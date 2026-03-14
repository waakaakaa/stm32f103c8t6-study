#include "stm32f10x.h"                  // Device header

void Motor_Init(void){
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);//RCC内部时钟使能
	
	//GPIO初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//时钟使能
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;//A2
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitTypeDef GPIO_InitStructure2;
	GPIO_InitStructure2.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure2.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5;//A4|A5
	GPIO_InitStructure2.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure2);
	
	TIM_InternalClockConfig(TIM2);//内部时钟模式
	
	//时基单元初始化
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;//时钟分频
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;//计数方式
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;//ARR自动装载器
	TIM_TimeBaseInitStructure.TIM_Prescaler = 36 - 1;//PSC预分频系数
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;//重复计数器，高级计数器才有用
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	//输出比较单元初始化
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);//先赋一个初始值，再更改部分值
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;//输出比较模式PWM1
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//高极性，电平不翻转
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;//输出使能
	TIM_OCInitStructure.TIM_Pulse = 0;//CCR捕获比较器:500~2500
	TIM_OC3Init(TIM2,&TIM_OCInitStructure);//通道3
	
	TIM_Cmd(TIM2,ENABLE);//启动定时器
}

void Motor_SetCompare3(uint16_t Compare){
	TIM_SetCompare3(TIM2, Compare);
}

uint16_t Motor_GetCapture3(void){
	return TIM_GetCapture3(TIM2);
}

void Motor_SetSpeed(int8_t Speed){
	if(Speed>0){
		GPIO_SetBits(GPIOA,GPIO_Pin_4);
		GPIO_ResetBits(GPIOA,GPIO_Pin_5);
		Motor_SetCompare3(Speed);
	}
	else{
		GPIO_SetBits(GPIOA,GPIO_Pin_5);
		GPIO_ResetBits(GPIOA,GPIO_Pin_4);
		Motor_SetCompare3(-Speed);
	}
}
