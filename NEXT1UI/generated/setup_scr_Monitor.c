/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



void setup_scr_Monitor(lv_ui *ui)
{
    //Write codes Monitor
    ui->Monitor = lv_obj_create(NULL);
    lv_obj_set_size(ui->Monitor, 800, 480);
    lv_obj_set_scrollbar_mode(ui->Monitor, LV_SCROLLBAR_MODE_OFF);

    //Write style for Monitor, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Monitor, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Monitor, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Monitor, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_cont_box
    ui->Monitor_cont_box = lv_obj_create(ui->Monitor);
    lv_obj_set_pos(ui->Monitor_cont_box, 11, 13);
    lv_obj_set_size(ui->Monitor_cont_box, 773, 454);
    lv_obj_set_scrollbar_mode(ui->Monitor_cont_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for Monitor_cont_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_cont_box, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Monitor_cont_box, 85, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Monitor_cont_box, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Monitor_cont_box, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_cont_box, 210, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Monitor_cont_box, lv_color_hex(0x041d01), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Monitor_cont_box, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_cont_temp
    ui->Monitor_cont_temp = lv_obj_create(ui->Monitor_cont_box);
    lv_obj_set_pos(ui->Monitor_cont_temp, 21, 103);
    lv_obj_set_size(ui->Monitor_cont_temp, 730, 249);
    lv_obj_set_scrollbar_mode(ui->Monitor_cont_temp, LV_SCROLLBAR_MODE_OFF);

    //Write style for Monitor_cont_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_chart_temp
    ui->Monitor_chart_temp = lv_chart_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_chart_temp, 30, 9);
    lv_obj_set_size(ui->Monitor_chart_temp, 660, 228);
    lv_obj_set_scrollbar_mode(ui->Monitor_chart_temp, LV_SCROLLBAR_MODE_OFF);
    lv_chart_set_type(ui->Monitor_chart_temp, LV_CHART_TYPE_LINE);
    lv_chart_set_div_line_count(ui->Monitor_chart_temp, 3, 5);
    lv_chart_set_point_count(ui->Monitor_chart_temp, 7);
    lv_chart_set_range(ui->Monitor_chart_temp, LV_CHART_AXIS_PRIMARY_Y, 10, 40);
    lv_chart_set_range(ui->Monitor_chart_temp, LV_CHART_AXIS_SECONDARY_Y, 0, 100);
    ui->Monitor_chart_temp_0 = lv_chart_add_series(ui->Monitor_chart_temp, lv_color_hex(0xff0027), LV_CHART_AXIS_PRIMARY_Y);
#if LV_USE_FREEMASTER == 0
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 30);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 27);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 29);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 25);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 26);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 28);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_0, 30);
#endif
    ui->Monitor_chart_temp_1 = lv_chart_add_series(ui->Monitor_chart_temp, lv_color_hex(0x0071ff), LV_CHART_AXIS_PRIMARY_Y);
#if LV_USE_FREEMASTER == 0
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 20);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 23);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 20);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 22);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 24);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 21);
    lv_chart_set_next_value(ui->Monitor_chart_temp, ui->Monitor_chart_temp_1, 20);
