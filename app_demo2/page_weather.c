#include "page_conf.h"

char weather_city[64] = "huizhou";
static lv_obj_t *wea;

//返回回调
static void lv_event_cb_func(lv_event_t *e)
{
    printf("click is ok\n");
    delete_current_page();
    init_page_main();
}
//键盘回调
static void keyboard_event_cb(lv_event_t *e)
{
    lv_obj_t *kb = lv_event_get_target(e);
    const char *city = lv_textarea_get_text(wea);

    if (city == NULL || city[0] == '\0')
        return;

    snprintf(weather_city, sizeof(weather_city), "%s", city);
    printf("当前城市：%s\n", weather_city);

    // 收起键盘
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);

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
    lv_img_set_src(img_setting,GET_IMAGE_PATH("icon_city.png"));
    lv_obj_align_to(img_setting,img_back,LV_ALIGN_OUT_RIGHT_MID,15,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"城市天气设置");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,10,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_func,LV_EVENT_CLICKED,NULL);
    return cont;
}

static lv_obj_t *init_weather_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    com_style_init(cont);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont,
    LV_FLEX_ALIGN_CENTER,  // 主轴居中
    LV_FLEX_ALIGN_CENTER,  // 交叉轴居中
    LV_FLEX_ALIGN_CENTER);

    lv_obj_t *img= lv_img_create(cont);
    lv_img_set_src(img,GET_IMAGE_PATH("icon_city.png"));
    lv_obj_align(img,LV_ALIGN_LEFT_MID,0,0);

    lv_obj_t *label1= lv_label_create(cont);
    obj_font_set(label1,FONT_TYPE_CN,18);
    lv_obj_set_style_text_color(label1,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label1,"城市输入(拼音):");

    wea = lv_textarea_create(cont);
    lv_textarea_set_one_line(wea, true);
    lv_obj_align_to(wea,label1,LV_ALIGN_OUT_RIGHT_MID,0,7);

    lv_obj_t *kb = lv_keyboard_create(lv_scr_act());
    lv_obj_set_size(kb,600, 280);
    lv_obj_set_style_bg_opa(kb, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_opa(kb, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(kb, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_add_event_cb(kb, keyboard_event_cb, LV_EVENT_READY, NULL);

    //创建后先隐藏键盘
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(wea,textarea_event_cb,LV_EVENT_CLICKED,kb);

    lv_obj_set_style_translate_y(img, 5, 0);
    lv_obj_set_style_translate_x(kb, 120, 0);
    return cont;
}

void init_page_weather(void)
{
    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));
      com_style_init(cont);
    lv_obj_t *img_bg= lv_img_create(cont);

    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_weather.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);
    lv_obj_t *back = init_back_view(cont);

    lv_obj_t *weather = init_weather_view(cont);

    lv_obj_align_to(weather,back,LV_ALIGN_OUT_BOTTOM_MID,60,40);
}
