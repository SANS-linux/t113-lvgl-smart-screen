#include "page_conf.h"
#include <stdlib.h>
#include <string.h>

static lv_obj_t *time_label;
static lv_obj_t *weather_label;
static lv_obj_t *date_label;
static char weather_str[50];
static lv_timer_t * timer;
//状态
lv_obj_t *img1;
lv_obj_t *img2;
lv_obj_t *img3;
lv_obj_t *img4;

//定时器
void stop_main_page_timer(void)
{
    if (timer != NULL)
    {
        lv_timer_del(timer);
        timer = NULL;
    }
}
static void timer_cb_func(lv_timer_t * timer)
{
    time_t rawtime;
    struct tm *timeinfo;
    // 1. 获取当前时间戳
    time(&rawtime);
    // 2. 将时间戳转换为本地时间的 tm 结构
    timeinfo = localtime(&rawtime);
   lv_label_set_text_fmt(time_label,"%02d:%02d",timeinfo->tm_hour,timeinfo->tm_min);

   lv_label_set_text(weather_label,weather_str);
  lv_label_set_text_fmt(date_label,
    "%04d-%02d-%02d",
    timeinfo->tm_year + 1900,
    timeinfo->tm_mon + 1,
    timeinfo->tm_mday);
}
//每秒刷新
static void init_time(void) {
    if(alarm_enabled == 1)
    {
        lv_img_set_src(img3,GET_IMAGE_PATH("icon_alarm_state.png"));
    }
    timer = lv_timer_create(timer_cb_func, 1000,  NULL);
    bool connected = app_wifi_is_connected();
    if(connected){
        lv_img_set_src(img2,GET_IMAGE_PATH("icon_wifi_connect.png"));
    }
     if(bluetooth_status == 1){
        lv_img_set_src(img4,GET_IMAGE_PATH("icon_ble_connect.png"));
    }

}
//点击的回调函
static void lv_event_cb_func(lv_event_t *e)
{
    char *str = (char *)lv_event_get_user_data(e);
    //判读定时器指针是否为空
    if(timer != NULL){
        lv_timer_del(timer);
        timer = NULL;
    }
    printf("%s click\n",str);
    if(strcmp(str,"闹钟设置") == 0)
    {
        delete_current_page();
        init_page_alarm();
    }
    else if(strcmp(str,"系统设置") == 0)
    {
        delete_current_page();
        init_page_setting();
    }
    else if(strcmp(str,"WIFI设置") == 0)
    {
        delete_current_page();
        init_page_wifi();
    }
    else if(strcmp(str,"番茄时钟") == 0)
    {
        delete_current_page();
        init_page_tomato();
    }
    else if(strcmp(str,"城市设置") == 0)
    {
        delete_current_page();
        init_page_weather();
    }
    else if(strcmp(str,"蓝牙音箱") == 0)
    {
        delete_current_page();
        init_page_bluetooth();
    }
}
//天气的回调函数
void weather_callback(char *str)
{
    printf("wheather is %s\n",str);
    strcpy(weather_str,str);
}

