#ifndef __MOTOR_H
#define __MOTOR_H

void Motor_Init(void);
void Motor_SetCompare3(uint16_t Compare);
uint16_t Motor_GetCapture3(void);
void Motor_SetSpeed(int8_t Speed);

#endif
