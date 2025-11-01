#include "25lc640.h"
#include "gd32f20x.h"
//#include "LPC17xx.H"
#include "main.h"

#ifndef SPI1_DEFINED
#define SPI1_DEFINED


//----------------------------------------------- 
//отправка и прием байта по SPI2
char spi2(char in)
{

while(RESET == spi_i2s_flag_get(SPI2,SPI_FLAG_TBE));

spi_i2s_data_transmit(SPI2,in);

while(RESET == spi_i2s_flag_get(SPI2,SPI_FLAG_RBNE));

return(spi_i2s_data_receive(SPI2));
}

#endif

//----------------------------------------------- 
//настройка SPI2
void spi2_config(void)
{ 
/***
SET_REG( LPC_PINCON->PINSEL0, 3, 15*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 0, (16-16)*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 3, (17-16)*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 3, (18-16)*2, 2); */
/*
S1SPCCR=100;
S1SPCR=0x3f; */
/***
LPC_SPI->SPCCR=8;
LPC_SPI->SPCR=0x20;*/

spi_parameter_struct spi_init_struct;

rcu_periph_clock_enable(RCU_GPIOB);
//rcu_periph_clock_enable(RCU_GPIOE);
rcu_periph_clock_enable(RCU_AF);
rcu_periph_clock_enable(RCU_SPI2);

gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5);

gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_6);

AFIO_PCF0&=0xf8ffffffU;
AFIO_PCF0|=0x02000000U;

CS_OFF 

/* SPI2 parameter config */
spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
spi_init_struct.device_mode          = SPI_MASTER;
spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
spi_init_struct.clock_polarity_phase = /*SPI_CK_PL_HIGH_PH_2EDGESPI_CK_PL_LOW_PH_2EDGESPI_CK_PL_HIGH_PH_1EDGE*/SPI_CK_PL_LOW_PH_1EDGE;
spi_init_struct.nss                  = SPI_NSS_SOFT;
spi_init_struct.prescale             = SPI_PSC_32;
spi_init_struct.endian               = SPI_ENDIAN_MSB;
spi_init(SPI2, &spi_init_struct);

spi_enable(SPI2);
}


//----------------------------------------------- 
//настройка SPI1
void spi1_config_mcp2515(void)
{ 
/***
SET_REG( LPC_PINCON->PINSEL0, 3, 15*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 0, (16-16)*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 3, (17-16)*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 3, (18-16)*2, 2); */
/*
S1SPCCR=100;
S1SPCR=0x3f; */
/***
LPC_SPI->SPCCR=32;
LPC_SPI->SPCR=0x38;*/
}


//----------------------------------------------- 
//выключение SPI1
void spi1_unconfig(void)
{ 
/***
SET_REG( LPC_PINCON->PINSEL0, 0, 15*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 0, (16-16)*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 0, (17-16)*2, 2);
SET_REG( LPC_PINCON->PINSEL1, 0, (18-16)*2, 2);

LPC_SPI->SPCR=0x00;*/
}

//----------------------------------------------- 
//выключение SPI2
void spi2_unconfig(void)
{ 
spi_disable(SPI2);
}

//----------------------------------------------- 
//Разрешение записи
void lc640_wren(void)
{
spi2_config();

CS_ON

spi2(0x06); 

CS_OFF

spi2_unconfig();
}

//-----------------------------------------------
//Чтение из м-мы регистра состояния
char lc640_rdsr(void)
{
char temp;

spi2_config();
CS_ON
spi2(0x05);
temp=spi2(0xff);
CS_OFF
spi2_unconfig();
return temp;
}

//----------------------------------------------- 
//Чтение из м-мы байта по адр. ADR
char lc640_read(int ADR)
{
char temp;
temp=0;

while(lc640_rdsr()&0x01)
	{
	}
spi2_config();
CS_ON
CS_ON
//temp_short[0]=PINSEL1;	
//
//IO0DIR|=1UL<<17;
//IO0CLR|=1UL<<17;
spi2(0x03);
temp=*(((char*)&ADR)+1);
spi2(temp);
temp=*((char*)&ADR);
spi2(temp);
temp=spi2(0xff);
//IO0SET|=1UL<<17;
CS_OFF
CS_OFF
spi2_unconfig();
return temp;
}

//----------------------------------------------- 
//Чтение из м-мы слова по адр. ADR
short lc640_read_int(int ADR)
{
char temp;
short temp_i;


//LPC_GPIO0->FIODIR|=0x00000002;
//LPC_GPIO0->FIOSET|=0x00000002;


while(lc640_rdsr()&0x01)
	{
	}

//lc640_rdsr();
//IO0DIR_bit.P0_11=1;
//IO0SET_bit.P0_11=1;
spi2_config();
CS_ON
spi2(0x03);
temp=*(((char*)&ADR)+1);
spi2(temp);
temp=*((char*)&ADR);
spi2(temp);
temp=spi2(0xff);
temp_i=spi2(0xff);
temp_i<<=2;
temp_i+=temp;
CS_OFF
CS_OFF
spi2_unconfig();

//LPC_GPIO0->FIOCLR|=0x00000002;*/
return temp_i;
}

