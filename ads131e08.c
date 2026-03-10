#include "ads131e08.h"

spi_device_handle_t spi_handle = NULL;

void gpio_init()
{
    gpio_reset_pin(RESET_PIN);
    gpio_set_direction(RESET_PIN, GPIO_MODE_OUTPUT);
    gpio_reset_pin(START_CVT);
    gpio_set_direction(START_CVT, GPIO_MODE_OUTPUT);
    gpio_reset_pin(DRDY_PIN);
    gpio_set_direction(DRDY_PIN, GPIO_MODE_INPUT);
   // gpio_set_intr_type(ADS131E08_DRDY, GPIO_INTR_NEGEDGE);

    //gpio_set_level(PIN_NUM_CS, 1);
   
   

}
void ads131e08_reset()
{
//     gpio_set_level(RESET_PIN, 0);
//    // vTaskDelay(pdMS_TO_TICKS(10));
//      esp_rom_delay_us(10); // ADS131E08 reset pulse width minimum 2ms
//     gpio_set_level(RESET_PIN, 1);
//     vTaskDelay(pdMS_TO_TICKS(1));
gpio_set_level(RESET_PIN, 0);
vTaskDelay(pdMS_TO_TICKS(3));
gpio_set_level(RESET_PIN, 1);
vTaskDelay(pdMS_TO_TICKS(3));
}
void ads131e08_init()
{
  
 vTaskDelay(pdMS_TO_TICKS(3));
  gpio_init();
  //ads131e08_reset();

    esp_err_t ret;
 ESP_LOGI(TAG, "Initializing bus SPI%d...",SPI2_HOST  + 1);
    spi_bus_config_t buscfg = {
        .miso_io_num = MISO_PIN,
        .mosi_io_num = MOSI_PIN,
        .sclk_io_num = SCLK_PIN,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 64, // command + frame
    };
    //Initialize the SPI bus
    ret = spi_bus_initialize(SPI2_HOST, &buscfg, 0);
    ESP_ERROR_CHECK(ret);
    ESP_LOGI(TAG, "SPI bus initialized.");
    spi_device_interface_config_t devcfg = {
        .spics_io_num = CS_PIN,
        .clock_speed_hz = 2000000,           // Clock out at 2 MHz
        .mode = 1,                            // SPI mode 1
        .queue_size = 1,
       // .flags = 0,
    };
    ret = spi_bus_add_device(SPI2_HOST, &devcfg, &spi_handle);
    ESP_ERROR_CHECK(ret);
    ESP_LOGI(TAG, "ADS131E08 device added to SPI bus.");
    ads131e08_reset();
    esp_rom_delay_us(3);
     gpio_set_level(START_CVT, 0);
    // esp_rom_delay_us(2);
//     ads131e08_send_command(0x11); // stop continuous mode
//     ESP_LOGI(TAG, "ADS131E08 SDATAC COMMAND SEND.");
// //     vTaskDelay(pdMS_TO_TICKS(10));
     vTaskDelay(pdMS_TO_TICKS(T_SDECODE_US));
   
}

void ads131e08s_read_frame(void)
{
    gpio_set_level(START_CVT, 1);
    esp_rom_delay_us(2);
    // Wait until DRDY goes low (new data ready)
    // while (gpio_get_level(DRDY_PIN) != 0) {
    //     ; // spin until data ready
    // }

    uint8_t txbuf[27] = {0};   // dummy bytes to generate clock
    uint8_t rxbuf[27] = {0};

    spi_transaction_t t = {
        .length = 16*8, // bits
        .tx_buffer = txbuf,
        .rx_buffer = rxbuf,
    };
    ESP_ERROR_CHECK(spi_device_transmit(spi_handle, &t));

    // Parse status + channel data
    uint32_t status = (rxbuf[0] << 16) | (rxbuf[1] << 8) | rxbuf[2];
    ESP_LOGI(TAG, "Status: 0x%06X", status);

    for (int ch = 0; ch < 8; ch++) {
        int idx = 3 + ch * 2;
        int16_t sample = (rxbuf[idx] << 8) | rxbuf[idx + 1];
        if (sample & 0x8000) sample |= 0xFF0000; // sign extend
        ESP_LOGI(TAG, "CH%d: 0x%x", ch+1, sample);
    }
}

