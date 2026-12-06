#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include "fingerprint_sensor.h"

#define UART_DEVICE_NODE DT_ALIAS(ext_uart)
static const struct device *const uart_dev = DEVICE_DT_GET(UART_DEVICE_NODE);

/* Kolejka na odebrane bajty (mieści 64 znaki) */
K_MSGQ_DEFINE(uart_msgq, sizeof(uint8_t), 64, 4);

/* Funkcja pomocnicza do wysyłania całego ciągu znaków */
void uart_send_command(const struct device *dev, const uint8_t *command)
{
    uart_poll_out(dev, 0xF5);
    uint8_t chk = 0;
    for (size_t i = 0; i < 5; i++) {
        uart_poll_out(dev, command[i]);
        chk ^= command[i];
    }
    uart_poll_out(dev, chk);
    uart_poll_out(dev, 0xF5);
}

int32_t uart_receive_answer(uint8_t *answer)
{
    uint8_t rx_byte, chk = 0;

    int32_t err = k_msgq_get(&uart_msgq, &rx_byte, K_SECONDS(10));
    if (err != 0) {
        return err;
    }
    if (rx_byte != 0xF5)
    {
        k_msleep(10);
        k_msgq_purge(&uart_msgq);
        return -2137;
    }

    printk("\n");
    for (uint8_t i = 0; i < 5; i++) {
        err = k_msgq_get(&uart_msgq, &rx_byte, K_MSEC(1));
        if (err != 0) {
            return err;
        }
        printk("%X ", rx_byte);
        answer[i] = rx_byte;
        chk ^= rx_byte;
    }
    printk("\n");

    err = k_msgq_get(&uart_msgq, &rx_byte, K_MSEC(1));
    if (err != 0) {
        return err;
    }
    if (rx_byte != chk) {
        k_msleep(10);
        k_msgq_purge(&uart_msgq);
        return -2137;
    }

    err = k_msgq_get(&uart_msgq, &rx_byte, K_MSEC(1));
    if (err != 0) {
        return err;
    }
    if (rx_byte != 0xF5) {
        k_msleep(10);
        k_msgq_purge(&uart_msgq);
        return -2137;
    }

}

int8_t fingerprint_add_fingerprint(void)
{
    uint8_t command[5] = {0x09, 0x00, 0x00, 0x00, 0x00};
    uart_send_command(uart_dev, command);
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

    static uint8_t command[5] = {0x2A, 0x00, 0x00, 0x00, 0x00};
    k_sleep(K_SECONDS(3));
    uart_send_command(uart_dev, command);
    uart_receive_answer(command);

    return 0;
}