//----------------------------------------------- 
//Чтение из м-мы 4 байт по адр. ADR
long lc640_read_long(int ADR)
{
char temp0,temp1,temp2;
long temp_i;
while(lc640_rdsr()&0x01)
	{
	}
spi2_config();
CS_ON
spi2(0x03);
temp0=*(((char*)&ADR)+1);
spi2(temp0);
temp0=*((char*)&ADR);
spi2(temp0);
temp0=spi2(0xff);
temp1=spi2(0xff);
temp2=spi2(0xff);
temp_i=spi2(0xff);
temp_i<<=8;
temp_i+=temp2;
temp_i<<=8;
temp_i+=temp1;
temp_i<<=8;
temp_i+=temp0;
CS_OFF
CS_OFF
spi2_unconfig();
return temp_i;
}

//----------------------------------------------- 
//Чтение из м-мы 4 байт по адр. ADR
void lc640_read_long_ptr(int ADR,char* out_ptr)
{
char temp0/*,temp1,temp2*/;
//long temp_i;
while(lc640_rdsr()&0x01)
	{
	}
spi2_config();
CS_ON
spi2(0x03);
temp0=*(((char*)&ADR)+1);
spi2(temp0);
temp0=*((char*)&ADR);
spi2(temp0);
out_ptr[0]=spi2(0xff);
out_ptr[1]=spi2(0xff);
out_ptr[2]=spi2(0xff);
out_ptr[3]=spi2(0xff);
CS_OFF
CS_OFF
spi2_unconfig();
}

//----------------------------------------------- 
//Чтение из м-мы N байт по адр. ADR
void lc640_read_str(int ADR, char* ram_ptr, char num)
{
char temp0,i;
while(lc640_rdsr()&0x01)
	{
	}
spi2_config();
CS_ON
spi2(0x03);
temp0=*(((char*)&ADR)+1);
spi2(temp0);
temp0=*((char*)&ADR);
spi2(temp0);

for(i=0;i<num;i++)
	{
	*ram_ptr++=spi2(0xff);
	}
CS_OFF
CS_OFF
spi2_unconfig();
}

//-----------------------------------------------
//Запись байта in по адресу ADR
char lc640_write(int ADR,char in)
{
char temp; 

while(lc640_rdsr()&0x01)
	{
	}
lc640_wren();
spi2_config();	
CS_ON
spi2(0x02);
temp=*(((char*)&ADR)+1);
spi2(temp);
temp=*((char*)&ADR);
spi2(temp);
temp=spi2(in);
CS_OFF
CS_OFF
spi2_unconfig(); 
return temp;
}

//-----------------------------------------------
//Запись слова in по адресу ADR
char lc640_write_int(short ADR,short in)
{
char temp; 
while(lc640_rdsr()&0x01)
	{
	}
lc640_wren();
spi2_config();	
CS_ON
spi2(0x02);
temp=*(((char*)&ADR)+1);
spi2(temp);
temp=*((char*)&ADR);
spi2(temp);
temp=*((char*)&in);
spi2(temp);
temp=*(((char*)&in)+1);
spi2(temp);
CS_OFF
CS_OFF
spi2_unconfig();
return temp;
}  

//-----------------------------------------------
//Запись 4 байт in по адресу ADR
char lc640_write_long(int ADR,long in)
{
char temp; 

while(lc640_rdsr()&0x01)
	{
	}
lc640_wren();	
spi2_config();
CS_ON
spi2(0x02);
temp=*(((char*)&ADR)+1);
spi2(temp);
temp=*((char*)&ADR);
spi2(temp);
temp=*((char*)&in);
spi2(temp);
temp=*(((char*)&in)+1);
spi2(temp);
temp=*(((char*)&in)+2);
spi2(temp);
temp=*(((char*)&in)+3);
spi2(temp);           
CS_OFF
CS_OFF  
spi2_unconfig();
return temp;
}

//-----------------------------------------------
//Запись 4 байт in по адресу ADR
char lc640_write_long_ptr(int ADR,char* in)
{
char temp; 

while(lc640_rdsr()&0x01)
	{
	}
lc640_wren();	
spi2_config();
CS_ON
spi2(0x02);
temp=*(((char*)&ADR)+1);
spi2(temp);
temp=*((char*)&ADR);
spi2(temp);
temp=in[0];
spi2(temp);
temp=in[1];
spi2(temp);
temp=in[2];
spi2(temp);
temp=in[3];
spi2(temp);

CS_OFF
CS_OFF  
spi2_unconfig();
return temp;
}		
