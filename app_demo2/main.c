#include "page_conf.h"

//lvgl显示和lvgl输入
extern void lv_port_disp_init(bool is_disp_orientation);
extern void lv_port_indev_init(void);

// 闹钟设置
int alarm_hour = 7;
int alarm_minute = 30;
int alarm_date = 0;

static int last_alarm_hour = -1;
static int last_alarm_minute = -1;
static int last_alarm_year = -1;
static int last_alarm_yday = -1;
// 默认关闭闹钟
int alarm_enabled = 0;

// 闹钟检测定时器
static lv_timer_t *alarm_check_timer = NULL;
//息屏定时器
static lv_timer_t *screen_off_timer = NULL;
static lv_obj_t *screen_off_obj = NULL;
static lv_obj_t *screen_time_label = NULL;
static void alarm_page_switch_async(void *user_data)
{
    stop_main_page_timer();  // 先停止主页定时器

    if (bt_ui_timer != NULL) {
        lv_timer_del(bt_ui_timer);
        bt_ui_timer = NULL;
    }
    if (tomato_timer != NULL) {
        lv_timer_del(tomato_timer);
        tomato_timer= NULL;
    }
    if (wifi_page_timer != NULL) {
        lv_timer_del(wifi_page_timer);
        wifi_page_timer= NULL;
    }
    // 删除息屏覆盖层
    if (screen_off_obj != NULL)
    {
        lv_obj_del(screen_off_obj);
        screen_off_obj = NULL;
        screen_time_label = NULL;
    }

    delete_current_page();
    page_alarm_end();

}
//闹钟回调函数
static void alarm_check_cb(lv_timer_t * timer)

{   time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int clock_ok = 0;
    if (t == NULL)
    {
    return;
    }

    if(alarm_enabled == 0)
    {
        return;
    }

    if(alarm_date == 0){
        clock_ok =1;
    }
    else if (alarm_date == 1)
    {
    clock_ok = (t->tm_wday >= 1 && t->tm_wday <= 5);
    }
    else if (alarm_date == 2)
    {
    clock_ok = (t->tm_wday == 0 || t->tm_wday == 6);
    }
    //防止多次触发
    if (last_alarm_year == t->tm_year &&
    last_alarm_yday == t->tm_yday &&
    last_alarm_hour == alarm_hour &&
    last_alarm_minute == alarm_minute)
    {
    return;
    }

    if (t->tm_hour == alarm_hour &&t->tm_min == alarm_minute && clock_ok)
    {
        //记录旧的让其在没有改新数据前不触发
        last_alarm_year = t->tm_year;
        last_alarm_yday = t->tm_yday;
        last_alarm_hour = alarm_hour;
        last_alarm_minute = alarm_minute;
        //不要立马执行避免删除过快
        lv_async_call(alarm_page_switch_async, NULL);
        return;
    }
}

static void screen_wake_cb(lv_event_t *e)
{
    if (screen_off_obj != NULL)
    {
        lv_obj_del(screen_off_obj);
        screen_off_obj = NULL;
        screen_time_label = NULL;
    }

    // 重置无操作时间
    lv_disp_trig_activity(NULL);
}
static void screen_off_cb(lv_timer_t * timer)
{
     // 已经息屏，不重复创建
    if (screen_off_obj != NULL)
    {
        time_t rawtime;
        struct tm *timeinfo;
        // 1. 获取当前时间戳
        time(&rawtime);
        // 2. 将时间戳转换为本地时间的 tm 结构
        timeinfo = localtime(&rawtime);
        if (timeinfo != NULL && screen_time_label != NULL)
        {
            lv_label_set_text_fmt(screen_time_label,"%02d:%02d",timeinfo->tm_hour,timeinfo->tm_min);
        }
        return;
    }
     //检查几秒没触发后息屏
     if (lv_disp_get_inactive_time(NULL) < 10000)
    {
        return;
    }
    screen_off_obj = lv_obj_create(lv_layer_top());
    lv_obj_set_size(screen_off_obj,LV_PCT(100),LV_PCT(100));
    com_style_init(screen_off_obj);
    screen_time_label = lv_label_create(screen_off_obj);
    obj_font_set(screen_time_label,FONT_TYPE_CN,80);
    lv_obj_set_style_text_color(screen_time_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(screen_time_label, "time refreshing");
    lv_obj_t *gif = lv_gif_create(screen_off_obj);
    lv_gif_set_src(gif,GET_IMAGE_PATH("earth01.gif"));
    lv_obj_align(screen_time_label, LV_ALIGN_CENTER, 0, -20);

     // 接收触摸事件，用于唤醒
    lv_obj_add_flag(screen_off_obj, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_add_event_cb(screen_off_obj, screen_wake_cb, LV_EVENT_CLICKED, NULL);

}
int main() {
    //LVGL框架初始化
    lv_init();
    //LVGL显示屏幕初始化
    lv_port_disp_init(false);
    //LVGL输入设备初始化
    lv_port_indev_init();
    //字库初始化
    font_init();
    //http初始化
    http_request_create();
    //先开始监听
    wpa_manager_add_callback(wifi_status_callback_func,connect_status_callback_func);
    //wifi初始化
    wpa_manager_open();
    if (alarm_check_timer == NULL)
    {
    alarm_check_timer = lv_timer_create(alarm_check_cb, 1000, NULL);

    }

     if (screen_off_timer == NULL)
    {
    screen_off_timer = lv_timer_create(screen_off_cb, 1000, NULL);

    }
    init_page_main();
    init_async_audio_player();

    int ret = app_bt_audio_init("zxyblue", NULL);
    if (ret == 0) {
    bluetooth_register_observer();
    }

    while(1)
    {
        lv_task_handler();
        //延时，保证cpu占有率不会过高
        usleep(5000);
    }

    return 0;
}
