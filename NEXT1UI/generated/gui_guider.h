/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"


typedef struct
{
  
	lv_obj_t *Home;
	bool Home_del;
	lv_obj_t *Home_line_1;
	lv_obj_t *Home_line_2;
	lv_obj_t *Home_cont_box;
	lv_obj_t *Home_label_tit;
	lv_obj_t *Home_cont_current;
	lv_obj_t *Home_label_num;
	lv_obj_t *Home_label_standar;
	lv_obj_t *Home_cont_highest;
	lv_obj_t *Home_label_w;
	lv_obj_t *Home_label_highest_num;
	lv_obj_t *Home_cont_low;
	lv_obj_t *Home_label_low;
	lv_obj_t *Home_label_low_num;
	lv_obj_t *Home_btn_more;
	lv_obj_t *Home_btn_more_label;
	lv_obj_t *Home_cont_temp;
	lv_obj_t *Home_img_temp;
	lv_obj_t *Home_spinner_temp;
	lv_obj_t *Home_cont_logo;
	lv_obj_t *Home_img_logo;
	lv_obj_t *Home_cont_lux;
	lv_obj_t *Home_img_lux;
	lv_obj_t *Home_spinner_lux;
	lv_obj_t *Home_cont_humidity;
	lv_obj_t *Home_img_hum;
	lv_obj_t *Home_spinner_humi;
	lv_obj_t *Home_cont_hour;
	lv_obj_t *Home_label_hour;
	lv_obj_t *Home_cont_agriculture;
	lv_obj_t *Home_spinner_agrigulture;
	lv_obj_t *Home_label_agriculture;
	lv_obj_t *Home_img_dot_move;
	lv_obj_t *Home_img_dot_move_2;
	lv_obj_t *Home_img_dot_move_3;
	lv_obj_t *Home_img_dot_move_4;
	lv_obj_t *Control;
	bool Control_del;
	lv_obj_t *Control_cont_right;
	lv_obj_t *Control_cont_temp;
	lv_obj_t *Control_label_temp_bak;
	lv_obj_t *Control_label_temp_progress;
	lv_obj_t *Control_label_temp;
	lv_obj_t *Control_label_unit;
	lv_obj_t *Control_sw_air;
	lv_obj_t *Control_label_s_temp_unit;
	lv_obj_t *Control_label_s_temp;
	lv_obj_t *Control_scale_temp;
	lv_obj_t *Control_slider_temp;
	lv_obj_t *Control_label_temp_w;
	lv_obj_t *Control_bar_temp;
	lv_obj_t *Control_cont_humidity;
	lv_obj_t *Control_label_humi_bak;
	lv_obj_t *Control_label_humi_progress;
	lv_obj_t *Control_label_humi;
	lv_obj_t *Control_label_humi_unit;
	lv_obj_t *Control_img_humi;
	lv_obj_t *Control_sw_humidity;
	lv_obj_t *Control_label_s_hum_unit;
	lv_obj_t *Control_label_s_hum;
	lv_obj_t *Control_label_humidity_nul;
	lv_obj_t *Control_scale_humi;
	lv_obj_t *Control_slider_humidity;
	lv_obj_t *Control_cont_lux;
	lv_obj_t *Control_label_lux_bak;
	lv_obj_t *Control_label_lux_progress;
	lv_obj_t *Control_label_lux_num;
	lv_obj_t *Control_label_lux;
	lv_obj_t *Control_img_lux;
	lv_obj_t *Control_sw_solar;
	lv_obj_t *Control_label_s_solar_unit;
	lv_obj_t *Control_label_s_solar;
	lv_obj_t *Control_label_solar_nul;
	lv_obj_t *Control_scale_solar;
	lv_obj_t *Control_slider_solar;
	lv_obj_t *Control_cont_outer;
	lv_obj_t *Control_label_title_temp;
	lv_obj_t *Control_label_o;
	lv_obj_t *Control_label_sunny;
	lv_obj_t *Control_label_low;
	lv_obj_t *Control_label_to;
	lv_obj_t *Control_label_high;
	lv_obj_t *Control_label_unit_tit;
	lv_obj_t *Control_label_status;
	lv_obj_t *Control_digital_clock;
	lv_obj_t *Control_label_outer;
	lv_obj_t *Control_datetext;
	lv_obj_t *Control_img_windy;
	lv_obj_t *Control_line_point;
	lv_obj_t *Control_btn_home;
	lv_obj_t *Control_btn_home_label;
	lv_obj_t *Control_img_dot;
	lv_obj_t *Control_img_top;
	lv_obj_t *Control_img_bottom;
	lv_obj_t *Control_img_border_lt;
	lv_obj_t *Control_img_border_lb;
	lv_obj_t *Control_img_border_rb;
	lv_obj_t *Control_img_border_rt;
	lv_obj_t *Control_img_dot_t;
	lv_obj_t *Control_img_dot_b;
	lv_obj_t *Monitor;
	bool Monitor_del;
	lv_obj_t *Monitor_cont_box;
	lv_obj_t *Monitor_cont_temp;
	lv_obj_t *Monitor_chart_temp;
	lv_chart_series_t *Monitor_chart_temp_0;
	lv_chart_series_t *Monitor_chart_temp_1;
	lv_obj_t *Monitor_label_l_22;
	lv_obj_t *Monitor_label_h_22;
	lv_obj_t *Monitor_label_h_23;
	lv_obj_t *Monitor_label_l_23;
	lv_obj_t *Monitor_label_l_24;
	lv_obj_t *Monitor_label_l_25;
	lv_obj_t *Monitor_label_h_25;
	lv_obj_t *Monitor_label_h_24;
	lv_obj_t *Monitor_label_l_28;
	lv_obj_t *Monitor_label_h_28;
	lv_obj_t *Monitor_label_h_27;
	lv_obj_t *Monitor_label_l_27;
	lv_obj_t *Monitor_label_l_26;
	lv_obj_t *Monitor_label_h_26;
	lv_obj_t *Monitor_btn_low;
	lv_obj_t *Monitor_btn_low_label;
	lv_obj_t *Monitor_btn_high;
	lv_obj_t *Monitor_btn_high_label;
	lv_obj_t *Monitor_cont_hum;
	lv_obj_t *Monitor_label_hum;
	lv_obj_t *Monitor_img_hum;
	lv_obj_t *Monitor_label_hum_23;
	lv_obj_t *Monitor_img_hum_23;
	lv_obj_t *Monitor_label_hum_24;
	lv_obj_t *Monitor_img_hum_24;
	lv_obj_t *Monitor_label_hum_25;
	lv_obj_t *Monitor_img_hum_25;
	lv_obj_t *Monitor_label_hum_26;
	lv_obj_t *Monitor_img_hum_26;
	lv_obj_t *Monitor_label_hum_27;
	lv_obj_t *Monitor_img_hum_27;
	lv_obj_t *Monitor_label_hum_28;
	lv_obj_t *Monitor_img_hum_28;
	lv_obj_t *Monitor_cont_date;
	lv_obj_t *Monitor_label_22;
	lv_obj_t *Monitor_label_23;
	lv_obj_t *Monitor_label_24;
	lv_obj_t *Monitor_label_25;
	lv_obj_t *Monitor_label_26;
	lv_obj_t *Monitor_label_27;
	lv_obj_t *Monitor_label_28;
	lv_obj_t *Monitor_cont_lux;
	lv_obj_t *Monitor_label_lux;
	lv_obj_t *Monitor_img_lux;
	lv_obj_t *Monitor_label_lux_23;
	lv_obj_t *Monitor_img_lux_23;
	lv_obj_t *Monitor_label_lux_24;
	lv_obj_t *Monitor_img_lux_24;
	lv_obj_t *Monitor_label_lux_25;
	lv_obj_t *Monitor_img_lux_25;
	lv_obj_t *Monitor_label_lux_26;
	lv_obj_t *Monitor_img_lux_26;
	lv_obj_t *Monitor_label_lux_27;
	lv_obj_t *Monitor_img_lux_27;
	lv_obj_t *Monitor_label_lux_28;
	lv_obj_t *Monitor_img_lux_28;
	lv_obj_t *Monitor_btn_home;
	lv_obj_t *Monitor_btn_home_label;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_screen_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, uint32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                  uint32_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                  lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_completed_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_bottom_layer(void);

void setup_ui(lv_ui *ui);

void video_play(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;


void setup_scr_Home(lv_ui *ui);
void setup_scr_Control(lv_ui *ui);
void setup_scr_Monitor(lv_ui *ui);

LV_IMAGE_DECLARE(_home_info_RGB565A8_350x225);

LV_IMAGE_DECLARE(_circle_2_RGB565A8_147x147);
LV_IMAGE_DECLARE(_temp_RGB565A8_48x60);
LV_IMAGE_DECLARE(_logo_RGB565A8_86x30);

LV_IMAGE_DECLARE(_circle_3_RGB565A8_99x99);
LV_IMAGE_DECLARE(_solar_RGB565A8_54x54);
LV_IMAGE_DECLARE(_humidity_RGB565A8_50x52);

LV_IMAGE_DECLARE(_circle_RGB565A8_207x207);
LV_IMAGE_DECLARE(_dot_RGB565A8_45x45);

LV_IMAGE_DECLARE(_sw_disable_RGB565A8_30x30);

LV_IMAGE_DECLARE(_sw_RGB565A8_30x30);

LV_IMAGE_DECLARE(_barver_RGB565A8_183x36);

LV_IMAGE_DECLARE(_barver_active_RGB565A8_183x36);

LV_IMAGE_DECLARE(_bar_knobver_RGB565A8_46x46);

LV_IMAGE_DECLARE(_temp_RGB565A8_40x39);
LV_IMAGE_DECLARE(_humidity_RGB565A8_33x36);

LV_IMAGE_DECLARE(_bar_knobver_hum_RGB565A8_46x46);
LV_IMAGE_DECLARE(_solar_RGB565A8_45x45);

LV_IMAGE_DECLARE(_bar_knobver_lux_RGB565A8_46x46);
LV_IMAGE_DECLARE(_windy_RGB565A8_41x27);
LV_IMAGE_DECLARE(_dot_RGB565A8_60x60);
LV_IMAGE_DECLARE(_brder_RGB565A8_34x34);
LV_IMAGE_DECLARE(_brder_right_RGB565A8_34x34);
LV_IMAGE_DECLARE(_brder_b_RGB565A8_34x34);
LV_IMAGE_DECLARE(_dot_RGB565A8_225x15);
LV_IMAGE_DECLARE(_dot_RGB565A8_333x16);
LV_IMAGE_DECLARE(_light_RGB565A8_39x39);

LV_FONT_DECLARE(lv_font_LiberationSans_21)
LV_FONT_DECLARE(lv_font_LiberationSans_42)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_30)
LV_FONT_DECLARE(lv_font_LiberationSans_19)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_27)
LV_FONT_DECLARE(lv_font_LiberationSans_30)
LV_FONT_DECLARE(lv_font_LiberationSans_24)
LV_FONT_DECLARE(lv_font_LiberationSans_45)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_19)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_18)
LV_FONT_DECLARE(lv_font_LiberationSans_18)
LV_FONT_DECLARE(lv_font_Amiko_Regular_15)
LV_FONT_DECLARE(lv_font_LiberationSans_15)
LV_FONT_DECLARE(lv_font_Antonio_Regular_75)
LV_FONT_DECLARE(lv_font_LiberationSans_27)
LV_FONT_DECLARE(lv_font_LiberationSans_22)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_22)


#ifdef __cplusplus
}
#endif
#endif
