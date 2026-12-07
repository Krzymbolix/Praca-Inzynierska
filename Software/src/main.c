#include <zephyr/kernel.h>
#include <dk_buttons_and_leds.h>
#include "ble.h"
#include "nfc.h"
#include "fingerprint_sensor.h"

#define KEY_BOND_REMOVE_MASK DK_BTN4_MSK
#define K_POOL_EVENTS_CNT (NFC_EVENTS_CNT + 1)

static struct k_poll_event events[K_POOL_EVENTS_CNT];

static void button_changed(uint32_t button_state, uint32_t has_changed)
{
	uint32_t buttons = button_state & has_changed;

	if (buttons & KEY_BOND_REMOVE_MASK) {
		ble_unpair_all();
	}
}

int main(void)
{
	int err;

	printk("Starting Bluetooth NFC Pairing Reference sample\n");

	err = dk_leds_init();
	if (err) {
		printk("Cannot init LEDs!\n");
		return 0;
	}

	err = dk_buttons_init(button_changed);
	if (err) {
		printk("Cannot init buttons (err %d)\n", err);
	}

	/* Ostatni element tablicy events przeznaczony jest na sygnał parowania BLE */
	err = ble_init(&events[NFC_EVENTS_CNT]);
	if (err) {
		return 0;
	}

	/* Pierwsze NFC_EVENTS_CNT elementów przeznaczonych jest dla TNEP */
	err = nfc_init(events);
	if (err) {
		return 0;
	}

	/* Inicjalizacja UART do fingerprint sensor */
	err = fingerprint_init();
	if (err) {
		printk("Fingerprint init failed, err: %d\n", err);
		return 0;
	}

	fingerprint_delete_all_fingerprints();
	fingerprint_add_fingerprint();
	printk("Fingerprint saved\n");
	k_sleep(K_SECONDS(5));
	printk("Please authorise yourself\n");
	fingerprint_validate_fingerprint();

	for (;;) {
		k_poll(events, ARRAY_SIZE(events), K_FOREVER);
		nfc_process();
		ble_pairing_key_process(&events[NFC_EVENTS_CNT]);
	}
}