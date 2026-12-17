#include "bsp_iic.h"

static inline void i2c_delay(soft_i2c_t *i2c)
{
    if (i2c->hal.delay_us) {
        i2c->hal.delay_us(i2c->delay_half_us);
    }
}

static void i2c_scl_high(soft_i2c_t *i2c) { i2c->hal.scl_write(1); }
static void i2c_scl_low (soft_i2c_t *i2c) { i2c->hal.scl_write(0); }
static void i2c_sda_high(soft_i2c_t *i2c) { i2c->hal.sda_write(1); }
static void i2c_sda_low (soft_i2c_t *i2c) { i2c->hal.sda_write(0); }

static void i2c_sda_input(soft_i2c_t *i2c)
{
    if (i2c->hal.sda_set_dir) i2c->hal.sda_set_dir(1);
}
static void i2c_sda_output(soft_i2c_t *i2c)
{
    if (i2c->hal.sda_set_dir) i2c->hal.sda_set_dir(0);
}

/* ---------------- 初始化 ---------------- */

void i2c_init(soft_i2c_t *i2c, const soft_i2c_hal_t *hal, uint32_t speed_hz)
{
    i2c->hal = *hal;

    if (speed_hz == 0) speed_hz = 100000;
    /* 半周期 (us) = 1e6 / (2 * speed) */
    i2c->delay_half_us = 1000000UL / (speed_hz * 2U);
    if (i2c->delay_half_us == 0) i2c->delay_half_us = 1;

    /* 空闲电平：SDA、SCL 均为高 */
    i2c_sda_output(i2c);
    i2c_sda_high(i2c);
    i2c_scl_high(i2c);
    i2c_delay(i2c);
}

/* ---------------- 起始 / 停止 ---------------- */

i2c_status_t i2c_start(soft_i2c_t *i2c)
{
    i2c_sda_output(i2c);
    i2c_sda_high(i2c);
    i2c_delay(i2c);
    i2c_scl_high(i2c);
    i2c_delay(i2c);

    /* SCL 高电平期间，SDA 下降沿 = START */
    if (i2c->hal.sda_read && i2c->hal.sda_read() == 0) {
        /* SDA 被拉低（总线忙），尝试恢复 */
        return I2C_ERR_BUS;
    }
    i2c_sda_low(i2c);
    i2c_delay(i2c);
    i2c_scl_low(i2c);
    i2c_delay(i2c);
    return I2C_OK;
}

void i2c_stop(soft_i2c_t *i2c)
{
    i2c_sda_output(i2c);
    i2c_sda_low(i2c);
    i2c_delay(i2c);
    i2c_scl_high(i2c);
    i2c_delay(i2c);
    /* SCL 高电平期间，SDA 上升沿 = STOP */
    i2c_sda_high(i2c);
    i2c_delay(i2c);
}

/* ---------------- 写一个字节（MSB first）---------------- */

i2c_status_t i2c_write_byte(soft_i2c_t *i2c, uint8_t byte)
{
    i2c_sda_output(i2c);

    for (int i = 7; i >= 0; i--) {
        if (byte & (1 << i)) i2c_sda_high(i2c);
        else                 i2c_sda_low(i2c);
        i2c_delay(i2c);

        i2c_scl_high(i2c);
        i2c_delay(i2c);
        i2c_scl_low(i2c);
        i2c_delay(i2c);
    }

    /* 第 9 个时钟：读取从机 ACK */
//    i2c_sda_input(i2c);
    i2c_sda_high(i2c);           /* 释放 SDA（依赖外部上拉） */
    i2c_delay(i2c);

    i2c_scl_high(i2c);
    i2c_delay(i2c);

     uint8_t ack = i2c->hal.sda_read ? i2c->hal.sda_read() : 0;

    i2c_scl_low(i2c);
    i2c_delay(i2c);
//    i2c_sda_output(i2c);

    return (ack == 0) ? I2C_OK : I2C_ERR_ACK;
}

/* ---------------- 读一个字节（MSB first）---------------- */

