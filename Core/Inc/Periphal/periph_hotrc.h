#ifndef __PERIPHAL_HOTRC_H__
#define __PERIPHAL_HOTRC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "usart.h"
#include "util_uart.h"

#define SBUS_DATANUM 16
#define SBUS_RAWDATA 25
#define ROCKER_NUM 4
#define LEVER_NUM 4

typedef enum {
  Remote_DisConnect = 0,
  Remote_Connect = 1,

} Remote_ConnectMode;

typedef enum {
  Lever_up = 0,
  Lever_middle = 1,
  Lever_down = 2

} Remote_LeverMode;

typedef struct {
  uint16_t ch[SBUS_DATANUM];
  uint8_t rx_buff[SBUS_RAWDATA];
  uint8_t state;

} Remote_RawDataTypeDef;

typedef struct {
  int16_t ch[ROCKER_NUM];
  Remote_LeverMode s[LEVER_NUM];
  Remote_RawDataTypeDef rawdata;
  Remote_ConnectMode connect;
	
  int16_t spd_value;
  uint16_t init;

} Remote_DataTypeDef;

void Remote_InitPeriphRemote(void);
void Remote_RXCallback(UART_HandleTypeDef *huart);
Remote_DataTypeDef *Remote_GetRemotePtr(void);
void Remote_DecodeRemoteData(uint8_t *rxbuff, uint8_t datalen);
int16_t Remote_RockerOffset(uint16_t data);
Remote_LeverMode Remote_LeverOffset(uint16_t data);

#ifdef __cplusplus
}
#endif

#endif
