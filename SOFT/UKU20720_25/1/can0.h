#include "gd32f20x.h"

extern char bCAN0_IN;
extern char RXBUFF[10],TXBUFF[40];
extern char can_reset_cnt;
extern can_trasnmit_message_struct     transmit_message;

//-----------------------------------------------
void can0_init(void);
//-----------------------------------------------
void can0_out(char dat0,char dat1,char dat2,char dat3,char dat4,char dat5,char dat6,char dat7);
//-----------------------------------------------
//void can0_in_an(void);
