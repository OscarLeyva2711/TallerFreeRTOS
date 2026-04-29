#ifndef LED_TASK_H
#define LED_TASK_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define RED_GPIO 13
#define GREEN_GPIO 16
#define YELLOW_GPIO 14

#define LED_TASK_STACK_SIZE 4096
#define LED_TASK_PRIORITY 1
#define LED_TASK_CORE_ID 1

typedef enum {
    LED_TASK_MSG_START = 0,
    LED_TASK_MSG_CHANGE_COLOR
} led_task_message_enum;

typedef struct led_task_message{
    led_task_message_enum msg_id;
    void * data;
} led_task_msg_t;

BaseType_t led_task_send_message(led_task_msg_t msg);

void led_task_start();

#endif