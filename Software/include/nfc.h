#ifndef NFC_H_
#define NFC_H_

#include <zephyr/kernel.h>
#include <nfc/tnep/tag.h>

/** Liczba zdarzeń obsługiwanych przez TNEP (do alokacji tablicy k_poll_event). */
#define NFC_EVENTS_CNT NFC_TNEP_EVENTS_NUMBER

/** Inicjalizacja NFC T4T oraz protokołu TNEP Connection Handover. */
int nfc_init(struct k_poll_event *tnep_events);

/** Funkcja przetwarzająca zdarzenia NFC w głównej pętli programu. */
void nfc_process(void);

#endif /* NFC_H_ */