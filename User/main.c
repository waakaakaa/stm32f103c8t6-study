#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "Buzzer.h"
#include "LightSensor.h"
#include "OLED.h"
#include "CountSensor.h"
#include "Encoder.h"
#include "Timer.h"
#include "Timer2.h"
#include "PWM.h"
#include "Servo.h"
#include "Motor.h"

void practice1(void);
void practice2(void);
void practice3(void);
void practice4(void);
void practice5(void);
void practice6(void);
void practice7(void);
void practice8(void);
void practice9(void);
void practice10(void);
void practice11(void);
void practice12(void);
void practice13(void);
void practice14(void);
void practice15(void);

uint16_t Num;

int main(void){
	practice15();
}

//1、寄存器法操作PC13对应的最小系统板LED
void practice1(void){
	RCC->APB2ENR = 0x00000010;//时钟使能
	GPIOC->CRH = 0x00300000;//推挽输出
	GPIOC->ODR = 0x00000000;//控制灯亮
	//GPIOC->ODR = 0x00002000;//控制灯灭
	while(1){}
}

//2、库函数法操作PC13对应的最小系统板LED
void practice2(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);//时钟使能
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	GPIO_ResetBits(GPIOC, GPIO_Pin_13);//控制灯亮
	//GPIO_SetBits(GPIOC, GPIO_Pin_13);//控制灯灭
	while(1){}
}

//3、PA0点亮LED
void practice3(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//时钟使能
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	while(1){
		GPIO_ResetBits(GPIOA, GPIO_Pin_0);//灯亮
		Delay_ms(500);
		GPIO_SetBits(GPIOA, GPIO_Pin_0);//灯灭
		Delay_ms(500);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_0,Bit_RESET);//灯亮
		Delay_ms(400);
		GPIO_WriteBit(GPIOA, GPIO_Pin_0,Bit_SET);//灯灭
		Delay_ms(400);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_0,(BitAction)0);//灯亮
		Delay_ms(300);
		GPIO_WriteBit(GPIOA, GPIO_Pin_0,(BitAction)1);//灯灭
		Delay_ms(300);
	}
}
	
//4、PA0~PA7跑马灯
void practice4(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//时钟使能
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;
	//GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	while(1){
		GPIO_Write(GPIOA,~0x0001);//0000 0000 0000 0001;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0002);//0000 0000 0000 0010;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0004);//0000 0000 0000 0100;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0008);//0000 0000 0000 1000;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0010);//0000 0000 0001 0000;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0020);//0000 0000 0010 0000;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0040);//0000 0000 0100 0000;
		Delay_ms(200);
		GPIO_Write(GPIOA,~0x0080);//0000 0000 1000 0000;
		Delay_ms(200);
	}
}

//5、PB12控制蜂鸣器
void practice5(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//时钟使能
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	while(1){
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);//蜂鸣
		Delay_ms(500);
		GPIO_SetBits(GPIOB, GPIO_Pin_12);//不蜂鸣
		Delay_ms(500);
	}
}

//6、两个按钮（PB1、PB11）分别控制两个LED（PA1、PA2）
void practice6(void){
	LED_Init();
	Key_Init();
	uint8_t KeyNum;
	
	while(1){
		/*
		LED1_ON();
		LED2_OFF();
		Delay_ms(500);
		LED1_OFF();
		LED2_ON();
		Delay_ms(500);
		*/
		
		KeyNum = Key_GetNum();
		if(KeyNum==1){
			LED1_Turn();
		}
		if(KeyNum==2){
			LED2_Turn();
		}
	}
}

//7、光电传感器PB13控制蜂鸣器PB12
void practice7(void){
	Buzzer_Init();
	LightSensor_Init();
	while(1){
		/*
		Buzzer_ON();
		Delay_ms(500);
		Buzzer_OFF();
		Delay_ms(500);
		Buzzer_Turn();
		Delay_ms(500);
		Buzzer_Turn();
		Delay_ms(500);
		*/
		if(LightSensor_Get()==1){
			Buzzer_ON();
		}else{
			Buzzer_OFF();
		}
	}
}

//8、OLED显示程序（VDD~PB7, GND~PB6, SCK~PB8, SDA~PB9）
void practice8(void){
	OLED_Init();
	OLED_ShowChar(1, 1, 'A');
	OLED_ShowString(1, 3, "HelloWorld!");
	OLED_ShowNum(2, 1, 12345, 5);
	OLED_ShowSignedNum(2, 7, -66, 2);
	OLED_ShowHexNum(3, 1, 0xAA55, 4);
	OLED_ShowBinNum(4, 1, 0xAA55, 16);
	while(1){}
}

