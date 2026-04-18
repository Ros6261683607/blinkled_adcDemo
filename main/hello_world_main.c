#include "indicator.h"
#include "adcDemo.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    xTaskCreate((TaskFunction_t)indicator, "indicator_task", 2048, NULL, 5, NULL);
    adcinit();
}