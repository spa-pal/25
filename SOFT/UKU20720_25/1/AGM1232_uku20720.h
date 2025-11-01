#ifndef _AGM1232_UKU20720_H_

#define _AGM1232_UKU20720_H_

#define LCD_DATA_GPIO		GPIOD
#define LCD_DATA_GPIO_CLK	RCU_GPIOD
#define LCD_DATA_GPIO_SCHIFT	8

#define LCD_A0_GPIO			GPIOC
#define LCD_A0_GPIO_CLK		RCU_GPIOC
#define LCD_A0_GPIO_SCHIFT	6
#define LCD_A0_PIN			BIT(LCD_A0_GPIO_SCHIFT)

#define LCD_E1_GPIO			GPIOC
#define LCD_E1_GPIO_CLK		RCU_GPIOC
#define LCD_E1_GPIO_SCHIFT	7
#define LCD_E1_PIN			BIT(LCD_E1_GPIO_SCHIFT)

#define LCD_E2_GPIO			GPIOC
#define LCD_E2_GPIO_CLK		RCU_GPIOC
#define LCD_E2_GPIO_SCHIFT	8
#define LCD_E2_PIN			BIT(LCD_E2_GPIO_SCHIFT)

#define LCD_RS_GPIO			GPIOC
#define LCD_RS_GPIO_CLK		RCU_GPIOC
#define LCD_RS_GPIO_SCHIFT	9
#define LCD_RS_PIN			BIT(LCD_RS_GPIO_SCHIFT)

#define LCD_RES_GPIO		GPIOD
#define LCD_RES_GPIO_CLK		RCU_GPIOD
#define LCD_RES_GPIO_SCHIFT	2
#define LCD_RES_PIN			BIT(LCD_RES_GPIO_SCHIFT)

#define LCD_D0_PIN			BIT(LCD_DATA_GPIO_SCHIFT+0)
#define LCD_D1_PIN			BIT(LCD_DATA_GPIO_SCHIFT+1)
#define LCD_D2_PIN			BIT(LCD_DATA_GPIO_SCHIFT+2)
#define LCD_D3_PIN			BIT(LCD_DATA_GPIO_SCHIFT+3)
#define LCD_D4_PIN			BIT(LCD_DATA_GPIO_SCHIFT+4)
#define LCD_D5_PIN			BIT(LCD_DATA_GPIO_SCHIFT+5)
#define LCD_D6_PIN			BIT(LCD_DATA_GPIO_SCHIFT+6)
#define LCD_D7_PIN			BIT(LCD_DATA_GPIO_SCHIFT+7)

#define A0	18
#define E1	19
#define E2	20
#define RW     21

#define D0     22
#define D1     D0+1
#define D2     D1+1
#define D3     D2+1
#define D4     D3+1
#define D5     D4+1
#define D6     D5+1
#define D7     D6+1

#define RES	30


#define _RESET_				226
#define _DISPLAY_ON_             	175
#define _DISPLAY_OFF_            	174
#define _SET_PAGE_               	184
#define _SET_COLUMN_             	0
#define _SET_RAW_             	0xc0
#define _SET_DISPLAY_START_LINE_ 	192
#define Max_Col		60
#define Max_page 		3   


void lcd1_chk(void);
void lcd1_wr(char in);
void lcd2_chk(void);
void lcd2_wr(char in);
char data1_wr(char in);
void data2_wr(char in);
void lcd_set_page(char in);
void lcd_set_col(char in);
void lcd_set_raw(char in);
void lcd_init(void);
void status(void);
void delay(void);
void ltstrobe(char in);
void lcd_init_(void);
void lcd_clear(void);
void lcd_on(void);
void lcd_off(void);
void lcd_out(char* adr);

#endif
