#include "LED_picker.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "LED_task.h"

const char * TAG = "LED picker";

const uint8_t RED = 0;
const uint8_t GREEN = 1;
const uint8_t YELLOW = 2;


static void picker_task(void * params){
    int idx = 0;
    uint8_t color_row[] = {RED, GREEN, YELLOW};
    led_task_msg_t msg;
    while(1){
        msg.msg_id = LED_TASK_MSG_CHANGE_COLOR;
        msg.data = &color_row[idx];
        led_task_send_message(msg);
        if(idx < 2)
            idx ++;
        else
            idx = 0;
        //Delay for 3 seconds
        vTaskDelay(3000/portTICK_PERIOD_MS);
    }
}

void led_picker_start_task(){
    ESP_LOGI(TAG, "starting led picker task!");
    xTaskCreatePinnedToCore(&picker_task, "picker_task", LED_PICKER_STACK_SIZE, NULL,
        LED_PICKER_PRIORITY, NULL, LED_PICKER_CORE_ID);
}