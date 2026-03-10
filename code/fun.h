#ifndef _fun_h
#define _fun_h

void led_show(uint8_t led , uint8_t mode);
void b1_keyscan_para_PD(void);
void b1_keyscan_para_PH(void);
void b1_keyscan_para_PX(void);
void b2_keyscan_para_PD(void);
void b2_keyscan_para_PH(void);
void b2_keyscan_para_PX(void);
void b3_keyscan_data(void);
void b3_keyscan_para(void);
void b4_keyscan(void);
void led_judge(void);
void ND_scan(void);
void lcd_clean(uint8_t clean);
void lcd_show(void);
#endif
