#ifndef BLE_H_
#define BLE_H_

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/kernel.h>
#include <nfc/ndef/le_oob_rec.h>

/** Inicjalizacja stosu BLE, callbacków oraz kolejki zdarzeń parowania. */
int ble_init(struct k_poll_event *pair_event);

/** Rozpoczęcie rozgłaszania (directed lub regular). */
void ble_advertising_start(void);

/** Zatrzymanie rozgłaszania. */
void ble_advertising_stop(void);

/** Usunięcie wszystkich sparowanych urządzeń (bondów). */
void ble_unpair_all(void);

/** Wygenerowanie nowych lokalnych kluczy OOB oraz TK. */
int ble_pairing_key_generate(void);

/** Przetwarzanie sygnału regeneracji kluczy w pętli głównej. */
void ble_pairing_key_process(struct k_poll_event *pair_event);

/** Gettery dla modułu NFC do budowy rekordów NDEF. */
const struct bt_le_oob *ble_get_local_oob(void);
const uint8_t *ble_get_tk_value(void);

/** Przekazanie danych OOB odebranych przez NFC ze smartfona. */
void ble_set_remote_oob_sc(const struct bt_le_oob_sc_data *sc_data, const bt_addr_le_t *addr);
void ble_set_remote_oob_tk(const uint8_t *tk, bool use_remote);

#endif /* BLE_H_ */