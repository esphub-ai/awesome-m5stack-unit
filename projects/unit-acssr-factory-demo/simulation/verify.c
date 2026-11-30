// SPDX-License-Identifier: MIT
#include "sdkconfig.h"
#include "hal.h"
#include "soc/i2c_struct.h"
#include "i2c_slave.h"
#include "modbusslave.h"
#include "neopixel.h"
#include <setjmp.h>
#include <string.h>

extern void acssr_factory_main(void);
extern uint8_t Selected_Menu;

typedef struct {
    size_t width;
    size_t length;
    unsigned char data[128];
} queue_t;

static queue_t *uart_queue;
static TaskHandle_t button_handler, i2c_irq, button_worker;
static void *button_arg;
static jmp_buf idle, restart;
static uint8_t saved_mode;
static bool stop_on_empty;
static int button = 1;
static int relay;
static uint64_t ticks;
static uint32_t rgb;
static uint8_t mode;
static uint8_t request[16], response[8];
static size_t cursor, bytes_sent;
i2c_dev_t I2C0;

void esp_restart(void)
{
    if (mode == 4) longjmp(restart, 1);
    abort();
}
int64_t esp_timer_get_time(void) { return (int64_t)ticks * 1000; }
void vTaskDelay(unsigned amount) { ticks += amount; }
void vTaskDelete(TaskHandle_t task) { (void)task; }
SemaphoreHandle_t xSemaphoreCreateMutex(void) { return (void *)1; }
int xTaskCreatePinnedToCore(TaskHandle_t task, const char *name, int stack, void *arg,
                           int priority, TaskHandle_t *handle, int core)
{
    if (strcmp(name, "button_task") == 0) button_worker = task;
    if (handle) *handle = task;
    return pdTRUE;
}

QueueHandle_t xQueueCreate(size_t length, size_t width)
{
    queue_t *queue = calloc(1, sizeof(*queue));
    assert(queue);
    queue->width = width;
    return queue;
}
int xQueueSendFromISR(QueueHandle_t handle, const void *item, void *awoken)
{
    queue_t *queue = handle;
    assert(queue->length + queue->width <= sizeof(queue->data));
    memcpy(queue->data + queue->length, item, queue->width);
    queue->length += queue->width;
    return pdTRUE;
}
int xQueueReceive(QueueHandle_t handle, void *item, unsigned timeout)
{
    queue_t *queue = handle;
    if (queue->length == 0) {
        if (stop_on_empty) longjmp(idle, 1);
        return pdFALSE;
    }
    memcpy(item, queue->data, queue->width);
    queue->length -= queue->width;
    memmove(queue->data, queue->data + queue->width, queue->length);
    return pdTRUE;
}
void xQueueReset(QueueHandle_t handle) { ((queue_t *)handle)->length = 0; }

int gpio_get_level(unsigned pin)
{
    if (pin != CONFIG_PUSH_BUTTON) return 0;
    if (mode == 4) {
        // Long hold at startup, short press to choose I2C, then long press to save.
        return !(ticks < 2100 || (ticks >= 2250 && ticks < 2450) || ticks >= 2600);
    }
    return button;
}
int gpio_set_level(unsigned pin, int level)
{
    assert(pin == CONFIG_OUTPUT_CONTROL);
    relay = level;
    return ESP_OK;
}
int gpio_isr_handler_add(unsigned pin, TaskHandle_t handler, void *arg)
{
    assert(pin == CONFIG_PUSH_BUTTON);
    button_handler = handler;
    button_arg = arg;
    return ESP_OK;
}
int esp_intr_alloc(int source, int flags, TaskHandle_t handler, void *arg, void *ret)
{
    assert(source == ETS_I2C_EXT0_INTR_SOURCE);
    i2c_irq = handler;
    return ESP_OK;
}
void neopixel_init(void) { puts("I [SIM HAL    ] WS2812 initialized"); }
void neo_color_all(uint32_t color, uint8_t brightness)
{
    rgb = color;
    printf("I [SIM HAL    ] RGB #%06lx at brightness %u\n", (unsigned long)rgb, brightness);
}
int nvs_open(const char *name, int flags, nvs_handle *handle)
{
    assert(strcmp(name, "SELECT_MODE") == 0);
    *handle = 1;
    return ESP_OK;
}
int nvs_get_u8(nvs_handle handle, const char *key, uint8_t *value)
{
    if (mode && strcmp(key, "mode") == 0) {
        *value = mode;
        return ESP_OK;
    }
    return ESP_ERR_NVS_NOT_FOUND;
}
int nvs_set_u8(nvs_handle handle, const char *key, uint8_t value)
{
    assert(mode == 4);
    if (strcmp(key, "mode") == 0) saved_mode = value;
    else assert(strcmp(key, "ctrl") == 0 && value == 0);
    return ESP_OK;
}
int uart_driver_install(int port, int rx, int tx, int size, QueueHandle_t *queue, int flags)
{
    assert(port == UART_NUM_1);
    uart_queue = *queue = xQueueCreate(size, sizeof(uart_event_t));
    return ESP_OK;
}
int uart_read_bytes(int port, void *data, size_t size, unsigned timeout)
{
    assert(port == UART_NUM_1 && cursor + size <= sizeof(request));
    memcpy(data, request + cursor, size);
    cursor += size;
    return (int)size;
}
int uart_write_bytes(int port, const void *data, size_t size)
{
    assert(port == UART_NUM_1 && size <= sizeof(response));
    memcpy(response, data, size);
    bytes_sent = size;
    return (int)size;
}

