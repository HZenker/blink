#ifndef STRIPE_STRUCT_HPP_
#define STRIPE_STRUCT_HPP_

extern "C" {
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
}

typedef struct sled {
    uint16_t r;
    uint16_t g;
    uint16_t b;
} sledColors;

#endif  /* STRIPE_STRUCT_HPP_ */