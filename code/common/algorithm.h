#ifndef __ALGORITHM_H_
#define __ALGORITHM_H_

//算法相关

//一阶低通滤波
void lpf_float(float *state, float in, float alpha);
void lpf_int(int *state, int in, float alpha);

//数值限幅
void limit_float(float *val, float min, float max);
void limit_int(int *val, int min, int max);


#endif