static void press_and_release(void)
{
    assert(button_handler && button_worker);
    // Deliver the edges individually so the actual task samples each GPIO state.
    stop_on_empty = true;
    button = 0;
    button_handler(button_arg);
    if (setjmp(idle) == 0) button_worker(NULL);
    button = 1;
    button_handler(button_arg);
    if (setjmp(idle) == 0) button_worker(NULL);
    stop_on_empty = false;
}

static void i2c_write(uint8_t reg, uint8_t value)
{
    assert(i2c_irq && I2C0.slave_addr.addr == CONFIG_I2C_SLAVE_ADDRESS);
    I2C0.sr.tx_fifo_cnt = 8;   // An already filled TX FIFO.
    I2C0.sr.rx_fifo_cnt = 1;
    I2C0.int_status.trans_complete = 0;
    I2C0.fifo_data.val = reg;
    i2c_irq(NULL);
    I2C0.fifo_data.val = value;
    I2C0.int_status.trans_complete = 1;
    i2c_irq(NULL);
    i2c_slave_update();
    printf("I [I2C        ] register 0x%02x <- 0x%02x  relay=%d\n", reg, value, relay);
}

static void modbus(uint8_t function, uint16_t address, uint16_t value, bool bad_crc)
{
    request[0] = CONFIG_MOD_SLAVE_ADDRESS;
    request[1] = function;
    request[2] = address >> 8;
    request[3] = address;
    request[4] = value >> 8;
    request[5] = value;
    unsigned crc = Get_CRC16(request, 6);
    request[6] = crc ^ bad_crc;
    request[7] = crc >> 8;
    cursor = bytes_sent = 0;
    const uart_event_t event = {UART_DATA, 8};
    xQueueSendFromISR(uart_queue, &event, NULL);
    receive_req_create_pdu();
    printf("I [MODBUS     ] function 0x%02x  relay=%d  response=%zu bytes\n", function, relay, bytes_sent);
    if (bad_crc) assert(bytes_sent == 0);
    else {
        assert(bytes_sent >= 6);
        assert(response[0] == CONFIG_MOD_SLAVE_ADDRESS && response[1] == function);
        unsigned response_crc = Get_CRC16(response, bytes_sent - 2);
        assert(response[bytes_sent - 2] == (response_crc & 0xff));
        assert(response[bytes_sent - 1] == (response_crc >> 8));
    }
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    mode = atoi(argv[1]);
    assert(mode == 0 || mode == 2 || mode == 3 || mode == 4);
    if (mode == 4) {
        if (setjmp(restart) == 0) {
            acssr_factory_main();
            abort();
        }
        assert(saved_mode == 2 && relay == 0);
        puts("PASS  Startup button enters setup, saves I2C mode and reboots");
        return 0;
    }
    acssr_factory_main();
    assert(relay == 0);
    if (mode == 0) {
        assert(Selected_Menu == 1);
        press_and_release();
        assert(relay == 1 && rgb == RED_COLOR);
        press_and_release();
        assert(relay == 0 && rgb == GREEN_COLOR);
        puts("PASS  Factory default, button toggle and RGB feedback");
    } else if (mode == 2) {
        i2c_write(CONFIG_OUTPUT_REG, 1);
        assert(relay == 1);
        i2c_write(CONFIG_NEOLED_ADDR, 0x22);
        assert(rgb == 0x220000);
        i2c_write(CONFIG_OUTPUT_REG, 0);
        assert(relay == 0);
        puts("PASS  I2C register writes for relay and RGB");
    } else if (mode == 3) {
        assert(uart_queue);
        modbus(WRITE_SINGLE_COIL, CONFIG_SSR_ADDR, 0xff00, true);
        assert(relay == 0);
        modbus(WRITE_SINGLE_COIL, CONFIG_SSR_ADDR, 0xff00, false);
        assert(relay == 1 && memcmp(request, response, 8) == 0);
        modbus(READ_COIL_STATUS, CONFIG_SSR_ADDR, 1, false);
        assert(response[2] == 1 && response[3] == 1);
        modbus(WRITE_SINGLE_REGISTER, CONFIG_LED_ADDR, 0xf800, false);
        assert(rgb == 0xff0000);
        modbus(WRITE_SINGLE_COIL, CONFIG_SSR_ADDR, 0, false);
        assert(relay == 0);
        puts("PASS  Modbus coil read/write, RGB register and CRC rejection");
    }
}
