#include "motor.h"
#include "zf_common_headfile.h"

static uint8 motor_ready = 0;
static uint8 servo_ready = 0;

void motor_init(void)
{
    pwm_init(MOTOR_PIN_PWM, PWM_FREP, 0);
    gpio_init(MOTOR_PIN_DIR, GPO, GPIO_LOW, GPO_PUSH_PULL);
    motor_ready = 1;
}

void motor_set_speed(int pwm_duty)
{
    if(motor_ready == 0)
    {
        motor_init();
    }

    if(pwm_duty > 10000)
    {
        pwm_duty = 10000;
    }
    else if(pwm_duty < -10000)
    {
        pwm_duty = -10000;
    }

    if(pwm_duty >= 0)
    {
        gpio_set_level(MOTOR_PIN_DIR, GPIO_LOW);
        pwm_set_duty(MOTOR_PIN_PWM, (uint32)pwm_duty);
    }
    else
    {
        gpio_set_level(MOTOR_PIN_DIR, GPIO_HIGH);
        pwm_set_duty(MOTOR_PIN_PWM, (uint32)(-pwm_duty));
    }
}

static int servo_clamp_duty(int duty)
{
    if(duty < SERVO_MIN_DUTY)
    {
        duty = SERVO_MIN_DUTY;
    }
    else if(duty > SERVO_MAX_DUTY)
    {
        duty = SERVO_MAX_DUTY;
    }
    return duty;
}

void servo_init(void)
{
    pwm_init(SERVO_PIN_PWM, SERVO_FREQ, SERVO_MID_DUTY);
    servo_ready = 1;
}

void servo_set_duty(int duty)
{
    if(servo_ready == 0)
    {
        servo_init();
    }
    pwm_set_duty(SERVO_PIN_PWM, (uint32)servo_clamp_duty(duty));
}

void servo_set_angle(int angle)
{
    int duty;

    if(servo_ready == 0)
    {
        servo_init();
    }

    if(angle < -SERVO_ANGLE_MAX)
    {
        angle = -SERVO_ANGLE_MAX;
    }
    else if(angle > SERVO_ANGLE_MAX)
    {
        angle = SERVO_ANGLE_MAX;
    }

    if(angle >= 0)
    {
        duty = SERVO_MID_DUTY + (angle * (SERVO_MAX_DUTY - SERVO_MID_DUTY)) / SERVO_ANGLE_MAX;
    }
    else
    {
        duty = SERVO_MID_DUTY - ((-angle) * (SERVO_MID_DUTY - SERVO_MIN_DUTY)) / SERVO_ANGLE_MAX;
    }

    pwm_set_duty(SERVO_PIN_PWM, (uint32)servo_clamp_duty(duty));
}
