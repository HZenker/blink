idf_component_register(SRCS "stripe.cpp" 
                            "led_stripe_2812.cpp"
                        PRIV_REQUIRES 
                        vfs 
                        fatfs 
                        pthread 
                        esp_driver_gpio 
                        esp_timer
                        INCLUDE_DIRS "." "include")
