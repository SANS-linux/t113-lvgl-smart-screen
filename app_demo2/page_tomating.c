#include "page_conf.h"
#include <string.h>

typedef struct {
    int study_seconds;      // 学习总时长
    int rest_seconds;       // 休息总时长
    int remaining_seconds;  // 当前剩余时间
    int is_study;           // 1：学习，0：休息
    int is_running;         // 1：运行，0：暂停或未开始
    int total_rounds;              //运行的轮次
    int current_round;            //目前运行的轮次
} tomato_state_t;

static tomato_state_t tomato;
lv_timer_t * tomato_timer = NULL;
lv_obj_t *study_count;
lv_obj_t *rest_count;
lv_obj_t *btn_label;
lv_obj_t *round_label;

// 确认结束后的处理函数
static void end_tomato_async(void *user_data)
{
    // 停止计时
    tomato.is_running = 0;

    if (tomato_timer != NULL)
    {
        lv_timer_del(tomato_timer);
        tomato_timer = NULL;
    }

    // 返回设置页面
    delete_current_page();
    init_page_tomato();
}

// 弹窗按钮回调
static void end_confirm_cb(lv_event_t *e)
{
    lv_obj_t *mbox = lv_event_get_current_target(e);

    const char *txt = lv_msgbox_get_active_btn_text(mbox);

    if (strcmp(txt, "取消") == 0)
    {
        // 只关闭弹窗，不改变计时状态
        lv_msgbox_close_async(mbox);
    }
    else if (strcmp(txt, "确认结束") == 0)
    {
        // 延迟执行页面切换，避免在当前事件处理中
        // 直接删除事件源所在的对象树
        lv_async_call(end_tomato_async, NULL);
    }
}
//定时器回调函数
static void refresh_timer_cb_func(lv_timer_t * timer)
{
       // 1. 暂停时不计时
    if (!tomato.is_running)
        return;

    // 2. 递减当前剩余时间
    if (tomato.remaining_seconds > 0)
        tomato.remaining_seconds--;

    // 3. 当前阶段还没结束，只更新显示
    if (tomato.remaining_seconds > 0)
    {
        if (tomato.is_study)
        {
            lv_label_set_text_fmt(study_count, "%02d:%02d",
                tomato.remaining_seconds / 60,
                tomato.remaining_seconds % 60);
        }
        else
        {
            lv_label_set_text_fmt(rest_count, "%02d:%02d",
                tomato.remaining_seconds / 60,
                tomato.remaining_seconds % 60);
        }

        return;
    }

    // 4. 学习结束，进入休息
    if (tomato.is_study)
    {
        tomato.is_study = 0;
        tomato.remaining_seconds = tomato.rest_seconds;

        lv_label_set_text(study_count, "00:00");
        lv_label_set_text_fmt(rest_count, "%02d:%02d",
            tomato.remaining_seconds / 60,
            tomato.remaining_seconds % 60);

        return;
    }

    // 5. 休息结束，判断是否完成全部轮次
    lv_label_set_text(rest_count, "00:00");

    if (tomato.current_round >= tomato.total_rounds)
    {
        tomato.is_running = 0;
         if (tomato_timer!= NULL)
    {
        lv_timer_del(tomato_timer);
        tomato_timer = NULL;
    }
        delete_current_page();
        page_tomato_end();
        return;
    }

    // 6. 开始下一轮学习
    tomato.current_round++;
    tomato.is_study = 1;
    tomato.remaining_seconds = tomato.study_seconds;

    lv_label_set_text_fmt(study_count, "%02d:%02d",
        tomato.remaining_seconds / 60,
        tomato.remaining_seconds % 60);
    lv_label_set_text_fmt(round_label,"第%d/%d轮:",tomato.current_round,tomato.total_rounds);

}

// 创建确认弹窗
static void show_end_confirm(void)
{
    static const char *btns[] = {"取消","确认结束",""};
    lv_obj_t *mbox = lv_msgbox_create(lv_scr_act(), "结束计时","确定要结束本次番茄钟吗？",btns,false );
    //获取字库
    lv_font_t *font = get_font(FONT_TYPE_CN, 24);
    // 设置弹窗标题字体
    lv_obj_set_style_text_font( lv_msgbox_get_title(mbox),font,LV_PART_MAIN);

    //设置弹窗正文的中文字体
    lv_obj_set_style_text_font(lv_msgbox_get_text(mbox),font,LV_PART_MAIN);

    // 设置弹窗按钮的字体
    lv_obj_t *btns_obj = lv_msgbox_get_btns(mbox);

    lv_obj_set_style_text_font(btns_obj,font,LV_PART_MAIN);

    lv_obj_set_style_text_font( btns_obj, font,LV_PART_ITEMS);

    lv_obj_add_event_cb(mbox, end_confirm_cb,LV_EVENT_VALUE_CHANGED,NULL);

    // 设置弹窗宽度
    lv_obj_set_width(mbox, 360);

    // 设置弹窗内部边距
    lv_obj_set_style_pad_all(mbox, 16, LV_PART_MAIN);

    // 取消按钮，宽度比例为 1
    lv_btnmatrix_set_btn_width(btns_obj, 0, 1);

    // 确认结束按钮，宽度比例为 2
    lv_btnmatrix_set_btn_width(btns_obj, 1, 1);
    lv_obj_set_width(btns_obj, LV_PCT(100));
    lv_obj_set_style_pad_column(btns_obj, 20, LV_PART_MAIN);
    lv_obj_center(mbox);
}
static void lv_event_cb_backfunc(lv_event_t *e)
{
     show_end_confirm();
}

