#include "page_conf.h"
#include <pthread.h>
#include "bt_manager.h"

//初始化
static int bt_conn_state = BTMG_A2DP_SINK_DISCONNECTED;
//ui刷新定时器
lv_timer_t *bt_ui_timer = NULL;
static pthread_mutex_t bt_state_lock = PTHREAD_MUTEX_INITIALIZER;
//刷新状态的label
static lv_obj_t *label1;
static lv_obj_t *label2;
//保留蓝牙开关
static bool bt_switch_on = false;
int bluetooth_status = 0;
//保存歌名
static char bt_song_title[256] = "";
//音乐状态回调
static void bt_track_cb(
    const char *addr,
    const char *title,
    const char *artist,
    const char *album,
    const char *track_num,
    const char *num_tracks,
    const char *genre,
    int duration_ms)
{
    pthread_mutex_lock(&bt_state_lock);

    snprintf(bt_song_title, sizeof(bt_song_title), "%s", title ? title : "");

    pthread_mutex_unlock(&bt_state_lock);
    printf("[歌曲] 歌名：%s，歌手：%s\n",title ? title : "暂无歌名",  artist ? artist : "暂无歌手");

}
//连接状态回调
static void bt_connection_cb(const char *addr, int state)
{
    //加锁防止条件冲突，因为读取和修改可能同时进行
    pthread_mutex_lock(&bt_state_lock);
            bt_conn_state = state;  // 保存组件传来的最新状态
            //清除旧歌名
            if (state == BTMG_A2DP_SINK_DISCONNECTED) {
             bt_song_title[0] = '\0';
            }
    pthread_mutex_unlock(&bt_state_lock);
    printf("[蓝牙] 设备：%s，连接状态：%d\n", addr ? addr : "未知", state);

}
//刷新状态
static void bt_ui_timer_cb(lv_timer_t *timer)
{
    (void)timer;

    if (label1 == NULL) {
        return;
    }
    char title_copy[256];
    /* 加锁读取连接状态，复制后立即解锁 */
    pthread_mutex_lock(&bt_state_lock);
    int state = bt_conn_state;
    snprintf(title_copy, sizeof(title_copy), "%s", bt_song_title);
    pthread_mutex_unlock(&bt_state_lock);

    const char *text;

    if (!bt_switch_on) {
        text = "状态:蓝牙未开启";
    } else {
        switch (state) {
        case BTMG_A2DP_SINK_CONNECTED:
            text = "状态:手机已连接";
            break;

        case BTMG_A2DP_SINK_CONNECTING:
            text = "状态:连接中";
            break;

        case BTMG_A2DP_SINK_DISCONNECTING:
            text = "状态:断开中";
            break;

        case BTMG_A2DP_SINK_CONNECT_FAILED:
            text = "状态:连接失败";
            break;

        default:
            text = "状态:等待手机连接";
            break;
        }
    }

    /* 已经解锁，在界面线程中更新文字 */
    lv_label_set_text(label1, text);
    if (label2!= NULL) {
    if (bt_switch_on &&state == BTMG_A2DP_SINK_CONNECTED &&  title_copy[0] != '\0')
       {
        lv_label_set_text_fmt(label2, "歌曲:%s", title_copy);
    } else {
        lv_label_set_text(label2, "歌曲:暂无歌曲");
    }
}
}
//返回回调
static void lv_event_cb_func(lv_event_t *e)
{
     if(bt_ui_timer != NULL){
        lv_timer_del(bt_ui_timer);
       bt_ui_timer = NULL;
    }
    printf("click is ok\n");
    delete_current_page();
    label1 = NULL;
    label2 = NULL;
    init_page_main();
}

/* 2. 告诉组件：连接状态变化时，请调用上面这个函数 */
static const app_bt_audio_observer_t bt_observer = {
     .on_track = bt_track_cb,
    .on_conn_state = bt_connection_cb,//连接状态通知
};

/* 3. 提供给 main.c 调用，用来登记这份通知表 */
void bluetooth_register_observer(void)
{
    app_bt_audio_set_observer(&bt_observer);
}
//开关回调
static void btn_sw_event_cb_func(lv_event_t * e)
{
    // 获取触发事件的开关
    lv_obj_t *sw = lv_event_get_target(e);

    // 读取开关当前状态
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    bt_switch_on = on;  // 保存用户选择
    if (on) {
        printf("开关打开\n");
         //蓝牙初始化

        app_bt_audio_start();
        bluetooth_status = 1;

    } else {
        printf("开关关闭\n");
        app_bt_audio_stop();
        bluetooth_status = 0;
    }
}

static void init_back_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,400,50);
     com_style_init(cont);
    lv_obj_align(cont,LV_ALIGN_TOP_LEFT,0,10);

    lv_obj_t *img_back= lv_img_create(cont);
    lv_img_set_src(img_back,GET_IMAGE_PATH("icon_back.png"));
    lv_obj_align(img_back,LV_ALIGN_OUT_LEFT_MID,10,0);

    lv_obj_t *img_setting= lv_img_create(cont);
    lv_img_set_src(img_setting,GET_IMAGE_PATH("icon_ble.png"));
    lv_obj_align_to(img_setting,img_back,LV_ALIGN_OUT_RIGHT_MID,15,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"蓝牙音箱");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,5,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_func,LV_EVENT_CLICKED,NULL);
}
static lv_obj_t *init_status_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);

    label1= lv_label_create(cont);
    obj_font_set(label1,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label1,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label1,"状态:蓝牙未开启");
    label2= lv_label_create(cont);
    obj_font_set(label2,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label2,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label2,"歌曲:暂无歌曲");
    lv_obj_set_width(label2, 400);
    //超过滚动
    lv_label_set_long_mode(label2, LV_LABEL_LONG_SCROLL_CIRCULAR);
    return cont;
}
static lv_obj_t *init_switch_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont,LV_FLEX_ALIGN_CENTER,  // 主轴居中
    LV_FLEX_ALIGN_CENTER,  // 交叉轴居中
    LV_FLEX_ALIGN_CENTER);
    lv_obj_t *label1= lv_label_create(cont);
    obj_font_set(label1,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label1,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label1,"蓝牙");
    lv_obj_t * sw = lv_switch_create(cont);
    lv_obj_center(sw);
    lv_obj_set_style_bg_color(sw, lv_color_hex(0x00FF00), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_clear_state(sw,LV_STATE_FOCUS_KEY);
    // 恢复上次保存的状态
    if (bt_switch_on) {
    lv_obj_add_state(sw, LV_STATE_CHECKED);
    } else {
    lv_obj_clear_state(sw, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(sw, btn_sw_event_cb_func,LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_set_style_translate_y(sw, 5, 0);
    return cont;
}

void init_page_bluetooth()
{

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));
    com_style_init(cont);
    init_back_view(cont);
     lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_bluetooth_280.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);
    lv_obj_t *status = init_status_view(cont);
    lv_obj_center(status);
    lv_obj_t *sw = init_switch_view(cont);
    lv_obj_align_to(sw,status, LV_ALIGN_OUT_LEFT_MID, -250, 0);
    /* 先立即刷新一次 */
    bt_ui_timer_cb(NULL);

    /* 之后每隔 300 毫秒刷新一次 */
    bt_ui_timer = lv_timer_create(bt_ui_timer_cb, 300, NULL);
}
