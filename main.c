/* SPI Master Half Duplex EEPROM example.

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "sdkconfig.h"
#include "esp_log.h"
#include "ads131e08.h"

  int32_t ch[ADS131E08_NUM_CHANNELS] = {0};
    uint8_t regval;
    uint8_t cfg1;
    uint8_t cfg2;
    uint8_t cfg3;
    uint8_t cfg4;
    uint8_t cfg5;
    uint8_t cfg6;
void app_main(void)
{
    int16_t frame[ADS131E08_NUM_CHANNELS] = {0};
    ads131e08_init();
vTaskDelay(pdMS_TO_TICKS(5));

ads131e08_send_command(ADS131E08_SDATAC_CMD);
vTaskDelay(pdMS_TO_TICKS(2));

ads131e08_write_register(ADS131E08_CONFIG1_ADDR, 0x91); // <-- YOUR correct value
vTaskDelay(pdMS_TO_TICKS(2));
ads_read_reg(ADS131E08_CONFIG1_ADDR, &cfg1);
vTaskDelay(pdMS_TO_TICKS(2));

ads131e08_write_register(ADS131E08_CONFIG3_ADDR, 0xC0C); // <-- YOUR correct value
vTaskDelay(pdMS_TO_TICKS(2));
ads_read_reg(ADS131E08_CONFIG3_ADDR, &cfg3);
vTaskDelay(pdMS_TO_TICKS(2));
gpio_set_level(START_CVT, 1);
vTaskDelay(pdMS_TO_TICKS(2));

ads131e08_send_command(ADS131E08_RDATAC_CMD);
vTaskDelay(pdMS_TO_TICKS(2));

while (1) {
    ads131e08s_read_frame_16bit();
    vTaskDelay(pdMS_TO_TICKS(1000));
}

}