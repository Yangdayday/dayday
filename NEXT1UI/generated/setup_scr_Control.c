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



int Control_digital_clock_min_value = 25;
int Control_digital_clock_hour_value = 11;
int Control_digital_clock_sec_value = 50;
char Control_digital_clock_meridiem[] = "AM";
void setup_scr_Control(lv_ui *ui)
{
    //Write codes Control
    ui->Control = lv_obj_create(NULL);
    lv_obj_set_size(ui->Control, 800, 480);
    lv_obj_set_scrollbar_mode(ui->Control, LV_SCROLLBAR_MODE_OFF);

    //Write style for Control, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_cont_right
    ui->Control_cont_right = lv_obj_create(ui->Control);
    lv_obj_set_pos(ui->Control_cont_right, 360, 15);
    lv_obj_set_size(ui->Control_cont_right, 421, 448);
    lv_obj_set_scrollbar_mode(ui->Control_cont_right, LV_SCROLLBAR_MODE_OFF);

    //Write style for Control_cont_right, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_cont_right, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_cont_right, 108, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_cont_right, lv_color_hex(0x00341c), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_cont_right, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_cont_right, 13, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->Control_cont_right, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->Control_cont_right, 132, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->Control_cont_right, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->Control_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_cont_temp
    ui->Control_cont_temp = lv_obj_create(ui->Control_cont_right);
    lv_obj_set_pos(ui->Control_cont_temp, 23, 7);
    lv_obj_set_size(ui->Control_cont_temp, 383, 135);
    lv_obj_set_scrollbar_mode(ui->Control_cont_temp, LV_SCROLLBAR_MODE_OFF);

    //Write style for Control_cont_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_cont_temp, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Control_cont_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Control_cont_temp, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Control_cont_temp, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_temp_bak
    ui->Control_label_temp_bak = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_temp_bak, 1, 1);
    lv_obj_set_size(ui->Control_label_temp_bak, 166, 129);
    lv_label_set_text(ui->Control_label_temp_bak, "");
    lv_label_set_long_mode(ui->Control_label_temp_bak, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_temp_bak, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_temp_bak, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_temp_bak, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_temp_bak, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_temp_bak, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_temp_bak, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_temp_bak, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_temp_bak, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_temp_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_temp_progress
    ui->Control_label_temp_progress = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_temp_progress, 1, 1);
    lv_obj_set_size(ui->Control_label_temp_progress, 1, 129);
    lv_label_set_text(ui->Control_label_temp_progress, "");
    lv_label_set_long_mode(ui->Control_label_temp_progress, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_temp_progress, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_temp_progress, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_temp_progress, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_temp_progress, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_temp_progress, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_temp_progress, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_temp_progress, lv_color_hex(0xff9ab5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_temp_progress, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_temp_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_temp
    ui->Control_label_temp = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_temp, 36, 49);
    lv_obj_set_size(ui->Control_label_temp, 88, 46);
    lv_label_set_text(ui->Control_label_temp, "10");
    lv_label_set_long_mode(ui->Control_label_temp, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_temp, lv_color_hex(0x814100), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_temp, &lv_font_LiberationSans_45, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_temp, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_unit
    ui->Control_label_unit = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_unit, 125, 99);
    lv_obj_set_size(ui->Control_label_unit, 36, 22);
    lv_label_set_text(ui->Control_label_unit, "℃");
    lv_label_set_long_mode(ui->Control_label_unit, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_unit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_unit, lv_color_hex(0x030301), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_unit, &lv_font_SourceHanSerifSC_Regular_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_unit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_unit, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_sw_air
    ui->Control_sw_air = lv_switch_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_sw_air, 125, 6);
    lv_obj_set_size(ui->Control_sw_air, 30, 30);
    lv_obj_remove_flag(ui->Control_sw_air, LV_OBJ_FLAG_CHECKABLE);

    //Write style for Control_sw_air, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_sw_air, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_sw_air, &_sw_disable_RGB565A8_30x30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_sw_air, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_sw_air, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_radius(ui->Control_sw_air, 16, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_src(ui->Control_sw_air, &_sw_RGB565A8_30x30, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_opa(ui->Control_sw_air, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_sw_air, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Control_sw_air, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->Control_sw_air, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->Control_sw_air, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for Control_sw_air, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_sw_air, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_sw_air, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_sw_air, 16, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes Control_label_s_temp_unit
    ui->Control_label_s_temp_unit = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_s_temp_unit, 335, 91);
    lv_obj_set_size(ui->Control_label_s_temp_unit, 26, 22);
    lv_label_set_text(ui->Control_label_s_temp_unit, "℃");
    lv_label_set_long_mode(ui->Control_label_s_temp_unit, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_s_temp_unit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_s_temp_unit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_s_temp_unit, &lv_font_SourceHanSerifSC_Regular_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_s_temp_unit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_s_temp_unit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_s_temp_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_s_temp
    ui->Control_label_s_temp = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_s_temp, 178, 88);
    lv_obj_set_size(ui->Control_label_s_temp, 66, 22);
    lv_label_set_text(ui->Control_label_s_temp, "Preset");
    lv_label_set_long_mode(ui->Control_label_s_temp, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_s_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_s_temp, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_s_temp, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_s_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_s_temp, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_s_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_scale_temp
    ui->Control_scale_temp = lv_scale_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_scale_temp, 183, 13);
    lv_obj_set_size(ui->Control_scale_temp, 183, 39);
    lv_scale_set_mode(ui->Control_scale_temp, LV_SCALE_MODE_HORIZONTAL_TOP);
    lv_scale_set_total_tick_count(ui->Control_scale_temp, 21);
    lv_scale_set_major_tick_every(ui->Control_scale_temp, 4);
    lv_scale_set_label_show(ui->Control_scale_temp, true);
    lv_scale_set_range(ui->Control_scale_temp, 10, 40);
    lv_scale_set_post_draw(ui->Control_scale_temp, true);


    //Write style for Control_scale_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_scale_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_scale_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_scale_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_scale_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_scale_temp, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_scale_temp, &lv_font_Amiko_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_scale_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_scale_temp, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->Control_scale_temp, 4, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_temp, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_scale_temp, lv_color_hex(0xcfcfcf), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_scale_temp, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_scale_temp, true, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style for Control_scale_temp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->Control_scale_temp, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_temp, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_scale_temp, lv_color_hex(0xfbfbfb), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_scale_temp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_scale_temp, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Control_slider_temp
    ui->Control_slider_temp = lv_slider_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_slider_temp, 179, 37);
    lv_obj_set_size(ui->Control_slider_temp, 183, 36);
    lv_slider_set_range(ui->Control_slider_temp, 10, 40);
    lv_slider_set_mode(ui->Control_slider_temp, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->Control_slider_temp, 10, LV_ANIM_OFF);

    //Write style for Control_slider_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->Control_slider_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_temp, &_barver_RGB565A8_183x36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_slider_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_slider_temp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_temp, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_temp, &_barver_active_RGB565A8_183x36, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_temp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor(ui->Control_slider_temp, lv_color_hex(0xff0034), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_temp, 233, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_temp, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for Control_slider_temp, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_temp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_temp, &_bar_knobver_RGB565A8_46x46, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_temp, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_temp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_temp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes Control_label_temp_w
    ui->Control_label_temp_w = lv_label_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_label_temp_w, 250, 79);
    lv_obj_set_size(ui->Control_label_temp_w, 71, 28);
    lv_label_set_text(ui->Control_label_temp_w, "10\n");
    lv_label_set_long_mode(ui->Control_label_temp_w, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_temp_w, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_temp_w, lv_color_hex(0xff5700), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_temp_w, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_temp_w, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_temp_w, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_temp_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_bar_temp
    ui->Control_bar_temp = lv_bar_create(ui->Control_cont_temp);
    lv_obj_set_pos(ui->Control_bar_temp, 10, 9);
    lv_obj_set_size(ui->Control_bar_temp, 40, 39);
    lv_obj_set_style_anim_duration(ui->Control_bar_temp, 1000, 0);
    lv_bar_set_mode(ui->Control_bar_temp, LV_BAR_MODE_NORMAL);
    lv_bar_set_range(ui->Control_bar_temp, 0, 100);
    lv_bar_set_value(ui->Control_bar_temp, 0, LV_ANIM_OFF);

    //Write style for Control_bar_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_bar_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_bar_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_bar_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_bar_temp, &_temp_RGB565A8_40x39, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_bar_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor(ui->Control_bar_temp, lv_color_hex(0xb76e82), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_bar_temp, 179, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_bar_temp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_bar_temp, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_bar_temp, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_bar_temp, &_temp_RGB565A8_40x39, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_bar_temp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor(ui->Control_bar_temp, lv_color_hex(0xa94301), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_bar_temp, 252, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Control_cont_humidity
    ui->Control_cont_humidity = lv_obj_create(ui->Control_cont_right);
    lv_obj_set_pos(ui->Control_cont_humidity, 23, 154);
    lv_obj_set_size(ui->Control_cont_humidity, 383, 135);
    lv_obj_set_scrollbar_mode(ui->Control_cont_humidity, LV_SCROLLBAR_MODE_OFF);

    //Write style for Control_cont_humidity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_cont_humidity, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Control_cont_humidity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Control_cont_humidity, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Control_cont_humidity, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_humi_bak
    ui->Control_label_humi_bak = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_humi_bak, 1, 1);
    lv_obj_set_size(ui->Control_label_humi_bak, 166, 129);
    lv_label_set_text(ui->Control_label_humi_bak, "");
    lv_label_set_long_mode(ui->Control_label_humi_bak, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_humi_bak, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_humi_bak, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_humi_bak, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_humi_bak, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_humi_bak, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_humi_bak, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_humi_bak, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_humi_bak, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_humi_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_humi_progress
    ui->Control_label_humi_progress = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_humi_progress, 1, 1);
    lv_obj_set_size(ui->Control_label_humi_progress, 1, 129);
    lv_label_set_text(ui->Control_label_humi_progress, "");
    lv_label_set_long_mode(ui->Control_label_humi_progress, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_humi_progress, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_humi_progress, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_humi_progress, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_humi_progress, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_humi_progress, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_humi_progress, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_humi_progress, lv_color_hex(0x9dfbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_humi_progress, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_humi_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_humi
    ui->Control_label_humi = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_humi, 21, 52);
    lv_obj_set_size(ui->Control_label_humi, 130, 49);
    lv_label_set_text(ui->Control_label_humi, "40");
    lv_label_set_long_mode(ui->Control_label_humi, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_humi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_humi, lv_color_hex(0x018aa2), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_humi, &lv_font_LiberationSans_45, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_humi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_humi, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_humi_unit
    ui->Control_label_humi_unit = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_humi_unit, 130, 97);
    lv_obj_set_size(ui->Control_label_humi_unit, 30, 25);
    lv_label_set_text(ui->Control_label_humi_unit, "%");
    lv_label_set_long_mode(ui->Control_label_humi_unit, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_humi_unit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_humi_unit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_humi_unit, &lv_font_LiberationSans_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_humi_unit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_humi_unit, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_humi_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_humi
    ui->Control_img_humi = lv_image_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_img_humi, 8, 4);
    lv_obj_set_size(ui->Control_img_humi, 33, 36);
    lv_obj_add_flag(ui->Control_img_humi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_humi, &_humidity_RGB565A8_33x36);
    lv_image_set_pivot(ui->Control_img_humi, 50,50);
    lv_image_set_rotation(ui->Control_img_humi, 0);

    //Write style for Control_img_humi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_humi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Control_img_humi, lv_color_hex(0x018aa2), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_humi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_sw_humidity
    ui->Control_sw_humidity = lv_switch_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_sw_humidity, 125, 6);
    lv_obj_set_size(ui->Control_sw_humidity, 30, 30);
    lv_obj_remove_flag(ui->Control_sw_humidity, LV_OBJ_FLAG_CHECKABLE);

    //Write style for Control_sw_humidity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_sw_humidity, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_sw_humidity, &_sw_disable_RGB565A8_30x30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_sw_humidity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_sw_humidity, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_radius(ui->Control_sw_humidity, 16, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_src(ui->Control_sw_humidity, &_sw_RGB565A8_30x30, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_opa(ui->Control_sw_humidity, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_sw_humidity, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Control_sw_humidity, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->Control_sw_humidity, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->Control_sw_humidity, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for Control_sw_humidity, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_sw_humidity, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_sw_humidity, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_sw_humidity, 16, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes Control_label_s_hum_unit
    ui->Control_label_s_hum_unit = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_s_hum_unit, 336, 94);
    lv_obj_set_size(ui->Control_label_s_hum_unit, 23, 19);
    lv_label_set_text(ui->Control_label_s_hum_unit, "%");
    lv_label_set_long_mode(ui->Control_label_s_hum_unit, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_s_hum_unit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_s_hum_unit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_s_hum_unit, &lv_font_SourceHanSerifSC_Regular_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_s_hum_unit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_s_hum_unit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_s_hum_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_s_hum
    ui->Control_label_s_hum = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_s_hum, 173, 93);
    lv_obj_set_size(ui->Control_label_s_hum, 66, 22);
    lv_label_set_text(ui->Control_label_s_hum, "Preset");
    lv_label_set_long_mode(ui->Control_label_s_hum, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_s_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_s_hum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_s_hum, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_s_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_s_hum, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_s_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_humidity_nul
    ui->Control_label_humidity_nul = lv_label_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_label_humidity_nul, 255, 85);
    lv_obj_set_size(ui->Control_label_humidity_nul, 60, 30);
    lv_label_set_text(ui->Control_label_humidity_nul, "40");
    lv_label_set_long_mode(ui->Control_label_humidity_nul, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_humidity_nul, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_humidity_nul, lv_color_hex(0x00fffc), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_humidity_nul, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_humidity_nul, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_humidity_nul, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_humidity_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_scale_humi
    ui->Control_scale_humi = lv_scale_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_scale_humi, 183, 22);
    lv_obj_set_size(ui->Control_scale_humi, 183, 25);
    lv_scale_set_mode(ui->Control_scale_humi, LV_SCALE_MODE_HORIZONTAL_TOP);
    lv_scale_set_total_tick_count(ui->Control_scale_humi, 21);
    lv_scale_set_major_tick_every(ui->Control_scale_humi, 5);
    lv_scale_set_label_show(ui->Control_scale_humi, true);
    lv_scale_set_range(ui->Control_scale_humi, 0, 60);
    lv_scale_set_post_draw(ui->Control_scale_humi, true);


    //Write style for Control_scale_humi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_scale_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_scale_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_scale_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_scale_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_scale_humi, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_scale_humi, &lv_font_Amiko_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_scale_humi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_scale_humi, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->Control_scale_humi, 4, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_humi, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_scale_humi, lv_color_hex(0xd0d0d0), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_scale_humi, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_scale_humi, true, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style for Control_scale_humi, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->Control_scale_humi, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_humi, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_scale_humi, lv_color_hex(0xffffff), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_scale_humi, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_scale_humi, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Control_slider_humidity
    ui->Control_slider_humidity = lv_slider_create(ui->Control_cont_humidity);
    lv_obj_set_pos(ui->Control_slider_humidity, 183, 34);
    lv_obj_set_size(ui->Control_slider_humidity, 183, 36);
    lv_slider_set_range(ui->Control_slider_humidity, 0, 60);
    lv_slider_set_mode(ui->Control_slider_humidity, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->Control_slider_humidity, 40, LV_ANIM_OFF);

    //Write style for Control_slider_humidity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->Control_slider_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_humidity, &_barver_RGB565A8_183x36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_humidity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_slider_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_slider_humidity, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_humidity, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_humidity, &_barver_active_RGB565A8_183x36, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_humidity, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor(ui->Control_slider_humidity, lv_color_hex(0x00e0ff), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_humidity, 239, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_humidity, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for Control_slider_humidity, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_humidity, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_humidity, &_bar_knobver_hum_RGB565A8_46x46, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_humidity, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_humidity, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_humidity, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes Control_cont_lux
    ui->Control_cont_lux = lv_obj_create(ui->Control_cont_right);
    lv_obj_set_pos(ui->Control_cont_lux, 23, 306);
    lv_obj_set_size(ui->Control_cont_lux, 383, 135);
    lv_obj_set_scrollbar_mode(ui->Control_cont_lux, LV_SCROLLBAR_MODE_OFF);

    //Write style for Control_cont_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_cont_lux, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Control_cont_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Control_cont_lux, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Control_cont_lux, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_lux_bak
    ui->Control_label_lux_bak = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_lux_bak, 1, 1);
    lv_obj_set_size(ui->Control_label_lux_bak, 166, 129);
    lv_label_set_text(ui->Control_label_lux_bak, "");
    lv_label_set_long_mode(ui->Control_label_lux_bak, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_lux_bak, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_lux_bak, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_lux_bak, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_lux_bak, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_lux_bak, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_lux_bak, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_lux_bak, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_lux_bak, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_lux_bak, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_lux_progress
    ui->Control_label_lux_progress = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_lux_progress, 1, 1);
    lv_obj_set_size(ui->Control_label_lux_progress, 1, 129);
    lv_label_set_text(ui->Control_label_lux_progress, "");
    lv_label_set_long_mode(ui->Control_label_lux_progress, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_lux_progress, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_lux_progress, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_lux_progress, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_lux_progress, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_lux_progress, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_lux_progress, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_lux_progress, lv_color_hex(0xfaff93), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_lux_progress, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_lux_progress, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_lux_num
    ui->Control_label_lux_num = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_lux_num, 13, 55);
    lv_obj_set_size(ui->Control_label_lux_num, 141, 39);
    lv_label_set_text(ui->Control_label_lux_num, "1000");
    lv_label_set_long_mode(ui->Control_label_lux_num, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_lux_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_lux_num, lv_color_hex(0x737900), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_lux_num, &lv_font_LiberationSans_45, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_lux_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_lux_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_lux_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_lux
    ui->Control_label_lux = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_lux, 123, 111);
    lv_obj_set_size(ui->Control_label_lux, 40, 16);
    lv_label_set_text(ui->Control_label_lux, "LUX");
    lv_label_set_long_mode(ui->Control_label_lux, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_lux, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_lux, &lv_font_LiberationSans_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_lux, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_lux
    ui->Control_img_lux = lv_image_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_img_lux, 0, 0);
    lv_obj_set_size(ui->Control_img_lux, 45, 45);
    lv_obj_add_flag(ui->Control_img_lux, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_lux, &_solar_RGB565A8_45x45);
    lv_image_set_pivot(ui->Control_img_lux, 50,50);
    lv_image_set_rotation(ui->Control_img_lux, 0);

    //Write style for Control_img_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_lux, 248, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Control_img_lux, lv_color_hex(0x737900), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_sw_solar
    ui->Control_sw_solar = lv_switch_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_sw_solar, 125, 4);
    lv_obj_set_size(ui->Control_sw_solar, 30, 30);
    lv_obj_remove_flag(ui->Control_sw_solar, LV_OBJ_FLAG_CHECKABLE);

    //Write style for Control_sw_solar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_sw_solar, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_sw_solar, &_sw_disable_RGB565A8_30x30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_sw_solar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_sw_solar, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_radius(ui->Control_sw_solar, 16, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_src(ui->Control_sw_solar, &_sw_RGB565A8_30x30, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_opa(ui->Control_sw_solar, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_sw_solar, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Control_sw_solar, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->Control_sw_solar, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->Control_sw_solar, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for Control_sw_solar, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_sw_solar, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_sw_solar, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_sw_solar, 16, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes Control_label_s_solar_unit
    ui->Control_label_s_solar_unit = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_s_solar_unit, 338, 100);
    lv_obj_set_size(ui->Control_label_s_solar_unit, 35, 15);
    lv_label_set_text(ui->Control_label_s_solar_unit, "LUX");
    lv_label_set_long_mode(ui->Control_label_s_solar_unit, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_s_solar_unit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_s_solar_unit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_s_solar_unit, &lv_font_LiberationSans_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_s_solar_unit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_s_solar_unit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_s_solar_unit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_s_solar
    ui->Control_label_s_solar = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_s_solar, 170, 96);
    lv_obj_set_size(ui->Control_label_s_solar, 66, 22);
    lv_label_set_text(ui->Control_label_s_solar, "Preset");
    lv_label_set_long_mode(ui->Control_label_s_solar, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_s_solar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_s_solar, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_s_solar, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_s_solar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_s_solar, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_s_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_solar_nul
    ui->Control_label_solar_nul = lv_label_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_label_solar_nul, 230, 88);
    lv_obj_set_size(ui->Control_label_solar_nul, 115, 30);
    lv_label_set_text(ui->Control_label_solar_nul, "1000");
    lv_label_set_long_mode(ui->Control_label_solar_nul, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_solar_nul, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_solar_nul, lv_color_hex(0xfff000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_solar_nul, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_solar_nul, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_solar_nul, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_solar_nul, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_scale_solar
    ui->Control_scale_solar = lv_scale_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_scale_solar, 183, 27);
    lv_obj_set_size(ui->Control_scale_solar, 183, 25);
    static const char * Control_scale_solar_text[] = {"0K","5K","10K","15K","20K", NULL};
    lv_scale_set_text_src(ui->Control_scale_solar, Control_scale_solar_text);
    lv_scale_set_mode(ui->Control_scale_solar, LV_SCALE_MODE_HORIZONTAL_TOP);
    lv_scale_set_total_tick_count(ui->Control_scale_solar, 21);
    lv_scale_set_major_tick_every(ui->Control_scale_solar, 5);
    lv_scale_set_label_show(ui->Control_scale_solar, true);
    lv_scale_set_range(ui->Control_scale_solar, 0, 20000);
    lv_scale_set_post_draw(ui->Control_scale_solar, true);


    //Write style for Control_scale_solar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_scale_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_scale_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_scale_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_scale_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_scale_solar, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_scale_solar, &lv_font_Amiko_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_scale_solar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_scale_solar, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->Control_scale_solar, 4, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_solar, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_scale_solar, lv_color_hex(0xd0d0d0), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_scale_solar, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_scale_solar, true, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style for Control_scale_solar, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->Control_scale_solar, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->Control_scale_solar, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_scale_solar, lv_color_hex(0xffffff), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_scale_solar, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_scale_solar, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Control_slider_solar
    ui->Control_slider_solar = lv_slider_create(ui->Control_cont_lux);
    lv_obj_set_pos(ui->Control_slider_solar, 183, 39);
    lv_obj_set_size(ui->Control_slider_solar, 183, 36);
    lv_slider_set_range(ui->Control_slider_solar, 0, 20000);
    lv_slider_set_mode(ui->Control_slider_solar, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->Control_slider_solar, 1000, LV_ANIM_OFF);

    //Write style for Control_slider_solar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->Control_slider_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_solar, &_barver_RGB565A8_183x36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_solar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_slider_solar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Control_slider_solar, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_solar, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_solar, &_barver_active_RGB565A8_183x36, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_solar, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor(ui->Control_slider_solar, lv_color_hex(0xe5ff00), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_solar, 239, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_solar, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for Control_slider_solar, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_slider_solar, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Control_slider_solar, &_bar_knobver_lux_RGB565A8_46x46, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Control_slider_solar, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Control_slider_solar, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_slider_solar, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes Control_cont_outer
    ui->Control_cont_outer = lv_obj_create(ui->Control);
    lv_obj_set_pos(ui->Control_cont_outer, 21, 151);
    lv_obj_set_size(ui->Control_cont_outer, 263, 213);
    lv_obj_set_scrollbar_mode(ui->Control_cont_outer, LV_SCROLLBAR_MODE_OFF);

    //Write style for Control_cont_outer, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_cont_outer, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Control_cont_outer, 51, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Control_cont_outer, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Control_cont_outer, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_cont_outer, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_cont_outer, 171, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_cont_outer, lv_color_hex(0x00341c), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_cont_outer, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_cont_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_cont_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_cont_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_cont_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_cont_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_title_temp
    ui->Control_label_title_temp = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_title_temp, 16, 55);
    lv_obj_set_size(ui->Control_label_title_temp, 105, 79);
    lv_label_set_text(ui->Control_label_title_temp, "10");
    lv_label_set_long_mode(ui->Control_label_title_temp, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_title_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_title_temp, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_title_temp, &lv_font_Antonio_Regular_75, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_title_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_title_temp, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_title_temp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_title_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_o
    ui->Control_label_o = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_o, 75, 43);
    lv_obj_set_size(ui->Control_label_o, 38, 33);
    lv_label_set_text(ui->Control_label_o, "o");
    lv_label_set_long_mode(ui->Control_label_o, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_o, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_o, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_o, &lv_font_LiberationSans_27, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_o, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_o, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_o, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_sunny
    ui->Control_label_sunny = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_sunny, 141, 78);
    lv_obj_set_size(ui->Control_label_sunny, 96, 28);
    lv_label_set_text(ui->Control_label_sunny, "Windy");
    lv_label_set_long_mode(ui->Control_label_sunny, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_sunny, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_sunny, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_sunny, &lv_font_LiberationSans_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_sunny, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_sunny, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_sunny, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_low
    ui->Control_label_low = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_low, 105, 126);
    lv_obj_set_size(ui->Control_label_low, 46, 28);
    lv_label_set_text(ui->Control_label_low, "0");
    lv_label_set_long_mode(ui->Control_label_low, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_low, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_low, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_low, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_low, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_low, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_to
    ui->Control_label_to = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_to, 135, 130);
    lv_obj_set_size(ui->Control_label_to, 43, 21);
    lv_label_set_text(ui->Control_label_to, "~");
    lv_label_set_long_mode(ui->Control_label_to, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_to, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_to, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_to, &lv_font_LiberationSans_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_to, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_to, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_to, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_high
    ui->Control_label_high = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_high, 161, 126);
    lv_obj_set_size(ui->Control_label_high, 51, 27);
    lv_label_set_text(ui->Control_label_high, "10");
    lv_label_set_long_mode(ui->Control_label_high, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_high, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_high, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_high, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_high, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_high, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_high, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_unit_tit
    ui->Control_label_unit_tit = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_unit_tit, 206, 129);
    lv_obj_set_size(ui->Control_label_unit_tit, 43, 21);
    lv_label_set_text(ui->Control_label_unit_tit, "℃");
    lv_label_set_long_mode(ui->Control_label_unit_tit, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_unit_tit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_unit_tit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_unit_tit, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_unit_tit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_unit_tit, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_unit_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_status
    ui->Control_label_status = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_status, 23, 151);
    lv_obj_set_size(ui->Control_label_status, 66, 28);
    lv_label_set_text(ui->Control_label_status, "Good");
    lv_label_set_long_mode(ui->Control_label_status, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_status, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_status, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_status, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_status, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_status, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_status, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_status, 253, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_status, lv_color_hex(0x0fb101), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_status, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_status, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_status, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_digital_clock
    static bool Control_digital_clock_timer_enabled = false;
    ui->Control_digital_clock = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_digital_clock, 120, 9);
    lv_obj_set_size(ui->Control_digital_clock, 128, 22);
    lv_label_set_text(ui->Control_digital_clock, "11:25:50 AM");
    if (!Control_digital_clock_timer_enabled) {
        lv_timer_create(Control_digital_clock_timer, 1000, NULL);
        Control_digital_clock_timer_enabled = true;
    }

    //Write style for Control_digital_clock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_digital_clock, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_digital_clock, &lv_font_LiberationSans_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_digital_clock, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_digital_clock, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_digital_clock, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_digital_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_label_outer
    ui->Control_label_outer = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_label_outer, 3, 7);
    lv_obj_set_size(ui->Control_label_outer, 120, 24);
    lv_label_set_text(ui->Control_label_outer, "OUTDOOR");
    lv_label_set_long_mode(ui->Control_label_outer, LV_LABEL_LONG_WRAP);

    //Write style for Control_label_outer, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_label_outer, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_label_outer, &lv_font_LiberationSans_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_label_outer, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_label_outer, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_label_outer, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Control_label_outer, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Control_label_outer, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_label_outer, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_label_outer, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_label_outer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_datetext
    ui->Control_datetext = lv_label_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_datetext, 135, 180);
    lv_obj_set_size(ui->Control_datetext, 118, 19);
    lv_label_set_text(ui->Control_datetext, "2025/02/25");
    lv_obj_set_style_text_align(ui->Control_datetext, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_flag(ui->Control_datetext, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui->Control_datetext, Control_datetext_event_handler, LV_EVENT_ALL, NULL);

    //Write style for Control_datetext, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->Control_datetext, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_datetext, &lv_font_LiberationSans_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_datetext, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_datetext, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_datetext, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_windy
    ui->Control_img_windy = lv_image_create(ui->Control_cont_outer);
    lv_obj_set_pos(ui->Control_img_windy, 111, 72);
    lv_obj_set_size(ui->Control_img_windy, 41, 27);
    lv_obj_add_flag(ui->Control_img_windy, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_windy, &_windy_RGB565A8_41x27);
    lv_image_set_pivot(ui->Control_img_windy, 50,50);
    lv_image_set_rotation(ui->Control_img_windy, 0);

    //Write style for Control_img_windy, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_windy, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_windy, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_line_point
    ui->Control_line_point = lv_line_create(ui->Control);
    lv_obj_set_pos(ui->Control_line_point, 283, 43);
    lv_obj_set_size(ui->Control_line_point, 1, 405);
    static lv_point_precise_t Control_line_point[] = {{73, 0},{0, 205},{0, 205},{73, 390}};
    lv_line_set_points(ui->Control_line_point, Control_line_point, 4);

    //Write style for Control_line_point, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_line_width(ui->Control_line_point, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Control_line_point, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Control_line_point, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Control_line_point, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_btn_home
    ui->Control_btn_home = lv_button_create(ui->Control);
    lv_obj_set_pos(ui->Control_btn_home, 10, 7);
    lv_obj_set_size(ui->Control_btn_home, 54, 54);
    ui->Control_btn_home_label = lv_label_create(ui->Control_btn_home);
    lv_label_set_text(ui->Control_btn_home_label, "" LV_SYMBOL_HOME "");
    lv_label_set_long_mode(ui->Control_btn_home_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Control_btn_home_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Control_btn_home, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->Control_btn_home_label, LV_PCT(100));

    //Write style for Control_btn_home, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Control_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Control_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Control_btn_home, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Control_btn_home, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->Control_btn_home, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->Control_btn_home, 221, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->Control_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->Control_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->Control_btn_home, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Control_btn_home, lv_color_hex(0xc3ffcd), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Control_btn_home, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Control_btn_home, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Control_btn_home, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_dot
    ui->Control_img_dot = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_dot, 250, 219);
    lv_obj_set_size(ui->Control_img_dot, 60, 60);
    lv_obj_add_flag(ui->Control_img_dot, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_dot, &_dot_RGB565A8_60x60);
    lv_image_set_pivot(ui->Control_img_dot, 50,50);
    lv_image_set_rotation(ui->Control_img_dot, 0);

    //Write style for Control_img_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_top
    ui->Control_img_top = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_top, 250, 219);
    lv_obj_set_size(ui->Control_img_top, 60, 60);
    lv_obj_add_flag(ui->Control_img_top, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->Control_img_top, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_top, &_dot_RGB565A8_60x60);
    lv_image_set_pivot(ui->Control_img_top, 50,50);
    lv_image_set_rotation(ui->Control_img_top, 0);

    //Write style for Control_img_top, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_top, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_top, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_bottom
    ui->Control_img_bottom = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_bottom, 250, 219);
    lv_obj_set_size(ui->Control_img_bottom, 60, 60);
    lv_obj_add_flag(ui->Control_img_bottom, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->Control_img_bottom, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_bottom, &_dot_RGB565A8_60x60);
    lv_image_set_pivot(ui->Control_img_bottom, 50,50);
    lv_image_set_rotation(ui->Control_img_bottom, 0);

    //Write style for Control_img_bottom, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_bottom, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_bottom, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_border_lt
    ui->Control_img_border_lt = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_border_lt, 15, 145);
    lv_obj_set_size(ui->Control_img_border_lt, 34, 34);
    lv_obj_add_flag(ui->Control_img_border_lt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_border_lt, &_brder_RGB565A8_34x34);
    lv_image_set_pivot(ui->Control_img_border_lt, 12,12);
    lv_image_set_rotation(ui->Control_img_border_lt, 900);

    //Write style for Control_img_border_lt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_border_lt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_border_lt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_border_lb
    ui->Control_img_border_lb = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_border_lb, 15, 336);
    lv_obj_set_size(ui->Control_img_border_lb, 34, 34);
    lv_obj_add_flag(ui->Control_img_border_lb, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_border_lb, &_brder_RGB565A8_34x34);
    lv_image_set_pivot(ui->Control_img_border_lb, 12,12);
    lv_image_set_rotation(ui->Control_img_border_lb, 0);

    //Write style for Control_img_border_lb, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_border_lb, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_border_lb, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_border_rb
    ui->Control_img_border_rb = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_border_rb, 253, 145);
    lv_obj_set_size(ui->Control_img_border_rb, 34, 34);
    lv_obj_add_flag(ui->Control_img_border_rb, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_border_rb, &_brder_right_RGB565A8_34x34);
    lv_image_set_pivot(ui->Control_img_border_rb, 12,12);
    lv_image_set_rotation(ui->Control_img_border_rb, 0);

    //Write style for Control_img_border_rb, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_border_rb, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_border_rb, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_border_rt
    ui->Control_img_border_rt = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_border_rt, 250, 336);
    lv_obj_set_size(ui->Control_img_border_rt, 34, 34);
    lv_obj_add_flag(ui->Control_img_border_rt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_border_rt, &_brder_b_RGB565A8_34x34);
    lv_image_set_pivot(ui->Control_img_border_rt, 12,12);
    lv_image_set_rotation(ui->Control_img_border_rt, 0);

    //Write style for Control_img_border_rt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_border_rt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_border_rt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_dot_t
    ui->Control_img_dot_t = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_dot_t, 551, 7);
    lv_obj_set_size(ui->Control_img_dot_t, 225, 15);
    lv_obj_add_flag(ui->Control_img_dot_t, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_dot_t, &_dot_RGB565A8_225x15);
    lv_image_set_pivot(ui->Control_img_dot_t, 12,12);
    lv_image_set_rotation(ui->Control_img_dot_t, 0);

    //Write style for Control_img_dot_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_dot_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_dot_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Control_img_dot_b
    ui->Control_img_dot_b = lv_image_create(ui->Control);
    lv_obj_set_pos(ui->Control_img_dot_b, 440, 454);
    lv_obj_set_size(ui->Control_img_dot_b, 333, 16);
    lv_obj_add_flag(ui->Control_img_dot_b, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Control_img_dot_b, &_dot_RGB565A8_333x16);
    lv_image_set_pivot(ui->Control_img_dot_b, 12,12);
    lv_image_set_rotation(ui->Control_img_dot_b, 0);

    //Write style for Control_img_dot_b, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Control_img_dot_b, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Control_img_dot_b, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of Control.


    //Update current screen layout.
    lv_obj_update_layout(ui->Control);

    //Init events for screen.
    events_init_Control(ui);
}
