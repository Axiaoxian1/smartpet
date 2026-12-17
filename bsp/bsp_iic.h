#ifndef __bsp_iic_H
#define __bsp_iic_H




#include <stdint.h>
#include <stdbool.h>

/* 返回状态码 */
typedef enum {
    I2C_OK      = 0,
    I2C_ERR_ACK = 1,   /* 从机无应答 */
    I2C_ERR_BUS = 2,   /* 总线错误 */
    I2C_ERR_PARAM = 3,
} i2c_status_t;

/* 硬件抽象：用户需实现的底层操作 */
typedef struct {
    void (*sda_write)(uint8_t level);       /* 写 SDA 电平 0/1 */
    uint8_t (*sda_read)(void);              /* 读 SDA 电平 */
    void (*scl_write)(uint8_t level);       /* 写 SCL 电平 0/1 */
    void (*delay_us)(uint32_t us);          /* 微秒延时（决定速率） */
    void (*sda_set_dir)(uint8_t is_input);  /* 切换 SDA 方向：1=输入, 0=输出（可选，如 51 需要） */
} soft_i2c_hal_t;

/* IIC 总线对象 */
typedef struct {
    soft_i2c_hal_t hal;
    uint32_t       delay_half_us;   /* 半个时钟周期延时 */
} soft_i2c_t;

/* ---------- 初始化 ---------- */
void i2c_init(soft_i2c_t *i2c, const soft_i2c_hal_t *hal, uint32_t speed_hz);

/* ---------- 基本操作 ---------- */
i2c_status_t i2c_start(soft_i2c_t *i2c);
void         i2c_stop(soft_i2c_t *i2c);
i2c_status_t i2c_write_byte(soft_i2c_t *i2c, uint8_t byte);
uint8_t      i2c_read_byte(soft_i2c_t *i2c, bool send_ack);

/* ---------- 高层封装 ---------- */
i2c_status_t i2c_write_reg(soft_i2c_t *i2c, uint8_t dev_addr,
                           uint8_t reg, const uint8_t *data, uint16_t len);
i2c_status_t i2c_read_reg(soft_i2c_t *i2c, uint8_t dev_addr,
                          uint8_t reg, uint8_t *data, uint16_t len);

/* ---------- 总线恢复 ---------- */
void i2c_bus_recover(soft_i2c_t *i2c);

#endif /* __SOFT_I2C_H__ */








