//Библиотеки
#include <string.h>

#include "global_define.h"
#include "mcu_depend_things.h"

#ifdef MCU_GD32F207

#include "gd32f20x.h"
#include "systick.h"
#include "uart6.h"
#include "uart3.h"
#include "can0.h"

#endif //MCU_GD32F207

//Приложение

#include "main.h"
#include "mess.h"
#include "beep.h"
#include "cmd.h"
#include "control.h"
#include "avar_hndl.h"
#include "intern_bus_can.h"
