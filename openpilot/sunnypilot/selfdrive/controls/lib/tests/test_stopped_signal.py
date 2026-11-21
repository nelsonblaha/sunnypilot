import time
import unittest
from unittest.mock import Mock, patch

import numpy as np

from openpilot.cereal import messaging
from openpilot.sunnypilot.selfdrive.controls.lib import e2e_alerts_helper as helper
from openpilot.sunnypilot.selfdrive.controls.lib.stopped_signal import CUE, SignalChange, lamp_colors


class TestStoppedSignal(unittest.TestCase):
  def test_padded_nv12_buffer(self):
    width, height, stride, offset = 960, 600, 1024, 1024*608
    buf = np.full(offset + stride*height//2, 128, dtype=np.uint8)
    uv = buf[offset:].reshape(-1, stride)
    uv[40:46,100:112:2], uv[40:46,101:112:2] = 98, 222
    reds, greens = lamp_colors(buf, width, height, stride, offset)
    self.assertEqual((len(reds), len(greens)), (1, 0))

  def test_transition_only_and_once(self):
    red, green = (100,20,5), (112,20,5)
    def run(frames):
      tracker = SignalChange()
      return sum(tracker.observe(100+i*.125,r,g) for i,(r,g) in enumerate(frames))
    a,b = ([red],[]), ([],[green])
    self.assertEqual(run([a]*8+[b]*10), 1)
    self.assertEqual(run([a]*8+[b]*10+[a]*8+[b]*8), 2)
    self.assertEqual(run([b]*10), 0)
    self.assertEqual(run([a]*8+[([],[])]*20+[b]*8), 0)
    self.assertEqual(run([([red],[green])]*8+[b]*8), 0)
    self.assertEqual(run([a]*8+[([],[(200,20,5)])]*8), 0)

  def test_mode_lead_standstill_and_stale_event(self):
    sm = messaging.SubMaster(['carState','carControl','radarState'])
    sm.valid['carState'] = True
    cue = messaging.new_message(None, valid=True, customReservedRawData0=CUE)
    with patch.object(helper.messaging, 'sub_sock'), patch.object(helper, 'Params') as params:
      params.return_value.get_bool.side_effect = lambda name: name == 'GreenLightAlert'
      obs = helper.E2EAlertsHelper()
    def set_data(service, **fields):
      message = messaging.new_message(service)
      for key,value in fields.items():
        setattr(getattr(message, service),key,value)
      sm.data[service]=getattr(message, service)
    for enabled in (False,True):
      for lead in (False,True):
        for stopped in (False,True):
          set_data('carState', standstill=stopped,vEgo=0. if stopped else .5)
          set_data('carControl', enabled=enabled)
          radar = messaging.new_message('radarState')
          radar.radarState.leadOne.present = lead
          sm.data['radarState'] = radar.radarState
          sm.logMonoTime['carState'] = time.monotonic_ns()
          cue.logMonoTime = time.monotonic_ns()
          with patch.object(helper.messaging,'recv_one_or_none',return_value=cue):
            events=Mock()
            obs.update(sm,events)
            self.assertEqual(obs.green_light_alert,stopped)
            self.assertEqual(events.add.called,stopped)
    cue.logMonoTime -= 2_000_000_000
    with patch.object(helper.messaging,'recv_one_or_none',return_value=cue):
      obs.update(sm,Mock())
      self.assertFalse(obs.green_light_alert)


if __name__ == '__main__':
  unittest.main()
