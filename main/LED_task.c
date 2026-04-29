#include "LED_task.h"
#include "esp_log.h"
#include "LED_picker.h"
#include "driver/gpio.h"

const char * TAG_LED = "LED TASK";

static QueueHandle_t led_task_queue;

void change_color(uint8_t color){
    switch(color){
        case 0:
            gpio_set_level(RED_GPIO, 1);
            gpio_set_level(GREEN_GPIO, 0);
            gpio_set_level(YELLOW_GPIO, 0);
        break;

        case 1:
            gpio_set_level(RED_GPIO, 0);
            gpio_set_level(GREEN_GPIO, 1);
            gpio_set_level(YELLOW_GPIO, 0);
        break;

        case 2:
            gpio_set_level(RED_GPIO, 0);
            gpio_set_level(GREEN_GPIO, 0);
            gpio_set_level(YELLOW_GPIO, 1);
        break;
    }
}

void setupGPIO(){
    gpio_reset_pin((gpio_num_t) RED_GPIO);
    gpio_set_direction((gpio_num_t) RED_GPIO, GPIO_MODE_OUTPUT);

    gpio_reset_pin((gpio_num_t) GREEN_GPIO);
    gpio_set_direction((gpio_num_t) GREEN_GPIO, GPIO_MODE_OUTPUT);

    gpio_reset_pin((gpio_num_t) YELLOW_GPIO);
    gpio_set_direction((gpio_num_t) YELLOW_GPIO, GPIO_MODE_OUTPUT);
}

BaseType_t led_task_send_message(led_task_msg_t msg){
    return xQueueSend(led_task_queue, &msg, portMAX_DELAY);
}

static void LED_task(void * params){
    led_task_msg_t msg = {
        .msg_id = LED_TASK_MSG_START,
        .data = NULL
    };

    led_picker_start_task();
    led_task_send_message(msg);
    while(1){
        if(xQueueReceive(led_task_queue, &msg, portMAX_DELAY)){
            switch(msg.msg_id){
                case LED_TASK_MSG_START:

                    ESP_LOGI(TAG_LED, "setting up GPIO");
                    setupGPIO();
                break;

                case LED_TASK_MSG_CHANGE_COLOR:
                    ESP_LOGI(TAG_LED, "changing LED color!");
                    uint8_t * n_color = msg.data;
                    change_color(*n_color);
                break;
            }
        }
    }
}

void led_task_start(){
    ESP_LOGI(TAG_LED, "starting LED_task!");
    led_task_queue = xQueueCreate(10, sizeof(led_task_msg_t));
    xTaskCreatePinnedToCore(&LED_task, "led_task", LED_TASK_STACK_SIZE, NULL, LED_TASK_PRIORITY, NULL, LED_TASK_CORE_ID);
}