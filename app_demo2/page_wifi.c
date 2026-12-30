#include "page_conf.h"
#include <stdatomic.h>
#include <stdlib.h>

static lv_obj_t *id_ta;
static lv_obj_t *pw_ta;
static atomic_int wifi_connect_status = ATOMIC_VAR_INIT(WPA_WIFI_INACTIVE);
static lv_obj_t *wifi_status_label = NULL;
lv_timer_t * wifi_page_timer;
//更新时间与主页状态
static int ntp_sync_started = 0;
int wifi_status = 0;

bool app_wifi_is_connected(void)
{
    return atomic_load(&wifi_connect_status) == WPA_WIFI_CONNECT;
}
//返回回调
static void lv_event_cb_func(lv_event_t *e)
{
     if(wifi_page_timer != NULL){
        lv_timer_del(wifi_page_timer);
        wifi_page_timer = NULL;
    }
    printf("click is ok\n");
    delete_current_page();
    init_page_main();
}
//连接的逻辑
static void connect_wifi(const char *name,const char *psw){
     wpa_ctrl_wifi_info_t wifi_info;
    if(strlen(name) > 32 || strlen(psw) > 32){
        printf("wifi str len error\n");
        return;
    }
    memset(wifi_info.ssid,'\0',sizeof(wifi_info.ssid));
    memset(wifi_info.psw,'\0',sizeof(wifi_info.psw));
    memcpy(wifi_info.ssid,name,strlen(name));
    memcpy(wifi_info.psw,psw,strlen(psw));
    wpa_manager_wifi_connect(&wifi_info);
 }
//wifi状态函数回调
 void connect_status_callback_func(WPA_WIFI_CONNECT_STATUS_E status)
 {
    atomic_store(&wifi_connect_status, (int)status);
    printf("----->connect_status_callback_func: %d\n", status);
 }

void wifi_status_callback_func(WPA_WIFI_STATUS_E status)
{
    printf("----->wifi_status_callback_func: %d\n", status);
}
//文本框回调
static void textarea_event_cb(lv_event_t *e)
{
    // 1. 获取当前点击的输入框
    lv_obj_t *ta = lv_event_get_target(e);
    // 2. 获取键盘对象
    lv_obj_t *kb = lv_event_get_user_data(e);
    // 3. 将键盘绑定到当前输入框
    lv_keyboard_set_textarea(kb, ta);
    // 4. 显示键盘
    lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
}
//键盘回调
static void keyboard_event_cb(lv_event_t *e)
{
    lv_obj_t *kb = lv_event_get_target(e);

     // 获取账号和密码
    const char *name = lv_textarea_get_text(id_ta);
    const char *psw = lv_textarea_get_text(pw_ta);

    // 调用封装好的WiFi连接函数
    connect_wifi(name, psw);
    // 收起键盘
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);

}
//定时器回调
static void wifi_status_timer_cb(lv_timer_t *timer)
{
    if (wifi_status_label == NULL) {
        return;
    }

    int status = atomic_load(&wifi_connect_status);

    switch (status)
    {
        case WPA_WIFI_INACTIVE:
            lv_label_set_text(wifi_status_label, "未启动");
            break;

        case WPA_WIFI_SCANNING:
            lv_label_set_text(wifi_status_label, "正在扫描");
            break;

        case WPA_WIFI_DISCONNECT:
            ntp_sync_started = 0;
            wifi_status = 0;
            lv_label_set_text(wifi_status_label, "未连接");
            break;

        case WPA_WIFI_CONNECT:
         // 连接成功后，只启动一次 NTP 校时
            if (!ntp_sync_started)
            {
            ntp_sync_started = 1;

            system("ntpd -n -q -p ntp.aliyun.com >/tmp/ntpd.log 2>&1 &");

            printf("NTP time synchronization started\n");
            }
            wifi_status = 1;
            lv_label_set_text(wifi_status_label, "连接成功");
            break;

        case WPA_WIFI_WRONG_KEY:
            lv_label_set_text(wifi_status_label, "密码错误");
            break;

        default:
            lv_label_set_text(wifi_status_label, "未知状态");
            break;
    }

    lv_obj_clear_flag(wifi_status_label, LV_OBJ_FLAG_HIDDEN);
}
static lv_obj_t *init_back_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,400,50);
     com_style_init(cont);
    lv_obj_align(cont,LV_ALIGN_TOP_LEFT,0,10);

    lv_obj_t *img_back= lv_img_create(cont);
    lv_img_set_src(img_back,GET_IMAGE_PATH("icon_back.png"));
    lv_obj_align(img_back,LV_ALIGN_OUT_LEFT_MID,10,0);

    lv_obj_t *img_setting= lv_img_create(cont);
    lv_img_set_src(img_setting,GET_IMAGE_PATH("icon_wifi.png"));
    lv_obj_align_to(img_setting,img_back,LV_ALIGN_OUT_RIGHT_MID,15,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"WIFI设置");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,5,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_func,LV_EVENT_CLICKED,NULL);
    return cont;
}

static lv_obj_t *init_pw(lv_obj_t *parent,const char *img_name,const char* str,lv_obj_t **ta)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_align(cont,LV_ALIGN_OUT_LEFT_MID,0,0);

    lv_obj_t *img= lv_img_create(cont);
    lv_img_set_src(img,img_name);
    lv_obj_align(img,LV_ALIGN_OUT_LEFT_MID,0,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,20);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,str);
    lv_obj_align_to(label,img,LV_ALIGN_OUT_RIGHT_MID,5,-1);

    lv_obj_t * ta_out = lv_textarea_create(cont);
    lv_textarea_set_one_line(ta_out, true);
    lv_obj_align_to(ta_out,label,LV_ALIGN_OUT_RIGHT_MID,0,7);
    //传参数回去
    *ta = ta_out;
    return cont;
}

static lv_obj_t *init_pw_view(lv_obj_t *parent)
{

    lv_obj_t * cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_set_flex_flow(cont,LV_FLEX_FLOW_COLUMN);
    init_pw(cont,GET_IMAGE_PATH("id.png"),"WIFI账号:",&id_ta);
    init_pw(cont,GET_IMAGE_PATH("clock.png"),"WIFI密码:",&pw_ta);

    lv_obj_t *kb = lv_keyboard_create(lv_scr_act());
    lv_obj_set_size(kb,600, 280);
    lv_obj_set_style_bg_opa(kb, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_opa(kb, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(kb, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_add_event_cb(kb, keyboard_event_cb, LV_EVENT_READY, NULL);

    //创建后先隐藏键盘
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(id_ta,textarea_event_cb,LV_EVENT_CLICKED,kb);
    lv_obj_add_event_cb(pw_ta,textarea_event_cb,LV_EVENT_CLICKED,kb);

    return cont;
}

void init_page_wifi()
{

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));
    com_style_init(cont);
    lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_3.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);
    lv_obj_t *back = init_back_view(cont);

    //显示wifi的文本
    wifi_status_label = lv_label_create(cont);
    obj_font_set( wifi_status_label,FONT_TYPE_CN,40);
    lv_obj_set_style_text_color( wifi_status_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_obj_align(wifi_status_label,LV_ALIGN_RIGHT_MID,-20,0);
    lv_obj_add_flag(wifi_status_label, LV_OBJ_FLAG_HIDDEN);
    lv_label_set_text( wifi_status_label,"ing...");
    //创建定时器
    wifi_page_timer = lv_timer_create(wifi_status_timer_cb, 300, NULL);
    lv_obj_t *pw = init_pw_view(cont);
    lv_obj_align_to(pw,back,LV_ALIGN_OUT_BOTTOM_MID,0,15);

}
