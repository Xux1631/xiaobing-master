#include "periph_hotrc.h"
#include "util_uart.h"
#include "sys_const.h"

#define ROCKER_MAX 1792
#define ROCKER_MIDDLE 992
#define ROCKER_MIN 192

Remote_DataTypeDef Remote_RemoteData;

void Remote_InitPeriphRemote(void) {
  Remote_DataTypeDef *rc = Remote_GetRemotePtr();

  Uart_InitUartDMA(&huart1);
  Uart_ReceiveDMA(&huart1, rc->rawdata.rx_buff, SBUS_RAWDATA);
}

Remote_DataTypeDef *Remote_GetRemotePtr(void) { return &Remote_RemoteData; }

void Remote_DecodeRemoteData(uint8_t *rxbuff, uint8_t datalen) {
  Remote_DataTypeDef *rc = Remote_GetRemotePtr();

  if (rxbuff[0] == 0x0F && rxbuff[24] == 0x00) {
    rc->connect = Remote_Connect;
  } else {
    rc->connect = Remote_DisConnect;
  }

  if (rc->connect == Remote_Connect) {
    rc->rawdata.ch[0] =
        (((uint16_t)rxbuff[1] | (uint16_t)rxbuff[2] << 8) & 0x07FF);
    rc->rawdata.ch[1] =
        (((uint16_t)rxbuff[2] >> 3 | (uint16_t)rxbuff[3] << 5) & 0x07FF);
    rc->rawdata.ch[2] = (((uint16_t)rxbuff[3] >> 6 | (uint16_t)rxbuff[4] << 2 |
                          (uint16_t)rxbuff[5] << 10) &
                         0x07FF);
    rc->rawdata.ch[3] =
        (((uint16_t)rxbuff[5] >> 1 | (uint16_t)rxbuff[6] << 7) & 0x07FF);
    rc->rawdata.ch[4] =
        (((uint16_t)rxbuff[6] >> 4 | (uint16_t)rxbuff[7] << 4) & 0x07FF);
    rc->rawdata.ch[5] = (((uint16_t)rxbuff[7] >> 7 | (uint16_t)rxbuff[8] << 1 |
                          (uint16_t)rxbuff[9] << 9) &
                         0x07FF);
    rc->rawdata.ch[6] =
        (((uint16_t)rxbuff[9] >> 2 | (uint16_t)rxbuff[10] << 6) & 0x07FF);
    rc->rawdata.ch[7] =
        (((uint16_t)rxbuff[10] >> 5 | (uint16_t)rxbuff[11] << 3) & 0x07FF);
    // #ifdef ALL_CHANNELS
    rc->rawdata.ch[8] =
        (((uint16_t)rxbuff[12] | (uint16_t)rxbuff[13] << 8) & 0x07FF);
    rc->rawdata.ch[9] =
        (((uint16_t)rxbuff[13] >> 3 | (uint16_t)rxbuff[14] << 5) & 0x07FF);
    rc->rawdata.ch[10] =
        (((uint16_t)rxbuff[14] >> 6 | (uint16_t)rxbuff[15] << 2 |
          (uint16_t)rxbuff[16] << 10) &
         0x07FF);
    rc->rawdata.ch[11] =
        (((uint16_t)rxbuff[16] >> 1 | (uint16_t)rxbuff[17] << 7) & 0x07FF);
    rc->rawdata.ch[12] =
        (((uint16_t)rxbuff[17] >> 4 | (uint16_t)rxbuff[18] << 4) & 0x07FF);
    rc->rawdata.ch[13] =
        (((uint16_t)rxbuff[18] >> 7 | (uint16_t)rxbuff[19] << 1 |
          (uint16_t)rxbuff[20] << 9) &
         0x07FF);
    rc->rawdata.ch[14] =
        (((uint16_t)rxbuff[20] >> 2 | (uint16_t)rxbuff[21] << 6) & 0x07FF);
    rc->rawdata.ch[15] =
        (((uint16_t)rxbuff[21] >> 5 | (uint16_t)rxbuff[22] << 3) & 0x07FF);

    rc->ch[0] = - Remote_RockerOffset(rc->rawdata.ch[0]); //use negative aim to turn to right hand coordinate system
    rc->ch[1] = Remote_RockerOffset(rc->rawdata.ch[1]);
    rc->ch[2] = Remote_RockerOffset(rc->rawdata.ch[2]);
    rc->ch[3] = - Remote_RockerOffset(rc->rawdata.ch[3]); //use negative aim to turn to right hand coordinate system

    rc->s[0] = Remote_LeverOffset(rc->rawdata.ch[4]);
    rc->s[1] = Remote_LeverOffset(rc->rawdata.ch[5]);
    rc->s[2] = Remote_LeverOffset(rc->rawdata.ch[6]);
    rc->s[3] = Remote_LeverOffset(rc->rawdata.ch[7]);
  }
}

int16_t Remote_RockerOffset(uint16_t data) {
  return data - 992;
}

Remote_LeverMode Remote_LeverOffset(uint16_t data) {
  if (data == 192)	return Lever_up;
  else if (data == 992)	return Lever_middle;
  else if (data == 1792)	return Lever_down;
}

void Remote_RXCallback(UART_HandleTypeDef *huart) {
  Remote_DataTypeDef *rc = Remote_GetRemotePtr();
  /* clear DMA transfer complete flag */
  __HAL_DMA_DISABLE(huart->hdmarx);

  /* handle uart data from DMA */
  uint8_t rxdatalen =
      SBUS_RAWDATA - Uart_DMACurrentDataCounter(huart->hdmarx->Instance);
  Remote_DecodeRemoteData(rc->rawdata.rx_buff, rxdatalen);

  /* restart dma transmission */
  __HAL_DMA_SET_COUNTER(huart->hdmarx, SBUS_RAWDATA);
  __HAL_DMA_ENABLE(huart->hdmarx);
}
