#include "page_conf.h"

static lv_timer_t *alarm_audio_timer = NULL;
//返回回调
static void lv_event_cb_backfunc(lv_event_t *e)
{
     if (alarm_audio_timer!= NULL)
        {
            lv_timer_del(alarm_audio_timer);
            alarm_audio_timer = NULL;
        }

    printf("click is ok\n");
    delete_current_page();
    init_page_alarm();
}

// 定时器回调
static void alarm_audio_cb(lv_timer_t *timer)
{
    printf("alarm_audio_cb triggered!\n");
    start_play_audio_async( GET_MUSIC_PATH("audio_finish2.wav"));

}

static lv_obj_t *init_back_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_align(cont,LV_ALIGN_TOP_LEFT,0,10);

    lv_obj_t *img_back= lv_img_create(cont);
    lv_img_set_src(img_back,GET_IMAGE_PATH("icon_back.png"));
    lv_obj_align(img_back,LV_ALIGN_OUT_LEFT_MID,10,0);

    lv_obj_t *img_setting= lv_img_create(cont);
    lv_img_set_src(img_setting,GET_IMAGE_PATH("icon_alarm.png"));
    lv_obj_align_to(img_setting,img_back,LV_ALIGN_OUT_RIGHT_MID,15,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"闹钟完成");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,10,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_backfunc,LV_EVENT_CLICKED,NULL);
    return cont;
}

void page_alarm_end(void)
{
    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));

    com_style_init(cont);

    lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_tomato_time.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);

    init_back_view(cont);
    lv_obj_t *end_label = lv_label_create(cont);
    obj_font_set(end_label,FONT_TYPE_CN,50);
    lv_obj_set_style_text_color(end_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(end_label,"闹钟到啦!!!QAQ!!");
    lv_obj_align(end_label, LV_ALIGN_CENTER, 0, 0);

    start_play_audio_async( GET_MUSIC_PATH("audio_finish2.wav"));

    alarm_audio_timer = lv_timer_create( alarm_audio_cb, 9000, NULL);

}
