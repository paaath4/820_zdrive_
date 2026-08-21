#ifndef FD_CANQUEUE_H
#define FD_CANQUEUE_H

#include "fdcan.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define CANQUEUE_DEPTH 32

typedef struct
{
    FDCAN_TxHeaderTypeDef header;//帧头
    uint8_t data[8];//数据段
} FDCAN_QueueFrame;

typedef struct
{
    FDCAN_QueueFrame buf[CANQUEUE_DEPTH];
    volatile uint16_t head;      
    volatile uint16_t tail;       
    FDCAN_HandleTypeDef *hfdcan; //在哪个fdcan上
    uint8_t nextBuf;             
} FDCAN_SendQueueType;

extern FDCAN_SendQueueType CAN1_Txqueue;  
extern FDCAN_SendQueueType CAN2_Txqueue;  
extern FDCAN_SendQueueType CAN3_Txqueue; 

/* 初始化队列 */
void CAN_Queue_Init(FDCAN_SendQueueType *q, FDCAN_HandleTypeDef *hfdcan);
void CAN_Queue_InitAll(void);

/*队列满了没*/
bool CAN_Queue_IfFull(FDCAN_SendQueueType *q);

/* 入队 */
void CAN_Enqueue(FDCAN_SendQueueType *q, FDCAN_RxHeaderTypeDef header, uint8_t *data);

/*轮询单个*/
void FDCAN_SendQueueProcess(FDCAN_SendQueueType *q);

/* 轮询所有已绑定队列（其实只有2在生效）*/
void FDCAN_AllTxProcess(void);

#endif
