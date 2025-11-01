#define CNT_SRC_MAX	60		// Максимальное значение счетчика отсутствия связи с источником

extern unsigned short max_net_slot;
extern signed short cnt_net_drv;
extern unsigned char bINTERN_BUS_CAN_STOP;		//Активность на внутренней шине CAN остановлена
extern unsigned char bINTERN_BUS_CAN_IN;		//Есть пришедшие сообщения по внутренней шине CAN
extern unsigned char intern_bus_can_rxbuff[10];	//Приемный буфер внутренней шины кан

//-----------------------------------------------
//отладка
extern short inter_bus_can_plazma;

//-----------------------------------------------
//Опрос внутренней шины CAN
void intern_bus_can_hndl(void);

//-----------------------------------------------
//анализ приема по внутренней шине CAN
void intern_bus_can_in_an(void);

//END
