#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3797835567946030688) {
   out_3797835567946030688[0] = delta_x[0] + nom_x[0];
   out_3797835567946030688[1] = delta_x[1] + nom_x[1];
   out_3797835567946030688[2] = delta_x[2] + nom_x[2];
   out_3797835567946030688[3] = delta_x[3] + nom_x[3];
   out_3797835567946030688[4] = delta_x[4] + nom_x[4];
   out_3797835567946030688[5] = delta_x[5] + nom_x[5];
   out_3797835567946030688[6] = delta_x[6] + nom_x[6];
   out_3797835567946030688[7] = delta_x[7] + nom_x[7];
   out_3797835567946030688[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4069369260796895331) {
   out_4069369260796895331[0] = -nom_x[0] + true_x[0];
   out_4069369260796895331[1] = -nom_x[1] + true_x[1];
   out_4069369260796895331[2] = -nom_x[2] + true_x[2];
   out_4069369260796895331[3] = -nom_x[3] + true_x[3];
   out_4069369260796895331[4] = -nom_x[4] + true_x[4];
   out_4069369260796895331[5] = -nom_x[5] + true_x[5];
   out_4069369260796895331[6] = -nom_x[6] + true_x[6];
   out_4069369260796895331[7] = -nom_x[7] + true_x[7];
   out_4069369260796895331[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8899420194313571430) {
   out_8899420194313571430[0] = 1.0;
   out_8899420194313571430[1] = 0.0;
   out_8899420194313571430[2] = 0.0;
   out_8899420194313571430[3] = 0.0;
   out_8899420194313571430[4] = 0.0;
   out_8899420194313571430[5] = 0.0;
   out_8899420194313571430[6] = 0.0;
   out_8899420194313571430[7] = 0.0;
   out_8899420194313571430[8] = 0.0;
   out_8899420194313571430[9] = 0.0;
   out_8899420194313571430[10] = 1.0;
   out_8899420194313571430[11] = 0.0;
   out_8899420194313571430[12] = 0.0;
   out_8899420194313571430[13] = 0.0;
   out_8899420194313571430[14] = 0.0;
   out_8899420194313571430[15] = 0.0;
   out_8899420194313571430[16] = 0.0;
   out_8899420194313571430[17] = 0.0;
   out_8899420194313571430[18] = 0.0;
   out_8899420194313571430[19] = 0.0;
   out_8899420194313571430[20] = 1.0;
   out_8899420194313571430[21] = 0.0;
   out_8899420194313571430[22] = 0.0;
   out_8899420194313571430[23] = 0.0;
   out_8899420194313571430[24] = 0.0;
   out_8899420194313571430[25] = 0.0;
   out_8899420194313571430[26] = 0.0;
   out_8899420194313571430[27] = 0.0;
   out_8899420194313571430[28] = 0.0;
   out_8899420194313571430[29] = 0.0;
   out_8899420194313571430[30] = 1.0;
   out_8899420194313571430[31] = 0.0;
   out_8899420194313571430[32] = 0.0;
   out_8899420194313571430[33] = 0.0;
   out_8899420194313571430[34] = 0.0;
   out_8899420194313571430[35] = 0.0;
   out_8899420194313571430[36] = 0.0;
   out_8899420194313571430[37] = 0.0;
   out_8899420194313571430[38] = 0.0;
   out_8899420194313571430[39] = 0.0;
   out_8899420194313571430[40] = 1.0;
   out_8899420194313571430[41] = 0.0;
   out_8899420194313571430[42] = 0.0;
   out_8899420194313571430[43] = 0.0;
   out_8899420194313571430[44] = 0.0;
   out_8899420194313571430[45] = 0.0;
   out_8899420194313571430[46] = 0.0;
   out_8899420194313571430[47] = 0.0;
   out_8899420194313571430[48] = 0.0;
   out_8899420194313571430[49] = 0.0;
   out_8899420194313571430[50] = 1.0;
   out_8899420194313571430[51] = 0.0;
   out_8899420194313571430[52] = 0.0;
   out_8899420194313571430[53] = 0.0;
   out_8899420194313571430[54] = 0.0;
   out_8899420194313571430[55] = 0.0;
   out_8899420194313571430[56] = 0.0;
   out_8899420194313571430[57] = 0.0;
   out_8899420194313571430[58] = 0.0;
   out_8899420194313571430[59] = 0.0;
   out_8899420194313571430[60] = 1.0;
   out_8899420194313571430[61] = 0.0;
   out_8899420194313571430[62] = 0.0;
   out_8899420194313571430[63] = 0.0;
   out_8899420194313571430[64] = 0.0;
   out_8899420194313571430[65] = 0.0;
   out_8899420194313571430[66] = 0.0;
   out_8899420194313571430[67] = 0.0;
   out_8899420194313571430[68] = 0.0;
   out_8899420194313571430[69] = 0.0;
   out_8899420194313571430[70] = 1.0;
   out_8899420194313571430[71] = 0.0;
   out_8899420194313571430[72] = 0.0;
   out_8899420194313571430[73] = 0.0;
   out_8899420194313571430[74] = 0.0;
   out_8899420194313571430[75] = 0.0;
   out_8899420194313571430[76] = 0.0;
   out_8899420194313571430[77] = 0.0;
   out_8899420194313571430[78] = 0.0;
   out_8899420194313571430[79] = 0.0;
   out_8899420194313571430[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3182346709030584390) {
   out_3182346709030584390[0] = state[0];
   out_3182346709030584390[1] = state[1];
   out_3182346709030584390[2] = state[2];
   out_3182346709030584390[3] = state[3];
   out_3182346709030584390[4] = state[4];
   out_3182346709030584390[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3182346709030584390[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3182346709030584390[7] = state[7];
   out_3182346709030584390[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5258347676136404011) {
   out_5258347676136404011[0] = 1;
   out_5258347676136404011[1] = 0;
   out_5258347676136404011[2] = 0;
   out_5258347676136404011[3] = 0;
   out_5258347676136404011[4] = 0;
   out_5258347676136404011[5] = 0;
   out_5258347676136404011[6] = 0;
   out_5258347676136404011[7] = 0;
   out_5258347676136404011[8] = 0;
   out_5258347676136404011[9] = 0;
   out_5258347676136404011[10] = 1;
   out_5258347676136404011[11] = 0;
   out_5258347676136404011[12] = 0;
   out_5258347676136404011[13] = 0;
   out_5258347676136404011[14] = 0;
   out_5258347676136404011[15] = 0;
   out_5258347676136404011[16] = 0;
   out_5258347676136404011[17] = 0;
   out_5258347676136404011[18] = 0;
   out_5258347676136404011[19] = 0;
   out_5258347676136404011[20] = 1;
   out_5258347676136404011[21] = 0;
   out_5258347676136404011[22] = 0;
   out_5258347676136404011[23] = 0;
   out_5258347676136404011[24] = 0;
   out_5258347676136404011[25] = 0;
   out_5258347676136404011[26] = 0;
   out_5258347676136404011[27] = 0;
   out_5258347676136404011[28] = 0;
   out_5258347676136404011[29] = 0;
   out_5258347676136404011[30] = 1;
   out_5258347676136404011[31] = 0;
   out_5258347676136404011[32] = 0;
   out_5258347676136404011[33] = 0;
   out_5258347676136404011[34] = 0;
   out_5258347676136404011[35] = 0;
   out_5258347676136404011[36] = 0;
   out_5258347676136404011[37] = 0;
   out_5258347676136404011[38] = 0;
   out_5258347676136404011[39] = 0;
   out_5258347676136404011[40] = 1;
   out_5258347676136404011[41] = 0;
   out_5258347676136404011[42] = 0;
   out_5258347676136404011[43] = 0;
   out_5258347676136404011[44] = 0;
   out_5258347676136404011[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5258347676136404011[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5258347676136404011[47] = -dt*stiffness_front*state[0]/state[1];
   out_5258347676136404011[48] = -dt*stiffness_front*state[0]/state[1];
   out_5258347676136404011[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5258347676136404011[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5258347676136404011[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5258347676136404011[52] = dt*stiffness_front*state[0]/state[1];
   out_5258347676136404011[53] = -9.8100000000000005*dt;
   out_5258347676136404011[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5258347676136404011[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5258347676136404011[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5258347676136404011[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5258347676136404011[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5258347676136404011[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5258347676136404011[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5258347676136404011[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5258347676136404011[62] = 0;
   out_5258347676136404011[63] = 0;
   out_5258347676136404011[64] = 0;
   out_5258347676136404011[65] = 0;
   out_5258347676136404011[66] = 0;
   out_5258347676136404011[67] = 0;
   out_5258347676136404011[68] = 0;
   out_5258347676136404011[69] = 0;
   out_5258347676136404011[70] = 1;
   out_5258347676136404011[71] = 0;
   out_5258347676136404011[72] = 0;
   out_5258347676136404011[73] = 0;
   out_5258347676136404011[74] = 0;
   out_5258347676136404011[75] = 0;
   out_5258347676136404011[76] = 0;
   out_5258347676136404011[77] = 0;
   out_5258347676136404011[78] = 0;
   out_5258347676136404011[79] = 0;
   out_5258347676136404011[80] = 1;
}
void h_25(double *state, double *unused, double *out_6982565791102037926) {
   out_6982565791102037926[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8780876117313772937) {
   out_8780876117313772937[0] = 0;
   out_8780876117313772937[1] = 0;
   out_8780876117313772937[2] = 0;
   out_8780876117313772937[3] = 0;
   out_8780876117313772937[4] = 0;
   out_8780876117313772937[5] = 0;
   out_8780876117313772937[6] = 1;
   out_8780876117313772937[7] = 0;
   out_8780876117313772937[8] = 0;
}
void h_24(double *state, double *unused, double *out_2429091666035046636) {
   out_2429091666035046636[0] = state[4];
   out_2429091666035046636[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1818513945521756617) {
   out_1818513945521756617[0] = 0;
   out_1818513945521756617[1] = 0;
   out_1818513945521756617[2] = 0;
   out_1818513945521756617[3] = 0;
   out_1818513945521756617[4] = 1;
   out_1818513945521756617[5] = 0;
   out_1818513945521756617[6] = 0;
   out_1818513945521756617[7] = 0;
   out_1818513945521756617[8] = 0;
   out_1818513945521756617[9] = 0;
   out_1818513945521756617[10] = 0;
   out_1818513945521756617[11] = 0;
   out_1818513945521756617[12] = 0;
   out_1818513945521756617[13] = 0;
   out_1818513945521756617[14] = 1;
   out_1818513945521756617[15] = 0;
   out_1818513945521756617[16] = 0;
   out_1818513945521756617[17] = 0;
}
void h_30(double *state, double *unused, double *out_6707371728817532037) {
   out_6707371728817532037[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4253179787186164739) {
   out_4253179787186164739[0] = 0;
   out_4253179787186164739[1] = 0;
   out_4253179787186164739[2] = 0;
   out_4253179787186164739[3] = 0;
   out_4253179787186164739[4] = 1;
   out_4253179787186164739[5] = 0;
   out_4253179787186164739[6] = 0;
   out_4253179787186164739[7] = 0;
   out_4253179787186164739[8] = 0;
}
void h_26(double *state, double *unused, double *out_8187299833391878997) {
   out_8187299833391878997[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5039372798439716713) {
   out_5039372798439716713[0] = 0;
   out_5039372798439716713[1] = 0;
   out_5039372798439716713[2] = 0;
   out_5039372798439716713[3] = 0;
   out_5039372798439716713[4] = 0;
   out_5039372798439716713[5] = 0;
   out_5039372798439716713[6] = 0;
   out_5039372798439716713[7] = 1;
   out_5039372798439716713[8] = 0;
}
void h_27(double *state, double *unused, double *out_9084006909973295341) {
   out_9084006909973295341[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2078416475385739828) {
   out_2078416475385739828[0] = 0;
   out_2078416475385739828[1] = 0;
   out_2078416475385739828[2] = 0;
   out_2078416475385739828[3] = 1;
   out_2078416475385739828[4] = 0;
   out_2078416475385739828[5] = 0;
   out_2078416475385739828[6] = 0;
   out_2078416475385739828[7] = 0;
   out_2078416475385739828[8] = 0;
}
void h_29(double *state, double *unused, double *out_1880790952987309371) {
   out_1880790952987309371[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4763411131500556923) {
   out_4763411131500556923[0] = 0;
   out_4763411131500556923[1] = 1;
   out_4763411131500556923[2] = 0;
   out_4763411131500556923[3] = 0;
   out_4763411131500556923[4] = 0;
   out_4763411131500556923[5] = 0;
   out_4763411131500556923[6] = 0;
   out_4763411131500556923[7] = 0;
   out_4763411131500556923[8] = 0;
}
void h_28(double *state, double *unused, double *out_4361063896075410630) {
   out_4361063896075410630[0] = state[0];
}
void H_28(double *state, double *unused, double *out_318987885568973651) {
   out_318987885568973651[0] = 1;
   out_318987885568973651[1] = 0;
   out_318987885568973651[2] = 0;
   out_318987885568973651[3] = 0;
   out_318987885568973651[4] = 0;
   out_318987885568973651[5] = 0;
   out_318987885568973651[6] = 0;
   out_318987885568973651[7] = 0;
   out_318987885568973651[8] = 0;
}
void h_31(double *state, double *unused, double *out_7826728754353491340) {
   out_7826728754353491340[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4413164696206365237) {
   out_4413164696206365237[0] = 0;
   out_4413164696206365237[1] = 0;
   out_4413164696206365237[2] = 0;
   out_4413164696206365237[3] = 0;
   out_4413164696206365237[4] = 0;
   out_4413164696206365237[5] = 0;
   out_4413164696206365237[6] = 0;
   out_4413164696206365237[7] = 0;
   out_4413164696206365237[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3797835567946030688) {
  err_fun(nom_x, delta_x, out_3797835567946030688);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4069369260796895331) {
  inv_err_fun(nom_x, true_x, out_4069369260796895331);
}
void car_H_mod_fun(double *state, double *out_8899420194313571430) {
  H_mod_fun(state, out_8899420194313571430);
}
void car_f_fun(double *state, double dt, double *out_3182346709030584390) {
  f_fun(state,  dt, out_3182346709030584390);
}
void car_F_fun(double *state, double dt, double *out_5258347676136404011) {
  F_fun(state,  dt, out_5258347676136404011);
}
void car_h_25(double *state, double *unused, double *out_6982565791102037926) {
  h_25(state, unused, out_6982565791102037926);
}
void car_H_25(double *state, double *unused, double *out_8780876117313772937) {
  H_25(state, unused, out_8780876117313772937);
}
void car_h_24(double *state, double *unused, double *out_2429091666035046636) {
  h_24(state, unused, out_2429091666035046636);
}
void car_H_24(double *state, double *unused, double *out_1818513945521756617) {
  H_24(state, unused, out_1818513945521756617);
}
void car_h_30(double *state, double *unused, double *out_6707371728817532037) {
  h_30(state, unused, out_6707371728817532037);
}
void car_H_30(double *state, double *unused, double *out_4253179787186164739) {
  H_30(state, unused, out_4253179787186164739);
}
void car_h_26(double *state, double *unused, double *out_8187299833391878997) {
  h_26(state, unused, out_8187299833391878997);
}
void car_H_26(double *state, double *unused, double *out_5039372798439716713) {
  H_26(state, unused, out_5039372798439716713);
}
void car_h_27(double *state, double *unused, double *out_9084006909973295341) {
  h_27(state, unused, out_9084006909973295341);
}
void car_H_27(double *state, double *unused, double *out_2078416475385739828) {
  H_27(state, unused, out_2078416475385739828);
}
void car_h_29(double *state, double *unused, double *out_1880790952987309371) {
  h_29(state, unused, out_1880790952987309371);
}
void car_H_29(double *state, double *unused, double *out_4763411131500556923) {
  H_29(state, unused, out_4763411131500556923);
}
void car_h_28(double *state, double *unused, double *out_4361063896075410630) {
  h_28(state, unused, out_4361063896075410630);
}
void car_H_28(double *state, double *unused, double *out_318987885568973651) {
  H_28(state, unused, out_318987885568973651);
}
void car_h_31(double *state, double *unused, double *out_7826728754353491340) {
  h_31(state, unused, out_7826728754353491340);
}
void car_H_31(double *state, double *unused, double *out_4413164696206365237) {
  H_31(state, unused, out_4413164696206365237);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
