#pragma once
// Chép file này thành secrets.h rồi điền thông tin thật.
// Để BLYNK_AUTH_TOKEN rỗng nếu muốn chạy không cần Blynk.

#define BLYNK_TEMPLATE_ID "TMPL000000000"
#define BLYNK_TEMPLATE_NAME "SmartBarn"
#define BLYNK_AUTH_TOKEN ""

#ifdef SIMULATION
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define WIFI_CHANNEL 6
#else
#define WIFI_SSID "ten-wifi"
#define WIFI_PASSWORD "mat-khau"
#define WIFI_CHANNEL 0
#endif
