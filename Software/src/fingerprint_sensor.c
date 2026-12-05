#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include "fingerprint_sensor.h"

#define UART_THREAD_STACK_SIZE 1024
#define UART_THREAD_PRIORITY   5
#define UART_DEVICE_NODE DT_ALIAS(ext_uart)
static const struct device *const uart_dev = DEVICE_DT_GET(UART_DEVICE_NODE);

/* Kolejka na odebrane bajty (mieści 64 znaki) */
K_MSGQ_DEFINE(uart_msgq, sizeof(uint8_t), 64, 4);

/* Funkcja pomocnicza do wysyłania całego ciągu znaków */
void uart_send_command(const struct device *dev, const uint8_t *command)
{
    for (size_t i = 0; i < 8; i++) {
        uart_poll_out(dev, command[i]);
    }
}

/* Callback wywoływany sprzętowo po odebraniu danych */
static void uart_cb(const struct device *dev, void *user_data)
{
    uint8_t c;

    if (!uart_irq_update(dev)) {
        return;
    }

    if (!uart_irq_rx_ready(dev)) {
        return;
    }

    /* Odczytuj bajty z bufora FIFO dopóki są dostępne */
    while (uart_fifo_read(dev, &c, 1) == 1) {
        /* Wrzucenie bajtu do kolejki (bez blokowania przerwania) */
        k_msgq_put(&uart_msgq, &c, K_NO_WAIT);
    }
}

void uart_rx_thread()
{
    uint8_t rx_byte;
    printk("Watek do odbierania komunikatow uart zainicjalizowany");
    while (1) {
        /* Wątek śpi (oszczędza energię), dopóki w kolejce nie pojawi się bajt */
        if (k_msgq_get(&uart_msgq, &rx_byte, K_FOREVER) == 0) {
            /* Echo: odeślij odebrany znak z powrotem */
            printk("Bit:%u", rx_byte);
        }
    }
}

K_THREAD_DEFINE(uart_rx_tid, UART_THREAD_STACK_SIZE,
            uart_rx_thread, NULL, NULL, NULL,
            UART_THREAD_PRIORITY, 0, 0);

int fingerprint_init(void)
{
    if (!device_is_ready(uart_dev)) {
        return -1;
    }

    /* Rejestracja funkcji obsługi przerwania i włączenie RX IRQ */
    int ret = uart_irq_callback_user_data_set(uart_dev, uart_cb, NULL);
    if (ret < 0) {
        return ret;
    }
    uart_irq_rx_enable(uart_dev);

    static uint8_t command[8] = {0xF5, 0x2A, 0x00, 0x00, 0x00, 0x00, 0x2A, 0xF5};
    k_msleep(300);
    uart_send_command(uart_dev, command);

    return 0;
}