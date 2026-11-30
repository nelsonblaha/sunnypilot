#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_50794465380606568);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4304859995120044070);
void pose_H_mod_fun(double *state, double *out_8576609491092607990);
void pose_f_fun(double *state, double dt, double *out_8688899385084730223);
void pose_F_fun(double *state, double dt, double *out_4286632168899592405);
void pose_h_4(double *state, double *unused, double *out_7433896546433130962);
void pose_H_4(double *state, double *unused, double *out_7378662009209709886);
void pose_h_10(double *state, double *unused, double *out_6142299763364321802);
void pose_H_10(double *state, double *unused, double *out_5766472612456734144);
void pose_h_13(double *state, double *unused, double *out_6418472068755105409);
void pose_H_13(double *state, double *unused, double *out_4166388183877377085);
void pose_h_14(double *state, double *unused, double *out_6868883884483518605);
void pose_H_14(double *state, double *unused, double *out_7985293632204469434);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}