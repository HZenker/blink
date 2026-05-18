// stripe.cpp
// LED stripe base class

extern "C" {
#include "esp_log.h"
#include "esp_system.h"
#include "esp_vfs.h"
#include "esp_vfs_fat.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "stripe_struct.hpp"
#include "led_strip_types.h"
#include "led_strip.h"
}

#include "stripe.hpp"
#include <cstring>
#include <fstream>
#include <iostream>
using namespace std;

stripeLED::stripeLED(/* args */) : m_led_strip(nullptr), m_rgbStripe(0), 
                                  m_backColor(0), m_monoColor(0),m_colE{0,0,0}
{
    cout << "stripe_struct constuctor called" << endl;
}

/*virtual*/ stripeLED::~stripeLED()
{
    cout << "stripe_struct destructor called" << endl;
}

stripeLED::stripeLED(stripeLED& other) //: m_rgbStripe(other.m_rgbStripe->clone())
{   
    m_led_strip = other.m_led_strip;
}

led_strip_handle_t stripeLED::configure_led(const int ngpio,
                const uint32_t uMaxLed,\
                const led_model_t nLedModel,\
                const uint32_t reso_hz, \
                const size_t memBlockW, \
                const uint32_t stripUseDMA) noexcept
{
    // LED strip general initialization, according to your led board design
    led_strip_config_t strip_config = {
        .strip_gpio_num = ngpio,            // LED_STRIP_GPIO_PIN, // The GPIO that connected to the LED strip's data line
        .max_leds = uMaxLed,                // LED_STRIP_LED_COUNT,      // The number of LEDs in the strip,
        .led_model = nLedModel,             // LED_MODEL_WS2812,        // LED strip model
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB, // The color order of the strip: GRB
        .flags = {
            .invert_out = false, // don't invert the output signal
        }
    };

    // LED strip backend configuration: RMT
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,        // different clock source can lead to different power consumption
        .resolution_hz = reso_hz,               // LED_STRIP_RMT_RES_HZ, // RMT counter clock frequency
        .mem_block_symbols = memBlockW,         // LED_STRIP_MEMORY_BLOCK_WORDS, // the memory block size used by the RMT channel
        .flags = {
            .with_dma = stripUseDMA,            // LED_STRIP_USE_DMA,     // Using DMA can improve performance when driving more LEDs
        }
    };

    // LED Strip object handle
    led_strip_handle_t led_strip;
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    m_led_strip = led_strip;
    //clearerr(TAG, "Created LED strip object with RMT backend");
    return led_strip;
}

/**
 * @brief fill_and_build a LED strip with mono or colored pixels 
 * 
 * @param uElements - number of elements inside stripe 298 ca 5 meters
 * @param ticks - delay between visual operations
 * @param bmono - sho mono or color
 * @return size_t of the filled mono-stripe
 */
size_t stripeLED::fill_and_build(const uint16_t uElements, uint16_t ticks,bool bmono = true) noexcept
{
    if(m_led_strip == nullptr) 
        return m_monoColor.size();
    else {
        using colE = sledColors;
        using coMono = sledColors;
        for (int i = 0; i < uElements; i++) {
            colE c;
            coMono cM;
            if (i % 3 == 0) {
                //cout << "i= " << i << endl;
                cM.b = cM.g = cM.r = 10;
                c.r = 10; c.g = 30; c.b = 5;
            } else if (i % 2 == 0) {
                cM.b = 14; cM.g = cM.r = 18;
                c.r = 0; c.g = 7; c.b = 15;
            } else {
                cM.b = 18; cM.g = cM.r = 14;
                c.r = 10; c.g = 3; c.b = 0;
            }
            m_backColor.emplace_back(c);     // save color
            m_monoColor.emplace_back(cM);    // save mono
            if(bmono) {
                ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, i, cM.r, cM.g, cM.b));
            } else {
                ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, i, c.r, c.g, c.b));
            }
            vTaskDelay(pdMS_TO_TICKS(ticks));
            ESP_ERROR_CHECK(led_strip_refresh(m_led_strip));
        }
    }
    return m_monoColor.size();
}

int stripeLED::fw_runningLight(const uint16_t uElements,uint16_t ticks) noexcept
{
    using colE = sledColors;
    int nz(0);
    for(int16_t it=0;it<uElements-6; it++) {
        //colE c = backColor.at(it);
        colE c = m_monoColor.at(it);
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, it, c.r, c.g, c.b));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, 1+it,  7, 0, 2));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, 2+it, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, 3+it, 15, 0, 0));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, 4+it, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, 5+it, 7, 0, 2));
        ESP_ERROR_CHECK(led_strip_refresh(m_led_strip));
        nz = it;
        vTaskDelay(pdMS_TO_TICKS(ticks));
    }
    cout << "it: " << nz << " -> last pos: " << (5+nz) << endl;
    return nz;
}

int stripeLED::bw_runningLight(const uint16_t uElements,uint16_t ticks) noexcept
{
    using colE = sledColors;
    uint16_t lastPos = uElements - 2;
    int nz{0};
    // move backwards
    for(int16_t it=lastPos; it >= 4; --it) {
        //colE c = backColor.at(it + 1);
        colE c = m_monoColor.at(it);
        cout << "it: " << it << " last pos: " << (1+it) << endl;

        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, it-4, 7, 0, 2));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, it-2, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, it-2, 15, 0, 0));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, it-1, 10, 0, 1));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, it,    7, 0, 2));
        ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, 1+it, c.r, c.g, c.b));
        ESP_ERROR_CHECK(led_strip_refresh(m_led_strip));
        vTaskDelay(pdMS_TO_TICKS(ticks));
        nz = it;
    }
    return nz;
}

void stripeLED::show_BackColor(bool bmono,uint16_t ticks) noexcept 
{
    if(m_led_strip == nullptr) return;
    if(bmono) {
        for (size_t si = 0; si < m_backColor.size(); si++) {
            sledColors c = m_backColor.at(si);
            ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, si, c.r, c.g, c.b));
        }
    } else {
        for (size_t si = 0; si < m_monoColor.size(); si++) {
            sledColors c = m_monoColor.at(si);
            ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, si, c.r, c.g, c.b));
        }
    }
    vTaskDelay(pdMS_TO_TICKS(ticks));
    ESP_ERROR_CHECK(led_strip_refresh(m_led_strip));
}


void stripeLED::showClear() noexcept
{
    if(m_led_strip != nullptr) {
        ESP_ERROR_CHECK(led_strip_clear(m_led_strip));
        ESP_ERROR_CHECK(led_strip_refresh(m_led_strip));
    }
}

void stripeLED::vanishing_point(const uint16_t uElements,uint16_t ticks) noexcept
{
    if(m_led_strip != nullptr) {
        for (int i = 1; i < uElements-1; ++i) {
            ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, i-1, 0, 0, 0));
            ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, i, 15, 0, 1));
            ESP_ERROR_CHECK(led_strip_set_pixel(m_led_strip, i+1, 0, 0, 0));
            ESP_ERROR_CHECK(led_strip_refresh(m_led_strip));
            vTaskDelay(pdMS_TO_TICKS(ticks));
        }
    }
}