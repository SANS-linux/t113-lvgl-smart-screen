#include "page_conf.h"

static void btn_click_event_cb_func(lv_event_t *e)
{
     lv_obj_t *act_scr = lv_layer_top();
     lv_obj_clean(act_scr);
}

static lv_obj_t * init_msg_view(lv_obj_t * parent)
{
    lv_obj_t *cont = lv_obj_create(lv_layer_top());
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    com_style_init(cont);
    lv_obj_center(cont);
    lv_obj_t *img_alarm= lv_img_create(cont);
    lv_img_set_src(img_alarm,GET_IMAGE_PATH("icon_alarm.png"));
    lv_obj_align(img_alarm,LV_ALIGN_TOP_MID,0,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,20);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"嘿，闹铃时间到了");
    lv_obj_align_to(label,img_alarm,LV_ALIGN_OUT_BOTTOM_MID,0,20);

    lv_obj_t * btn = lv_btn_create(cont);
    lv_obj_t * btn_label = lv_label_create(btn);

    obj_font_set(btn_label,FONT_TYPE_CN,20);
    lv_label_set_recolor(btn_label,true);
    lv_label_set_text(btn_label,"#ffffff 确定#");
    lv_obj_set_size(btn,132,59);
    lv_obj_align_to(btn,label,LV_ALIGN_OUT_BOTTOM_MID,0,50);
    lv_obj_align(btn_label,LV_ALIGN_CENTER,0,0);
    lv_obj_add_event_cb(btn, btn_click_event_cb_func,LV_EVENT_CLICKED,NULL);

}

void init_page_dialog()
{
    lv_obj_t *cont = lv_obj_create(lv_layer_top());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));

    com_style_init(cont);
    init_msg_view(cont);
}
