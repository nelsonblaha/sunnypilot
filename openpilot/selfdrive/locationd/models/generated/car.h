#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3797835567946030688);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4069369260796895331);
void car_H_mod_fun(double *state, double *out_8899420194313571430);
void car_f_fun(double *state, double dt, double *out_3182346709030584390);
void car_F_fun(double *state, double dt, double *out_5258347676136404011);
void car_h_25(double *state, double *unused, double *out_6982565791102037926);
void car_H_25(double *state, double *unused, double *out_8780876117313772937);
void car_h_24(double *state, double *unused, double *out_2429091666035046636);
void car_H_24(double *state, double *unused, double *out_1818513945521756617);
void car_h_30(double *state, double *unused, double *out_6707371728817532037);
void car_H_30(double *state, double *unused, double *out_4253179787186164739);
void car_h_26(double *state, double *unused, double *out_8187299833391878997);
void car_H_26(double *state, double *unused, double *out_5039372798439716713);
void car_h_27(double *state, double *unused, double *out_9084006909973295341);
void car_H_27(double *state, double *unused, double *out_2078416475385739828);
void car_h_29(double *state, double *unused, double *out_1880790952987309371);
void car_H_29(double *state, double *unused, double *out_4763411131500556923);
void car_h_28(double *state, double *unused, double *out_4361063896075410630);
void car_H_28(double *state, double *unused, double *out_318987885568973651);
void car_h_31(double *state, double *unused, double *out_7826728754353491340);
void car_H_31(double *state, double *unused, double *out_4413164696206365237);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}