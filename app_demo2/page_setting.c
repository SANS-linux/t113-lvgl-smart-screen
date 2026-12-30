#include "page_conf.h"
#include "em_hal_audio.h"

static void lv_event_cb_func(lv_event_t *e)
{
    printf("click is ok\n");
    delete_current_page();
    init_page_main();
}

typedef struct
{
    int type;
    char *img_url;
    char name[10];
    int value;
}system_setting_info_t;

static system_setting_info_t info[2] =
{
    {0,GET_IMAGE_PATH("icon_brightness.png"),"亮度",0},
    {1,GET_IMAGE_PATH("icon_volume.png"),"音量",0},
};
//音量回调
static void volume_slider_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    /* 获取被操作的滑块 */
    lv_obj_t *slider = lv_event_get_target(e);

    /* 获取注册时传进来的百分比标签 */
    lv_obj_t *label = lv_event_get_user_data(e);

    /* 读取当前滑块数值 */
    int volume = lv_slider_get_value(slider);

    /* 显示百分比 */
    lv_label_set_text_fmt(label, "%d%%", volume);

    /* 松手时，才调用底层接口 */
    if (code == LV_EVENT_RELEASED) {
        em_set_audio_vol(volume);
    }
}
//返回背景设置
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
    lv_img_set_src(img_setting,GET_IMAGE_PATH("icon_setting.png"));
    lv_obj_align_to(img_setting,img_back,LV_ALIGN_OUT_RIGHT_MID,15,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,"系统设置");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,5,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_func,LV_EVENT_CLICKED,NULL);
}
//滑块回调
static void slider_event_cb(lv_event_t * e)
{

    lv_obj_t * slider = lv_event_get_target(e);
    //拿到滑块的当前值
    int value = (int)lv_slider_get_value(slider);
    //拿到传进来的标签指针好重新写值
    lv_obj_t *label = (lv_obj_t*)lv_event_get_user_data(e);
    lv_label_set_text_fmt(label,"%d%%",value);
   em_hal_brightness_set_value(value);

}
//滑块设置
static lv_obj_t *init_slider(lv_obj_t *parent,int type)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,600,50);
     com_style_init(cont);

    lv_obj_t *icon= lv_img_create(cont);
    lv_img_set_src(icon,info[type].img_url);
    lv_obj_align(icon,LV_ALIGN_LEFT_MID,20,0);

    lv_obj_t *label = lv_label_create(cont);
    obj_font_set(label,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(label,info[type].name);
    lv_obj_align_to(label,icon,LV_ALIGN_OUT_RIGHT_MID,15,-10);

    lv_obj_t *slider = lv_slider_create(cont);
    lv_obj_align_to(slider,label,LV_ALIGN_OUT_RIGHT_MID,37,5);

    lv_obj_t *value = lv_label_create(cont);
    obj_font_set(value,FONT_TYPE_CN,24);
    lv_obj_set_style_text_color(value,lv_color_hex(0xffffff),LV_PART_MAIN);
    //滑块没动的时候显示的
    lv_label_set_text_fmt(value,"%d%%",info[type].value);
    lv_obj_align_to(value,slider,LV_ALIGN_OUT_RIGHT_MID,15,-5);

    lv_slider_set_range(slider, 0, 100);

    if (type == 0) {
         /* 1. 读取当前实际亮度 */
        int brightness = em_hal_brightness_get_value();

        if (brightness < 0) brightness = 0;
        if (brightness > 100) brightness = 100;

        /* 2. 恢复滑块位置 */
        lv_slider_set_value(slider, brightness, LV_ANIM_OFF);

        /* 3. 恢复百分比文字 */
        lv_label_set_text_fmt(value, "%d%%", brightness);

        /* 4. 注册拖动回调 */
        lv_obj_add_event_cb(slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, value);

        } else {
        /* 音量：进入页面时读取当前值 */
        int volume = em_get_audio_vol();

        /* 保证显示值落在滑块范围内 */
        if (volume < 0) volume = 0;
        if (volume > 100) volume = 100;

        lv_slider_set_value(slider, volume, LV_ANIM_OFF);
        lv_label_set_text_fmt(value, "%d%%", volume);

        /* 拖动时更新文字 */
        lv_obj_add_event_cb(slider, volume_slider_event_cb,
                           LV_EVENT_VALUE_CHANGED, value);

        /* 松手时设置音量 */
        lv_obj_add_event_cb(slider, volume_slider_event_cb,
                           LV_EVENT_RELEASED, value);
}
    return cont;
}
//滑块界面
 static lv_obj_t *init_slider_view(lv_obj_t *parent)
{
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
     com_style_init(cont);

    init_slider(cont,0);
    init_slider(cont,1);

    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cont,50,LV_PART_MAIN);
    return cont;
}

void init_page_setting()
{

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));
    com_style_init(cont);
     lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_system_setting.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);
    init_back_view(cont);
    lv_obj_t * slider_view = init_slider_view(cont);
    lv_obj_center(slider_view);

}