//时间界面
static lv_obj_t *init_info_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,200,200);
    com_style_init(cont);

    time_label = lv_label_create(cont);
    obj_font_set(time_label,FONT_TYPE_CN,60);
    lv_obj_set_style_text_color(time_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(time_label,"00:00");
    lv_obj_align(time_label,LV_ALIGN_TOP_MID,0,-30);

    weather_label = lv_label_create(cont);
    obj_font_set(weather_label,FONT_TYPE_CN,24);
    lv_label_set_text(weather_label,"城市 , 天气");
    lv_obj_set_style_text_color(weather_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_obj_align_to(weather_label,time_label,LV_ALIGN_OUT_BOTTOM_MID,-10,10);

    date_label = lv_label_create(cont);
    obj_font_set(date_label,FONT_TYPE_CN,24);
    lv_label_set_text(date_label,"日期");
    lv_obj_set_style_text_color(date_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_obj_align_to(date_label,weather_label,LV_ALIGN_OUT_BOTTOM_MID,-30,0);
    return cont;
}
//菜单控件
static lv_obj_t *init_item(lv_obj_t *parent,const char *img_name,const char* str)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);

    lv_obj_t *img = lv_img_create(cont);
    lv_img_set_src(img,img_name);
    lv_obj_align(img,LV_ALIGN_TOP_MID,0,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,20);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,str);
    lv_obj_align_to(label,img,LV_ALIGN_OUT_BOTTOM_MID,0,7);

    lv_obj_add_flag(cont,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(cont,lv_event_cb_func,LV_EVENT_CLICKED,lv_label_get_text(label));
    return cont;
}
//菜单平铺
static lv_obj_t *init_item_view(lv_obj_t *parent)
{
    lv_obj_t * cont = lv_obj_create(parent);
    lv_obj_set_size(cont,960,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_set_flex_flow(cont,LV_FLEX_FLOW_ROW);
    init_item(cont,GET_IMAGE_PATH("icon_menu_tomato_time.png"),"番茄时钟");
    init_item(cont,GET_IMAGE_PATH("icon_menu_wifi.png"),"WIFI设置");
    init_item(cont,GET_IMAGE_PATH("icon_menu_time.png"),"闹钟设置");
    init_item(cont,GET_IMAGE_PATH("icon_menu_setting.png"),"系统设置");
    init_item(cont,GET_IMAGE_PATH("icon_menu_city.png"),"城市设置");
    init_item(cont,GET_IMAGE_PATH("icon_bluetooth_music_130.png"),"蓝牙音箱");
    //消除滑动条
    lv_obj_set_scrollbar_mode(cont,LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_style_pad_column(cont,30,LV_PART_MAIN);
    return cont;
}
static lv_obj_t *Status_display(lv_obj_t *parent)
{
    lv_obj_t * cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_set_flex_flow(cont,LV_FLEX_FLOW_ROW);
    img1 = lv_img_create(cont);
    lv_img_set_src(img1,GET_IMAGE_PATH("icon_volume.png"));
    img2 = lv_img_create(cont);
    lv_img_set_src(img2,GET_IMAGE_PATH("icon_wifi.png"));
    img3 = lv_img_create(cont);
    lv_img_set_src(img3,GET_IMAGE_PATH("icon_alarm.png"));
    img4 = lv_img_create(cont);
    lv_img_set_src(img4,GET_IMAGE_PATH("icon_ble_connect1.png"));
    return cont;
}
//主函数
 void init_page_main()
{

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));

    com_style_init(cont);
    lv_obj_t *usr = lv_img_create(cont);

    lv_img_set_src(usr,GET_IMAGE_PATH("icon_sans_130.png"));
    lv_obj_align(usr,LV_ALIGN_LEFT_MID,40,0);

    lv_obj_t * info_view = init_info_view(cont);
    lv_obj_align_to(info_view,usr,LV_ALIGN_OUT_RIGHT_MID,20,30);

    lv_obj_t *item_view = init_item_view(cont);
    lv_obj_align_to(item_view,info_view,LV_ALIGN_OUT_RIGHT_MID,57,-10);

    lv_obj_t *status = Status_display(cont);
    lv_obj_set_align(status,LV_ALIGN_TOP_RIGHT);
    lv_obj_set_style_translate_x(status, -60, 0);
    http_set_weather_callback(weather_callback);
    // Optional local setting. Do not put personal service keys into the source tree.
    char *key = getenv("WEATHER_API_KEY");
    const size_t base_len = sizeof("/v3/weather/now.json?key=&location=&language=zh-Hans&unit=c") - 1;
    if (key && *key && base_len + strlen(key) + strlen(weather_city) < sizeof(((net_obj *)0)->path)) {
        http_get_weather_async(key, weather_city);
    }
    init_time();
}
