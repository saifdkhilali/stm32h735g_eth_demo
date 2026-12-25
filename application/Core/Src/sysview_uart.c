#include "sysview_uart.h"
#include "usart.h"
#include "SEGGER_SYSVIEW_REC.h"

#define SYSVIEW_TX_BUFFER_SIZE    128U


/* Private variables */
static uint8_t uart_rx_byte;
static uint8_t uart_tx_buffer[SYSVIEW_TX_BUFFER_SIZE];
static uint16_t uart_tx_length = 0U;


/**
 * @brief Initialize SystemView UART reception.
 */
bool SYSVIEW_UART_Init(void)
{
    if (HAL_UART_Receive_IT(&huart3, &uart_rx_byte, 1U) != HAL_OK)
    {
        return false;
    }

    return true;
}

/**
 * @brief UART reception complete callback.
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        /* Process incoming SystemView command */
        (void)SYSVIEW_REC_ProcessIncoming(&uart_rx_byte, 1U);

        /* Rearm UART reception */
        (void)HAL_UART_Receive_IT(huart, &uart_rx_byte, 1U);
    }
}

/**
 * @brief Process outgoing SystemView trace data.
 */
void SYSVIEW_UART_Process(void)
{
    int length;

    /* Wait until the previous transmission is complete */
    if (huart3.gState != HAL_UART_STATE_READY)
    {
        return;
    }

    /* Retrieve pending trace data */
    if (uart_tx_length == 0U)
    {
        uint32_t primask = __get_PRIMASK();
        __disable_irq();

        length = SYSVIEW_REC_GetOutgoing(uart_tx_buffer,
                                        SYSVIEW_TX_BUFFER_SIZE);

        __set_PRIMASK(primask);

        if (length <= 0)
        {
            return;
        }

        uart_tx_length = (uint16_t)length;
    }

    /* Start non-blocking transmission */
    if (HAL_UART_Transmit_IT(&huart3,
                            uart_tx_buffer,
                            uart_tx_length) == HAL_OK)
    {
        uart_tx_length = 0U;
    }
}