static void lv_event_cb_stopfunc(lv_event_t *e)
{

    if (tomato.is_running == 1)
    {
        // 当前正在运行，点击后暂停
        tomato.is_running = 0;
        lv_label_set_text(btn_label, "继续");
    }
    else
    {
        // 当前已暂停，点击后继续
        tomato.is_running = 1;
        lv_label_set_text(btn_label, "暂停");
    }

}

static lv_obj_t * tomato_run_view(lv_obj_t * parent)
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

    lv_obj_t *study_label = lv_label_create(cont);
    obj_font_set(study_label,FONT_TYPE_CN,30);
    lv_obj_set_style_text_color(study_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(study_label,"学习倒计时:");

    study_count = lv_label_create(cont);
    obj_font_set(study_count,FONT_TYPE_CN,70);
    lv_obj_set_style_text_color(study_count,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(study_count,"00:00");

    lv_obj_t *rest_label = lv_label_create(cont);
    obj_font_set(rest_label,FONT_TYPE_CN,30);
    lv_obj_set_style_text_color(rest_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(rest_label,"休息倒计时:");

    rest_count = lv_label_create(cont);
    obj_font_set(rest_count,FONT_TYPE_CN,70);
    lv_obj_set_style_text_color(rest_count,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text(rest_count,"00:00");

    round_label = lv_label_create(cont);
    obj_font_set(round_label,FONT_TYPE_CN,30);
    lv_obj_set_style_text_color(round_label,lv_color_hex(0xffffff),LV_PART_MAIN);
    lv_label_set_text_fmt(round_label,"第1/%d轮:",tomato.total_rounds);

    lv_obj_t *btn = lv_btn_create(cont);
    btn_label = lv_label_create(btn);

    obj_font_set(btn_label,FONT_TYPE_CN,24);
    lv_label_set_recolor(btn_label,true);
    lv_label_set_text(btn_label,"#ffffff 暂停#");
    lv_obj_set_size(btn,132,59);
    lv_obj_align(btn_label,LV_ALIGN_CENTER,0,-5);
    lv_obj_add_event_cb(btn,lv_event_cb_stopfunc,LV_EVENT_CLICKED,NULL);
    //微调
    lv_obj_set_style_translate_y(img_clock, 5, 0);
    lv_obj_set_style_translate_y(rest_count, -7, 0);
    lv_obj_set_style_translate_y(study_count, -7, 0);
    lv_obj_set_style_translate_y(btn, -7, 0);

    return cont;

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
    lv_label_set_text(label,"番茄时钟进行中");
    lv_obj_align_to(label,img_setting,LV_ALIGN_OUT_RIGHT_MID,10,-5);
    lv_obj_add_flag(img_back,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(img_back,lv_event_cb_backfunc,LV_EVENT_CLICKED,NULL);

    return cont;
}

void tomato_page_run(int study_seconds,int rest_seconds,int rount)
{

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(cont,LV_PCT(100),LV_PCT(100));
    com_style_init(cont);
    lv_obj_t *img_bg= lv_img_create(cont);
    lv_img_set_src(img_bg,GET_IMAGE_PATH("bg_2.png"));
    lv_obj_align(img_bg,LV_ALIGN_RIGHT_MID,0,0);
    tomato.study_seconds = study_seconds;
    tomato.rest_seconds = rest_seconds;
    tomato.total_rounds = rount;

    tomato.current_round = 1;
    tomato.is_running = 1;
    tomato.remaining_seconds = tomato.study_seconds;
    tomato.is_study = 1;

    init_back_view(cont);
    lv_obj_t * view = tomato_run_view(cont);
    lv_obj_align(view, LV_ALIGN_CENTER, 0, 0);
     if(tomato_timer == NULL)
       tomato_timer = lv_timer_create(refresh_timer_cb_func, 1000, NULL);

}
