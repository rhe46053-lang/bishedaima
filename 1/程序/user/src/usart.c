#include "usart.h"
#include "math.h"
#include "MLX90640_API.h"
/*******************************鍙橀噺**************************************/
uint8_t usart_TX_buffer[1544]={0};			//妯″紡0/1 鍙戦€佹暟鎹紦瀛?
uint8_t usart_RX_buffer[8]={0};				//涓插彛鎺ユ敹缂撳瓨
uint8_t usart_TX_buffer1[8]={0};			//鍥炲簲璇诲啓鍚嶅瓧涓撶敤缂撳瓨鍖?

COM_REG com_reg=defaut_reg;					//澹版槑瀵勫瓨鍣?

uint8_t usart_state;   //楂樺洓浣?---鍙戦€佺姸鎬佹帶鍒?  bit7 涓?锛?妯″紡0鎵ц杩囩▼涓紝 bit 4 涓? 鍙戦€佺姸鎬? 
												//浣庡洓浣?---鎺ユ敹鐘舵€佹帶鍒? 0绌洪棽锛屽浜庢帴鏀剁姸鎬侊紝1 鎺ユ敹鍒版暟鎹紱 2 鏁版嵁澶勭悊涓紱 3 鏁版嵁澶勭悊瀹屾垚鍚庡彂閫侊紙鎺ユ敹杩囩▼涓級 
/*
uint8_t mode0_state;		//妯″紡0 涓嬪彂閫佺姸鎬?0涓虹┖闂茬姸鎬侊紝鍏朵粬涓哄繖鐘舵€?
uint16_t mode_CRC;			//鏁版嵁鏇存柊涓?CRC

float * mode0;				//	鎸囧悜To鍐呭瓨鍖哄煙

*/


/************************澶栭儴鍙橀噺*************************/
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;



extern float emissivity;



/************************鍐呴儴鍑芥暟******************************/
static void mode0_handle(void);				//鍙戦€佹俯搴﹀€?
static void mode1_handle(void);				//妯″紡1 鍙戦€佺浉鍏虫暟鎹?


static void ack_read_datapack(uint8_t reg);	//璇绘寚浠ゆ暟鎹墦鍖?
static void write_cmd_handle(uint8_t reg);	//澶勭悊鍐欐寚浠?
static void ack_write_datapack(void);				//澶勭悊鍐欐寚浠ゅ悗鏁版嵁鎵撳寘


/*************************************************
鏇存柊瀵勫瓨鍣ㄧ殑鍊?

**************************************************/
void update_com_reg(float ta)
{
	float min=300,max=0;
	float aver=0;
	
	
	//鑾峰彇涓績鐐圭殑鍊?
		com_reg.com_R0= (uint16_t)(mlx90640To[383]*100);
	//鑾峰彇浼犳劅鍣ㄨ嚜韬俯搴﹀€?
	com_reg.com_R1 = (uint16_t)(ta*100);
	for(uint16_t i=0;i<768;i++)
	{
		if(min>mlx90640To[i])
		{
			min=mlx90640To[i];
		}
		if(max<mlx90640To[i])
		{
			max=mlx90640To[i];
		}
		aver=aver+mlx90640To[i];
		
	}
	
	com_reg.com_R2 =(uint16_t)(max*100);
	com_reg.com_R3 =(uint16_t)(min*100);
	com_reg.com_R4 =(uint16_t)(aver/768*100);	
	temperature.min=com_reg.com_R3*1.0/100;
	temperature.max=com_reg.com_R2*1.0/100;
	temperature.aver=com_reg.com_R4*1.0/100;
}








/*******************
涓插彛鎺ユ敹鍒濆鍖?

******************/
void usart_rx_init(void)
{
		usart_state &=0x00;
		
		USART1->CR1 |=(1<<4);  //寮€鍚疘DLE涓柇		
		huart1.RxState=HAL_UART_STATE_READY;  //寮哄埗鏇存柊鐘舵€?
		HAL_UART_Receive_DMA(&huart1,usart_RX_buffer,8);
}

/***************************************
涓插彛鎺ユ敹鍒版暟鎹悗澶勭悊

****************************************/


