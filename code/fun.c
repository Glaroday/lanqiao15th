#include "headfile.h"

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
uint8_t lcd_mode = 0;
int lcd_cleanstate=1;
char text[30];
int ld8_light;
int b1_state,b1_laststate,b2_state,b2_laststate,b3_state,b3_laststate,b4_state,b4_laststate;
int Afrequency,Bfrequency;
int Aperiod,Bperiod;
int data_mode;
int para_mode;
int PD_value=1000;
int PH_value=5000;
int PX_value=0;
int NDA_value,NDB_value,NHA_value,NHB_value;
int Afrequency_high,Bfrequency_high;
int Afrequency_low=1000000000;
int Bfrequency_low=1000000000;

void led_show(uint8_t led , uint8_t mode){
	HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
	if (mode){
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8 << (led-1),GPIO_PIN_RESET);
	}else{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8 << (led-1),GPIO_PIN_SET);
	}
	HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);
}




void b1_keyscan_para_PD(){
	b1_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0);
	if (b1_state == 0 && b1_laststate == 1 ){
		if (PD_value<901){
			PD_value +=100;
		}
	}
	b1_laststate= b1_state;
}

void b1_keyscan_para_PH(){
	b1_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0);
	if (b1_state == 0 && b1_laststate == 1 ){
		if (PH_value<9901){
			PH_value +=100;
		}
	}
	b1_laststate= b1_state;
}

void b1_keyscan_para_PX(){
	b1_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0);
	if (b1_state == 0 && b1_laststate == 1 ){
		if (PX_value < 901){
			PX_value +=100;
		}
	}
	b1_laststate= b1_state;
}





void b2_keyscan_para_PD(){
	b2_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1);
	if (b2_state == 0 && b2_laststate == 1 ){
		if (PD_value>199){
			PD_value -=100;
		}
	}
	b2_laststate= b2_state;
}

void b2_keyscan_para_PH(){
	b2_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1);
	if (b2_state == 0 && b2_laststate == 1 ){
		if (PH_value>1099){
			PH_value -=100;
		}
	}
	b2_laststate= b2_state;
}

void b2_keyscan_para_PX(){
	b2_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1);
	if (b2_state == 0 && b2_laststate == 1 ){
		if (PX_value > -999){
			PX_value -=100;
		}
	}
	b2_laststate= b2_state;
}



void b3_keyscan_data(){
	b3_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_2);
	if (b3_state == 0 && b3_laststate == 1 ){
		data_mode++;
		data_mode %=2;
	}
	b3_laststate= b3_state;
}

void b3_keyscan_para(){
	b3_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_2);
	if (b3_state == 0 && b3_laststate == 1 ){
		para_mode++;
		para_mode %=3;
	}
	b3_laststate= b3_state;
}

void b3_keyscan_recd(){
	b3_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_2);
	if (b3_state == 0 && b3_laststate == 1 ){
		TIM4->CNT = 0;
	}
	if (b3_state == 0 && b3_laststate == 0 ){
		if (TIM4->CNT > 10000){
			NDA_value=0;
			NDB_value=0;
			NHA_value=0;
			NHB_value=0;
			
			
		}
	}
	b3_laststate= b3_state;
}



void b4_keyscan(){
	b4_state = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0);
	if (b4_state == 0 && b4_laststate == 1 ){
		lcd_mode++;
		lcd_mode %=3;
		lcd_cleanstate = 1;
	}
	b4_laststate= b4_state;
}



void lcd_clean(uint8_t clean_state){
	if (clean_state){
		LCD_Clear(Black);
	}
}


