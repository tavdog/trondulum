#include <esp_crt_bundle.h>
#include <esp_heap_caps.h>
#include <esp_log.h>
#include <esp_netif.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/timers.h>

#include "ap.h"
#include "display.h"
#include "esp_sntp.h"
#include "flash.h"
#include "nvs_settings.h"
#include "ota.h"
#include "sdkconfig.h"
#include "sntp.h"
#include "syslog.h"
#ifdef CONFIG_BOARD_TIDBYT_GEN2
#include "touch_control.h"
#endif
#include "double_pendulum.h"
#include "version.h"
#include "wifi.h"

#if CONFIG_BUTTON_PIN >= 0
#include <driver/gpio.h>
#endif

static const char* TAG = "main";

static bool button_boot = false;

#ifdef CONFIG_BOARD_TIDBYT_GEN2
static bool display_power_on = true;
static uint8_t saved_brightness = 30;
static void handle_touch_event(touch_event_t event);
#endif

static void ota_task_entry(void* pvParameter) {
  char* url = (char*)pvParameter;
  run_ota(url);
  free(url);
  vTaskDelete(NULL);
}

void app_main(void) {
  ESP_LOGI(TAG, "App Main Start");

#if CONFIG_BUTTON_PIN >= 0
  gpio_config_t button_config = {.pin_bit_mask = (1ULL << CONFIG_BUTTON_PIN),
                                 .mode = GPIO_MODE_INPUT,
                                 .pull_up_en = GPIO_PULLUP_ENABLE,
                                 .pull_down_en = GPIO_PULLDOWN_DISABLE,
                                 .intr_type = GPIO_INTR_DISABLE};
  gpio_config(&button_config);

  button_boot = (gpio_get_level(CONFIG_BUTTON_PIN) == 0);

  if (button_boot) {
    ESP_LOGI(TAG, "Boot button pressed - forcing configuration mode");
  } else {
    ESP_LOGI(TAG, "Boot button not pressed");
  }
#else
  ESP_LOGI(TAG, "No button pin defined - skipping button check");
#endif

  if (flash_initialize()) {
    ESP_LOGE(TAG, "failed to initialize flash");
    return;
  }
  ESP_LOGI(TAG, "finished flash init");
  esp_register_shutdown_handler(&flash_shutdown);

  if (nvs_settings_init() != ESP_OK) {
    ESP_LOGE(TAG, "failed to initialize NVS");
    return;
  }

  char saved_ssid[33] = {0};
  nvs_get_ssid(saved_ssid, sizeof(saved_ssid));

  if (wifi_initialize(saved_ssid, "") != 0) {
    ESP_LOGE(TAG, "failed to initialize wifi, continuing anyway");
  }

  ESP_LOGI(TAG, "Starting config portal");
  ap_start();
  ap_start_shutdown_timer();

  esp_netif_t* sta_netif = esp_netif_get_handle_from_ifkey("WIFI_STA");
  if (sta_netif) {
    esp_netif_ip_info_t ip_info;
    if (esp_netif_get_ip_info(sta_netif, &ip_info) == ESP_OK) {
      uint32_t ip = ip_info.ip.addr;
      ESP_LOGI(TAG, "Connected IP: %d.%d.%d.%d", (ip >> 0) & 0xFF,
               (ip >> 8) & 0xFF, (ip >> 16) & 0xFF, (ip >> 24) & 0xFF);
    }
  }

  if (display_initialize()) {
    ESP_LOGE(TAG, "failed to initialize display");
    return;
  }
  esp_register_shutdown_handler(&display_shutdown);

  wifi_display_ip();

  ESP_LOGI(TAG, "Starting double pendulum animation");
  dp_run();

  while (1) {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}