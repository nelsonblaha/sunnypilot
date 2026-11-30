#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_50794465380606568) {
   out_50794465380606568[0] = delta_x[0] + nom_x[0];
   out_50794465380606568[1] = delta_x[1] + nom_x[1];
   out_50794465380606568[2] = delta_x[2] + nom_x[2];
   out_50794465380606568[3] = delta_x[3] + nom_x[3];
   out_50794465380606568[4] = delta_x[4] + nom_x[4];
   out_50794465380606568[5] = delta_x[5] + nom_x[5];
   out_50794465380606568[6] = delta_x[6] + nom_x[6];
   out_50794465380606568[7] = delta_x[7] + nom_x[7];
   out_50794465380606568[8] = delta_x[8] + nom_x[8];
   out_50794465380606568[9] = delta_x[9] + nom_x[9];
   out_50794465380606568[10] = delta_x[10] + nom_x[10];
   out_50794465380606568[11] = delta_x[11] + nom_x[11];
   out_50794465380606568[12] = delta_x[12] + nom_x[12];
   out_50794465380606568[13] = delta_x[13] + nom_x[13];
   out_50794465380606568[14] = delta_x[14] + nom_x[14];
   out_50794465380606568[15] = delta_x[15] + nom_x[15];
   out_50794465380606568[16] = delta_x[16] + nom_x[16];
   out_50794465380606568[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4304859995120044070) {
   out_4304859995120044070[0] = -nom_x[0] + true_x[0];
   out_4304859995120044070[1] = -nom_x[1] + true_x[1];
   out_4304859995120044070[2] = -nom_x[2] + true_x[2];
   out_4304859995120044070[3] = -nom_x[3] + true_x[3];
   out_4304859995120044070[4] = -nom_x[4] + true_x[4];
   out_4304859995120044070[5] = -nom_x[5] + true_x[5];
   out_4304859995120044070[6] = -nom_x[6] + true_x[6];
   out_4304859995120044070[7] = -nom_x[7] + true_x[7];
   out_4304859995120044070[8] = -nom_x[8] + true_x[8];
   out_4304859995120044070[9] = -nom_x[9] + true_x[9];
   out_4304859995120044070[10] = -nom_x[10] + true_x[10];
   out_4304859995120044070[11] = -nom_x[11] + true_x[11];
   out_4304859995120044070[12] = -nom_x[12] + true_x[12];
   out_4304859995120044070[13] = -nom_x[13] + true_x[13];
   out_4304859995120044070[14] = -nom_x[14] + true_x[14];
   out_4304859995120044070[15] = -nom_x[15] + true_x[15];
   out_4304859995120044070[16] = -nom_x[16] + true_x[16];
   out_4304859995120044070[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8576609491092607990) {
   out_8576609491092607990[0] = 1.0;
   out_8576609491092607990[1] = 0.0;
   out_8576609491092607990[2] = 0.0;
   out_8576609491092607990[3] = 0.0;
   out_8576609491092607990[4] = 0.0;
   out_8576609491092607990[5] = 0.0;
   out_8576609491092607990[6] = 0.0;
   out_8576609491092607990[7] = 0.0;
   out_8576609491092607990[8] = 0.0;
   out_8576609491092607990[9] = 0.0;
   out_8576609491092607990[10] = 0.0;
   out_8576609491092607990[11] = 0.0;
   out_8576609491092607990[12] = 0.0;
   out_8576609491092607990[13] = 0.0;
   out_8576609491092607990[14] = 0.0;
   out_8576609491092607990[15] = 0.0;
   out_8576609491092607990[16] = 0.0;
   out_8576609491092607990[17] = 0.0;
   out_8576609491092607990[18] = 0.0;
   out_8576609491092607990[19] = 1.0;
   out_8576609491092607990[20] = 0.0;
   out_8576609491092607990[21] = 0.0;
   out_8576609491092607990[22] = 0.0;
   out_8576609491092607990[23] = 0.0;
   out_8576609491092607990[24] = 0.0;
   out_8576609491092607990[25] = 0.0;
   out_8576609491092607990[26] = 0.0;
   out_8576609491092607990[27] = 0.0;
   out_8576609491092607990[28] = 0.0;
   out_8576609491092607990[29] = 0.0;
   out_8576609491092607990[30] = 0.0;
   out_8576609491092607990[31] = 0.0;
   out_8576609491092607990[32] = 0.0;
   out_8576609491092607990[33] = 0.0;
   out_8576609491092607990[34] = 0.0;
   out_8576609491092607990[35] = 0.0;
   out_8576609491092607990[36] = 0.0;
   out_8576609491092607990[37] = 0.0;
   out_8576609491092607990[38] = 1.0;
   out_8576609491092607990[39] = 0.0;
   out_8576609491092607990[40] = 0.0;
   out_8576609491092607990[41] = 0.0;
   out_8576609491092607990[42] = 0.0;
   out_8576609491092607990[43] = 0.0;
   out_8576609491092607990[44] = 0.0;
   out_8576609491092607990[45] = 0.0;
   out_8576609491092607990[46] = 0.0;
   out_8576609491092607990[47] = 0.0;
   out_8576609491092607990[48] = 0.0;
   out_8576609491092607990[49] = 0.0;
   out_8576609491092607990[50] = 0.0;
   out_8576609491092607990[51] = 0.0;
   out_8576609491092607990[52] = 0.0;
   out_8576609491092607990[53] = 0.0;
   out_8576609491092607990[54] = 0.0;
   out_8576609491092607990[55] = 0.0;
   out_8576609491092607990[56] = 0.0;
   out_8576609491092607990[57] = 1.0;
   out_8576609491092607990[58] = 0.0;
   out_8576609491092607990[59] = 0.0;
   out_8576609491092607990[60] = 0.0;
   out_8576609491092607990[61] = 0.0;
   out_8576609491092607990[62] = 0.0;
   out_8576609491092607990[63] = 0.0;
   out_8576609491092607990[64] = 0.0;
   out_8576609491092607990[65] = 0.0;
   out_8576609491092607990[66] = 0.0;
   out_8576609491092607990[67] = 0.0;
   out_8576609491092607990[68] = 0.0;
   out_8576609491092607990[69] = 0.0;
   out_8576609491092607990[70] = 0.0;
   out_8576609491092607990[71] = 0.0;
   out_8576609491092607990[72] = 0.0;
   out_8576609491092607990[73] = 0.0;
   out_8576609491092607990[74] = 0.0;
   out_8576609491092607990[75] = 0.0;
   out_8576609491092607990[76] = 1.0;
   out_8576609491092607990[77] = 0.0;
   out_8576609491092607990[78] = 0.0;
   out_8576609491092607990[79] = 0.0;
   out_8576609491092607990[80] = 0.0;
   out_8576609491092607990[81] = 0.0;
   out_8576609491092607990[82] = 0.0;
   out_8576609491092607990[83] = 0.0;
   out_8576609491092607990[84] = 0.0;
   out_8576609491092607990[85] = 0.0;
   out_8576609491092607990[86] = 0.0;
   out_8576609491092607990[87] = 0.0;
   out_8576609491092607990[88] = 0.0;
   out_8576609491092607990[89] = 0.0;
   out_8576609491092607990[90] = 0.0;
   out_8576609491092607990[91] = 0.0;
   out_8576609491092607990[92] = 0.0;
   out_8576609491092607990[93] = 0.0;
   out_8576609491092607990[94] = 0.0;
   out_8576609491092607990[95] = 1.0;
   out_8576609491092607990[96] = 0.0;
   out_8576609491092607990[97] = 0.0;
   out_8576609491092607990[98] = 0.0;
   out_8576609491092607990[99] = 0.0;
   out_8576609491092607990[100] = 0.0;
   out_8576609491092607990[101] = 0.0;
   out_8576609491092607990[102] = 0.0;
   out_8576609491092607990[103] = 0.0;
   out_8576609491092607990[104] = 0.0;
   out_8576609491092607990[105] = 0.0;
   out_8576609491092607990[106] = 0.0;
   out_8576609491092607990[107] = 0.0;
   out_8576609491092607990[108] = 0.0;
   out_8576609491092607990[109] = 0.0;
   out_8576609491092607990[110] = 0.0;
   out_8576609491092607990[111] = 0.0;
   out_8576609491092607990[112] = 0.0;
   out_8576609491092607990[113] = 0.0;
   out_8576609491092607990[114] = 1.0;
   out_8576609491092607990[115] = 0.0;
   out_8576609491092607990[116] = 0.0;
   out_8576609491092607990[117] = 0.0;
   out_8576609491092607990[118] = 0.0;
   out_8576609491092607990[119] = 0.0;
   out_8576609491092607990[120] = 0.0;
   out_8576609491092607990[121] = 0.0;
   out_8576609491092607990[122] = 0.0;
   out_8576609491092607990[123] = 0.0;
   out_8576609491092607990[124] = 0.0;
   out_8576609491092607990[125] = 0.0;
   out_8576609491092607990[126] = 0.0;
   out_8576609491092607990[127] = 0.0;
   out_8576609491092607990[128] = 0.0;
   out_8576609491092607990[129] = 0.0;
   out_8576609491092607990[130] = 0.0;
   out_8576609491092607990[131] = 0.0;
   out_8576609491092607990[132] = 0.0;
   out_8576609491092607990[133] = 1.0;
   out_8576609491092607990[134] = 0.0;
   out_8576609491092607990[135] = 0.0;
   out_8576609491092607990[136] = 0.0;
   out_8576609491092607990[137] = 0.0;
   out_8576609491092607990[138] = 0.0;
   out_8576609491092607990[139] = 0.0;
   out_8576609491092607990[140] = 0.0;
   out_8576609491092607990[141] = 0.0;
   out_8576609491092607990[142] = 0.0;
   out_8576609491092607990[143] = 0.0;
   out_8576609491092607990[144] = 0.0;
   out_8576609491092607990[145] = 0.0;
   out_8576609491092607990[146] = 0.0;
   out_8576609491092607990[147] = 0.0;
   out_8576609491092607990[148] = 0.0;
   out_8576609491092607990[149] = 0.0;
   out_8576609491092607990[150] = 0.0;
   out_8576609491092607990[151] = 0.0;
   out_8576609491092607990[152] = 1.0;
   out_8576609491092607990[153] = 0.0;
   out_8576609491092607990[154] = 0.0;
   out_8576609491092607990[155] = 0.0;
   out_8576609491092607990[156] = 0.0;
   out_8576609491092607990[157] = 0.0;
   out_8576609491092607990[158] = 0.0;
   out_8576609491092607990[159] = 0.0;
   out_8576609491092607990[160] = 0.0;
   out_8576609491092607990[161] = 0.0;
   out_8576609491092607990[162] = 0.0;
   out_8576609491092607990[163] = 0.0;
   out_8576609491092607990[164] = 0.0;
   out_8576609491092607990[165] = 0.0;
   out_8576609491092607990[166] = 0.0;
   out_8576609491092607990[167] = 0.0;
   out_8576609491092607990[168] = 0.0;
   out_8576609491092607990[169] = 0.0;
   out_8576609491092607990[170] = 0.0;
   out_8576609491092607990[171] = 1.0;
   out_8576609491092607990[172] = 0.0;
   out_8576609491092607990[173] = 0.0;
   out_8576609491092607990[174] = 0.0;
   out_8576609491092607990[175] = 0.0;
   out_8576609491092607990[176] = 0.0;
   out_8576609491092607990[177] = 0.0;
   out_8576609491092607990[178] = 0.0;
   out_8576609491092607990[179] = 0.0;
   out_8576609491092607990[180] = 0.0;
   out_8576609491092607990[181] = 0.0;
   out_8576609491092607990[182] = 0.0;
   out_8576609491092607990[183] = 0.0;
   out_8576609491092607990[184] = 0.0;
   out_8576609491092607990[185] = 0.0;
   out_8576609491092607990[186] = 0.0;
   out_8576609491092607990[187] = 0.0;
   out_8576609491092607990[188] = 0.0;
   out_8576609491092607990[189] = 0.0;
   out_8576609491092607990[190] = 1.0;
   out_8576609491092607990[191] = 0.0;
   out_8576609491092607990[192] = 0.0;
   out_8576609491092607990[193] = 0.0;
   out_8576609491092607990[194] = 0.0;
   out_8576609491092607990[195] = 0.0;
   out_8576609491092607990[196] = 0.0;
   out_8576609491092607990[197] = 0.0;
   out_8576609491092607990[198] = 0.0;
   out_8576609491092607990[199] = 0.0;
   out_8576609491092607990[200] = 0.0;
   out_8576609491092607990[201] = 0.0;
   out_8576609491092607990[202] = 0.0;
   out_8576609491092607990[203] = 0.0;
   out_8576609491092607990[204] = 0.0;
   out_8576609491092607990[205] = 0.0;
   out_8576609491092607990[206] = 0.0;
   out_8576609491092607990[207] = 0.0;
   out_8576609491092607990[208] = 0.0;
   out_8576609491092607990[209] = 1.0;
   out_8576609491092607990[210] = 0.0;
   out_8576609491092607990[211] = 0.0;
   out_8576609491092607990[212] = 0.0;
   out_8576609491092607990[213] = 0.0;
   out_8576609491092607990[214] = 0.0;
   out_8576609491092607990[215] = 0.0;
   out_8576609491092607990[216] = 0.0;
   out_8576609491092607990[217] = 0.0;
   out_8576609491092607990[218] = 0.0;
   out_8576609491092607990[219] = 0.0;
   out_8576609491092607990[220] = 0.0;
   out_8576609491092607990[221] = 0.0;
   out_8576609491092607990[222] = 0.0;
   out_8576609491092607990[223] = 0.0;
   out_8576609491092607990[224] = 0.0;
   out_8576609491092607990[225] = 0.0;
   out_8576609491092607990[226] = 0.0;
   out_8576609491092607990[227] = 0.0;
   out_8576609491092607990[228] = 1.0;
   out_8576609491092607990[229] = 0.0;
   out_8576609491092607990[230] = 0.0;
   out_8576609491092607990[231] = 0.0;
   out_8576609491092607990[232] = 0.0;
   out_8576609491092607990[233] = 0.0;
   out_8576609491092607990[234] = 0.0;
   out_8576609491092607990[235] = 0.0;
   out_8576609491092607990[236] = 0.0;
   out_8576609491092607990[237] = 0.0;
   out_8576609491092607990[238] = 0.0;
   out_8576609491092607990[239] = 0.0;
   out_8576609491092607990[240] = 0.0;
   out_8576609491092607990[241] = 0.0;
   out_8576609491092607990[242] = 0.0;
   out_8576609491092607990[243] = 0.0;
   out_8576609491092607990[244] = 0.0;
   out_8576609491092607990[245] = 0.0;
   out_8576609491092607990[246] = 0.0;
   out_8576609491092607990[247] = 1.0;
   out_8576609491092607990[248] = 0.0;
   out_8576609491092607990[249] = 0.0;
   out_8576609491092607990[250] = 0.0;
   out_8576609491092607990[251] = 0.0;
   out_8576609491092607990[252] = 0.0;
   out_8576609491092607990[253] = 0.0;
   out_8576609491092607990[254] = 0.0;
   out_8576609491092607990[255] = 0.0;
   out_8576609491092607990[256] = 0.0;
   out_8576609491092607990[257] = 0.0;
   out_8576609491092607990[258] = 0.0;
   out_8576609491092607990[259] = 0.0;
   out_8576609491092607990[260] = 0.0;
   out_8576609491092607990[261] = 0.0;
   out_8576609491092607990[262] = 0.0;
   out_8576609491092607990[263] = 0.0;
   out_8576609491092607990[264] = 0.0;
   out_8576609491092607990[265] = 0.0;
   out_8576609491092607990[266] = 1.0;
   out_8576609491092607990[267] = 0.0;
   out_8576609491092607990[268] = 0.0;
   out_8576609491092607990[269] = 0.0;
   out_8576609491092607990[270] = 0.0;
   out_8576609491092607990[271] = 0.0;
   out_8576609491092607990[272] = 0.0;
   out_8576609491092607990[273] = 0.0;
   out_8576609491092607990[274] = 0.0;
   out_8576609491092607990[275] = 0.0;
   out_8576609491092607990[276] = 0.0;
   out_8576609491092607990[277] = 0.0;
   out_8576609491092607990[278] = 0.0;
   out_8576609491092607990[279] = 0.0;
   out_8576609491092607990[280] = 0.0;
   out_8576609491092607990[281] = 0.0;
   out_8576609491092607990[282] = 0.0;
   out_8576609491092607990[283] = 0.0;
   out_8576609491092607990[284] = 0.0;
   out_8576609491092607990[285] = 1.0;
   out_8576609491092607990[286] = 0.0;
   out_8576609491092607990[287] = 0.0;
   out_8576609491092607990[288] = 0.0;
   out_8576609491092607990[289] = 0.0;
   out_8576609491092607990[290] = 0.0;
   out_8576609491092607990[291] = 0.0;
   out_8576609491092607990[292] = 0.0;
   out_8576609491092607990[293] = 0.0;
   out_8576609491092607990[294] = 0.0;
   out_8576609491092607990[295] = 0.0;
   out_8576609491092607990[296] = 0.0;
   out_8576609491092607990[297] = 0.0;
   out_8576609491092607990[298] = 0.0;
   out_8576609491092607990[299] = 0.0;
   out_8576609491092607990[300] = 0.0;
   out_8576609491092607990[301] = 0.0;
   out_8576609491092607990[302] = 0.0;
   out_8576609491092607990[303] = 0.0;
   out_8576609491092607990[304] = 1.0;
   out_8576609491092607990[305] = 0.0;
   out_8576609491092607990[306] = 0.0;
   out_8576609491092607990[307] = 0.0;
   out_8576609491092607990[308] = 0.0;
   out_8576609491092607990[309] = 0.0;
   out_8576609491092607990[310] = 0.0;
   out_8576609491092607990[311] = 0.0;
   out_8576609491092607990[312] = 0.0;
   out_8576609491092607990[313] = 0.0;
   out_8576609491092607990[314] = 0.0;
   out_8576609491092607990[315] = 0.0;
   out_8576609491092607990[316] = 0.0;
   out_8576609491092607990[317] = 0.0;
   out_8576609491092607990[318] = 0.0;
   out_8576609491092607990[319] = 0.0;
   out_8576609491092607990[320] = 0.0;
   out_8576609491092607990[321] = 0.0;
   out_8576609491092607990[322] = 0.0;
   out_8576609491092607990[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8688899385084730223) {
   out_8688899385084730223[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8688899385084730223[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8688899385084730223[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8688899385084730223[3] = dt*state[12] + state[3];
   out_8688899385084730223[4] = dt*state[13] + state[4];
   out_8688899385084730223[5] = dt*state[14] + state[5];
   out_8688899385084730223[6] = state[6];
   out_8688899385084730223[7] = state[7];
   out_8688899385084730223[8] = state[8];
   out_8688899385084730223[9] = state[9];
   out_8688899385084730223[10] = state[10];
   out_8688899385084730223[11] = state[11];
   out_8688899385084730223[12] = state[12];
   out_8688899385084730223[13] = state[13];
   out_8688899385084730223[14] = state[14];
   out_8688899385084730223[15] = state[15];
   out_8688899385084730223[16] = state[16];
   out_8688899385084730223[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4286632168899592405) {
   out_4286632168899592405[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4286632168899592405[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4286632168899592405[2] = 0;
   out_4286632168899592405[3] = 0;
   out_4286632168899592405[4] = 0;
   out_4286632168899592405[5] = 0;
   out_4286632168899592405[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4286632168899592405[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4286632168899592405[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4286632168899592405[9] = 0;
   out_4286632168899592405[10] = 0;
   out_4286632168899592405[11] = 0;
   out_4286632168899592405[12] = 0;
   out_4286632168899592405[13] = 0;
   out_4286632168899592405[14] = 0;
   out_4286632168899592405[15] = 0;
   out_4286632168899592405[16] = 0;
   out_4286632168899592405[17] = 0;
   out_4286632168899592405[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4286632168899592405[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4286632168899592405[20] = 0;
   out_4286632168899592405[21] = 0;
   out_4286632168899592405[22] = 0;
   out_4286632168899592405[23] = 0;
   out_4286632168899592405[24] = 0;
   out_4286632168899592405[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4286632168899592405[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4286632168899592405[27] = 0;
   out_4286632168899592405[28] = 0;
   out_4286632168899592405[29] = 0;
   out_4286632168899592405[30] = 0;
   out_4286632168899592405[31] = 0;
   out_4286632168899592405[32] = 0;
   out_4286632168899592405[33] = 0;
   out_4286632168899592405[34] = 0;
   out_4286632168899592405[35] = 0;
   out_4286632168899592405[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4286632168899592405[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4286632168899592405[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4286632168899592405[39] = 0;
   out_4286632168899592405[40] = 0;
   out_4286632168899592405[41] = 0;
   out_4286632168899592405[42] = 0;
   out_4286632168899592405[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4286632168899592405[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4286632168899592405[45] = 0;
   out_4286632168899592405[46] = 0;
   out_4286632168899592405[47] = 0;
   out_4286632168899592405[48] = 0;
   out_4286632168899592405[49] = 0;
   out_4286632168899592405[50] = 0;
   out_4286632168899592405[51] = 0;
   out_4286632168899592405[52] = 0;
   out_4286632168899592405[53] = 0;
   out_4286632168899592405[54] = 0;
   out_4286632168899592405[55] = 0;
   out_4286632168899592405[56] = 0;
   out_4286632168899592405[57] = 1;
   out_4286632168899592405[58] = 0;
   out_4286632168899592405[59] = 0;
   out_4286632168899592405[60] = 0;
   out_4286632168899592405[61] = 0;
   out_4286632168899592405[62] = 0;
   out_4286632168899592405[63] = 0;
   out_4286632168899592405[64] = 0;
   out_4286632168899592405[65] = 0;
   out_4286632168899592405[66] = dt;
   out_4286632168899592405[67] = 0;
   out_4286632168899592405[68] = 0;
   out_4286632168899592405[69] = 0;
   out_4286632168899592405[70] = 0;
   out_4286632168899592405[71] = 0;
   out_4286632168899592405[72] = 0;
   out_4286632168899592405[73] = 0;
   out_4286632168899592405[74] = 0;
   out_4286632168899592405[75] = 0;
   out_4286632168899592405[76] = 1;
   out_4286632168899592405[77] = 0;
   out_4286632168899592405[78] = 0;
   out_4286632168899592405[79] = 0;
   out_4286632168899592405[80] = 0;
   out_4286632168899592405[81] = 0;
   out_4286632168899592405[82] = 0;
   out_4286632168899592405[83] = 0;
   out_4286632168899592405[84] = 0;
   out_4286632168899592405[85] = dt;
   out_4286632168899592405[86] = 0;
   out_4286632168899592405[87] = 0;
   out_4286632168899592405[88] = 0;
   out_4286632168899592405[89] = 0;
   out_4286632168899592405[90] = 0;
   out_4286632168899592405[91] = 0;
   out_4286632168899592405[92] = 0;
   out_4286632168899592405[93] = 0;
   out_4286632168899592405[94] = 0;
   out_4286632168899592405[95] = 1;
   out_4286632168899592405[96] = 0;
   out_4286632168899592405[97] = 0;
   out_4286632168899592405[98] = 0;
   out_4286632168899592405[99] = 0;
   out_4286632168899592405[100] = 0;
   out_4286632168899592405[101] = 0;
   out_4286632168899592405[102] = 0;
   out_4286632168899592405[103] = 0;
   out_4286632168899592405[104] = dt;
   out_4286632168899592405[105] = 0;
   out_4286632168899592405[106] = 0;
   out_4286632168899592405[107] = 0;
   out_4286632168899592405[108] = 0;
   out_4286632168899592405[109] = 0;
   out_4286632168899592405[110] = 0;
   out_4286632168899592405[111] = 0;
   out_4286632168899592405[112] = 0;
   out_4286632168899592405[113] = 0;
   out_4286632168899592405[114] = 1;
   out_4286632168899592405[115] = 0;
   out_4286632168899592405[116] = 0;
   out_4286632168899592405[117] = 0;
   out_4286632168899592405[118] = 0;
   out_4286632168899592405[119] = 0;
   out_4286632168899592405[120] = 0;
   out_4286632168899592405[121] = 0;
   out_4286632168899592405[122] = 0;
   out_4286632168899592405[123] = 0;
   out_4286632168899592405[124] = 0;
   out_4286632168899592405[125] = 0;
   out_4286632168899592405[126] = 0;
   out_4286632168899592405[127] = 0;
   out_4286632168899592405[128] = 0;
   out_4286632168899592405[129] = 0;
   out_4286632168899592405[130] = 0;
   out_4286632168899592405[131] = 0;
   out_4286632168899592405[132] = 0;
   out_4286632168899592405[133] = 1;
   out_4286632168899592405[134] = 0;
   out_4286632168899592405[135] = 0;
   out_4286632168899592405[136] = 0;
   out_4286632168899592405[137] = 0;
   out_4286632168899592405[138] = 0;
   out_4286632168899592405[139] = 0;
   out_4286632168899592405[140] = 0;
   out_4286632168899592405[141] = 0;
   out_4286632168899592405[142] = 0;
   out_4286632168899592405[143] = 0;
   out_4286632168899592405[144] = 0;
   out_4286632168899592405[145] = 0;
   out_4286632168899592405[146] = 0;
   out_4286632168899592405[147] = 0;
   out_4286632168899592405[148] = 0;
   out_4286632168899592405[149] = 0;
   out_4286632168899592405[150] = 0;
   out_4286632168899592405[151] = 0;
   out_4286632168899592405[152] = 1;
   out_4286632168899592405[153] = 0;
   out_4286632168899592405[154] = 0;
   out_4286632168899592405[155] = 0;
   out_4286632168899592405[156] = 0;
   out_4286632168899592405[157] = 0;
   out_4286632168899592405[158] = 0;
   out_4286632168899592405[159] = 0;
   out_4286632168899592405[160] = 0;
   out_4286632168899592405[161] = 0;
   out_4286632168899592405[162] = 0;
   out_4286632168899592405[163] = 0;
   out_4286632168899592405[164] = 0;
   out_4286632168899592405[165] = 0;
   out_4286632168899592405[166] = 0;
   out_4286632168899592405[167] = 0;
   out_4286632168899592405[168] = 0;
   out_4286632168899592405[169] = 0;
   out_4286632168899592405[170] = 0;
   out_4286632168899592405[171] = 1;
   out_4286632168899592405[172] = 0;
   out_4286632168899592405[173] = 0;
   out_4286632168899592405[174] = 0;
   out_4286632168899592405[175] = 0;
   out_4286632168899592405[176] = 0;
   out_4286632168899592405[177] = 0;
   out_4286632168899592405[178] = 0;
   out_4286632168899592405[179] = 0;
   out_4286632168899592405[180] = 0;
   out_4286632168899592405[181] = 0;
   out_4286632168899592405[182] = 0;
   out_4286632168899592405[183] = 0;
   out_4286632168899592405[184] = 0;
   out_4286632168899592405[185] = 0;
   out_4286632168899592405[186] = 0;
   out_4286632168899592405[187] = 0;
   out_4286632168899592405[188] = 0;
   out_4286632168899592405[189] = 0;
   out_4286632168899592405[190] = 1;
   out_4286632168899592405[191] = 0;
   out_4286632168899592405[192] = 0;
   out_4286632168899592405[193] = 0;
   out_4286632168899592405[194] = 0;
   out_4286632168899592405[195] = 0;
   out_4286632168899592405[196] = 0;
   out_4286632168899592405[197] = 0;
   out_4286632168899592405[198] = 0;
   out_4286632168899592405[199] = 0;
   out_4286632168899592405[200] = 0;
   out_4286632168899592405[201] = 0;
   out_4286632168899592405[202] = 0;
   out_4286632168899592405[203] = 0;
   out_4286632168899592405[204] = 0;
   out_4286632168899592405[205] = 0;
   out_4286632168899592405[206] = 0;
   out_4286632168899592405[207] = 0;
   out_4286632168899592405[208] = 0;
   out_4286632168899592405[209] = 1;
   out_4286632168899592405[210] = 0;
   out_4286632168899592405[211] = 0;
   out_4286632168899592405[212] = 0;
   out_4286632168899592405[213] = 0;
   out_4286632168899592405[214] = 0;
   out_4286632168899592405[215] = 0;
   out_4286632168899592405[216] = 0;
   out_4286632168899592405[217] = 0;
   out_4286632168899592405[218] = 0;
   out_4286632168899592405[219] = 0;
   out_4286632168899592405[220] = 0;
   out_4286632168899592405[221] = 0;
   out_4286632168899592405[222] = 0;
   out_4286632168899592405[223] = 0;
   out_4286632168899592405[224] = 0;
   out_4286632168899592405[225] = 0;
   out_4286632168899592405[226] = 0;
   out_4286632168899592405[227] = 0;
   out_4286632168899592405[228] = 1;
   out_4286632168899592405[229] = 0;
   out_4286632168899592405[230] = 0;
   out_4286632168899592405[231] = 0;
   out_4286632168899592405[232] = 0;
   out_4286632168899592405[233] = 0;
   out_4286632168899592405[234] = 0;
   out_4286632168899592405[235] = 0;
   out_4286632168899592405[236] = 0;
   out_4286632168899592405[237] = 0;
   out_4286632168899592405[238] = 0;
   out_4286632168899592405[239] = 0;
   out_4286632168899592405[240] = 0;
   out_4286632168899592405[241] = 0;
   out_4286632168899592405[242] = 0;
   out_4286632168899592405[243] = 0;
   out_4286632168899592405[244] = 0;
   out_4286632168899592405[245] = 0;
   out_4286632168899592405[246] = 0;
   out_4286632168899592405[247] = 1;
   out_4286632168899592405[248] = 0;
   out_4286632168899592405[249] = 0;
   out_4286632168899592405[250] = 0;
   out_4286632168899592405[251] = 0;
   out_4286632168899592405[252] = 0;
   out_4286632168899592405[253] = 0;
   out_4286632168899592405[254] = 0;
   out_4286632168899592405[255] = 0;
   out_4286632168899592405[256] = 0;
   out_4286632168899592405[257] = 0;
   out_4286632168899592405[258] = 0;
   out_4286632168899592405[259] = 0;
   out_4286632168899592405[260] = 0;
   out_4286632168899592405[261] = 0;
   out_4286632168899592405[262] = 0;
   out_4286632168899592405[263] = 0;
   out_4286632168899592405[264] = 0;
   out_4286632168899592405[265] = 0;
   out_4286632168899592405[266] = 1;
   out_4286632168899592405[267] = 0;
   out_4286632168899592405[268] = 0;
   out_4286632168899592405[269] = 0;
   out_4286632168899592405[270] = 0;
   out_4286632168899592405[271] = 0;
   out_4286632168899592405[272] = 0;
   out_4286632168899592405[273] = 0;
   out_4286632168899592405[274] = 0;
   out_4286632168899592405[275] = 0;
   out_4286632168899592405[276] = 0;
   out_4286632168899592405[277] = 0;
   out_4286632168899592405[278] = 0;
   out_4286632168899592405[279] = 0;
   out_4286632168899592405[280] = 0;
   out_4286632168899592405[281] = 0;
   out_4286632168899592405[282] = 0;
   out_4286632168899592405[283] = 0;
   out_4286632168899592405[284] = 0;
   out_4286632168899592405[285] = 1;
   out_4286632168899592405[286] = 0;
   out_4286632168899592405[287] = 0;
   out_4286632168899592405[288] = 0;
   out_4286632168899592405[289] = 0;
   out_4286632168899592405[290] = 0;
   out_4286632168899592405[291] = 0;
   out_4286632168899592405[292] = 0;
   out_4286632168899592405[293] = 0;
   out_4286632168899592405[294] = 0;
   out_4286632168899592405[295] = 0;
   out_4286632168899592405[296] = 0;
   out_4286632168899592405[297] = 0;
   out_4286632168899592405[298] = 0;
   out_4286632168899592405[299] = 0;
   out_4286632168899592405[300] = 0;
   out_4286632168899592405[301] = 0;
   out_4286632168899592405[302] = 0;
   out_4286632168899592405[303] = 0;
   out_4286632168899592405[304] = 1;
   out_4286632168899592405[305] = 0;
   out_4286632168899592405[306] = 0;
   out_4286632168899592405[307] = 0;
   out_4286632168899592405[308] = 0;
   out_4286632168899592405[309] = 0;
   out_4286632168899592405[310] = 0;
   out_4286632168899592405[311] = 0;
   out_4286632168899592405[312] = 0;
   out_4286632168899592405[313] = 0;
   out_4286632168899592405[314] = 0;
   out_4286632168899592405[315] = 0;
   out_4286632168899592405[316] = 0;
   out_4286632168899592405[317] = 0;
   out_4286632168899592405[318] = 0;
   out_4286632168899592405[319] = 0;
   out_4286632168899592405[320] = 0;
   out_4286632168899592405[321] = 0;
   out_4286632168899592405[322] = 0;
   out_4286632168899592405[323] = 1;
}
void h_4(double *state, double *unused, double *out_7433896546433130962) {
   out_7433896546433130962[0] = state[6] + state[9];
   out_7433896546433130962[1] = state[7] + state[10];
   out_7433896546433130962[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7378662009209709886) {
   out_7378662009209709886[0] = 0;
   out_7378662009209709886[1] = 0;
   out_7378662009209709886[2] = 0;
   out_7378662009209709886[3] = 0;
   out_7378662009209709886[4] = 0;
   out_7378662009209709886[5] = 0;
   out_7378662009209709886[6] = 1;
   out_7378662009209709886[7] = 0;
   out_7378662009209709886[8] = 0;
   out_7378662009209709886[9] = 1;
   out_7378662009209709886[10] = 0;
   out_7378662009209709886[11] = 0;
   out_7378662009209709886[12] = 0;
   out_7378662009209709886[13] = 0;
   out_7378662009209709886[14] = 0;
   out_7378662009209709886[15] = 0;
   out_7378662009209709886[16] = 0;
   out_7378662009209709886[17] = 0;
   out_7378662009209709886[18] = 0;
   out_7378662009209709886[19] = 0;
   out_7378662009209709886[20] = 0;
   out_7378662009209709886[21] = 0;
   out_7378662009209709886[22] = 0;
   out_7378662009209709886[23] = 0;
   out_7378662009209709886[24] = 0;
   out_7378662009209709886[25] = 1;
   out_7378662009209709886[26] = 0;
   out_7378662009209709886[27] = 0;
   out_7378662009209709886[28] = 1;
   out_7378662009209709886[29] = 0;
   out_7378662009209709886[30] = 0;
   out_7378662009209709886[31] = 0;
   out_7378662009209709886[32] = 0;
   out_7378662009209709886[33] = 0;
   out_7378662009209709886[34] = 0;
   out_7378662009209709886[35] = 0;
   out_7378662009209709886[36] = 0;
   out_7378662009209709886[37] = 0;
   out_7378662009209709886[38] = 0;
   out_7378662009209709886[39] = 0;
   out_7378662009209709886[40] = 0;
   out_7378662009209709886[41] = 0;
   out_7378662009209709886[42] = 0;
   out_7378662009209709886[43] = 0;
   out_7378662009209709886[44] = 1;
   out_7378662009209709886[45] = 0;
   out_7378662009209709886[46] = 0;
   out_7378662009209709886[47] = 1;
   out_7378662009209709886[48] = 0;
   out_7378662009209709886[49] = 0;
   out_7378662009209709886[50] = 0;
   out_7378662009209709886[51] = 0;
   out_7378662009209709886[52] = 0;
   out_7378662009209709886[53] = 0;
}
void h_10(double *state, double *unused, double *out_6142299763364321802) {
   out_6142299763364321802[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6142299763364321802[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6142299763364321802[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5766472612456734144) {
   out_5766472612456734144[0] = 0;
   out_5766472612456734144[1] = 9.8100000000000005*cos(state[1]);
   out_5766472612456734144[2] = 0;
   out_5766472612456734144[3] = 0;
   out_5766472612456734144[4] = -state[8];
   out_5766472612456734144[5] = state[7];
   out_5766472612456734144[6] = 0;
   out_5766472612456734144[7] = state[5];
   out_5766472612456734144[8] = -state[4];
   out_5766472612456734144[9] = 0;
   out_5766472612456734144[10] = 0;
   out_5766472612456734144[11] = 0;
   out_5766472612456734144[12] = 1;
   out_5766472612456734144[13] = 0;
   out_5766472612456734144[14] = 0;
   out_5766472612456734144[15] = 1;
   out_5766472612456734144[16] = 0;
   out_5766472612456734144[17] = 0;
   out_5766472612456734144[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5766472612456734144[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5766472612456734144[20] = 0;
   out_5766472612456734144[21] = state[8];
   out_5766472612456734144[22] = 0;
   out_5766472612456734144[23] = -state[6];
   out_5766472612456734144[24] = -state[5];
   out_5766472612456734144[25] = 0;
   out_5766472612456734144[26] = state[3];
   out_5766472612456734144[27] = 0;
   out_5766472612456734144[28] = 0;
   out_5766472612456734144[29] = 0;
   out_5766472612456734144[30] = 0;
   out_5766472612456734144[31] = 1;
   out_5766472612456734144[32] = 0;
   out_5766472612456734144[33] = 0;
   out_5766472612456734144[34] = 1;
   out_5766472612456734144[35] = 0;
   out_5766472612456734144[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5766472612456734144[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5766472612456734144[38] = 0;
   out_5766472612456734144[39] = -state[7];
   out_5766472612456734144[40] = state[6];
   out_5766472612456734144[41] = 0;
   out_5766472612456734144[42] = state[4];
   out_5766472612456734144[43] = -state[3];
   out_5766472612456734144[44] = 0;
   out_5766472612456734144[45] = 0;
   out_5766472612456734144[46] = 0;
   out_5766472612456734144[47] = 0;
   out_5766472612456734144[48] = 0;
   out_5766472612456734144[49] = 0;
   out_5766472612456734144[50] = 1;
   out_5766472612456734144[51] = 0;
   out_5766472612456734144[52] = 0;
   out_5766472612456734144[53] = 1;
}
void h_13(double *state, double *unused, double *out_6418472068755105409) {
   out_6418472068755105409[0] = state[3];
   out_6418472068755105409[1] = state[4];
   out_6418472068755105409[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4166388183877377085) {
   out_4166388183877377085[0] = 0;
   out_4166388183877377085[1] = 0;
   out_4166388183877377085[2] = 0;
   out_4166388183877377085[3] = 1;
   out_4166388183877377085[4] = 0;
   out_4166388183877377085[5] = 0;
   out_4166388183877377085[6] = 0;
   out_4166388183877377085[7] = 0;
   out_4166388183877377085[8] = 0;
   out_4166388183877377085[9] = 0;
   out_4166388183877377085[10] = 0;
   out_4166388183877377085[11] = 0;
   out_4166388183877377085[12] = 0;
   out_4166388183877377085[13] = 0;
   out_4166388183877377085[14] = 0;
   out_4166388183877377085[15] = 0;
   out_4166388183877377085[16] = 0;
   out_4166388183877377085[17] = 0;
   out_4166388183877377085[18] = 0;
   out_4166388183877377085[19] = 0;
   out_4166388183877377085[20] = 0;
   out_4166388183877377085[21] = 0;
   out_4166388183877377085[22] = 1;
   out_4166388183877377085[23] = 0;
   out_4166388183877377085[24] = 0;
   out_4166388183877377085[25] = 0;
   out_4166388183877377085[26] = 0;
   out_4166388183877377085[27] = 0;
   out_4166388183877377085[28] = 0;
   out_4166388183877377085[29] = 0;
   out_4166388183877377085[30] = 0;
   out_4166388183877377085[31] = 0;
   out_4166388183877377085[32] = 0;
   out_4166388183877377085[33] = 0;
   out_4166388183877377085[34] = 0;
   out_4166388183877377085[35] = 0;
   out_4166388183877377085[36] = 0;
   out_4166388183877377085[37] = 0;
   out_4166388183877377085[38] = 0;
   out_4166388183877377085[39] = 0;
   out_4166388183877377085[40] = 0;
   out_4166388183877377085[41] = 1;
   out_4166388183877377085[42] = 0;
   out_4166388183877377085[43] = 0;
   out_4166388183877377085[44] = 0;
   out_4166388183877377085[45] = 0;
   out_4166388183877377085[46] = 0;
   out_4166388183877377085[47] = 0;
   out_4166388183877377085[48] = 0;
   out_4166388183877377085[49] = 0;
   out_4166388183877377085[50] = 0;
   out_4166388183877377085[51] = 0;
   out_4166388183877377085[52] = 0;
   out_4166388183877377085[53] = 0;
}
void h_14(double *state, double *unused, double *out_6868883884483518605) {
   out_6868883884483518605[0] = state[6];
   out_6868883884483518605[1] = state[7];
   out_6868883884483518605[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7985293632204469434) {
   out_7985293632204469434[0] = 0;
   out_7985293632204469434[1] = 0;
   out_7985293632204469434[2] = 0;
   out_7985293632204469434[3] = 0;
   out_7985293632204469434[4] = 0;
   out_7985293632204469434[5] = 0;
   out_7985293632204469434[6] = 1;
   out_7985293632204469434[7] = 0;
   out_7985293632204469434[8] = 0;
   out_7985293632204469434[9] = 0;
   out_7985293632204469434[10] = 0;
   out_7985293632204469434[11] = 0;
   out_7985293632204469434[12] = 0;
   out_7985293632204469434[13] = 0;
   out_7985293632204469434[14] = 0;
   out_7985293632204469434[15] = 0;
   out_7985293632204469434[16] = 0;
   out_7985293632204469434[17] = 0;
   out_7985293632204469434[18] = 0;
   out_7985293632204469434[19] = 0;
   out_7985293632204469434[20] = 0;
   out_7985293632204469434[21] = 0;
   out_7985293632204469434[22] = 0;
   out_7985293632204469434[23] = 0;
   out_7985293632204469434[24] = 0;
   out_7985293632204469434[25] = 1;
   out_7985293632204469434[26] = 0;
   out_7985293632204469434[27] = 0;
   out_7985293632204469434[28] = 0;
   out_7985293632204469434[29] = 0;
   out_7985293632204469434[30] = 0;
   out_7985293632204469434[31] = 0;
   out_7985293632204469434[32] = 0;
   out_7985293632204469434[33] = 0;
   out_7985293632204469434[34] = 0;
   out_7985293632204469434[35] = 0;
   out_7985293632204469434[36] = 0;
   out_7985293632204469434[37] = 0;
   out_7985293632204469434[38] = 0;
   out_7985293632204469434[39] = 0;
   out_7985293632204469434[40] = 0;
   out_7985293632204469434[41] = 0;
   out_7985293632204469434[42] = 0;
   out_7985293632204469434[43] = 0;
   out_7985293632204469434[44] = 1;
   out_7985293632204469434[45] = 0;
   out_7985293632204469434[46] = 0;
   out_7985293632204469434[47] = 0;
   out_7985293632204469434[48] = 0;
   out_7985293632204469434[49] = 0;
   out_7985293632204469434[50] = 0;
   out_7985293632204469434[51] = 0;
   out_7985293632204469434[52] = 0;
   out_7985293632204469434[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_50794465380606568) {
  err_fun(nom_x, delta_x, out_50794465380606568);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4304859995120044070) {
  inv_err_fun(nom_x, true_x, out_4304859995120044070);
}
void pose_H_mod_fun(double *state, double *out_8576609491092607990) {
  H_mod_fun(state, out_8576609491092607990);
}
void pose_f_fun(double *state, double dt, double *out_8688899385084730223) {
  f_fun(state,  dt, out_8688899385084730223);
}
void pose_F_fun(double *state, double dt, double *out_4286632168899592405) {
  F_fun(state,  dt, out_4286632168899592405);
}
void pose_h_4(double *state, double *unused, double *out_7433896546433130962) {
  h_4(state, unused, out_7433896546433130962);
}
void pose_H_4(double *state, double *unused, double *out_7378662009209709886) {
  H_4(state, unused, out_7378662009209709886);
}
void pose_h_10(double *state, double *unused, double *out_6142299763364321802) {
  h_10(state, unused, out_6142299763364321802);
}
void pose_H_10(double *state, double *unused, double *out_5766472612456734144) {
  H_10(state, unused, out_5766472612456734144);
}
void pose_h_13(double *state, double *unused, double *out_6418472068755105409) {
  h_13(state, unused, out_6418472068755105409);
}
void pose_H_13(double *state, double *unused, double *out_4166388183877377085) {
  H_13(state, unused, out_4166388183877377085);
}
void pose_h_14(double *state, double *unused, double *out_6868883884483518605) {
  h_14(state, unused, out_6868883884483518605);
}
void pose_H_14(double *state, double *unused, double *out_7985293632204469434) {
  H_14(state, unused, out_7985293632204469434);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
