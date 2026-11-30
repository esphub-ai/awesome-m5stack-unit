// SPDX-License-Identifier: MIT
#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define IRAM_ATTR
#define DRAM_ATTR
#define BIT(n) (1U << (n))
#define ESP_OK 0
#define ESP_ERR_NVS_NOT_FOUND 1
#define ESP_ERR_INVALID_ARG 2
#define ESP_ERR_NO_MEM 3
#define ESP_ERROR_CHECK(call) do { int sim_status = (call); assert(sim_status == ESP_OK); } while (0)
#define ESP_RETURN_ON_ERROR(call, tag, msg) do { int sim_status = (call); if (sim_status) return sim_status; } while (0)
#define ESP_LOGI(tag, ...) do { printf("I [%-11s] ", tag); printf(__VA_ARGS__); puts(""); } while (0)
#define ESP_LOG_INFO 1
#define esp_log_level_set(tag, level) ((void)0)
#define pdTRUE 1
#define pdFALSE 0
#define portMAX_DELAY UINT32_MAX
#define portTICK_PERIOD_MS 1
#define pdMS_TO_TICKS(ms) (ms)
#define portYIELD_FROM_ISR() ((void)0)
#define GPIO_MODE_INPUT 0
#define GPIO_MODE_OUTPUT 1
#define GPIO_INTR_DISABLE 0
#define GPIO_INTR_ANYEDGE 1
#define GPIO_PULLUP_ENABLE 1
#define I2C_MODE_SLAVE 1
#define I2C_NUM_MAX 1
#define ETS_I2C_EXT0_INTR_SOURCE 1
#define ESP_INTR_FLAG_IRAM 1
#define ESP_INTR_FLAG_LEVEL3 2
#define PERIPH_I2C0_MODULE 0
#define UART_NUM_1 1
#define UART_DATA_8_BITS 8
#define UART_PARITY_DISABLE 0
#define UART_STOP_BITS_1 1
#define UART_HW_FLOWCTRL_DISABLE 0
#define UART_SCLK_APB 1
#define UART_PIN_NO_CHANGE -1
#define UART_DATA 1
#define UART_FIFO_OVF 2
#define UART_BUFFER_FULL 3
#define NVS_READWRITE 1

typedef int esp_err_t;
typedef int BaseType_t;
typedef int nvs_handle;
typedef void *SemaphoreHandle_t;
typedef void *QueueHandle_t;
typedef void *TimerHandle_t;
typedef void (*TaskHandle_t)(void *);
typedef struct { uint64_t pin_bit_mask; int mode, intr_type, pull_up_en, pull_down_en; } gpio_config_t;
typedef struct { int baud_rate, data_bits, parity, stop_bits, flow_ctrl, source_clk; } uart_config_t;
typedef struct { int type; size_t size; } uart_event_t;

void esp_restart(void);
int64_t esp_timer_get_time(void);
void vTaskDelay(unsigned ticks);
void vTaskDelete(TaskHandle_t task);
int xTaskCreatePinnedToCore(TaskHandle_t task, const char *name, int stack, void *arg,
                           int priority, TaskHandle_t *handle, int core);
SemaphoreHandle_t xSemaphoreCreateMutex(void);
#define xSemaphoreTake(lock, timeout) ((void)(lock))
#define xSemaphoreGive(lock) ((void)(lock))
#define vSemaphoreDelete(lock) ((void)(lock))
QueueHandle_t xQueueCreate(size_t length, size_t width);
int xQueueReceive(QueueHandle_t queue, void *data, unsigned timeout);
int xQueueSendFromISR(QueueHandle_t queue, const void *data, void *awoken);
void xQueueReset(QueueHandle_t queue);
int gpio_get_level(unsigned pin);
int gpio_set_level(unsigned pin, int level);
int gpio_isr_handler_add(unsigned pin, TaskHandle_t handler, void *arg);
#define gpio_config(config) ((void)(config), ESP_OK)
#define gpio_install_isr_service(flags) ESP_OK
#define i2c_set_pin(port, sda, scl, up_sda, up_scl, mode) ESP_OK
#define i2c_reset_rx_fifo(port) ESP_OK
#define periph_module_enable(mod) ((void)0)
int esp_intr_alloc(int source, int flags, TaskHandle_t handler, void *arg, void *ret);
#define uart_param_config(port, config) ((void)(config), ESP_OK)
#define uart_set_pin(port, tx, rx, rts, cts) ESP_OK
#define uart_set_rx_timeout(port, timeout) ESP_OK
int uart_driver_install(int port, int rx, int tx, int size, QueueHandle_t *queue, int flags);
int uart_read_bytes(int port, void *bytes, size_t length, unsigned timeout);
int uart_write_bytes(int port, const void *bytes, size_t length);
#define uart_flush_input(port) ESP_OK
#define nvs_flash_init() ESP_OK
int nvs_open(const char *namespace, int flags, nvs_handle *handle);
int nvs_get_u8(nvs_handle handle, const char *key, uint8_t *value);
int nvs_set_u8(nvs_handle handle, const char *key, uint8_t value);
#define nvs_commit(handle) ESP_OK
#define nvs_close(handle) ((void)0)