uint8_t i2c_read_byte(soft_i2c_t *i2c, bool send_ack)
{
    uint8_t byte = 0;

    i2c_sda_input(i2c);
    i2c_sda_high(i2c);           /* 释放 SDA */

    for (int i = 7; i >= 0; i--) {
        i2c_delay(i2c);
        i2c_scl_high(i2c);
        i2c_delay(i2c);

        byte <<= 1;
        if (i2c->hal.sda_read && i2c->hal.sda_read()) byte |= 0x01;

        i2c_scl_low(i2c);
    }
    i2c_delay(i2c);

    /* 第 9 个时钟：主机发送 ACK/NACK */
    i2c_sda_output(i2c);
    if (send_ack) i2c_sda_low(i2c);   /* ACK  */
    else          i2c_sda_high(i2c);  /* NACK */
    i2c_delay(i2c);

    i2c_scl_high(i2c);
    i2c_delay(i2c);
    i2c_scl_low(i2c);
    i2c_delay(i2c);

    return byte;
}

/* ---------------- 写寄存器（支持连续写）---------------- */

i2c_status_t i2c_write_reg(soft_i2c_t *i2c, uint8_t dev_addr,
                           uint8_t reg, const uint8_t *data, uint16_t len)
{
    if (!data || len == 0) return I2C_ERR_PARAM;

    if (i2c_start(i2c) != I2C_OK) return I2C_ERR_BUS;

    if (i2c_write_byte(i2c, (dev_addr << 1) & 0xFE) != I2C_OK) {
        i2c_stop(i2c);
        return I2C_ERR_ACK;
    }
    if (i2c_write_byte(i2c, reg) != I2C_OK) {
        i2c_stop(i2c);
        return I2C_ERR_ACK;
    }
    for (uint16_t i = 0; i < len; i++) {
        if (i2c_write_byte(i2c, data[i]) != I2C_OK) {
            i2c_stop(i2c);
            return I2C_ERR_ACK;
        }
    }
    i2c_stop(i2c);
    return I2C_OK;
}

/* ---------------- 读寄存器（支持连续读）---------------- */

i2c_status_t i2c_read_reg(soft_i2c_t *i2c, uint8_t dev_addr,
                          uint8_t reg, uint8_t *data, uint16_t len)
{
    if (!data || len == 0) return I2C_ERR_PARAM;

    /* 第一阶段：写寄存器地址 */
    if (i2c_start(i2c) != I2C_OK) return I2C_ERR_BUS;
    if (i2c_write_byte(i2c, (dev_addr << 1) & 0xFE) != I2C_OK) {
        i2c_stop(i2c); return I2C_ERR_ACK;
    }
    if (i2c_write_byte(i2c, reg) != I2C_OK) {
        i2c_stop(i2c); return I2C_ERR_ACK;
    }

    /* 第二阶段：重复起始 + 读 */
    if (i2c_start(i2c) != I2C_OK) return I2C_ERR_BUS;
    if (i2c_write_byte(i2c, (dev_addr << 1) | 0x01) != I2C_OK) {
        i2c_stop(i2c); return I2C_ERR_ACK;
    }

    for (uint16_t i = 0; i < len; i++) {
        bool ack = (i < len - 1);   /* 最后一个字节 NACK */
        data[i] = i2c_read_byte(i2c, ack);
    }
    i2c_stop(i2c);
    return I2C_OK;
}

/* ---------------- 总线恢复（从机把 SDA 拉死时使用）---------------- */

void i2c_bus_recover(soft_i2c_t *i2c)
{
    i2c_sda_input(i2c);
    i2c_sda_high(i2c);
    i2c_scl_high(i2c);
    i2c_delay(i2c);

    /* 若 SDA 长时间为低，打 9 个时钟释放 */
    if (i2c->hal.sda_read && i2c->hal.sda_read() == 0) {
        for (int i = 0; i < 9; i++) {
            i2c_scl_low(i2c);
            i2c_delay(i2c);
            i2c_scl_high(i2c);
            i2c_delay(i2c);
        }
    }
    i2c_stop(i2c);
}



