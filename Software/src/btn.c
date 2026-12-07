#include <zephyr/kernel.h>
#include <zephyr/sys/poweroff.h>
#include <dk_buttons_and_leds.h>
#include "btn.h"

static void button_changed(uint32_t button_state, uint32_t has_changed)
{
	if (((button_state & SLEEP_MASK) == SLEEP_MASK) &&
	    (has_changed & SLEEP_MASK)) {
        dk_set_leds(0);
        k_msleep(10);
		sys_poweroff();
	}
}

int btn_init(void)
{
    int err = dk_buttons_init(button_changed);
    return err;
}