#ifndef __SERVO_H
#define __SERVO_H

void Servo_Init(void);
void Servo_SetCompare2(uint16_t Compare1);
uint16_t Servo_GetCapture2(void);
void Servo_SetAngle(float Angle);

#endif
