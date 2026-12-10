#ifndef HIMAX8526a_H
#define HIMAX8526a_H
#include <linux/types.h>
#include <linux/i2c.h>

#define HIMAX8526A_NAME "Himax8526a"

struct himax_config_init_api {
	int (*i2c_himax_master_write)(struct i2c_client *client, uint8_t *data, uint8_t length);
	int (*i2c_himax_write_command)(struct i2c_client *client, uint8_t command);
	int (*i2c_himax_read_command)(struct i2c_client *client, uint8_t length, uint8_t *data, uint8_t *readlength);
};

struct himax_i2c_platform_data {
	uint16_t version;
	int abs_x_min;
	int abs_x_max;
	int abs_y_min;
	int abs_y_max;
	int abs_pressure_min;
	int abs_pressure_max;
	int abs_width_min;
	int abs_width_max;
	int (*power)(int on);
	int gpio_irq;
	uint8_t slave_addr;
	struct himax_config_init_api init_call;
	int (*loadSensorConfig)(struct i2c_client *client, struct himax_i2c_platform_data *pdata);
	uint8_t cable_config[2];
	void (*reset)(void);
};
#endif

