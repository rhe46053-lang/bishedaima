#ifndef __usart_h__
#define __usart_h__

#include "main.h"



#ifdef __cplusplus
 extern "C" {
#endif

typedef struct 
{
	uint16_t com_R0;				//T0中心点温度
	uint16_t com_R1;				//Ta传感器自身温度
	uint16_t com_R2;				//Tmax目标最高温度
	uint16_t com_R3;				//Tmin目标最低温度
	uint16_t com_R4;				//Taver目标平均温度
	uint16_t com_R5;				//Sv 固件版本
	uint16_t com_R6;				//Hv 硬件版本
	
	//--------------------以上只读
	uint16_t com_R7;
	uint16_t com_R8;
	uint16_t com_R9;
	//--------------------R7-R9 未定义
	
	uint16_t com_R10;				//Emissivity发射率
	uint16_t com_R11;				//baud rate 波特率
	uint16_t com_R12;				//output mode 输出模式
	uint16_t com_R13;				//Threshold 阈值
	uint16_t com_R14;				//IR Refresh Rate 传感器刷新率
	
	//R10-R14 读写
	
}COM_REG;


#define defaut_reg  {0,0,0,0,0,01,01,0,0,0,95,9,0,0x0032,2}













void update_com_reg(float ta);

void usart_rx_init(void); 

void rx_data_handler(void);

void tx_data_handler(void);

void USART1_IRQHandler_prg(void);







#ifdef __cplusplus
}
#endif


#endif

