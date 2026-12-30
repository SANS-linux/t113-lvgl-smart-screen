#include "page_conf.h"
#include <stdlib.h>

static lv_obj_t *study_roller;
static lv_obj_t *rest_roller;
static lv_obj_t *rount_roller;

//返回回调
static void lv_event_cb_backfunc(lv_event_t *e)
{
    printf("click is ok\n");
    delete_current_page();
    init_page_main();
}
//
static void lv_event_cb_settingfunc(lv_event_t *e)
{

    char buf[16];
    lv_roller_get_selected_str(study_roller,buf,sizeof(buf));

    int study_seconds = atoi(buf) * 60;
    lv_roller_get_selected_str(rest_roller,buf,sizeof(buf));

    int rest_seconds = atoi(buf) * 60;
    lv_roller_get_selected_str(rount_roller,buf,sizeof(buf));
    int rount = atoi(buf);

    delete_current_page();
    tomato_page_run(study_seconds,rest_seconds,rount);
}

//滚轮设置
static void roller_style_init(lv_obj_t *roller)
{
    // 主体背景、文字、边框
    lv_obj_set_style_bg_color(roller, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_color(roller, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_border_width(roller, 0, LV_PART_MAIN);

    // 选中区域样式
    lv_obj_set_style_bg_color(roller, lv_color_hex(0x000000), LV_PART_SELECTED);
    lv_obj_set_style_text_color(roller, lv_color_hex(0xffffff), LV_PART_SELECTED);

    // 字体设置
    const lv_font_t *select_font = get_font(FONT_TYPE_CN, 30);
    const lv_font_t *unselect_font = get_font(FONT_TYPE_CN, 20);

    lv_obj_set_style_text_font(roller, select_font, LV_PART_SELECTED);
    lv_obj_set_style_text_font(roller, unselect_font, LV_PART_MAIN);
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
    lv_img_set_src(img_setting,GET_IMAGE_PATH("icon_tomato.png"));
    lv_obj_align_to(img_setting,img_back,LV_ALIGN_OUT_RIGHT_MID,15,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"番茄时钟设置");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,10,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_backfunc,LV_EVENT_CLICKED,NULL);
    return cont;
}
static lv_obj_t * init_tomato_setting_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    com_style_init(cont);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont,
    LV_FLEX_ALIGN_CENTER,  // 主轴居中
    LV_FLEX_ALIGN_CENTER,  // 交叉轴居中
    LV_FLEX_ALIGN_CENTER);

    lv_obj_t *img_clock= lv_img_create(cont);
    lv_img_set_src(img_clock,GET_IMAGE_PATH("icon_clock.png"));
    lv_obj_align(img_clock,LV_ALIGN_LEFT_MID,0,0);

    lv_obj_t *label1= lv_label_create(cont);
    obj_font_set(label1,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label1,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label1,"学习时长:");

    //滚轮
    study_roller = lv_roller_create(cont);
    lv_roller_set_options(study_roller,
    "1min\n"
    "20min\n"
    "25min\n"
    "30min\n"
    "40min\n"
    "45min\n"
    "50min\n"
    "60min\n"
    "90min",
    LV_ROLLER_MODE_INFINITE);
    roller_style_init(study_roller);

    lv_obj_t *img_clock1= lv_img_create(cont);
    lv_img_set_src(img_clock1,GET_IMAGE_PATH("icon_clock.png"));

    lv_obj_t *label2= lv_label_create(cont);
    obj_font_set(label2,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label2,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label2,"休息时长:");

    rest_roller = lv_roller_create(cont);
    lv_roller_set_options(rest_roller,
    "1min\n"
    "10min\n"
    "15min\n"
    "20min\n"
    "25min\n"
    "30min",
    LV_ROLLER_MODE_INFINITE);
    roller_style_init(rest_roller);

    lv_obj_t *label3= lv_label_create(cont);
    obj_font_set(label3,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label3,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label3,"轮次:");

    rount_roller = lv_roller_create(cont);
    lv_roller_set_options(rount_roller,
    "1\n"
    "2\n"
    "3\n"
    "4\n"
    "5\n"
    "6",
    LV_ROLLER_MODE_INFINITE);
    roller_style_init(rount_roller);

    lv_obj_t *btn = lv_btn_create(cont);
    lv_obj_t * btn_label = lv_label_create(btn);
    obj_font_set(btn_label,FONT_TYPE_CN,24);
    lv_label_set_recolor(btn_label,true);
    lv_label_set_text(btn_label,"#ffffff 开始学习#");
    lv_obj_set_size(btn,132,59);
    lv_obj_align(btn_label,LV_ALIGN_CENTER,0,-5);
    lv_obj_add_event_cb(btn,lv_event_cb_settingfunc,LV_EVENT_CLICKED,NULL);
    //微调
    lv_obj_set_style_translate_y(img_clock, 5, 0);
    lv_obj_set_style_translate_y(img_clock1, 5, 0);
    return cont;
}

void init_page_tomato(void)
{
    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));
    com_style_init(cont);
    lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_2.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);

    init_back_view(cont);
    lv_obj_t *setting = init_tomato_setting_view(cont);
    lv_obj_align(setting, LV_ALIGN_CENTER, 0, 0);

}