/*void ads131e08s_read_frame_16bit(void)
{
    uint8_t txbuf[19] = {0};
    uint8_t rxbuf[19] = {0};
    int16_t ch[ADS131E08_NUM_CHANNELS] = {0};
    uint32_t voltage = 0;
    gpio_set_level(START_CVT, 1);
    esp_rom_delay_us(22);
    int timeout = 100000;
    while (gpio_get_level(DRDY_PIN) == 1 ) {
     //   esp_rom_delay_us(1);
    }

    // if (timeout <= 0) {
    //     ESP_LOGE(TAG, "DRDY timeout");
    //     return;
    // }

    spi_transaction_t t = {
        .length = 19 * 8,
        .tx_buffer = txbuf,
        .rx_buffer = rxbuf,
    };

    ESP_ERROR_CHECK(spi_device_transmit(spi_handle, &t));

    for (int i = 0; i < 18; i++) {
            // Data starts at index 3. Each channel is 2 bytes.
            int idx = 3 + (i * 2);

            // Combine two bytes into a signed 16-bit integer
           // int16_t raw_val = ((rxbuf[idx] << 8) | rxbuf[idx + 1]);

            // Store in your global 32-bit array
            //ch[i] = raw_val;
            // ch[0] = ((rxbuf[4] << 8) | rxbuf[5]);
            // ch[1] = ((rxbuf[6] << 8) | rxbuf[7]);
            // ch[2] = ((rxbuf[8] << 8) | rxbuf[9]);
            // ch[3] = ((rxbuf[10] << 8) | rxbuf[11]);
        // ESP_LOGI(TAG, "CH%d: %u, CH%d: %u, CH%d: %u, CH%d: %u", 1, ch[0], 2, ch[1], 3, ch[2], 4, ch[3]);
        // voltage = ((ch[0] * 2500) / 32768) /1000; // Example conversion to mV
        // ESP_LOGI(TAG, " Voltage: %lu V", voltage);
        ESP_LOGI(TAG, "CH%d: %u", i+1, rxbuf[i]);

    }
    
}*/

void ads131_adcRead(int16_t *frame,size_t frame_len)
{
    uint8_t txBuf[1 + frame_len]; // 1 byte opcode + frame_len dummy bytes
    uint8_t rxBuf[1 + frame_len];
    gpio_set_level(START_CVT,1);
    // Wait for DRDY low (new data ready)
    while (gpio_get_level(DRDY_PIN) == 1) {
        ;//esp_rom_delay_us(1); // wait until DRDY goes low
    }
    gpio_set_level(START_CVT,0); // Z_2, Y_2 , X_2, Hall Effect_2, Z_1, Y_1, X_1, Hall Effect_1    
    gpio_set_level(CS_PIN,0);
    txBuf[0] = ADS131E08_RDATA_CMD;
    memset(&txBuf[1], 0x00, frame_len); // send NOPs to clock out data
    spi_transaction_t t = {
        .length = 8+(frame_len * 8),
        .tx_buffer = txBuf,
        .rx_buffer = rxBuf,
    };
    esp_err_t ret = spi_device_transmit(spi_handle, &t);
    if(ret == ESP_OK) {
        ESP_LOGD(TAG,"ads131_single_read spi_device_transmit, ret: %d ",ret);
    }
    else {
        ESP_LOGE(TAG, "ads131_single_read spi_device_transmit failed: %d", ret);
    }
    //esp_rom_delay_us(1);
    gpio_set_level(CS_PIN,1); // rxBuf[0]==dummy,rxBuf[1]==Status MSB, rxBuf[2]==Status MSB, rxBuf[3] == Status LSB
    //gpio_set_level(ADC7606C_CONVST,1);
    //if(frame_len >= 5)
    frame[0] = (int16_t)rxBuf[4] << 8 | (int16_t)rxBuf[5];
    //if(frame_len >= 7)
    frame[1] = (int16_t)rxBuf[6] << 8 | (int16_t)rxBuf[7];
    //if(frame_len >= 9)
    frame[2] = (int16_t)rxBuf[8] << 8 | (int16_t)rxBuf[9];
    //if(frame_len >= 11)
    frame[3] = (int16_t)rxBuf[10] << 8 | (int16_t)rxBuf[11];
    // if(frame_len >= 13)
    //     frame[4] = (int16_t)rxBuf[12] << 8 | (int16_t)rxBuf[13];
    // if(frame_len >= 13)
    //     frame[5] = (int16_t)rxBuf[12] << 8 | (int16_t)rxBuf[13];
    // if(frame_len >= 15)
    //     frame[6] = (int16_t)rxBuf[14] << 8 | (int16_t)rxBuf[15];
    // if(frame_len >= 17)
    //     frame[7] = (int16_t)rxBuf[16] << 8 | (int16_t)rxBuf[17];  
}

void ads131e08_read_frame(int32_t  *ch)
{
    uint8_t rx[ADS131E08_DATA_BYTES] = {0};
    uint8_t tx[ADS131E08_DATA_BYTES] = {0};

    // Start conversions first
    gpio_set_level(START_CVT, 1);
    esp_rom_delay_us(2);

    // Wait for DRDY low with timeout
    // int timeout = 10000; // some loop count
    // while (gpio_get_level(DRDY_PIN) == 1) {
    //     if (--timeout == 0) {
    //         ESP_LOGE(TAG, "DRDY timeout - not going low");
    //         return;
    //     }
    // }

    tx[0] = ADS131E08_RDATA_CMD;

    spi_transaction_t t = {0};
    t.length = ADS131E08_DATA_BYTES * 8;
    t.tx_buffer = tx;
    t.rx_buffer = rx;

    ESP_LOGI(TAG, "Before transmit");
    ESP_ERROR_CHECK(spi_device_transmit(spi_handle, &t));
    ESP_LOGI(TAG, "After transmit");

   // gpio_set_level(START_CVT, 0);

    // parse data...
}
void ads131e08_write_register(uint8_t reg, uint8_t value)
{
   // printf("Writing 0x%02X to register 0x%02X\n", value, reg);
    uint8_t tx[4] = {0x40 | (reg & 0x1F), 0x00, value,0}; // WREG command, write 1 register, value
    printf("Writing 0x%02X to register 0x%02X\n", value, reg);
    spi_transaction_t t = {
        .length = 4 * 8,
        .tx_buffer = tx,
    };
    esp_err_t ret = spi_device_transmit(spi_handle, &t);
    esp_rom_delay_us(T_SDECODE_US);     //2us delay for SDECODE
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "WREG failed for reg 0x%02X: %d", reg, ret);
    }
    else {
        ESP_LOGI(TAG, "WREG succeeded for reg 0x%02X", reg);
    }
}

