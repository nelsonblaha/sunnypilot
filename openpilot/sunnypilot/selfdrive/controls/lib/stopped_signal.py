"""Road-camera red-to-green attention cue. This observer has no vehicle output."""
from dataclasses import dataclass, field
import math
import os
import time

import numpy as np

SERVICE = 'customReservedRawData0'
CUE = b'stopped-red-to-green-v1'
PERIOD = 0.125


def lamps(mask):
  """Find compact illuminated patches at a nominal image width of 480 pixels."""
  ys, xs = np.nonzero(mask)
  if len(xs) > 4500:
    return []
  stride = mask.shape[1] + 2
  pixels = set((ys * stride + xs + 1).tolist())
  found = []
  while pixels:
    stack = [pixels.pop()]
    xmin = ymin = 10000
    xmax = ymax = count = 0
    while stack:
      p = stack.pop()
      y, x = divmod(p, stride)
      xmin, xmax = min(xmin, x), max(xmax, x)
      ymin, ymax = min(ymin, y), max(ymax, y)
      count += 1
      for q in (p - stride, p + stride, p - 1, p + 1):
        if q in pixels:
          pixels.remove(q)
          stack.append(q)
    w, h = xmax - xmin + 1, ymax - ymin + 1
    if 4 <= count and 2 <= min(w, h) and max(w, h) <= 30 and 0.5 <= w/h <= 2 and count >= w*h*.37:
      found.append(((xmin+xmax)/2-1, (ymin+ymax)/2, (w+h)/2))
  return found


def lamp_colors(data, width, height, stride, uv_offset):
  # Read subsampled NV12 directly; discard the lower road surface. The masks
  # include saturated halos around overexposed LED cores in night images.
  step = max(2, 2 * round(width / 960))
  rows = int(height * .54) // 2 * 2
  raw = np.frombuffer(data, dtype=np.uint8)
  y = raw[:rows*stride].reshape(rows, stride)[::step, :width:step].astype(np.int16)
  uv = raw[uv_offset:uv_offset+rows//2*stride].reshape(rows//2, stride)[::step//2]
  u = uv[:, :width:step].astype(np.int16)-128
  v = uv[:, 1:width:step].astype(np.int16)-128
  return lamps((v > 45) & (u < 8) & (y > 46)), lamps((v < -30) & (u > -65) & (y > 88))


def same(a, b):
  return math.hypot(a[0]-b[0], a[1]-b[1]) <= max(2, min(a[2], b[2])*.65)


def adjacent(red, green):
  # Horizontal heads usually progress right, vertical heads down.
  dx, dy = green[0]-red[0], green[1]-red[1]
  diameter = (red[2]+green[2])/2
  return (.4 <= green[2]/red[2] <= 2.5 and
          .65*diameter <= max(dx, dy) <= 5*diameter and
          abs(min(dx, dy)) <= max(2., .75*diameter))


@dataclass
class Track:
  red: tuple
  since: float
  last_red: float
  old_greens: list = field(default_factory=list)
  green: tuple | None = None
  green_since: float = 0.


class SignalChange:
  def __init__(self):
    self.reset()

  def reset(self):
    self.tracks = []
    self.last_frame = 0.
    self.reported_green = None

  def observe(self, stamp, reds, greens):
    if stamp <= self.last_frame or stamp-self.last_frame > .45:
      self.reset()
    self.last_frame = stamp
    if self.reported_green is not None:
      # One chime per transition. Re-arm only when the same head shows red again.
      red, green = self.reported_green
      if any(same(green, g) for g in greens) or not any(same(red, r) for r in reds):
        return False
      self.reported_green = None

    kept = []
    for track in self.tracks:
      if any(same(track.red, r) for r in reds):
        track.last_red = stamp
        track.green = None
        for g in greens:
          if adjacent(track.red, g) and not any(same(g, old) for old, _ in track.old_greens):
            track.old_greens.append((g, stamp))
      elif track.last_red-track.since >= .4 and stamp-track.last_red <= 1.25:
        matches = [g for g in greens if adjacent(track.red, g) and not any(same(g, old) and track.last_red-first > .25
                      for old, first in track.old_greens)]
        if len(matches) == 1:
          g = matches[0]
          if track.green is None or not same(track.green, g):
            track.green, track.green_since = g, stamp
          elif stamp-track.green_since >= .25:
            self.reported_green = (track.red, g)
            self.tracks.clear()
            return True
        else:
          track.green = None
      else:
        continue
      kept.append(track)
    for r in reds:
      if len(kept) < 40 and not any(same(t.red, r) for t in kept):
        kept.append(Track(r, stamp, stamp, [(g, stamp) for g in greens if adjacent(r, g)]))
    self.tracks = kept
    return False


def main():
  from msgq.visionipc import VisionIpcClient
  from openpilot.cereal import messaging
  from openpilot.cereal.visionipc import VisionStreamType
  from openpilot.common.params import Params

  os.nice(10)
  params = Params()
  sm = messaging.SubMaster(['carState'])
  pm = messaging.PubMaster([SERVICE])
  cam = VisionIpcClient('camerad', VisionStreamType.VISION_STREAM_NARROW_ROAD, True)
  tracker = SignalChange()
  camera_clock = getattr(time, 'CLOCK_BOOTTIME', time.CLOCK_MONOTONIC)
  while True:
    time.sleep(PERIOD)
    sm.update(0)
    cs = sm['carState']
    if (not sm.valid['carState'] or not 0 <= time.monotonic()-sm.logMonoTime['carState']*1e-9 <= .3 or
        not cs.standstill or cs.vEgo > .1 or not params.get_bool('GreenLightAlert')):
      tracker.reset()
      continue
    if not cam.is_connected() and not cam.connect(False):
      tracker.reset()
      continue
    buf = cam.recv(20)
    stamp = cam.timestamp_sof * 1e-9
    # camerad fills frame ID and timestamps; its optional IPC valid field is unset.
    if buf is None or not 0 <= time.clock_gettime(camera_clock)-stamp <= .35:
      tracker.reset()
      continue
    reds, greens = lamp_colors(buf.data, buf.width, buf.height, buf.stride, buf.uv_offset)
    if tracker.observe(stamp, reds, greens):
      msg = messaging.new_message(None, valid=True, customReservedRawData0=CUE)
      pm.send(SERVICE, msg)


if __name__ == '__main__':
  main()
