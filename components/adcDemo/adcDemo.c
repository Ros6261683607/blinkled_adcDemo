#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

// Old classic ADC driver
#include "driver/adc.h"

#define TAG_AI        "AI_POT_MON"

// ADC1 Channel 6 → GPIO34
#define AI_POT_CH     ADC1_CHANNEL_6
#define ADC_RAW_MIN   0
#define ADC_RAW_MAX   4095     // 12-bit ADC

void pot_adc_monitor_run(void)
{
    /*
     * LESSON 1: ANALOG INPUT (POTENTIOMETER) MONITOR
     *
     * Wiring:
     *   • Pot middle → GPIO34 (ADC1_CH6)
     *   • Other pins → 3.3V & GND
     */

    adc1_config_width(ADC_WIDTH_BIT_12);               // 0–4095 range
    adc1_config_channel_atten(AI_POT_CH, ADC_ATTEN_DB_11);   // 0–3.3V

    ESP_LOGI(TAG_AI, "==============================================");
    ESP_LOGI(TAG_AI, "LESSON 1: Potentiometer Analog Input Monitor");
    ESP_LOGI(TAG_AI, "AI-1: ADC1_CH6 (GPIO34), 12-bit RAW reading");
    ESP_LOGI(TAG_AI, "Rotate the POT → Raw ADC changes");
    ESP_LOGI(TAG_AI, "==============================================");

    while (1)
    {
        int raw = adc1_get_raw(AI_POT_CH);

        if (raw < ADC_RAW_MIN) raw = ADC_RAW_MIN;
        if (raw > ADC_RAW_MAX) raw = ADC_RAW_MAX;

        ESP_LOGI(TAG_AI, "AI-1 (POT) RAW: %4d", raw);

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}


void adcinit(void)
{
    ESP_LOGI(TAG_AI, "Starting POT ADC Lesson...");
    pot_adc_monitor_run();
}