void rx_data_handler(void)
{
	uint16_t CRC_temp;
	uint8_t temp_reg;
	
	if((usart_state &0x0F)==0x01)
	{
			CRC_temp=0;
			usart_state &=0xF0;
			usart_state |=0x02;		//寮€濮嬫暟鎹鐞?
			//CRC 鏍￠獙
			if(usart_RX_buffer[2]==0x03)			//璇绘寚浠?
			{
				temp_reg =usart_RX_buffer[3];		//鑾峰彇璇诲啓鐨勫瘎瀛樺櫒
				
				for(uint8_t i=0;i<4;i++)
				{
					CRC_temp +=(uint16_t)usart_RX_buffer[i];		///鑾峰彇CRC鍜屾牎楠?
				}
				if(CRC_temp==(((uint16_t)usart_RX_buffer[4]<<8)|usart_RX_buffer[5]))	//鍒ゆ柇CRC鍜屾牎楠屾槸鍚﹂€氳繃	
				{
					
					//鏁版嵁鎵撳寘
					ack_read_datapack(temp_reg);

							
					
				}					
			}
			if(usart_RX_buffer[2]==0x06)		//鍐欐寚浠?
			{
				
				temp_reg =usart_RX_buffer[3];		//鑾峰彇璇诲啓鐨勫瘎瀛樺櫒				
				
				for(uint8_t i=0;i<6;i++)
				{
					CRC_temp +=(uint16_t)usart_RX_buffer[i];		///鑾峰彇CRC鍜屾牎楠?
				}
				if(CRC_temp==(((uint16_t)usart_RX_buffer[6]<<8)|usart_RX_buffer[7]))	//鍒ゆ柇CRC鍜屾牎楠屾槸鍚﹂€氳繃	
				{
					//澶勭悊鏁版嵁
					
					write_cmd_handle(temp_reg);
					//ACK鏁版嵁鎵撳寘
					ack_write_datapack();
				}
			
			}
			
			usart_state &=0xF0;
			usart_state |=0x03;  //鏁版嵁鍑嗗瀹屾垚锛屽噯澶囧彂閫?	鍙戦€佸畬鎴愬悗鏇存敼涓虹┖闂茬姸鎬?
	}
	
}


/********************************
鍙戦€佹暟鎹鐞?

********************************/
void tx_data_handler(void)
{
	if((usart_state &0xFF)==0x03)		//鍝嶅簲璇诲啓瀵勫瓨鍣紝鍙戦€佽繑鍥炲€?
	{
		//鍒ゆ柇鏄惁鍦ㄥ繖鐘舵€?
		//鍒ゆ柇mode0_state 鏄惁涓?锛屽嵆mode0 鐘舵€佷笅娌℃湁寮€濮嬪彂閫佹暟鎹?
		usart_state |=0x10;    //鍙戦€佷腑
		//DMA鍙戦€?
		HAL_UART_Transmit_DMA(&huart1,usart_TX_buffer1,8);
		
		
		//DMA鍙戦€佸畬鎴愶紝灏嗗彂閫佹洿鏀逛负绌洪棽
		usart_state &=0xF0;
		
		USART1->CR1 |=(1<<4);  //寮€鍚疘DLE涓柇		
		huart1.RxState=HAL_UART_STATE_READY;  //寮哄埗鏇存柊鐘舵€?
		HAL_UART_Receive_DMA(&huart1,usart_RX_buffer,8);
		
	}
	if(1)														//鏍规嵁閰嶇疆鐨勬ā寮?鍙戦€佹俯搴︽暟鎹?
	{
		
		/*********澧炲姞鍒锋柊閫熺巼鎺у埗***********************/
		
		
		if((usart_state &0x70)==0)			//绌洪棽鐘舵€?
		{
			usart_state |=0x10;						//鏇存敼涓哄彂閫佺姸鎬?
			
			//鏍规嵁妯″紡閫夋嫨鍙戦€佺殑鏁版嵁
			switch(com_reg.com_R12) 
			{
				case 0:
				{		
					mode0_handle();
					
					break;
				}
				case 1:
				{
					mode1_handle();
					break;
				}
				case 2:
				{
					/************鏈€澶у€间笌璁剧疆闃堝€兼瘮杈?澶т簬杈撳嚭PWM娉?*************/
					
					
					
					break;
				}
				case 3:
				{
					/*****************绂佹涓插彛杈撳嚭**********************/
					
					
					
					
					break;
				}
				default:
					break;
			}
		
		}

	}
}



/******************************
* 鍥炲簲璇绘寚浠わ紝鏁版嵁鎵撳寘

****************************/
void ack_read_datapack(uint8_t reg)
{
	uint16_t * reg_content;
	uint16_t sum_crc;
	
	sum_crc=0;
	reg_content = &com_reg.com_R0;
	//head
	usart_TX_buffer1[0]=0x5A;
	usart_TX_buffer1[1]=0x5A;
	//鍙戦€佹暟鎹噺
	usart_TX_buffer1[2]=0x00;
	usart_TX_buffer1[3]=0x02;
	//鏁版嵁鍐呭
	usart_TX_buffer1[4]=(reg_content[reg]&0xFF00)>>8;
	usart_TX_buffer1[5]=reg_content[reg]&0x00FF;
	//CRC鍜屾牎楠?
	sum_crc=0;
	for(uint8_t i=0;i<6;i++)
	{
		sum_crc =sum_crc+ usart_TX_buffer1[i];
	}
	
	usart_TX_buffer1[6]=(sum_crc&0xFF00)>>8;
	usart_TX_buffer1[7]=(sum_crc&0x00FF);

}

