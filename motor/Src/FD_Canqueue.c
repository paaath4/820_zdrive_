#include "FD_Canqueue.h"
#include <stm32h7xx_hal_fdcan.h>

FDCAN_SendQueueType CAN1_Txqueue;
FDCAN_SendQueueType CAN2_Txqueue;
FDCAN_SendQueueType CAN3_Txqueue;

/*初始化*/
void CAN_Queue_Init(FDCAN_SendQueueType *q, FDCAN_HandleTypeDef *hfdcan)
{
    q->head = 0U;
    q->tail = 0U;
    q->nextBuf = 0U;
    q->hfdcan = hfdcan;
    memset(q->buf, 0, sizeof(q->buf));
}


void CAN_Queue_InitAll(void)
{
    CAN_Queue_Init(&CAN1_Txqueue, NULL);
    CAN_Queue_Init(&CAN2_Txqueue, &hfdcan2);//本工程ioc只使用了fdcan2
    CAN_Queue_Init(&CAN3_Txqueue, NULL);
}

bool CAN_Queue_IfFull(FDCAN_SendQueueType *q)
{
    uint16_t next = (uint16_t)((q->head + 1U) % CANQUEUE_DEPTH);
    return (next == q->tail);
}

/*入队*/
void CAN_Enqueue(FDCAN_SendQueueType *q, FDCAN_RxHeaderTypeDef header, uint8_t *data)
{
    FDCAN_QueueFrame *f;
    uint16_t next;

    if (q == NULL || q->hfdcan == NULL)
    {
        return;//是否绑定了can口
    }
    if (CAN_Queue_IfFull(q))
    {
        return; //满了没
    }

    next = (uint16_t)((q->head + 1U) % CANQUEUE_DEPTH);
    f = &q->buf[q->head];

    f->header.Identifier          = header.Identifier;
    f->header.IdType              = header.IdType;
    f->header.TxFrameType         = FDCAN_DATA_FRAME;
    f->header.DataLength          = header.DataLength;
    f->header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    f->header.BitRateSwitch       = FDCAN_BRS_OFF;
    f->header.FDFormat            = FDCAN_CLASSIC_CAN; 
    f->header.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
    f->header.MessageMarker       = 0U;

    memset(f->data, 0, sizeof(f->data));
    memcpy(f->data, data, header.DataLength); 

    q->head = next;
}


void FDCAN_SendQueueProcess(FDCAN_SendQueueType *q)
{
    uint32_t buf;

    if (q == NULL || q->hfdcan == NULL)
    {
        return;
    }
    if (q->head == q->tail)
    {
        return; /* 队列空 */
    }

    for (uint8_t i = 0U; i < 16U; i++)
    {
        if (q->head == q->tail)
        {
            break; /* 队列已排空 */
        }

        buf = (uint32_t)(1U << q->nextBuf); /* FDCAN_TX_BUFFERn 掩码 */
        q->nextBuf = (uint8_t)((q->nextBuf + 1U) % 16U);

        if (HAL_FDCAN_IsTxBufferMessagePending(q->hfdcan, buf) != 0U)
        {
            continue; /* 该缓冲区仍在发送，换下一个 */
        }

        if (HAL_FDCAN_AddMessageToTxBuffer(q->hfdcan,
                                           &q->buf[q->tail].header,
                                           q->buf[q->tail].data,
                                           buf) != HAL_OK)
        {
            return;
        }
        HAL_FDCAN_EnableTxBufferRequest(q->hfdcan, buf);
        q->tail = (uint16_t)((q->tail + 1U) % CANQUEUE_DEPTH);
    }
}

void FDCAN_AllTxProcess(void)
{
    FDCAN_SendQueueProcess(&CAN1_Txqueue);
    FDCAN_SendQueueProcess(&CAN2_Txqueue);
    FDCAN_SendQueueProcess(&CAN3_Txqueue);
}
