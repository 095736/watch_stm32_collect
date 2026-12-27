#include "filter.h"

//=====================================================================
// MPU6050 Complementary Filter
//=====================================================================
void Filter_MPU6050_Init(Filter_MPU6050_TypeDef *f, float dt)
{
    if(f == NULL) return;

    f->angle        = 0.0f;
    f->gyro_weight  = 0.98f;
    f->dt           = dt;
}

float Filter_MPU6050_Update(Filter_MPU6050_TypeDef *f, float gyro_rate, float acc_angle)
{
    if(f == NULL) return 0.0f;

    f->angle += gyro_rate * f->dt;
    f->angle = f->gyro_weight * f->angle + (1.0f - f->gyro_weight) * acc_angle;

    return f->angle;
}

//=====================================================================
// SHT 平均滤波
//=====================================================================
void Filter_SHT_Init(Filter_SHT_TypeDef *f, float *buf, uint8_t win_size)
{
    uint8_t i;
    if(f == NULL || buf == NULL || win_size == 0) return;

    f->buf  = buf;
    f->size = win_size;
    f->idx  = 0;
    f->sum  = 0.0f;

    for(i = 0; i < win_size; i++)
    {
        f->buf[i] = 0.0f;
    }
}

float Filter_SHT_Update(Filter_SHT_TypeDef *f, float val)
{
    if(f == NULL || f->buf == NULL) return val;

    f->sum -= f->buf[f->idx];
    f->buf[f->idx] = val;
    f->sum += val;

    f->idx = (f->idx + 1) % f->size;

    return f->sum / f->size;
}

