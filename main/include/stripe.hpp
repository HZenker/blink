#ifndef STRIPE_HPP_
#define STRIPE_HPP_

extern "C" {
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "led_strip_types.h"
#include "led_strip.h"
#include "stripe_struct.hpp"
}

#include <sys/time.h> 
#include <iostream>
#include <fstream>
#include <thread>
#include <mutex>
#include <algorithm>
#include <chrono>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

class stripeLED
{
public:
    stripeLED(/* args */);
    /*virtual*/~stripeLED();

    stripeLED(stripeLED& other);
    /*{
        m_rgbStripe = cpy.m_rgbStripe;
    }*/

    // copy-and-swap idiom
    stripeLED& operator=(stripeLED cpy)
    {
        cout << "copy assignment operator of stripeLED" << endl;
        std::swap (m_led_strip, cpy.m_led_strip);
        std::swap (m_rgbStripe, cpy.m_rgbStripe);
        std::swap (m_monoColor, cpy.m_monoColor);
        return *this;
    }  

    led_strip_handle_t configure_led(const int ngpio,const uint32_t uMaxLed,\
        const led_model_t nLedModel,const uint32_t reso_hz,const size_t memBlockW, const uint32_t stripUseDMA) noexcept ;
    
    size_t fill_and_build(const uint16_t uElements,uint16_t ticks,bool bmono ) noexcept;

    int fw_runningLight(const uint16_t uElements,uint16_t ticks) noexcept;

    int bw_runningLight(const uint16_t uElements,uint16_t ticks) noexcept;

    void show_BackColor(bool bmono,uint16_t ticks) noexcept;

    void showClear() noexcept;

    void vanishing_point(const uint16_t uElements,uint16_t ticks) noexcept;

private:
    led_strip_handle_t        m_led_strip;
    std::vector<sledColors>   m_rgbStripe;
    vector<sledColors>        m_backColor;
    vector<sledColors>        m_monoColor;
    //unique_ptr<vector< sledColors >> m_rgbStripe;
    sledColors                m_colE;
};

#ifdef __cplusplus
}
#endif

#endif  /* STRIPE_HPP_ */