void lcd_show(){
	if (lcd_mode == 0){
		lcd_clean(lcd_cleanstate);
		lcd_cleanstate = 0;
		para_mode=0;
		b3_keyscan_data();
		sprintf(text,"         DATA");
		LCD_DisplayStringLine(Line1,(uint8_t *)text);
		if (data_mode == 0){
			if (Afrequency<1001 && Afrequency>=0){
				sprintf(text,"      A = %d Hz       ",Afrequency);
				LCD_DisplayStringLine(Line3,(uint8_t *)text);
			}else if (Afrequency>1000){
				float Afrequency_tran=Afrequency/1000;
				sprintf(text,"      A = %.2f KHz      ",Afrequency_tran);
				LCD_DisplayStringLine(Line3,(uint8_t *)text);
			}else if (Afrequency<0){
				sprintf(text,"      A = NULL      ");
				LCD_DisplayStringLine(Line3,(uint8_t *)text);
			}
			if (Bfrequency<1001 && Bfrequency >=0){
				sprintf(text,"      B = %d Hz      ",Bfrequency);
				LCD_DisplayStringLine(Line4,(uint8_t *)text);
			}else if (Bfrequency>1000){
				float Bfrequency_tran=Bfrequency/1000;
				sprintf(text,"      B = %.2f KHz     ",Bfrequency_tran);
				LCD_DisplayStringLine(Line4,(uint8_t *)text);
			}else if (Bfrequency<0){
				sprintf(text,"      B = NULL     ");
				LCD_DisplayStringLine(Line4,(uint8_t *)text);
			}
		}else{
			if (Aperiod<1001 && Aperiod >=0){
				sprintf(text,"      A = %d uS      ",Aperiod);
				LCD_DisplayStringLine(Line3,(uint8_t *)text);
			}else if (Aperiod>1000){
				float Aperiod_tran=Aperiod/1000;
				sprintf(text,"      A = %.2f mS      ",Aperiod_tran);
				LCD_DisplayStringLine(Line3,(uint8_t *)text);
			}else if (Aperiod<0){
				sprintf(text,"      A = NULL      ");
				LCD_DisplayStringLine(Line3,(uint8_t *)text);
			}
			if (Bperiod<1001 && Bperiod >=0){
				sprintf(text,"      B = %d uS         ",Bperiod);
				LCD_DisplayStringLine(Line4,(uint8_t *)text);
			}else if (Bperiod>1000){
				float Bperiod_tran=Bperiod/1000;
				sprintf(text,"      B = %.2f mS         ",Bperiod_tran);
				LCD_DisplayStringLine(Line4,(uint8_t *)text);
			}else if (Bperiod<0){
				sprintf(text,"      B = NULL         ");
				LCD_DisplayStringLine(Line4,(uint8_t *)text);
			}
			
		}
	}else if (lcd_mode == 1){
		lcd_clean(lcd_cleanstate);
		lcd_cleanstate = 0;
		b3_keyscan_para();
		if (para_mode ==0){
			b1_keyscan_para_PD();
			b2_keyscan_para_PD();
		}else if (para_mode == 1){
			b1_keyscan_para_PH();
			b2_keyscan_para_PH();
		}else if (para_mode == 2){
			b1_keyscan_para_PX();
			b2_keyscan_para_PX();
		}
		sprintf(text,"         PARA");
		LCD_DisplayStringLine(Line1,(uint8_t *)text);
	  sprintf(text,"     PD:%d Hz   ",PD_value);
		LCD_DisplayStringLine(Line3,(uint8_t *)text);
	  sprintf(text,"     PH:%d Hz   ",PH_value);
		LCD_DisplayStringLine(Line4,(uint8_t *)text);
	  sprintf(text,"     PX:%d Hz   ",PX_value);
		LCD_DisplayStringLine(Line5,(uint8_t *)text);
	}else if (lcd_mode == 2){
		data_mode=0;
		b3_keyscan_recd();
		lcd_clean(lcd_cleanstate);
		lcd_cleanstate = 0;
		sprintf(text,"         RECD");
		LCD_DisplayStringLine(Line1,(uint8_t *)text);
	  sprintf(text,"     NDA:%d    ",NDA_value);
		LCD_DisplayStringLine(Line3,(uint8_t *)text);
	  sprintf(text,"     NDB:%d    ",NDB_value);
		LCD_DisplayStringLine(Line4,(uint8_t *)text);
	  sprintf(text,"     NHA:%d    ",NHA_value);
		LCD_DisplayStringLine(Line5,(uint8_t *)text);
	  sprintf(text,"     NHB:%d    ",NHB_value);
		LCD_DisplayStringLine(Line6,(uint8_t *)text);
	  sprintf(text,"     AH:%d    ",Afrequency_high);
		LCD_DisplayStringLine(Line7,(uint8_t *)text);
	  sprintf(text,"     AL:%d    ",Afrequency_low);
		LCD_DisplayStringLine(Line8,(uint8_t *)text);
	}
	led_judge();
	if (NDA_value >= 3 || NDB_value >= 3){
		ld8_light ++;
	}else{
		ld8_light = 0;
	}
	
}
void led_judge(){
	if (lcd_mode == 0){
		led_show(1,1);
	}else{
		led_show(1,0);
	}
	if (Afrequency >PH_value){
		led_show(2,1);
	}else{
		led_show(2,0);
	}
	if (Bfrequency >PH_value){
		led_show(3,1);
	}else{
		led_show(3,0);
	}
	if (ld8_light >0){
		led_show(8,1);
	}else{
		led_show(8,0);
	}
}

void ND_scan(){
	if (TIM4->CNT > 30000){
		if (Afrequency_high - Afrequency_low > PD_value){
			NDA_value++;
		}
		if (Bfrequency_high - Bfrequency_low > PD_value){
			NDB_value++;
		}
		Afrequency_low = 100000000;
		Afrequency_high = 0;
		Bfrequency_low = 100000000;
		Bfrequency_high = 0;
		TIM4->CNT = 0;
	}
	
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim){
	if (htim == &htim2){
		Afrequency=20000/HAL_TIM_ReadCapturedValue(htim,TIM_CHANNEL_1);
		Afrequency += PX_value;
		Aperiod = 1000000/Afrequency;
		if (Afrequency >PH_value){
			NHA_value++;
		}
		if (Afrequency>Afrequency_high){
			Afrequency_high = Afrequency;
		}
		if (Afrequency<Bfrequency_low){
			Afrequency_low = Afrequency;
		}
	}
	if (htim == &htim3){
		Bfrequency=20000/HAL_TIM_ReadCapturedValue(htim,TIM_CHANNEL_1);
		Bfrequency += PX_value;
		Bperiod = 1000000/Bfrequency;
		if (Bfrequency >PH_value){
			NHB_value++;
		}
		if (Bfrequency>Bfrequency_high){
			Bfrequency_high = Bfrequency;
		}
		if (Bfrequency<Bfrequency_low){
			Bfrequency_low = Bfrequency;
		}
	}
}

