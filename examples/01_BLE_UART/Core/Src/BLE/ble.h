#ifndef ATK_BLE_H
#define ATK_BLE_H
#include "stm32f1xx_hal.h"
HAL_StatusTypeDef BLE_Init(void);
void BLE_Update(void);
typedef void (*BLE_Receiver)(const uint8_t *data,uint16_t size);
/* data=NULL,size=0 signals dropped/invalid partial receive data. */
void BLE_SetReceiver(BLE_Receiver receiver);
uint8_t BLE_IsConnected(void);
/* Only available after successful return to transparent mode. */
HAL_StatusTypeDef BLE_Send(const uint8_t *data,uint16_t size);
#endif
