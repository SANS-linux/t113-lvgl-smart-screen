#include "page_conf.h"

static lv_obj_t *roller1;
static lv_obj_t *roller2;
static lv_obj_t *roller3;

//返回回调
static void lv_event_cb_func(lv_event_t *e)
{
    printf("click is ok\n");
    delete_current_page();
    init_page_main();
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

//开关回调
static void btn_sw_event_cb_func(lv_event_t * e){
     lv_event_code_t code = lv_event_get_code(e);
     if (code != LV_EVENT_VALUE_CHANGED)
        return;

    lv_obj_t *sw = lv_event_get_target(e);

    // 判断开关是否打开
    if (lv_obj_has_state(sw, LV_STATE_CHECKED))
    {
        alarm_enabled = 1;

        printf("闹钟已开启\n");
    }
    else
    {
        alarm_enabled = 0;

        printf("闹钟已关闭\n");
    }
}

//滚轮回调获取分钟秒数
static void event_handler1(lv_event_t * e)
{

    alarm_hour = lv_roller_get_selected(roller1);

}

static void event_handler2(lv_event_t * e)
{

    alarm_minute = lv_roller_get_selected(roller2);

}
static void event_handler3(lv_event_t * e)
{

    alarm_date = lv_roller_get_selected(roller3);

}
//返回界面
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
    lv_label_set_text(label,"闹铃设置");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,10,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_func,LV_EVENT_CLICKED,NULL);
    return cont;
}
//选项设置
static lv_obj_t * init_alarm_setting_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    com_style_init(cont);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont,
    LV_FLEX_ALIGN_CENTER,  // 主轴居中
    LV_FLEX_ALIGN_CENTER,  // 交叉轴居中
    LV_FLEX_ALIGN_CENTER);
    lv_obj_t *img_alarm= lv_img_create(cont);
    lv_img_set_src(img_alarm,GET_IMAGE_PATH("icon_alarm.png"));
    lv_obj_align(img_alarm,LV_ALIGN_LEFT_MID,0,10);

    //滚轮
    roller1 = lv_roller_create(cont);
    lv_roller_set_options(roller1, "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23", LV_ROLLER_MODE_NORMAL);
    roller_style_init(roller1);
    lv_obj_add_event_cb(roller1, event_handler1, LV_EVENT_VALUE_CHANGED, NULL);
    //字体
    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"时");

    roller2 = lv_roller_create(cont);
    lv_roller_set_options(roller2, "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59", LV_ROLLER_MODE_NORMAL);
    roller_style_init(roller2);
    lv_obj_add_event_cb(roller2, event_handler2, LV_EVENT_VALUE_CHANGED, NULL);

    //字体
    lv_obj_t *label1 = lv_label_create(cont);
    obj_font_set(label1,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label1,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label1,"分");

    roller3 = lv_roller_create(cont);
    lv_roller_set_options(roller3, "每天\n工作日\n周末", LV_ROLLER_MODE_NORMAL);
    roller_style_init(roller3);
    lv_obj_add_event_cb(roller3, event_handler3, LV_EVENT_VALUE_CHANGED, NULL);
    //字体
    lv_obj_t *label2 = lv_label_create(cont);
    obj_font_set(label2,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label2,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label2,"重复");

    //开关
    lv_obj_t * sw = lv_switch_create(cont);
    lv_obj_set_style_bg_color(sw, lv_color_hex(0x00FF00), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_clear_state(sw,LV_STATE_FOCUS_KEY);
    //如果是enable额度==1，才使得开关打开，保持上次设置
    if (alarm_enabled)
    {
    lv_obj_add_state(sw, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(sw, btn_sw_event_cb_func, LV_EVENT_ALL, NULL);

    //微调
    lv_obj_set_style_translate_y(label, -5, 0);
    lv_obj_set_style_translate_y(label1,-5, 0);
    lv_obj_set_style_translate_y(img_alarm, 5, 0);

    // 恢复之前选择的时间和重复模式
    lv_roller_set_selected(roller1, alarm_hour, LV_ANIM_OFF);
    lv_roller_set_selected(roller2, alarm_minute, LV_ANIM_OFF);
    lv_roller_set_selected(roller3, alarm_date, LV_ANIM_OFF);
    return cont;
}

void init_page_alarm()
{

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));

    com_style_init(cont);

    lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_tomato_time.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);

    lv_obj_t * back = init_back_view(cont);

    lv_obj_t *alarm_time =init_alarm_setting_view(cont);
    lv_obj_align(alarm_time, LV_ALIGN_CENTER, 0, 0);

}
