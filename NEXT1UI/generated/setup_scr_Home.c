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



void setup_scr_Home(lv_ui *ui)
{
    //Write codes Home
    ui->Home = lv_obj_create(NULL);
    lv_obj_set_size(ui->Home, 800, 480);
    lv_obj_set_scrollbar_mode(ui->Home, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Home, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Home, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Home, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_line_1
    ui->Home_line_1 = lv_line_create(ui->Home);
    lv_obj_set_pos(ui->Home_line_1, 88, 135);
    lv_obj_set_size(ui->Home_line_1, 153, 189);
    static lv_point_precise_t Home_line_1[] = {{0, 90},{0, 60},{33, 60},{33, 19},{33, 60},{126, 60},{100, 60},{100, 195}};
    lv_line_set_points(ui->Home_line_1, Home_line_1, 8);

    //Write style for Home_line_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_line_width(ui->Home_line_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Home_line_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Home_line_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Home_line_1, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_line_2
    ui->Home_line_2 = lv_line_create(ui->Home);
    lv_obj_set_pos(ui->Home_line_2, 445, 75);
    lv_obj_set_size(ui->Home_line_2, 181, 189);
    static lv_point_precise_t Home_line_2[] = {{0, 90},{200, 90},{66, 90},{66, 45},{66, 90},{33, 90},{33, 186}};
    lv_line_set_points(ui->Home_line_2, Home_line_2, 7);

    //Write style for Home_line_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_line_width(ui->Home_line_2, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->Home_line_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->Home_line_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->Home_line_2, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_box
    ui->Home_cont_box = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_box, 436, 246);
    lv_obj_set_size(ui->Home_cont_box, 350, 225);
    lv_obj_set_scrollbar_mode(ui->Home_cont_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_box, &_home_info_RGB565A8_350x225, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_box, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_tit
    ui->Home_label_tit = lv_label_create(ui->Home_cont_box);
    lv_obj_set_pos(ui->Home_label_tit, 60, 19);
    lv_obj_set_size(ui->Home_label_tit, 280, 25);
    lv_label_set_text(ui->Home_label_tit, "Temperature\n");
    lv_label_set_long_mode(ui->Home_label_tit, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_tit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_tit, lv_color_hex(0x5e4600), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_tit, &lv_font_LiberationSans_21, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_tit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_tit, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_tit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Home_label_tit, lv_color_hex(0xd1ff3f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Home_label_tit, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_tit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_tit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_current
    ui->Home_cont_current = lv_obj_create(ui->Home_cont_box);
    lv_obj_set_pos(ui->Home_cont_current, 38, 64);
    lv_obj_set_size(ui->Home_cont_current, 116, 135);
    lv_obj_set_scrollbar_mode(ui->Home_cont_current, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_current, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_current, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Home_cont_current, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Home_cont_current, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Home_cont_current, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_current, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_num
    ui->Home_label_num = lv_label_create(ui->Home_cont_current);
    lv_obj_set_pos(ui->Home_label_num, 1, 1);
    lv_obj_set_size(ui->Home_label_num, 110, 75);
    lv_label_set_text(ui->Home_label_num, "10");
    lv_label_set_long_mode(ui->Home_label_num, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_num, lv_color_hex(0xdbb42c), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_num, &lv_font_LiberationSans_42, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_num, 251, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Home_label_num, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Home_label_num, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_num, 9, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_standar
    ui->Home_label_standar = lv_label_create(ui->Home_cont_current);
    lv_obj_set_pos(ui->Home_label_standar, 6, 88);
    lv_obj_set_size(ui->Home_label_standar, 100, 28);
    lv_label_set_text(ui->Home_label_standar, "°C");
    lv_label_set_long_mode(ui->Home_label_standar, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_standar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_standar, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_standar, &lv_font_SourceHanSerifSC_Regular_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_standar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_standar, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_standar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_highest
    ui->Home_cont_highest = lv_obj_create(ui->Home_cont_box);
    lv_obj_set_pos(ui->Home_cont_highest, 166, 63);
    lv_obj_set_size(ui->Home_cont_highest, 166, 36);
    lv_obj_set_scrollbar_mode(ui->Home_cont_highest, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_highest, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_highest, 106, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Home_cont_highest, lv_color_hex(0x324604), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Home_cont_highest, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_highest, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_w
    ui->Home_label_w = lv_label_create(ui->Home_cont_highest);
    lv_obj_set_pos(ui->Home_label_w, -8, 7);
    lv_obj_set_size(ui->Home_label_w, 105, 21);
    lv_label_set_text(ui->Home_label_w, "Highest");
    lv_label_set_long_mode(ui->Home_label_w, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_w, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_w, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_w, &lv_font_LiberationSans_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_w, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_w, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_w, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_highest_num
    ui->Home_label_highest_num = lv_label_create(ui->Home_cont_highest);
    lv_obj_set_pos(ui->Home_label_highest_num, 88, 4);
    lv_obj_set_size(ui->Home_label_highest_num, 68, 28);
    lv_label_set_text(ui->Home_label_highest_num, "10°C");
    lv_label_set_long_mode(ui->Home_label_highest_num, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_highest_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_highest_num, lv_color_hex(0xddff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_highest_num, &lv_font_SourceHanSerifSC_Regular_27, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_highest_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_highest_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_highest_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_low
    ui->Home_cont_low = lv_obj_create(ui->Home_cont_box);
    lv_obj_set_pos(ui->Home_cont_low, 166, 103);
    lv_obj_set_size(ui->Home_cont_low, 166, 36);
    lv_obj_set_scrollbar_mode(ui->Home_cont_low, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_low, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_low, 106, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Home_cont_low, lv_color_hex(0x324604), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Home_cont_low, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_low
    ui->Home_label_low = lv_label_create(ui->Home_cont_low);
    lv_obj_set_pos(ui->Home_label_low, -8, 7);
    lv_obj_set_size(ui->Home_label_low, 105, 21);
    lv_label_set_text(ui->Home_label_low, "Lowest");
    lv_label_set_long_mode(ui->Home_label_low, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_low, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_low, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_low, &lv_font_LiberationSans_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_low, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_low, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_low, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_low_num
    ui->Home_label_low_num = lv_label_create(ui->Home_cont_low);
    lv_obj_set_pos(ui->Home_label_low_num, 88, 1);
    lv_obj_set_size(ui->Home_label_low_num, 68, 28);
    lv_label_set_text(ui->Home_label_low_num, "0°C");
    lv_label_set_long_mode(ui->Home_label_low_num, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_low_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_low_num, lv_color_hex(0x00e0ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_low_num, &lv_font_SourceHanSerifSC_Regular_27, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_low_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_low_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_low_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_btn_more
    ui->Home_btn_more = lv_button_create(ui->Home_cont_box);
    lv_obj_set_pos(ui->Home_btn_more, 170, 153);
    lv_obj_set_size(ui->Home_btn_more, 161, 45);
    ui->Home_btn_more_label = lv_label_create(ui->Home_btn_more);
    lv_label_set_text(ui->Home_btn_more_label, "SETTING");
    lv_label_set_long_mode(ui->Home_btn_more_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Home_btn_more_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Home_btn_more, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->Home_btn_more_label, LV_PCT(100));

    //Write style for Home_btn_more, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Home_btn_more, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->Home_btn_more, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_btn_more, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_btn_more, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->Home_btn_more, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->Home_btn_more, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->Home_btn_more, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->Home_btn_more, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->Home_btn_more, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_btn_more, lv_color_hex(0x003535), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_btn_more, &lv_font_LiberationSans_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_btn_more, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_btn_more, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_temp
    ui->Home_cont_temp = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_temp, 131, 321);
    lv_obj_set_size(ui->Home_cont_temp, 147, 147);
    lv_obj_set_scrollbar_mode(ui->Home_cont_temp, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_temp, &_circle_2_RGB565A8_147x147, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_temp
    ui->Home_img_temp = lv_image_create(ui->Home_cont_temp);
    lv_obj_set_pos(ui->Home_img_temp, 51, 46);
    lv_obj_set_size(ui->Home_img_temp, 48, 60);
    lv_obj_add_flag(ui->Home_img_temp, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_temp, &_temp_RGB565A8_48x60);
    lv_image_set_pivot(ui->Home_img_temp, 50,50);
    lv_image_set_rotation(ui->Home_img_temp, 0);

    //Write style for Home_img_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_spinner_temp
    ui->Home_spinner_temp = lv_spinner_create(ui->Home_cont_temp);
    lv_obj_set_pos(ui->Home_spinner_temp, 15, 15);
    lv_obj_set_size(ui->Home_spinner_temp, 131, 117);
    lv_obj_add_flag(ui->Home_spinner_temp, LV_OBJ_FLAG_CLICKABLE);
    lv_spinner_set_anim_params(ui->Home_spinner_temp, 3000, 200);

    //Write style for Home_spinner_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->Home_spinner_temp, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_spinner_temp, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_spinner_temp, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_spinner_temp, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_spinner_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->Home_spinner_temp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_temp, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_temp, lv_color_hex(0xd5d6de), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_temp, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_spinner_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Home_spinner_temp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->Home_spinner_temp, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_temp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_temp, lv_color_hex(0xffffff), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_temp, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Home_cont_logo
    ui->Home_cont_logo = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_logo, 41, 10);
    lv_obj_set_size(ui->Home_cont_logo, 147, 147);
    lv_obj_set_scrollbar_mode(ui->Home_cont_logo, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_logo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_logo, &_circle_2_RGB565A8_147x147, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_logo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_logo
    ui->Home_img_logo = lv_image_create(ui->Home_cont_logo);
    lv_obj_set_pos(ui->Home_img_logo, 38, 57);
    lv_obj_set_size(ui->Home_img_logo, 86, 30);
    lv_obj_add_flag(ui->Home_img_logo, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_logo, &_logo_RGB565A8_86x30);
    lv_image_set_pivot(ui->Home_img_logo, 50,50);
    lv_image_set_rotation(ui->Home_img_logo, 0);

    //Write style for Home_img_logo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_logo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_logo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_lux
    ui->Home_cont_lux = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_lux, 25, 223);
    lv_obj_set_size(ui->Home_cont_lux, 99, 99);
    lv_obj_set_scrollbar_mode(ui->Home_cont_lux, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_lux, &_circle_3_RGB565A8_99x99, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_lux
    ui->Home_img_lux = lv_image_create(ui->Home_cont_lux);
    lv_obj_set_pos(ui->Home_img_lux, 25, 22);
    lv_obj_set_size(ui->Home_img_lux, 54, 54);
    lv_obj_add_flag(ui->Home_img_lux, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_lux, &_solar_RGB565A8_54x54);
    lv_image_set_pivot(ui->Home_img_lux, 50,50);
    lv_image_set_rotation(ui->Home_img_lux, 0);

    //Write style for Home_img_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Home_img_lux, lv_color_hex(0xecff09), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_lux, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_spinner_lux
    ui->Home_spinner_lux = lv_spinner_create(ui->Home_cont_lux);
    lv_obj_set_pos(ui->Home_spinner_lux, 15, 12);
    lv_obj_set_size(ui->Home_spinner_lux, 72, 72);
    lv_obj_add_flag(ui->Home_spinner_lux, LV_OBJ_FLAG_CLICKABLE);
    lv_spinner_set_anim_params(ui->Home_spinner_lux, 2000, 200);

    //Write style for Home_spinner_lux, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->Home_spinner_lux, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_spinner_lux, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_spinner_lux, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_spinner_lux, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_spinner_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->Home_spinner_lux, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_lux, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_lux, lv_color_hex(0xd5d6de), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_lux, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_spinner_lux, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Home_spinner_lux, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->Home_spinner_lux, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_lux, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_lux, lv_color_hex(0xe5ff00), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_lux, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Home_cont_humidity
    ui->Home_cont_humidity = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_humidity, 621, 67);
    lv_obj_set_size(ui->Home_cont_humidity, 147, 147);
    lv_obj_set_scrollbar_mode(ui->Home_cont_humidity, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_humidity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_humidity, &_circle_2_RGB565A8_147x147, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_humidity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_humidity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_hum
    ui->Home_img_hum = lv_image_create(ui->Home_cont_humidity);
    lv_obj_set_pos(ui->Home_img_hum, 61, 46);
    lv_obj_set_size(ui->Home_img_hum, 50, 52);
    lv_obj_add_flag(ui->Home_img_hum, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_hum, &_humidity_RGB565A8_50x52);
    lv_image_set_pivot(ui->Home_img_hum, 50,50);
    lv_image_set_rotation(ui->Home_img_hum, 0);

    //Write style for Home_img_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_spinner_humi
    ui->Home_spinner_humi = lv_spinner_create(ui->Home_cont_humidity);
    lv_obj_set_pos(ui->Home_spinner_humi, 16, 18);
    lv_obj_set_size(ui->Home_spinner_humi, 130, 118);
    lv_obj_add_flag(ui->Home_spinner_humi, LV_OBJ_FLAG_CLICKABLE);
    lv_spinner_set_anim_params(ui->Home_spinner_humi, 2000, 200);

    //Write style for Home_spinner_humi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->Home_spinner_humi, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_spinner_humi, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_spinner_humi, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_spinner_humi, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_spinner_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->Home_spinner_humi, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_humi, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_humi, lv_color_hex(0xd5d6de), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_humi, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_spinner_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Home_spinner_humi, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->Home_spinner_humi, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_humi, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_humi, lv_color_hex(0xffffff), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_humi, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Home_cont_hour
    ui->Home_cont_hour = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_hour, 453, 18);
    lv_obj_set_size(ui->Home_cont_hour, 99, 99);
    lv_obj_set_scrollbar_mode(ui->Home_cont_hour, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_flag(ui->Home_cont_hour, LV_OBJ_FLAG_CLICKABLE);

    //Write style for Home_cont_hour, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_hour, 100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_hour, &_circle_3_RGB565A8_99x99, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_hour, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_label_hour
    ui->Home_label_hour = lv_label_create(ui->Home_cont_hour);
    lv_obj_set_pos(ui->Home_label_hour, 30, 27);
    lv_obj_set_size(ui->Home_label_hour, 45, 45);
    lv_label_set_text(ui->Home_label_hour, "M");
    lv_label_set_long_mode(ui->Home_label_hour, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_hour, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_hour, 41, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_hour, lv_color_hex(0xd0ff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_hour, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_hour, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_hour, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_hour, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_cont_agriculture
    ui->Home_cont_agriculture = lv_obj_create(ui->Home);
    lv_obj_set_pos(ui->Home_cont_agriculture, 216, 84);
    lv_obj_set_size(ui->Home_cont_agriculture, 207, 207);
    lv_obj_set_scrollbar_mode(ui->Home_cont_agriculture, LV_SCROLLBAR_MODE_OFF);

    //Write style for Home_cont_agriculture, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->Home_cont_agriculture, &_circle_RGB565A8_207x207, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->Home_cont_agriculture, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_cont_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_spinner_agrigulture
    ui->Home_spinner_agrigulture = lv_spinner_create(ui->Home_cont_agriculture);
    lv_obj_set_pos(ui->Home_spinner_agrigulture, 1, 3);
    lv_obj_set_size(ui->Home_spinner_agrigulture, 204, 204);
    lv_spinner_set_anim_params(ui->Home_spinner_agrigulture, 2000, 200);

    //Write style for Home_spinner_agrigulture, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->Home_spinner_agrigulture, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_spinner_agrigulture, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_spinner_agrigulture, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_spinner_agrigulture, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_spinner_agrigulture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->Home_spinner_agrigulture, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_agrigulture, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_agrigulture, lv_color_hex(0xd5d6de), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_agrigulture, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_spinner_agrigulture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Home_spinner_agrigulture, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->Home_spinner_agrigulture, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->Home_spinner_agrigulture, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->Home_spinner_agrigulture, lv_color_hex(0x00dc0c), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->Home_spinner_agrigulture, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes Home_label_agriculture
    ui->Home_label_agriculture = lv_label_create(ui->Home_cont_agriculture);
    lv_obj_set_pos(ui->Home_label_agriculture, -11, 89);
    lv_obj_set_size(ui->Home_label_agriculture, 223, 46);
    lv_label_set_text(ui->Home_label_agriculture, "智阳先锋\n");
    lv_label_set_long_mode(ui->Home_label_agriculture, LV_LABEL_LONG_WRAP);

    //Write style for Home_label_agriculture, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Home_label_agriculture, lv_color_hex(0x00dc0c), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Home_label_agriculture, &lv_font_LiberationSans_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Home_label_agriculture, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Home_label_agriculture, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Home_label_agriculture, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Home_label_agriculture, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_dot_move
    ui->Home_img_dot_move = lv_image_create(ui->Home);
    lv_obj_set_pos(ui->Home_img_dot_move, 63, 172);
    lv_obj_set_size(ui->Home_img_dot_move, 45, 45);
    lv_obj_add_flag(ui->Home_img_dot_move, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_dot_move, &_dot_RGB565A8_45x45);
    lv_image_set_pivot(ui->Home_img_dot_move, 50,50);
    lv_image_set_rotation(ui->Home_img_dot_move, 0);

    //Write style for Home_img_dot_move, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_dot_move, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Home_img_dot_move, lv_color_hex(0xecff06), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_dot_move, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_dot_move_2
    ui->Home_img_dot_move_2 = lv_image_create(ui->Home);
    lv_obj_set_pos(ui->Home_img_dot_move_2, 418, 142);
    lv_obj_set_size(ui->Home_img_dot_move_2, 45, 45);
    lv_obj_add_flag(ui->Home_img_dot_move_2, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->Home_img_dot_move_2, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_dot_move_2, &_dot_RGB565A8_45x45);
    lv_image_set_pivot(ui->Home_img_dot_move_2, 50,50);
    lv_image_set_rotation(ui->Home_img_dot_move_2, 0);

    //Write style for Home_img_dot_move_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_dot_move_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Home_img_dot_move_2, lv_color_hex(0xecff06), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_dot_move_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_dot_move_3
    ui->Home_img_dot_move_3 = lv_image_create(ui->Home);
    lv_obj_set_pos(ui->Home_img_dot_move_3, 163, 172);
    lv_obj_set_size(ui->Home_img_dot_move_3, 45, 45);
    lv_obj_add_flag(ui->Home_img_dot_move_3, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->Home_img_dot_move_3, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_dot_move_3, &_dot_RGB565A8_45x45);
    lv_image_set_pivot(ui->Home_img_dot_move_3, 50,50);
    lv_image_set_rotation(ui->Home_img_dot_move_3, 0);

    //Write style for Home_img_dot_move_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_dot_move_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Home_img_dot_move_3, lv_color_hex(0xf9ff06), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_dot_move_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Home_img_dot_move_4
    ui->Home_img_dot_move_4 = lv_image_create(ui->Home);
    lv_obj_set_pos(ui->Home_img_dot_move_4, 486, 144);
    lv_obj_set_size(ui->Home_img_dot_move_4, 45, 45);
    lv_obj_add_flag(ui->Home_img_dot_move_4, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->Home_img_dot_move_4, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->Home_img_dot_move_4, &_dot_RGB565A8_45x45);
    lv_image_set_pivot(ui->Home_img_dot_move_4, 50,50);
    lv_image_set_rotation(ui->Home_img_dot_move_4, 0);

    //Write style for Home_img_dot_move_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->Home_img_dot_move_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor(ui->Home_img_dot_move_4, lv_color_hex(0xf3ff06), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->Home_img_dot_move_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of Home.


    //Update current screen layout.
    lv_obj_update_layout(ui->Home);

    //Init events for screen.
    events_init_Home(ui);
}
