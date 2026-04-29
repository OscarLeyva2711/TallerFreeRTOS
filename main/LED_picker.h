#ifndef LED_PICKER_H
#define LED_PICKER_H

#define LED_PICKER_STACK_SIZE 4096
#define LED_PICKER_PRIORITY 1
#define LED_PICKER_CORE_ID 0

/*
* Funcion que permite iniciar la task encargada de seleccionar
* el led a encender
*/

void led_picker_start_task();

#endif