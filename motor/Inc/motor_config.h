#ifndef MOTOR_CONFIG_H
#define MOTOR_CONFIG_H

#define USE_ZMDR 1
#define MOTOR_ZDRIVE_COUNT       4
#define MOTOR_ZDRIVE_SPLIT_COUNT 0

#define MOTOR_ZDRIVE_CAN_BUS_1   1
#define MOTOR_ZDRIVE_CAN_BUS_2   1   

#define DEG2N(deg) ((deg) / 360.0f)   
#define N2DEG(n)   ((n) * 360.0f)   

#endif
