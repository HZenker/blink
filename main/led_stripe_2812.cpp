/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include "sdkconfig.h"
extern "C" {
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "esp_vfs.h"
#include "esp_vfs_fat.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip_types.h"
#include "led_strip.h"
#include "sdkconfig.h"
#include "driver/gpio.h"
}

#include "stripe_struct.hpp"
#include "stripe.hpp"
#include <sys/time.h>
#include <iostream>
#include <fstream>
#include <thread>
#include <algorithm>
#include <chrono>
#include <memory>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

/* now in include
typedef struct sled {
    uint16_t r;
    uint16_t g;
    uint16_t b;
} sledColors;*/

// Set to 1 to use DMA for driving the LED strip, 0 otherwise
// Please note the RMT DMA feature is only available on chips e.g. ESP32-S3/P4
#define LED_STRIP_USE_DMA  0

#define BLUE_LED GPIO_NUM_2
#define STACK_SIZE (2024 + configMINIMAL_STACK_SIZE)
const TickType_t secondsT = 1000 / portTICK_PERIOD_MS;

#if LED_STRIP_USE_DMA
// Numbers of the LED in the strip
#define LED_STRIP_LED_COUNT 256
#define LED_STRIP_MEMORY_BLOCK_WORDS 1024 // this determines the DMA block size
#else
// Numbers of the LED in the strip
#define LED_STRIP_LED_COUNT 290
#define LED_STRIP_MEMORY_BLOCK_WORDS 0 // let the driver choose a proper memory block size automatically
#endif // LED_STRIP_USE_DMA

// GPIO assignment
#define LED_STRIP_GPIO_PIN  5  //OR 2

// 10MHz resolution, 1 tick = 0.1us (led strip needs a high resolution)

#define LED_STRIP_RMT_RES_HZ  (10 * 1000 * 1000)

static const char *TAG = "example";

/* Use project configuration menu (idf.py menuconfig) to choose the GPIO to blink,
   or you can edit the following line and set a number here.
*/
#define BLINK_GPIO CONFIG_BLINK_GPIO

//static uint8_t s_led_state = 0;

#ifdef CONFIG_BLINK_LED_STRIP
#endif

void blinkyTask(void *pvParam)
{
	bool bRun = true;
	gpio_reset_pin(BLUE_LED);
	gpio_set_direction(BLUE_LED,GPIO_MODE_OUTPUT);
	while(bRun) {
        //ESP_LOGI(TAG, "BLUE ON \n");
		gpio_set_level(BLUE_LED, 1);
		vTaskDelay(1 * secondsT);
        //ESP_LOGI(TAG, "BLUE OFF \n");
		gpio_set_level(BLUE_LED, 0);
		vTaskDelay(1 * secondsT);
	}
}

//static led_strip_handle_t led_strip;

extern "C" led_strip_handle_t configure_led(void)
{
    // LED strip general initialization, according to your led board design
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_STRIP_GPIO_PIN, // The GPIO that connected to the LED strip's data line
        .max_leds = LED_STRIP_LED_COUNT,      // The number of LEDs in the strip,
        .led_model = LED_MODEL_WS2812,        // LED strip model
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB, // The color order of the strip: GRB
        .flags = {
            .invert_out = false, // don't invert the output signal
        }
    };

    // LED strip backend configuration: RMT
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,        // different clock source can lead to different power consumption
        .resolution_hz = LED_STRIP_RMT_RES_HZ, // RMT counter clock frequency
        .mem_block_symbols = LED_STRIP_MEMORY_BLOCK_WORDS, // the memory block size used by the RMT channel
        .flags = {
            .with_dma = LED_STRIP_USE_DMA,     // Using DMA can improve performance when driving more LEDs
        }
    };

    // LED Strip object handle
    led_strip_handle_t led_strip;
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    //clearerr(TAG, "Created LED strip object with RMT backend");
    return led_strip;
}