#endif

    //Write style for Monitor_chart_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Monitor_chart_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Monitor_chart_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_chart_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Monitor_chart_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_chart_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_22
    ui->Monitor_label_l_22 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_22, 18, 166);
    lv_obj_set_size(ui->Monitor_label_l_22, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_22, "20℃");
    lv_label_set_long_mode(ui->Monitor_label_l_22, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_22, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_22, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_22, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_22, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_22, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_22
    ui->Monitor_label_h_22 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_22, 15, 63);
    lv_obj_set_size(ui->Monitor_label_h_22, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_22, "30℃");
    lv_label_set_long_mode(ui->Monitor_label_h_22, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_22, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_22, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_22, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_22, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_22, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_23
    ui->Monitor_label_h_23 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_23, 120, 81);
    lv_obj_set_size(ui->Monitor_label_h_23, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_23, "27℃");
    lv_label_set_long_mode(ui->Monitor_label_h_23, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_23, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_23, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_23
    ui->Monitor_label_l_23 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_23, 116, 148);
    lv_obj_set_size(ui->Monitor_label_l_23, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_23, "23℃");
    lv_label_set_long_mode(ui->Monitor_label_l_23, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_23, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_23, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_24
    ui->Monitor_label_l_24 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_24, 221, 166);
    lv_obj_set_size(ui->Monitor_label_l_24, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_24, "20℃");
    lv_label_set_long_mode(ui->Monitor_label_l_24, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_24, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_24, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_24, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_25
    ui->Monitor_label_l_25 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_25, 326, 151);
    lv_obj_set_size(ui->Monitor_label_l_25, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_25, "22℃");
    lv_label_set_long_mode(ui->Monitor_label_l_25, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_25, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_25, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_25
    ui->Monitor_label_h_25 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_25, 330, 91);
    lv_obj_set_size(ui->Monitor_label_h_25, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_25, "25℃");
    lv_label_set_long_mode(ui->Monitor_label_h_25, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_25, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_25, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_24
    ui->Monitor_label_h_24 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_24, 223, 67);
    lv_obj_set_size(ui->Monitor_label_h_24, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_24, "29℃");
    lv_label_set_long_mode(ui->Monitor_label_h_24, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_24, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_24, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_24, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_28
    ui->Monitor_label_l_28 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_28, 640, 160);
    lv_obj_set_size(ui->Monitor_label_l_28, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_28, "20℃");
    lv_label_set_long_mode(ui->Monitor_label_l_28, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_28, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_28, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_28
    ui->Monitor_label_h_28 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_28, 633, 63);
    lv_obj_set_size(ui->Monitor_label_h_28, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_28, "30℃");
    lv_label_set_long_mode(ui->Monitor_label_h_28, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_28, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_28, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_27
    ui->Monitor_label_h_27 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_27, 533, 70);
    lv_obj_set_size(ui->Monitor_label_h_27, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_27, "28℃");
    lv_label_set_long_mode(ui->Monitor_label_h_27, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_27, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_27, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_27
    ui->Monitor_label_l_27 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_27, 535, 160);
    lv_obj_set_size(ui->Monitor_label_l_27, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_27, "21℃");
    lv_label_set_long_mode(ui->Monitor_label_l_27, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_27, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_27, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_l_26
    ui->Monitor_label_l_26 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_l_26, 431, 142);
    lv_obj_set_size(ui->Monitor_label_l_26, 66, 27);
    lv_label_set_text(ui->Monitor_label_l_26, "24℃");
    lv_label_set_long_mode(ui->Monitor_label_l_26, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_l_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_l_26, lv_color_hex(0x5faaff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_l_26, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_l_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_l_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_l_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_h_26
    ui->Monitor_label_h_26 = lv_label_create(ui->Monitor_cont_temp);
    lv_obj_set_pos(ui->Monitor_label_h_26, 431, 84);
    lv_obj_set_size(ui->Monitor_label_h_26, 66, 27);
    lv_label_set_text(ui->Monitor_label_h_26, "26℃");
    lv_label_set_long_mode(ui->Monitor_label_h_26, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_h_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_h_26, lv_color_hex(0xf16f6f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_h_26, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_h_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_h_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_h_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_btn_low
    ui->Monitor_btn_low = lv_button_create(ui->Monitor_cont_box);
    lv_obj_set_pos(ui->Monitor_btn_low, 701, 3);
    lv_obj_set_size(ui->Monitor_btn_low, 66, 30);
    ui->Monitor_btn_low_label = lv_label_create(ui->Monitor_btn_low);
    lv_label_set_text(ui->Monitor_btn_low_label, "Low");
    lv_label_set_long_mode(ui->Monitor_btn_low_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Monitor_btn_low_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Monitor_btn_low, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->Monitor_btn_low_label, LV_PCT(100));

    //Write style for Monitor_btn_low, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Monitor_btn_low, 70, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Monitor_btn_low, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Monitor_btn_low, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Monitor_btn_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_btn_low, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_btn_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_btn_low, lv_color_hex(0x6db2ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_btn_low, &lv_font_LiberationSans_21, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_btn_low, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_btn_low, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_btn_high
    ui->Monitor_btn_high = lv_button_create(ui->Monitor_cont_box);
    lv_obj_set_pos(ui->Monitor_btn_high, 633, 3);
    lv_obj_set_size(ui->Monitor_btn_high, 66, 30);
    ui->Monitor_btn_high_label = lv_label_create(ui->Monitor_btn_high);
    lv_label_set_text(ui->Monitor_btn_high_label, "High");
    lv_label_set_long_mode(ui->Monitor_btn_high_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Monitor_btn_high_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Monitor_btn_high, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->Monitor_btn_high_label, LV_PCT(100));

    //Write style for Monitor_btn_high, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Monitor_btn_high, 70, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Monitor_btn_high, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Monitor_btn_high, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Monitor_btn_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_btn_high, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_btn_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_btn_high, lv_color_hex(0xff0050), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_btn_high, &lv_font_LiberationSans_21, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_btn_high, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_btn_high, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_cont_hum
    ui->Monitor_cont_hum = lv_obj_create(ui->Monitor);
    lv_obj_set_pos(ui->Monitor_cont_hum, 20, 40);
    lv_obj_set_size(ui->Monitor_cont_hum, 745, 136);
    lv_obj_set_scrollbar_mode(ui->Monitor_cont_hum, LV_SCROLLBAR_MODE_OFF);

    //Write style for Monitor_cont_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_cont_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum
    ui->Monitor_label_hum = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum, 23, 37);
    lv_obj_set_size(ui->Monitor_label_hum, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum, "50%");
    lv_label_set_long_mode(ui->Monitor_label_hum, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum
    ui->Monitor_img_hum = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum, 45, 82);
    lv_obj_set_size(ui->Monitor_img_hum, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum, 0);

    //Write style for Monitor_img_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum, lv_color_hex(0x0aeb48), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum_23
    ui->Monitor_label_hum_23 = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum_23, 130, 37);
    lv_obj_set_size(ui->Monitor_label_hum_23, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum_23, "23%");
    lv_label_set_long_mode(ui->Monitor_label_hum_23, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum_23, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum_23, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum_23, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum_23
    ui->Monitor_img_hum_23 = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum_23, 150, 82);
    lv_obj_set_size(ui->Monitor_img_hum_23, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum_23, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum_23, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum_23, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum_23, 0);

    //Write style for Monitor_img_hum_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum_23, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum_23, lv_color_hex(0xa9fbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum_24
    ui->Monitor_label_hum_24 = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum_24, 230, 37);
    lv_obj_set_size(ui->Monitor_label_hum_24, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum_24, "70%");
    lv_label_set_long_mode(ui->Monitor_label_hum_24, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum_24, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum_24, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum_24, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum_24, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum_24
    ui->Monitor_img_hum_24 = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum_24, 251, 82);
    lv_obj_set_size(ui->Monitor_img_hum_24, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum_24, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum_24, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum_24, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum_24, 0);

    //Write style for Monitor_img_hum_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum_24, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum_24, lv_color_hex(0x00ffe7), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum_25
    ui->Monitor_label_hum_25 = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum_25, 336, 37);
    lv_obj_set_size(ui->Monitor_label_hum_25, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum_25, "13%");
    lv_label_set_long_mode(ui->Monitor_label_hum_25, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum_25, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum_25, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum_25, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum_25
    ui->Monitor_img_hum_25 = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum_25, 356, 82);
    lv_obj_set_size(ui->Monitor_img_hum_25, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum_25, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum_25, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum_25, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum_25, 0);

    //Write style for Monitor_img_hum_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum_25, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum_25, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum_26
    ui->Monitor_label_hum_26 = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum_26, 441, 37);
    lv_obj_set_size(ui->Monitor_label_hum_26, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum_26, "23%");
    lv_label_set_long_mode(ui->Monitor_label_hum_26, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum_26, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum_26, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum_26, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum_26
    ui->Monitor_img_hum_26 = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum_26, 461, 82);
    lv_obj_set_size(ui->Monitor_img_hum_26, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum_26, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum_26, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum_26, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum_26, 0);

    //Write style for Monitor_img_hum_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum_26, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum_26, lv_color_hex(0xa9fbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum_27
    ui->Monitor_label_hum_27 = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum_27, 541, 37);
    lv_obj_set_size(ui->Monitor_label_hum_27, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum_27, "70%");
    lv_label_set_long_mode(ui->Monitor_label_hum_27, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum_27, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum_27, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum_27, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum_27
    ui->Monitor_img_hum_27 = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum_27, 563, 82);
    lv_obj_set_size(ui->Monitor_img_hum_27, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum_27, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum_27, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum_27, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum_27, 0);

    //Write style for Monitor_img_hum_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum_27, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum_27, lv_color_hex(0x00ffe7), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_hum_28
    ui->Monitor_label_hum_28 = lv_label_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_label_hum_28, 648, 37);
    lv_obj_set_size(ui->Monitor_label_hum_28, 78, 33);
    lv_label_set_text(ui->Monitor_label_hum_28, "13%");
    lv_label_set_long_mode(ui->Monitor_label_hum_28, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_hum_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_hum_28, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_hum_28, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_hum_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_hum_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_hum_28, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_hum_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_hum_28
    ui->Monitor_img_hum_28 = lv_image_create(ui->Monitor_cont_hum);
    lv_obj_set_pos(ui->Monitor_img_hum_28, 668, 82);
    lv_obj_set_size(ui->Monitor_img_hum_28, 33, 36);
    lv_obj_add_flag(ui->Monitor_img_hum_28, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_hum_28, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Monitor_img_hum_28, 50,50);
    lv_image_set_rotation(ui->Monitor_img_hum_28, 0);

    //Write style for Monitor_img_hum_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_hum_28, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_hum_28, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_hum_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_cont_date
    ui->Monitor_cont_date = lv_obj_create(ui->Monitor);
    lv_obj_set_pos(ui->Monitor_cont_date, 28, 433);
    lv_obj_set_size(ui->Monitor_cont_date, 738, 28);
    lv_obj_set_scrollbar_mode(ui->Monitor_cont_date, LV_SCROLLBAR_MODE_OFF);

    //Write style for Monitor_cont_date, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_cont_date, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Monitor_cont_date, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Monitor_cont_date, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_cont_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_22
    ui->Monitor_label_22 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_22, 20, 0);
    lv_obj_set_size(ui->Monitor_label_22, 88, 25);
    lv_label_set_text(ui->Monitor_label_22, "02/22");
    lv_label_set_long_mode(ui->Monitor_label_22, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_22, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_22, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_22, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_22, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_22, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_22, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_23
    ui->Monitor_label_23 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_23, 113, 0);
    lv_obj_set_size(ui->Monitor_label_23, 88, 25);
    lv_label_set_text(ui->Monitor_label_23, "02/23");
    lv_label_set_long_mode(ui->Monitor_label_23, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_23, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_23, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_24
    ui->Monitor_label_24 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_24, 218, 0);
    lv_obj_set_size(ui->Monitor_label_24, 88, 25);
    lv_label_set_text(ui->Monitor_label_24, "02/24");
    lv_label_set_long_mode(ui->Monitor_label_24, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_24, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_24, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_24, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_25
    ui->Monitor_label_25 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_25, 323, 0);
    lv_obj_set_size(ui->Monitor_label_25, 88, 25);
    lv_label_set_text(ui->Monitor_label_25, "02/25");
    lv_label_set_long_mode(ui->Monitor_label_25, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_25, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_25, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_26
    ui->Monitor_label_26 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_26, 423, 0);
    lv_obj_set_size(ui->Monitor_label_26, 88, 25);
    lv_label_set_text(ui->Monitor_label_26, "02/26");
    lv_label_set_long_mode(ui->Monitor_label_26, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_26, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_26, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_27
    ui->Monitor_label_27 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_27, 528, 0);
    lv_obj_set_size(ui->Monitor_label_27, 88, 25);
    lv_label_set_text(ui->Monitor_label_27, "02/27");
    lv_label_set_long_mode(ui->Monitor_label_27, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_27, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_27, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_28
    ui->Monitor_label_28 = lv_label_create(ui->Monitor_cont_date);
    lv_obj_set_pos(ui->Monitor_label_28, 633, 0);
    lv_obj_set_size(ui->Monitor_label_28, 88, 25);
    lv_label_set_text(ui->Monitor_label_28, "02/28");
    lv_label_set_long_mode(ui->Monitor_label_28, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_28, lv_color_hex(0xc5c5c5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_28, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_cont_lux
    ui->Monitor_cont_lux = lv_obj_create(ui->Monitor);
    lv_obj_set_pos(ui->Monitor_cont_lux, 25, 297);
    lv_obj_set_size(ui->Monitor_cont_lux, 745, 109);
    lv_obj_set_scrollbar_mode(ui->Monitor_cont_lux, LV_SCROLLBAR_MODE_OFF);

    //Write style for Monitor_cont_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux
    ui->Monitor_label_lux = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux, 20, 75);
    lv_obj_set_size(ui->Monitor_label_lux, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux, "14K");
    lv_label_set_long_mode(ui->Monitor_label_lux, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux
    ui->Monitor_img_lux = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux, 38, 31);
    lv_obj_set_size(ui->Monitor_img_lux, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux, 0);

    //Write style for Monitor_img_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux, lv_color_hex(0xddff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux_23
    ui->Monitor_label_lux_23 = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux_23, 125, 75);
    lv_obj_set_size(ui->Monitor_label_lux_23, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux_23, "300");
    lv_label_set_long_mode(ui->Monitor_label_lux_23, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux_23, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux_23, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux_23, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux_23, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux_23
    ui->Monitor_img_lux_23 = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux_23, 141, 31);
    lv_obj_set_size(ui->Monitor_img_lux_23, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux_23, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux_23, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux_23, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux_23, 0);

    //Write style for Monitor_img_lux_23, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux_23, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux_23, lv_color_hex(0xa9fbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux_23, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux_24
    ui->Monitor_label_lux_24 = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux_24, 230, 75);
    lv_obj_set_size(ui->Monitor_label_lux_24, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux_24, "15K");
    lv_label_set_long_mode(ui->Monitor_label_lux_24, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux_24, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux_24, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux_24, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux_24, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux_24, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux_24
    ui->Monitor_img_lux_24 = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux_24, 245, 31);
    lv_obj_set_size(ui->Monitor_img_lux_24, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux_24, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux_24, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux_24, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux_24, 0);

    //Write style for Monitor_img_lux_24, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux_24, 251, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux_24, lv_color_hex(0xe5ff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux_24, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux_25
    ui->Monitor_label_lux_25 = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux_25, 331, 75);
    lv_obj_set_size(ui->Monitor_label_lux_25, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux_25, "175");
    lv_label_set_long_mode(ui->Monitor_label_lux_25, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux_25, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux_25, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux_25, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux_25, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux_25
    ui->Monitor_img_lux_25 = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux_25, 348, 31);
    lv_obj_set_size(ui->Monitor_img_lux_25, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux_25, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux_25, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux_25, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux_25, 0);

    //Write style for Monitor_img_lux_25, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux_25, 236, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux_25, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux_25, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux_26
    ui->Monitor_label_lux_26 = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux_26, 435, 75);
    lv_obj_set_size(ui->Monitor_label_lux_26, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux_26, "300");
    lv_label_set_long_mode(ui->Monitor_label_lux_26, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux_26, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux_26, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux_26, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux_26, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux_26
    ui->Monitor_img_lux_26 = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux_26, 451, 31);
    lv_obj_set_size(ui->Monitor_img_lux_26, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux_26, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux_26, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux_26, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux_26, 0);

    //Write style for Monitor_img_lux_26, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux_26, 246, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux_26, lv_color_hex(0xccffa5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux_26, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux_27
    ui->Monitor_label_lux_27 = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux_27, 536, 75);
    lv_obj_set_size(ui->Monitor_label_lux_27, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux_27, "10K");
    lv_label_set_long_mode(ui->Monitor_label_lux_27, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux_27, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux_27, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux_27, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux_27, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux_27
    ui->Monitor_img_lux_27 = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux_27, 555, 31);
    lv_obj_set_size(ui->Monitor_img_lux_27, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux_27, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux_27, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux_27, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux_27, 0);

    //Write style for Monitor_img_lux_27, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux_27, 217, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux_27, lv_color_hex(0x7deb0a), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux_27, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_label_lux_28
    ui->Monitor_label_lux_28 = lv_label_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_label_lux_28, 645, 75);
    lv_obj_set_size(ui->Monitor_label_lux_28, 78, 33);
    lv_label_set_text(ui->Monitor_label_lux_28, "15K");
    lv_label_set_long_mode(ui->Monitor_label_lux_28, LV_LABEL_LONG_WRAP);

    //Write style for Monitor_label_lux_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_label_lux_28, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_label_lux_28, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_label_lux_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_label_lux_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Monitor_label_lux_28, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_label_lux_28, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_img_lux_28
    ui->Monitor_img_lux_28 = lv_image_create(ui->Monitor_cont_lux);
    lv_obj_set_pos(ui->Monitor_img_lux_28, 658, 31);
    lv_obj_set_size(ui->Monitor_img_lux_28, 39, 39);
    lv_obj_add_flag(ui->Monitor_img_lux_28, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Monitor_img_lux_28, &_light_RGB565A8_39x39);
    lv_image_set_pivot(ui->Monitor_img_lux_28, 50,50);
    lv_image_set_rotation(ui->Monitor_img_lux_28, 0);

    //Write style for Monitor_img_lux_28, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Monitor_img_lux_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Monitor_img_lux_28, lv_color_hex(0xddff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Monitor_img_lux_28, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Monitor_btn_home
    ui->Monitor_btn_home = lv_button_create(ui->Monitor);
    lv_obj_set_pos(ui->Monitor_btn_home, 21, 22);
    lv_obj_set_size(ui->Monitor_btn_home, 54, 54);
    ui->Monitor_btn_home_label = lv_label_create(ui->Monitor_btn_home);
    lv_label_set_text(ui->Monitor_btn_home_label, "" LV_SYMBOL_HOME "");
    lv_label_set_long_mode(ui->Monitor_btn_home_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Monitor_btn_home_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Monitor_btn_home, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->Monitor_btn_home_label, LV_PCT(100));

    //Write style for Monitor_btn_home, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Monitor_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Monitor_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Monitor_btn_home, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Monitor_btn_home, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->Monitor_btn_home, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->Monitor_btn_home, 221, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->Monitor_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->Monitor_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->Monitor_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Monitor_btn_home, lv_color_hex(0xc3ffcd), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Monitor_btn_home, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Monitor_btn_home, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Monitor_btn_home, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of Monitor.


    //Update current screen layout.
    lv_obj_update_layout(ui->Monitor);

    //Init events for screen.
    events_init_Monitor(ui);
}
