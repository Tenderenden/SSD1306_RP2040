#include "ssd1306.h"
#include <stdlib.h>
#include <string.h>
#include "fonts.h"

/**
 * @brief Array with configuration values
 * 
 */
static uint8_t ssd1306_cfg_cmds[] = {
    SSD1306_STREAM_CMD,
    SSD1306_SET_DISPLAY_OFF_CMD,
    SSD1306_SET_DISPLAY_CLK_DIVIDE_FREQ_CMD, SSD1306_CLK_FREQ_VAL,
    SSD1306_SET_MULTIPLEX_RATIO_CMD, SSD1306_MUX_RATIO_32,
    SSD1306_SET_DISPLAY_OFFSET_CMD, SSD1306_DISP_OFFSET_VAL,
    SSD1306_SET_DISPLAY_START_LINE_CMD,
    SSD1306_SET_SEGMENT_REMAP_NORMAL_CMD,
    SSD1306_SET_COM_SCAN_DIR_NORMAL_CMD,
    SSD1306_SET_COM_HW_CONFIG_CMD, SSD1306_HW_CONFIG_VAL,
    SSD1306_SET_CONTRAST_CMD, SSD1306_CONTRAST_VAL,
    SSD1306_DISPLAY_ON_RAM_CMD,
    SSD1306_SET_NORMAL_DISPLAY_CMD,
    SSD1306_CHARGE_PUMP_SETTING_CMD, SSD1306_CHARGE_PUMP_VAL,
    SSD1306_SET_DISPLAY_ON_CMD,
    SSD1306_DISPLAY_ON_RAM_CMD
};

static ssd1306_status_t ssd1306_set_mem_addr_mode(ssd1306_config_t* cfg, ssd1306_addr_mode_t mode, uint8_t col_start, uint8_t col_stop, uint8_t page_start, uint8_t page_stop);

 
/**
 * @brief Initialize SSD1306 driver
 * Set configuration structure cfg with address of screen, setup pointer to data buffer and pass i2c tx handler.
 * Then send `ssd1306_cfg_cmds` configuration array, set memory addressing mode to horizontal and clear screen.
 * 
 * @param cfg Configuration structure to selected screen
 * @param tx_handler Function pointer for i2c data transmission
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_init(ssd1306_config_t* cfg, i2c_tx_t tx_handler) 
{
    ssd1306_status_t ret_val = SSD1306_NOT_INITIALIZED_ERR;

    cfg->address = SSD1306_ADDR;
    cfg->screen_data_buffer = &cfg->tx_buffer[1U];
    cfg->i2c_tx_handler = tx_handler;

    ret_val = cfg->i2c_tx_handler(cfg->address, ssd1306_cfg_cmds, sizeof(ssd1306_cfg_cmds)/sizeof(ssd1306_cfg_cmds[0]));
    if(ret_val != sizeof(ssd1306_cfg_cmds)/sizeof(ssd1306_cfg_cmds[0])) {
        return SSD1306_I2C_INIT_ERR;
    }

    //Set horizontal mode for full screen
    ret_val = ssd1306_set_mem_addr_mode(cfg, ADDR_MODE_HORIZONTAL, 0, (SSD1306_NUM_OF_COLUMNS-1U), 0, (SSD1306_NUM_OF_PAGES-1U));
    if (ret_val != SSD1306_NO_ERR) {
        return ret_val;
    }
    ssd1306_clear_buff(cfg);
    ret_val = ssd1306_update(cfg);
    return ret_val;
}

/**
 * @brief Update screen
 * Update screen by starting I2C transmission with buffer passed in cfg structure.
 * 
 * @param cfg Structure with buffer used for update
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_update(ssd1306_config_t* cfg)
{
    ssd1306_status_t ret_val = SSD1306_NOT_INITIALIZED_ERR;
    cfg->tx_buffer[0] = SSD1306_STREAM_DATA;
    ret_val = cfg->i2c_tx_handler(cfg->address, cfg->tx_buffer, SSD1306_TX_BUF_SIZE);
    return ret_val;
}

/**
 * @brief Fill buffer with value
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param val Value to fill with
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_fill_buff(ssd1306_config_t* cfg, uint8_t val)
{
    memset(cfg->screen_data_buffer, val, SSD1306_DATA_BUF_SIZE);
    return SSD1306_NO_ERR;
}

/**
 * @brief Change address mode of the screen
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param mode Chosen enum with either horizontal, vertical or page mode
 * @param col_start Column start
 * @param col_stop End column
 * @param page_start Page start
 * @param page_stop End page
 * @return ssd1306_status_t 
 */
static ssd1306_status_t ssd1306_set_mem_addr_mode(ssd1306_config_t* cfg, ssd1306_addr_mode_t mode, uint8_t col_start, uint8_t col_stop, uint8_t page_start, uint8_t page_stop)
{
    ssd1306_status_t ret_val = SSD1306_NOT_INITIALIZED_ERR;
    uint8_t cmds[] = {
        SSD1306_STREAM_CMD,
        SSD1306_ADDRSET_MEMORY_ADDRESSING_MODE_CMD, 
        mode, 
        SSD1306_SET_COLUMN_ADDRESS_CMD,
        col_start,
        col_stop,
        SSD1306_SET_PAGE_ADDRESS_CMD,
        page_start,
        page_stop
    };

    ret_val = cfg->i2c_tx_handler(cfg->address, cmds, sizeof(cmds)/sizeof(cmds[0]));
    if (SSD1306_NO_ERR != ret_val){
        return ret_val;
    }
    return SSD1306_NO_ERR;
}