/******************************************
澶勭悊鍐欐寚浠?
*******************************************/
void write_cmd_handle(uint8_t reg)
{
	uint16_t * reg_content;
	reg_content = &com_reg.com_R0;
	reg_content[reg]= (usart_RX_buffer[4]<<8)|usart_RX_buffer[5];  //鏇存柊瀵勫瓨鍣ㄥ唴瀹?


	
	//鏍规嵁鏈€鏂扮殑瀵勫瓨鍣ㄥ唴瀹瑰搷搴旂姸鎬? 澶勭悊鍚庢爣蹇楁竻0
	
	switch(reg)
	{
		case 10:		//鏇存敼鍙戝皠鐜?
		{
			emissivity= ((float)com_reg.com_R10)/100;
			break;
		}
		case 11: //鏇存柊娉㈢壒鐜?
		{
			
		switch(com_reg.com_R11)
		{
			case 5:		//19200
			{
				USART1->BRR = 0x0EA6;
				break;
			}
			case 6:	//38400
				
			{
				USART1->BRR = 0x0753;
				break;
			}
			case 8:	//57600
			{
				USART1->BRR = 0x04E2;
				break;
			}
			case 9:	//115200
			{
				USART1->BRR = 0x0271;
				break;
			}
			case 10:	//256000
			{
				USART1->BRR = 0x0119;
				break;
			}
			case 11:	//460800
			{
				USART1->BRR = 0x009C;
				break;
			}
			default:
			{
				break;
			}
		}
		
	   break;
		}
		case 12:  //鏇存柊杈撳嚭妯″紡
		{
		
			break;
		}
		case 13:	//鏇存敼闃堝€?
		{
			
		 break;
		}
		case 14:	//鏇存敼鍒锋柊棰戠巼
		{
			MLX90640_SetRefreshRate(MLX90640_ADDR, (uint8_t)com_reg.com_R14);
			break;
		}
		default:
		{
			break;
		}
		
		
			
			
	
	}
	
}



/******************************
* 鍥炲簲鍐欐寚浠わ紝鏁版嵁鎵撳寘

****************************/
void ack_write_datapack(void)
{
	uint16_t sum_crc;
	sum_crc=0;

	//鍙戦€佹暟鎹噺
	usart_TX_buffer1[2]=0x00;
	usart_TX_buffer1[3]=0x02;
	//鏁版嵁鍐呭

	//CRC鍜屾牎楠?
	sum_crc=0;
	for(uint8_t i=0;i<6;i++)
	{
		sum_crc =sum_crc+ usart_TX_buffer1[i];
	}
	
	usart_TX_buffer1[6]=(sum_crc&0xFF00)>>8;
	usart_TX_buffer1[7]=(sum_crc&0x00FF);

}


