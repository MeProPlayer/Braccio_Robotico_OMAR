#include "s3_hal.h"

u64 millis(void) {
    return (u64)(esp_timer_get_time() / 1000);
}