/**
 * @brief Set pixel in buffer
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param x Selected pixel x coordinate
 * @param y Selected pixel y coordinate
 * @param pixel_state On/off value for pixel. 0 -off, 0> -on
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_set_pixel(ssd1306_config_t* cfg, uint8_t x, uint8_t y, uint8_t pixel_state)
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) return SSD1306_INV_PARAM_ERR;

    uint8_t page = y / 8;
    uint8_t bit = y % 8;
    
    uint16_t index =(page * SSD1306_WIDTH) + x;

    if (pixel_state > 0) {
        cfg->screen_data_buffer[index] |= (1 << bit);
    } else {
        cfg->screen_data_buffer[index] &= ~(1 << bit);
    }
    return SSD1306_NO_ERR;
}

/**
 * @brief Get selected pixel state from buffer
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param x Selected pixel x coordinate
 * @param y Selected pixel y coordinate
 * @param pixel_state Return pointer for pixel state
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_get_pixel(ssd1306_config_t* cfg, uint8_t x, uint8_t y, uint8_t* pixel_state)
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) return SSD1306_INV_PARAM_ERR;
    uint8_t page = y / 8;
    uint16_t index = (page * SSD1306_WIDTH) + x;
    *pixel_state = (bool)((cfg->screen_data_buffer[index]) & (1 << (y % 8)));
    return SSD1306_NO_ERR;
}

/**
 * @brief Draw line to buffer
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param x0 Start x coordinate
 * @param y0 Start y coordinate
 * @param x1 End x coordinate
 * @param y1 End y coordinate
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_line(ssd1306_config_t* cfg, uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
    /* source: https://zingl.github.io/bresenham.html */
    int dx, sx, dy, sy, err, e2;

    dx = abs((int)x1-(int)x0);
    sx = (x0<x1) ? 1: -1;
    dy = -abs((int)y1-(int)y0);
    sy = (y0<y1) ? 1: -1;
    err = dx + dy;

    while (true) {
        ssd1306_set_pixel(cfg, x0, y0, true);
        if(x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; } /* e_xy+e_x > 0 */
        if (e2 <= dx) { err += dx; y0 += sy; } /* e_xy+e_y < 0 */
    }
    return SSD1306_NO_ERR;
}

/**
 * @brief Draw horizontal line to buffer
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param x Start x coordinate
 * @param y Start y coordinate
 * @param length Length of the line
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_h_line(ssd1306_config_t* cfg, uint8_t x, uint8_t y, uint8_t length)
{
    if((SSD1306_WIDTH < (x+length)) || (SSD1306_HEIGHT < y)) return SSD1306_INV_PARAM_ERR;
    for(uint16_t i=x; i<(x+length); i++)
    {
        ssd1306_set_pixel(cfg, i, y, true);
    }
    return SSD1306_NO_ERR;
}

/**
 * @brief Draw vertical line to buffer
 * 
 * @param cfg Pointer to structure with destination buffer
 * @param x Start x coordinate
 * @param y Start y coordinate
 * @param length Length of the line
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_v_line(ssd1306_config_t* cfg, uint8_t x, uint8_t y, uint8_t length)
{
    if((SSD1306_HEIGHT < (y+length)) || (SSD1306_WIDTH < x)) return SSD1306_INV_PARAM_ERR;
    for(uint16_t i=y; i<(y+length); i++)
    {
        ssd1306_set_pixel(cfg, x, i, true);
    }
    return SSD1306_NO_ERR;
}

/**
 * @brief Clear screen buffer
 * 
 * @param cfg Pointer to structure with destination buffer
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_clear_buff(ssd1306_config_t* cfg)
{
    ssd1306_fill_buff(cfg, 0x00);
    return  SSD1306_NO_ERR;
}

/**
 * @brief Write char to buffer
 * 
 * @param cfg Pointer to driver config with buffer
 * @param x Topleft coordinate of character start
 * @param y Topleft coordinate of character start
 * @param input Character to put in buffer
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_write_char(ssd1306_config_t* cfg, uint8_t x, uint8_t y, unsigned char input)
{
    if(((x + FONT_WIDTH) > SSD1306_WIDTH)||((y + FONT_HEIGTH) > SSD1306_HEIGHT)){
        return SSD1306_INV_PARAM_ERR;
    }
    int index = (int)input - (int)' ';
    unsigned char character_line;
    for(uint8_t i=0; i<FONT_WIDTH; i++){
        character_line = ssd1306xled_font6x8[(index * FONT_WIDTH) + i];
        for(uint8_t j=0; j<FONT_HEIGTH; j++){
            if(character_line & (1<<j)){
                ssd1306_set_pixel(cfg, x+i, y+j, true);
            }
            else {
                ssd1306_set_pixel(cfg, x+i, y+j, false);
            }
        }
    }
    return SSD1306_NO_ERR;
}

/**
 * @brief Write string to buffer
 * 
 * @param cfg Pointer to driver config with buffer
 * @param x Topleft coordinate of text start
 * @param y Topleft coordinate of text start
 * @param text String of text
 * @return ssd1306_status_t 
 */
ssd1306_status_t ssd1306_write_string(ssd1306_config_t* cfg, uint8_t x, uint8_t y, unsigned char* text)
{
    uint32_t iter=0;
    while(text[iter]!='\0'){
        ssd1306_write_char(cfg, x + (FONT_WIDTH * iter), y, text[iter]);
        iter++;
    }
    return SSD1306_NO_ERR;
}