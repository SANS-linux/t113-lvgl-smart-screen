#ifndef _PAGE_CONF_H_
#define _PAGE_CONF_H_

#include "lvgl.h"
#include <stdio.h>
#include "font_conf.h"
#include "image_conf.h"
#include <time.h>
#include <unistd.h>
#include "osal_thread.h"
#include "audio_player_async.h"
#include "music_conf.h"
#include "em_hal_brightness.h"
#include "wpa_manager.h"
#include "http_manager.h"
#include "app_bt_audio.h"

//全局变量
extern int alarm_hour;
extern int alarm_minute;
extern int alarm_date;
extern int alarm_enabled;
extern char weather_city[64];
extern int wifi_status;
extern int bluetooth_status;
extern lv_timer_t *bt_ui_timer;
extern lv_timer_t * tomato_timer;
extern lv_timer_t * wifi_page_timer;
//界面函数
void init_page_main(void);
void init_page_setting(void);
void init_page_alarm(void);
void page_alarm_end(void);
void text(void);
void init_page_dialog(void);
void file_save_test(void);
void init_page_weather(void);
void init_page_wifi(void);
void init_page_bluetooth(void);

//番茄钟
void tomato_page_run(int study_seconds,int rest_seconds,int rount);
void init_page_tomato(void);
void page_tomato_end(void);

//复用函数
void obj_font_set(lv_obj_t *obj,int type, uint16_t weight);
void com_style_init(lv_obj_t *obj);
void delete_current_page(void);

//删除page_main定时器
void stop_main_page_timer(void);

//wifi的玩意
void wifi_status_callback_func(WPA_WIFI_STATUS_E status);
void connect_status_callback_func(WPA_WIFI_CONNECT_STATUS_E status);
bool app_wifi_is_connected(void);

//蓝牙
void bluetooth_register_observer(void);
#endif
