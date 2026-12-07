#ifndef FINGERPRINT_SENSOR_H_
#define FINGERPRINT_SENSOR_H_

#include <zephyr/drivers/uart.h>

int fingerprint_init(void);
int32_t fingerprint_add_fingerprint(void);
int32_t fingerprint_validate_fingerprint(void);
int32_t fingerprint_delete_all_fingerprints(void);

#endif /* FINGERPRINT_SENSOR_H_ */