#include "stdint.h"

#define EXT_MUX_CH0                    ((uint8_t)0x00U)        /*управление для входа X0 м/сх MC14051 */
#define EXT_MUX_CH1                    ((uint8_t)0x01U)        /*управление для входа X1 м/сх MC14051 */
#define EXT_MUX_CH2                    ((uint8_t)0x02U)        /*управление для входа X2 м/сх MC14051 */
#define EXT_MUX_CH3                    ((uint8_t)0x03U)        /*управление для входа X3 м/сх MC14051 */
#define EXT_MUX_CH4                    ((uint8_t)0x04U)        /*управление для входа X4 м/сх MC14051 */
#define EXT_MUX_CH5                    ((uint8_t)0x05U)        /*управление для входа X5 м/сх MC14051 */
#define EXT_MUX_CH6                    ((uint8_t)0x06U)        /*управление для входа X6 м/сх MC14051 */
#define EXT_MUX_CH7                    ((uint8_t)0x07U)        /*управление для входа X7 м/сх MC14051 */

//-----------------------------------------------
//Внутренний АЦП MCU
#define MAX_ADC_CHANNEL	16



//-----------------------------------------------
//Инициализация АЦП
void adc_init(void);

//-----------------------------------------------
//Периодическая обработка АЦП
void adc_hndl(void);

//-----------------------------------------------
//Инициализация U(S)ARTа первого порта RS485
void modbus_uart_init(uint32_t baudrate);

//-----------------------------------------------
//Передача байта в MODBUS
void modbus_putchar(char byte);

//-----------------------------------------------
//обработчик прерывания USARTа MODBUS
void Modbus_IRQHandler(void);

//-----------------------------------------------
//Передача в MODBUS большой посылки из внешнего буфера (напрямую, не через внутренний буфер модбаса
void modbus_transmit_big_frame (unsigned char adr, unsigned char func, unsigned char **ptr, unsigned char len);


//End
