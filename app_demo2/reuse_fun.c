#include "page_conf.h"

static lv_style_t com_style;
//字库封装
void obj_font_set(lv_obj_t *obj,int type, uint16_t weight)
{

    lv_font_t* font = get_font(type, weight);
    if(font != NULL)
        lv_obj_set_style_text_font(obj, font, LV_PART_MAIN);
}

//通用样式

void com_style_init(lv_obj_t *obj)
{
    lv_obj_set_style_bg_color(
        obj,
        lv_color_hex(0x000000),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        obj,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_outline_width(obj, 0, LV_PART_MAIN);
}

//页面切换
void delete_current_page()
{

    lv_obj_t * act_scr = lv_scr_act();
    //获取显示屏幕对象
    lv_disp_t * d = lv_obj_get_disp(act_scr);
    //不在页面切换或者加载过程中才清除,避免页面触发过快，手指还停留着导致显示异常
    //页面加载完成后d->prev_scr会清空，d->scr_to_load会指向当前焦点界面
    if (d->prev_scr == NULL && (d->scr_to_load == NULL || d->scr_to_load == act_scr))
    {
        //则调用lv_obj_clean清掉lv_scr_act下所有对象
        lv_obj_clean(act_scr);
    }

}
