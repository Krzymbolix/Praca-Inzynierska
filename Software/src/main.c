#include <zephyr/kernel.h>
#include <zephyr/sys/poweroff.h>
#include <dk_buttons_and_leds.h>
#include "ble.h"
#include "nfc.h"
#include "fingerprint_sensor.h"
#include "btn.h"

#define K_POOL_EVENTS_CNT (NFC_EVENTS_CNT + 1)

static struct k_poll_event events[K_POOL_EVENTS_CNT];

int main(void)
{
	int err;

	printk("Starting Bluetooth NFC Pairing Reference sample\n");

	err = dk_leds_init();
	if (err) {
		printk("Cannot init LEDs!\n");
		return 0;
	}

	err = btn_init();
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

	// fingerprint_delete_all_fingerprints();
	// fingerprint_add_fingerprint();
	// printk("Fingerprint saved\n");
	// k_sleep(K_SECONDS(5));
	// printk("Please authorise yourself\n");
	// fingerprint_validate_fingerprint();

	for (;;) {
		k_poll(events, ARRAY_SIZE(events), K_FOREVER);
		nfc_process();
		ble_pairing_key_process(&events[NFC_EVENTS_CNT]);
	}
}