/*************************************************
mode 0 澶勭悊鍑芥暟
鍙戦€佹俯搴﹀€?
*************************************************/
void mode0_handle(void)
{
			uint16_t sum_crc;
			uint16_t temp_to;
	
			sum_crc=0;
			//甯уご
			usart_TX_buffer[0]=0x5A;
			usart_TX_buffer[1]=0x5A;
			usart_TX_buffer[2]=0x06;
			usart_TX_buffer[3]=0x02;
			
		
			//鏁版嵁绔?
			for(uint16_t i=0;i<768;i++)
			{
				temp_to= (uint16_t)( fabs(mlx90640To[i])*100);
				usart_TX_buffer[i*2+4] = (temp_to&0xFF00)>>8;
				usart_TX_buffer[i*2+5] =(temp_to)&0x00FF;
			
			}
			usart_TX_buffer[1540]= (com_reg.com_R1&0xFF00)>>8;;
			usart_TX_buffer[1541]= com_reg.com_R1&0x00FF;
			for(uint16_t j=0;j<1542;j++)
			{
				sum_crc =sum_crc+usart_TX_buffer[j];
			}
			
			
			usart_TX_buffer[1542]= (sum_crc&0xFF00)>>8;
			usart_TX_buffer[1543]= sum_crc&0x00FF;
	
			HAL_UART_Transmit_DMA(&huart1,usart_TX_buffer,1544);
	
	/***************************
	
	switch(mode0_state)
	{
		case 0:   				
		{ 
			usart_state |=0x80;		// 妯″紡0鎵ц涓?
			mode0 = mlx90640To;			//鎸囧悜娓╁害鍊煎尯鍩?		
			mode0_state=1;			
		//	break;
		}
		case 1:								//寮€濮嬪彂閫?
		{
			usart_TX_buffer[0]=0x5A;
			usart_TX_buffer[1]=0x5A;
			usart_TX_buffer[2]=0x06;
			usart_TX_buffer[3]=0x02;
			mode_CRC= 0xBC;
			mode0_state=2;
			break;
		}
		case 25:						//鍙戦€佸抚灏? Ta 鍊煎拰鏍￠獙鍜?
		{	
			usart_state &= 0x7F;	// 妯″紡0鎵ц瀹屾瘯
			usart_TX_buffer[0]=(com_reg.com_R1&0xFF00)>>8;			
			usart_TX_buffer[1]=com_reg.com_R1&0x00FF;
			//璁＄畻CRC
			mode_CRC= mode_CRC+usart_TX_buffer[0]+usart_TX_buffer[1];
			//鏇存柊鍙戦€佺紦瀛?
			usart_TX_buffer[2] = (mode_CRC&0xFF00)>>8;
			usart_TX_buffer[3] =mode_CRC&0x00FF;
			
			//鏇存敼鐘舵€?
			mode0_state=0;
			break;
		}
		default:
		{
			for(uint8_t i=0;i<32;i++)
			{
				usart_TX_buffer[i*2]= (((int16_t)mode0[i*(mode0_state-2)])&0xFF00)>>8;
				usart_TX_buffer[i*2+1]=((int16_t)mode0[i*(mode0_state-2)])&0x00FF;	
				
				mode_CRC= mode_CRC+usart_TX_buffer[i*2]+usart_TX_buffer[i*2+1];
			}
			mode0_state++;
			break;
		}		
	}
	
	if((mode0_state==1)||(mode0_state==25))		//鍙戦€佸洓瀛楄妭
	{
		HAL_UART_Transmit_DMA(&huart1,usart_TX_buffer,4);
	}
	else if(mode0==0)					//绌?
	{	}
	else											//鍙戦€?4瀛楄妭
	{
		HAL_UART_Transmit_DMA(&huart1,usart_TX_buffer,64);
	}
	***************************************/
	
}


void mode1_handle(void)
{
	uint16_t sum_crc=0;
	//head
	usart_TX_buffer[0]=0x5A;
	usart_TX_buffer[1]=0x5A;
	//data number
	usart_TX_buffer[2]=0x00;
	usart_TX_buffer[3]=0x08;
	// max temperature
	usart_TX_buffer[4]= (com_reg.com_R2&0xFF00)>>8;
	usart_TX_buffer[5]=com_reg.com_R2&0x00FF;
	//min to
	usart_TX_buffer[6]= (com_reg.com_R3&0xFF00)>>8;
	usart_TX_buffer[7]=com_reg.com_R3&0x00FF;	
	//average to
	usart_TX_buffer[8]= (com_reg.com_R4&0xFF00)>>8;
	usart_TX_buffer[9]=com_reg.com_R4&0x00FF;
	//center to
	usart_TX_buffer[10]= (com_reg.com_R0&0xFF00)>>8;
	usart_TX_buffer[11]=com_reg.com_R0&0x00FF;
	//sum crc
	for(uint8_t i=0;i<12;i++)
	{
		sum_crc =sum_crc+usart_TX_buffer[i];
	}
	usart_TX_buffer[12] =(sum_crc&0xFF00)>>8;
	usart_TX_buffer[13] =sum_crc&0x00FF;
	
	HAL_UART_Transmit_DMA(&huart1,usart_TX_buffer,14);
}




/**********************************

涓柇澶勭悊鍑芥暟

*************************************/

void USART1_IRQHandler_prg(void)
{ 
	uint8_t clear=clear;
	

		//鎺ユ敹绌洪棽涓柇
	if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_IDLE))  //鍒ゆ柇鏄惁涓虹┖闂蹭腑鏂?
	{
		clear= USART1->SR;
		clear= USART1->DR;
		huart1.gState= HAL_UART_STATE_READY;
		
		usart_state &=0xF0;
		usart_state |=0x01;						//鎺ユ敹鍒版暟鎹?
		

	}	
	//涓插彛DMA鍙戦€佸畬姣曪紝涓插彛鍙戦€佸畬鎴愪覆鍙ｄ腑鏂?
	if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_TC))
	{
		__HAL_UART_CLEAR_FLAG(&huart1, UART_FLAG_TC);
		huart1.gState= HAL_UART_STATE_READY;
		
		
		//鍙戦€佸畬鎴愶紝鏇存敼涓虹┖闂茬姸鎬?,濡傛灉鏄痬ode 0锛宐it7 淇濇寔鍘熺姸鎬?
		usart_state &=0x8f;				
		
	}
}







