#ifndef ADS131E08_H
#define ADS131E08_H

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "sdkconfig.h"
#include "esp_log.h"

#define START_CVT   GPIO_NUM_6
#define CS_PIN      GPIO_NUM_7
#define MISO_PIN    GPIO_NUM_8
#define SCLK_PIN    GPIO_NUM_9
#define MOSI_PIN    GPIO_NUM_10
#define DRDY_PIN    GPIO_NUM_12
#define RESET_PIN   GPIO_NUM_16
#define T_SDECODE_US    2

static const char *TAG = "ADS131E08_ADC";

#define ADS131E08_ID_ADDR       0X00
#define ADS131E08_CONFIG1_ADDR  0x01
#define ADS131E08_CONFIG2_ADDR  0X02
#define ADS131E08_CONFIG3_ADDR  0X03
#define ADS131E08_FAULT_ADDR    0X04
#define ADS131E08_CH1SET_ADDR   0X05
#define ADS131E08_CH2SET_ADDR   0X06
#define ADS131E08_CH3SET_ADDR   0X07
#define ADS131E08_CH4SET_ADDR   0X08
#define ADS131E08_CH5SET_ADDR   0X09
#define ADS131E08_CH6SET_ADDR   0X0A    
#define ADS131E08_CH7SET_ADDR   0X0B
#define ADS131E08_CH8SET_ADDR   0X0C

#define ADS131E08_RESET_CMD      0X06
#define ADS131E08_START_CMD      0X08
#define ADS131E08_STOP_CMD       0X0A
#define ADS131E08_RDATAC_CMD     0X10
#define ADS131E08_SDATAC_CMD     0X11
#define ADS131E08_RDATA_CMD      0X12
#define ADS131E08_RREG_CMD       0X20
#define ADS131E08_WREG_CMD       0X40
#define ADS131E08_NUM_CHANNELS   8
#define ADS131E08_DATA_BYTES     (ADS131E08_NUM_CHANNELS * 3 + 3) // 3 status bytes + 8 channels * 3 bytes each
#define ADS131E08_FAULT_STATUSP_ADDR 0X12
#define ADS131E08_FAULT_STATUSN_ADDR 0X13
#define ADS131E08_GPIO_ADDR         0X14

typedef enum {
    ADS131E08_OK = 0,
    ADS131E08_ERROR,    
    ADS131E08_INVALID_PARAM,
    ADS131E08_TIMEOUT,
    ADS131E08_NOT_INITIALIZED,
    ADS131E08_COMM_ERROR,
    ADS131E08_UNKNOWN_ERROR,
    ADS131E08_SPI_ERROR,
    ADS131E08_GPIO_ERROR,
    ADS131E08_CONFIG_ERROR,
    ADS131E08_DATA_ERROR,
    ADS131E08_WRITE_ERROR,
    ADS131E08_READ_ERROR
} ADS131E08_Error_t;
// Function declarations
void ads131e08_init(void);
void ads131e08_reset();
void gpio_init();
void ads131e08_read_frame(int32_t *ch);
void ads131e08s_read_frame(void);
void ads131e08s_read_frame_16bit(void);
void ads131e08_write_register(uint8_t reg, uint8_t value);
void ads131e08_send_command(uint8_t cmd);
//void ads131e08_read_register(uint8_t reg, uint8_t *value);
 esp_err_t ads_read_reg(uint8_t reg, uint8_t *val);
 esp_err_t ads131e08s_read_register(uint8_t reg_addr, uint8_t *data, size_t len);
 void ads131_adcRead(int16_t *frame,size_t frame_len);
#endif // ADS131E08_H