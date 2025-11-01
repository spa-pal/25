
//#define LC640_CS 20
#define CS_ON       gpio_bit_reset(GPIOB,GPIO_PIN_6);
#define CS_OFF      gpio_bit_set(GPIOB,GPIO_PIN_6);






char spi1(char in);
void spi1_config(void);
void spi1_config_mcp2515(void);
void spi1_unconfig(void);
void lc640_wren(void);
char lc640_rdsr(void);
char lc640_read(int ADR);
short lc640_read_int(int ADR);
long lc640_read_long(int ADR);
void lc640_read_long_ptr(int ADR,char* out_ptr);
void lc640_read_str(int ADR, char* ram_ptr, char num);
char lc640_write(int ADR,char in);
char lc640_write_int(short ADR,short in);
char lc640_write_long(int ADR,long in);
char lc640_write_long_ptr(int ADR,char* in);

void spi2_config(void);
char spi2(char in);
void spi2_unconfig(void);
