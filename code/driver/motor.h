#ifndef __MOTOR_H_
#define __MOTOR_H_

#define MOTOR_PIN_PWM      (ATOM0_CH1_P21_3)
#define MOTOR_PIN_DIR      (P21_2)
#define PWM_FREP           (17000)

#define SERVO_PIN_PWM      (ATOM0_CH6_P02_6)
#define SERVO_FREQ         (100)

#define SERVO_MID_DUTY     (1550)
#define SERVO_MIN_DUTY     (1350)
#define SERVO_MAX_DUTY     (1750)
#define SERVO_ANGLE_MAX    (30)

void motor_init(void);
void motor_set_speed(int pwm_duty);
void servo_init(void);
void servo_set_duty(int duty);
void servo_set_angle(int angle);

#endif
