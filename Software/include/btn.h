#ifndef BTN_H_
#define BTN_H_

#include <zephyr/kernel.h>

#define SLEEP_MASK (DK_BTN4_MSK | DK_BTN3_MSK)

int btn_init(void);

#endif