//9、对射式传感器（DO~PB14）触发外部中断显示次数到OLED（VDD~PB7, GND~PB6, SCK~PB8, SDA~PB9）
void practice9(void){
	OLED_Init();
	CountSensor_Init();
	OLED_ShowString(1, 3, "HelloWorld!");
	OLED_ShowString(2, 1, "Count: ");
	while(1){
		OLED_ShowNum(2,8,CountSensor_Get(),5);
	}
}

//10、机械式旋转编码器（B0、B1）触发外部中断显示旋转到OLED（VDD~PB7, GND~PB6, SCK~PB8, SDA~PB9）
void practice10(void){
	OLED_Init();
	Encoder_Init();
	OLED_ShowString(1, 3, "HelloWorld!");
	OLED_ShowString(2, 1, "Num: ");
	//int16_t Num;
	while(1){
		//Num += Encoder_Get();
		//OLED_ShowSignedNum(2,8,Num,5);
		OLED_ShowSignedNum(2,8,Encoder_Get(),5);
	}
}

//11、定时器内部时钟模式
void practice11(void){
	OLED_Init();
	Timer_Init();
	OLED_ShowString(1, 3, "HelloWorld!");
	while(1){
		OLED_ShowSignedNum(2,5,Num,5);
		OLED_ShowSignedNum(3,5,TIM_GetPrescaler(TIM2),5); 
		OLED_ShowSignedNum(4,5,TIM_GetCounter(TIM2),5);
	}
}

//12、定时器外部时钟模式2
void practice12(void){
	OLED_Init();
	Timer2_Init();
	OLED_ShowString(1, 1, "Num:");
	OLED_ShowString(2, 1, "CNT:");
	while(1){
		OLED_ShowSignedNum(1,5,Num,5);
		OLED_ShowSignedNum(2,5,Timer2_GetCounter(),5); 
	}
}

//13、呼吸灯
void practice13(void){
	OLED_Init();
	OLED_ShowString(1, 3, "HelloWorld!");
	PWM_Init();
	uint8_t i;
	while(1){
		for(i=0;i<100;i++){
			PWM_SetCompare1(i);
			OLED_ShowString(2, 1, "PSC:");
			OLED_ShowNum(2,6,TIM_GetPrescaler(TIM2),5);
			OLED_ShowString(3, 1, "CNT:");
			OLED_ShowNum(3,6,TIM_GetCounter(TIM2),5);
			OLED_ShowString(4, 1, "CCR:");
			OLED_ShowNum(4,6,PWM_GetCapture1(),2);
			Delay_ms(20);
		}
		for(i=0;i<100;i++){
			PWM_SetCompare1(100-i);
			OLED_ShowString(2, 1, "PSC:");
			OLED_ShowNum(2,6,TIM_GetPrescaler(TIM2),5);
			OLED_ShowString(3, 1, "CNT:");
			OLED_ShowNum(3,6,TIM_GetCounter(TIM2),5);
			OLED_ShowString(4, 1, "CCR:");
			OLED_ShowNum(4,6,PWM_GetCapture1(),2);
			Delay_ms(20);
		}
	}
}

//14、舵机
void practice14(void){
	OLED_Init();
	OLED_ShowString(1, 3, "HelloWorld!");
	Key_Init();
	Servo_Init();
	uint8_t KeyNum;
	float Angle = 0;
	Servo_SetAngle(Angle);
	while(1){
		KeyNum = Key_GetNum();
		if(KeyNum == 1){
			Angle += 30;
			if(Angle>180){
				Angle = 0;
			}
			Servo_SetAngle(Angle);
			OLED_ShowString(2, 1, "PSC:");
			OLED_ShowNum(2,6,TIM_GetPrescaler(TIM2),5);
			OLED_ShowString(3, 1, "CNT:");
			OLED_ShowNum(3,6,TIM_GetCounter(TIM2),5);
			OLED_ShowString(4, 1, "CCR:");
			OLED_ShowNum(4,6,Servo_GetCapture2(),2);
		}
	}
}

//15、直流电机
void practice15(void){
	OLED_Init();
	OLED_ShowString(1, 3, "HelloWorld!");
	Key_Init();
	Motor_Init();
	uint8_t KeyNum;
	int8_t speed = 0;
	Motor_SetSpeed(speed);
	while(1){
		KeyNum = Key_GetNum();
		if(KeyNum == 1){
			speed += 5;
			if(speed>30){
				speed = 0;
			}
			Motor_SetSpeed(speed);
			OLED_ShowString(2, 1, "PSC:");
			OLED_ShowNum(2,6,TIM_GetPrescaler(TIM2),5);
			OLED_ShowString(3, 1, "CNT:");
			OLED_ShowNum(3,6,TIM_GetCounter(TIM2),5);
			OLED_ShowString(4, 1, "CCR:");
			OLED_ShowNum(4,6,TIM_GetCapture2(TIM2),2);
		}
	}
}