extern "C" void app_main(void)
{
    //led_strip_handle_t led_strip = configure_led();
    //bool led_on_off = false;

    std::shared_ptr <stripeLED> LEDstripe(new stripeLED());
    auto stripe = LEDstripe.get();
    led_strip_handle_t led_strip = stripe->configure_led(LED_STRIP_GPIO_PIN,LED_STRIP_LED_COUNT,LED_MODEL_WS2812,\
                          LED_STRIP_RMT_RES_HZ,LED_STRIP_MEMORY_BLOCK_WORDS,LED_STRIP_USE_DMA);

    ESP_LOGI(TAG, "Start blinking task");
    xTaskCreate(&blinkyTask,"Blinky", STACK_SIZE,(void*)1,5,NULL);
    uint16_t ticks(70);
    size_t slen_stripe = stripe->fill_and_build(LED_STRIP_LED_COUNT,ticks,true);
    cout << "stripe  vector size: " << slen_stripe << "\n";
    ticks = 80;
    int lenLED = stripe->fw_runningLight(LED_STRIP_LED_COUNT,ticks);
    cout << "led bumers: " << lenLED << endl;
    lenLED = stripe->bw_runningLight(LED_STRIP_LED_COUNT,ticks);
    stripe->showClear();
    stripe->show_BackColor(false,ticks);
    stripe->showClear();
    ticks = 80;
    stripe->vanishing_point(LED_STRIP_LED_COUNT,ticks);

    /*using colE = sledColors;
    using coMono = sledColors;
    vector<sledColors> backColor;
    vector<sledColors> monoColor;
    // show lights and fill e vector backColor of rgb elements of sledColors
    for (int i = 0; i < LED_STRIP_LED_COUNT; i++) {
        colE c;
        coMono cM;
        if (i % 3 == 0) {
            ESP_LOGI(TAG, "i= %2d\n",i);
            cout << "i= " << i << endl;
            //ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 10, 30, 5));
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 10, 10, 10));
            cM.b = cM.g = cM.r = 10;
            c.r = 10; c.g = 30; c.b = 5;
        } else if (i % 2 == 0) {
            //ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 0, 7,15));    
            //ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 2, 2, 2));  
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 10, 3, 0));
            cM.b = 14; cM.g = cM.r = 18;
            c.r = 0; c.g = 7; c.b = 15;
        } else {
            //ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, LED_STRIP_LED_COUNT - i, 10, 3, 0)); 
            ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 18, 16, 14)); 
            for(int k = i+1; k < LED_STRIP_LED_COUNT; k+=2) {
                ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 10, 3, 0)); 
            }
            cM.b = 18; cM.g = cM.r = 14;
            c.r = 10; c.g = 3; c.b = 0;
        }
        backColor.emplace_back(c);
        monoColor.emplace_back(cM);
        vTaskDelay(pdMS_TO_TICKS(50));
        ESP_ERROR_CHECK(led_strip_refresh(led_strip));
    }
    
    //ESP_ERROR_CHECK(led_strip_clear(led_strip));

    size_t st = backColor.size();
    sledColors  lastElement = backColor.at(st-1);
    int nz(0);
    cout << "size bk: " << st << " last r " << lastElement.r << " g " << lastElement.g << " b " << lastElement.b << endl;
    // move forward
    for(int16_t it=0;it<LED_STRIP_LED_COUNT-6; it++) {
        //colE c = backColor.at(it);
        colE c = monoColor.at(it);
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it, c.r, c.g, c.b));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, 1+it,  7, 0, 2));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, 2+it, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, 3+it, 15, 0, 0));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, 4+it, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, 5+it, 7, 0, 2));
        ESP_ERROR_CHECK(led_strip_refresh(led_strip));
        nz = it;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    cout << "it: " << nz << " -> last pos: " << (5+nz) << endl;
    uint16_t lastPos = nz + 5;
    // move backwards
    for(int16_t it=lastPos; it >= 4; --it) {
        //colE c = backColor.at(it + 1);
        colE c = monoColor.at(it);
        cout << "it: " << it << " last pos: " << (1+it) << endl;

        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it-4, 8, 0, 2));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it-2, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it-2, 15, 0, 0));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it-1, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it,    8, 0, 2));
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, 1+it, c.r, c.g, c.b));
        ESP_ERROR_CHECK(led_strip_refresh(led_strip));
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    vTaskDelay(pdMS_TO_TICKS(900));
    // overwrite lasT (- first) five positions of chasing lights 
    for(int16_t it = 0; it < 5; ++it) {
        colE c = backColor.at(it);
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it,c.r, c.g, c.b));
    }
    for(int16_t it = 5; it < backColor.size(); ++it) {
        colE c = backColor.at(it);
        ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, it,c.r, c.g, c.b));
    }
    ESP_ERROR_CHECK(led_strip_refresh(led_strip));*/
}

