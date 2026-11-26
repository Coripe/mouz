#include"algorithm.h"
#include"zf_common_headfile.h"

/*
 * 一阶低通滤波（浮点版）
 * state  滤波状态，滤波结果写回该指针
 * in     本次输入值
 * alpha  滤波系数，内部限制在 0~1，越大越跟随输入
 */
void lpf_float(float *state, float in, float alpha)
{
    if(alpha < 0.0f)      alpha = 0.0f;
    else if(alpha > 1.0f) alpha = 1.0f;

    *state = alpha * in + (1.0f - alpha) * (*state);
}

/*
 * 一阶低通滤波（整型版）
 */
void lpf_int(int *state, int in, float alpha)
{
    if(alpha < 0.0f)      alpha = 0.0f;
    else if(alpha > 1.0f) alpha = 1.0f;

    *state = (int)(alpha * (float)in + (1.0f - alpha) * (float)(*state));
}

/*
 * 数值限幅（浮点版）
 */
void limit_float(float *val, float min, float max)
{
    if(*val > max)
        *val = max;
    else if(*val < min)
        *val = min;
}

/*
 * 数值限幅（整型版）
 */
void limit_int(int *val, int min, int max)
{
    if(*val > max)
        *val = max;
    else if(*val < min)
        *val = min;
}