void ads131e08_send_command(uint8_t cmd)
{
    uint8_t tx = cmd;
    printf("Command to send: 0x%02X\n", tx);
    spi_transaction_t t = {
        .length = 16,
        .tx_buffer = &tx,
    };
    spi_device_transmit(spi_handle, &t);
}

esp_err_t ads131e08s_read_register(uint8_t reg_addr, uint8_t *data, size_t len) {
    if (len == 0 || len > 32) return ESP_ERR_INVALID_ARG;

    // Prepare tx: cmd (RREG), count, then len dummy bytes to clock out data
    size_t total = 2 + len;
    uint8_t *tx_buf = malloc(total);
    uint8_t *rx_buf = malloc(total);
    if (!tx_buf || !rx_buf) {
        free(tx_buf); free(rx_buf);
        return ESP_ERR_NO_MEM;
    }
    memset(tx_buf, 0x00, total);
    memset(rx_buf, 0xFF, total);

    tx_buf[0] = 0x20 | (reg_addr & 0x1F);    // RREG
    tx_buf[1] = (uint8_t)(len - 1);          // count = N-1
    // tx_buf[2..] are 0x00 to clock readback

    spi_transaction_t t = {
        .length = total * 8,   // total bytes in bits
        .tx_buffer = tx_buf,
        .rx_buffer = rx_buf,
    };

    esp_err_t ret = spi_device_transmit(spi_handle, &t);
    if (ret == ESP_OK) {
        memcpy(data, rx_buf + 2, len);
    } else {
        ESP_LOGE(TAG, "RREG SPI error %d", ret);
    }

    free(tx_buf);
    free(rx_buf);
    return ret;
}


esp_err_t ads_read_reg(uint8_t reg, uint8_t *val) {
    // Correct 3-byte sequence for RREG
    // Byte 0: 0x20 | reg
    // Byte 1: 0x00 (read 1 register)
    // Byte 2: 0x00 (dummy to receive data)
    uint8_t tx[2] = { (0x20 | (reg & 0x1F)), 0x00 };
    uint8_t rx[2] = { 0,0 };
    uint8_t rtx[1] = {0};
    gpio_set_level(CS_PIN, 0);
    spi_transaction_t t = {
        .length = 16,
        .tx_buffer = tx,
        .rx_buffer = rx,
    };

    esp_err_t ret = spi_device_transmit(spi_handle, &t);
    spi_transaction_t ts = {
        .length = 16,
       // .rxlength = 8,
        .tx_buffer = rtx,
        .rx_buffer = rx,
    };
    ret = spi_device_transmit(spi_handle, &ts);
    if(ret!=ESP_OK){
        ESP_LOGI(TAG, "SPI receive error ERROR");
        return ret;
    }
    gpio_set_level(CS_PIN, 1);
    *val = rx[0]; // Data comes back during the 3rd byte
    ESP_LOGI(TAG, "RREG reg");
    for(int i=0;i<1;i++){
        ESP_LOGI(TAG, "0x%02X ",rx[i]);
    }
    esp_rom_delay_us(T_SDECODE_US);     //2us delay for SDECODE
    return ret;
}
void ads131e08s_read_frame_16bit(void)
{
    uint8_t txbuf[18] = {0};
    uint8_t rxbuf[18] = {0};

    gpio_set_level(START_CVT, 1);

    // Wait for DRDY LOW (with timeout)
    int timeout = 100000;
    while (gpio_get_level(DRDY_PIN) == 1 && timeout--) {
        esp_rom_delay_us(1);
    }

    if (timeout <= 0) {
        ESP_LOGE(TAG, "DRDY timeout");
        return;
    }

    spi_transaction_t t = {
        .length = 18 * 8,   // 144 bits
        .tx_buffer = txbuf,
        .rx_buffer = rxbuf,
    };

    ESP_ERROR_CHECK(spi_device_transmit(spi_handle, &t));

    uint16_t status = (rxbuf[0] << 8) | rxbuf[1];
    ESP_LOGI(TAG, "STATUS: 0x%04X", status);

    for (int ch = 0; ch < 8; ch++) {
        int idx = 2 + ch * 2;
        int16_t sample = (rxbuf[idx] << 8) | rxbuf[idx + 1];
        ESP_LOGI(TAG, "CH%d: %d", ch + 1, sample);
    }
}
