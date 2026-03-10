set(PROJECT_NAME "ADS131E08_ADC")

idf_component_register(SRCS "main.c" "ads131e08.c"
                       PRIV_REQUIRES esp_driver_spi esp_driver_gpio eeprom
                       INCLUDE_DIRS ".")
