/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif

#include "custom.h"
extern int32_t current_temperature;
extern int32_t current_humidity;
extern int32_t current_lux;
extern int32_t temperature;
extern int32_t humidity;
extern int32_t lux;
static lv_timer_t  * temperature_task;
static lv_timer_t  * humidity_task;
static lv_timer_t  * lux_task;
#include <string.h>

static void Home_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_SCREEN_LOADED:
    {
        lv_label_set_text_fmt(guider_ui.Home_label_num, "%"LV_PRId32, current_temperature);
        ui_animation(guider_ui.Home_img_dot_move, 1000, 0, lv_obj_get_x(guider_ui.Home_img_dot_move), 113, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_x, NULL, NULL, NULL);
        lv_image_set_pivot(guider_ui.Home_img_dot_move, 85, 8);
        ui_animation(guider_ui.Home_img_dot_move, 1000, 1000, lv_image_get_rotation(guider_ui.Home_img_dot_move), -185*10, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_image_set_rotation, NULL, NULL, dot1_deleted_callback);
        ui_animation(guider_ui.Home_img_dot_move_2, 1000, 2000, lv_obj_get_x(guider_ui.Home_img_dot_move_2), 360, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_x, NULL, NULL, NULL);
        lv_image_set_pivot(guider_ui.Home_img_dot_move_2, 60, 1);
        ui_animation(guider_ui.Home_img_dot_move_2, 1000, 3000, lv_image_get_rotation(guider_ui.Home_img_dot_move_2), -360*10, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_image_set_rotation, NULL, NULL, NULL);
        ui_animation(guider_ui.Home_img_dot_move_3, 1000, 800, lv_obj_get_y(guider_ui.Home_img_dot_move_3), 200, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_y, dot3_start_callback, NULL, NULL);
        lv_image_set_pivot(guider_ui.Home_img_dot_move_3, 30, 60);
        ui_animation(guider_ui.Home_img_dot_move_3, 1000, 1800, lv_image_get_rotation(guider_ui.Home_img_dot_move_3), -360*10, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_image_set_rotation, NULL, NULL, NULL);
        ui_animation(guider_ui.Home_img_dot_move_4, 500, 2600, lv_obj_get_y(guider_ui.Home_img_dot_move_4), 63, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_y, dot4_start_callback, NULL, NULL);
        lv_image_set_pivot(guider_ui.Home_img_dot_move_4, 15, -17);
        ui_animation(guider_ui.Home_img_dot_move_4, 820, 3100, lv_image_get_rotation(guider_ui.Home_img_dot_move_4), -360*10, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_image_set_rotation, NULL, NULL, NULL);
        break;
    }
    default:
        break;
    }
}

static void Home_btn_more_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Control, guider_ui.Control_del, &guider_ui.Home_del, setup_scr_Control, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

static void Home_spinner_temp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        lv_label_set_text(guider_ui.Home_label_tit, "Temperature");
        lv_label_set_text(guider_ui.Home_label_low_num, "0°C");
        lv_label_set_text(guider_ui.Home_label_highest_num, "10°C");
        lv_label_set_text(guider_ui.Home_label_standar, "°C");
        lv_label_set_text_fmt(guider_ui.Home_label_num, "%"LV_PRId32, current_temperature);

        break;
    }
    default:
        break;
    }
}

static void Home_spinner_lux_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        lv_label_set_text(guider_ui.Home_label_low_num, "175");
        lv_label_set_text(guider_ui.Home_label_highest_num, "15K");
        lv_label_set_text(guider_ui.Home_label_standar, "LUX");
        lv_label_set_text(guider_ui.Home_label_tit, "Illuminance");
        const int _lux = current_lux / 1000;
        static char str[4];
        if (_lux > 0) {
            sprintf(str, "%d", _lux);
            strcat(str, "K");
        } else {
            sprintf(str, "%d", current_lux);
        }

        lv_label_set_text(guider_ui.Home_label_num, str);

        break;
    }
    default:
        break;
    }
}

static void Home_spinner_humi_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        lv_label_set_text(guider_ui.Home_label_low_num, "30%");
        lv_label_set_text(guider_ui.Home_label_highest_num, "60%");
        lv_label_set_text(guider_ui.Home_label_standar, "%");
        lv_label_set_text(guider_ui.Home_label_tit, "Humidity");
        lv_label_set_text_fmt(guider_ui.Home_label_num, "%"LV_PRId32, current_humidity);

        break;
    }
    default:
        break;
    }
}

static void Home_cont_hour_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Monitor, guider_ui.Monitor_del, &guider_ui.Home_del, setup_scr_Monitor, LV_SCR_LOAD_ANIM_NONE, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

void events_init_Home (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->Home, Home_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Home_btn_more, Home_btn_more_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Home_spinner_temp, Home_spinner_temp_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Home_spinner_lux, Home_spinner_lux_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Home_spinner_humi, Home_spinner_humi_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Home_cont_hour, Home_cont_hour_event_handler, LV_EVENT_ALL, ui);
}

static void Control_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_SCREEN_LOADED:
    {
        ui_animation(guider_ui.Control_img_top, 1000, 1000, lv_obj_get_x(guider_ui.Control_img_top), 195, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_x, NULL, NULL, NULL);
        ui_animation(guider_ui.Control_img_top, 1000, 1000, lv_obj_get_y(guider_ui.Control_img_top), 11, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_y, NULL, NULL, NULL);
        ui_animation(guider_ui.Control_img_bottom, 1000, 1000, lv_obj_get_x(guider_ui.Control_img_bottom), 195, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_x, NULL, NULL, NULL);
        ui_animation(guider_ui.Control_img_bottom, 1000, 1000, lv_obj_get_y(guider_ui.Control_img_bottom), 270, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_y, NULL, NULL, NULL);
        ui_animation(guider_ui.Control_line_point, 1000, 0, lv_obj_get_width(guider_ui.Control_line_point), 44, &lv_anim_path_ease_in, 0, 0, 0, 0, (lv_anim_exec_xcb_t)lv_obj_set_width, NULL, NULL, dot_point_delete_callback);
        break;
    }
    default:
        break;
    }
}

static void Control_slider_temp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_VALUE_CHANGED:
    {
        temperature = lv_slider_get_value(guider_ui.Control_slider_temp);
        lv_label_set_text_fmt(guider_ui.Control_label_temp_w, "%"LV_PRId32, temperature);

        break;
    }
    case LV_EVENT_RELEASED:
    {
        if (temperature != current_temperature) {
            temperature_task = lv_timer_create(temperature_timer_cb, 800, &guider_ui);
            lv_bar_set_value(guider_ui.Control_bar_temp, 0, LV_ANIM_OFF);
            lv_obj_add_state(guider_ui.Control_sw_air, LV_STATE_CHECKED);
            ui_animation(guider_ui.Control_bar_temp, 2000, 0, lv_bar_get_value(guider_ui.Control_bar_temp), 100, &lv_anim_path_ease_in, -1, 0, 2000, 0, (lv_anim_exec_xcb_t)lv_bar_set_value, NULL, NULL, NULL);
        } else {
            lv_timer_del(temperature_task);
            lv_obj_clear_state(guider_ui.Control_sw_air, LV_STATE_CHECKED);
            lv_anim_t * current_anim_a = lv_anim_get(guider_ui.Control_bar_temp, (lv_anim_exec_xcb_t)lv_bar_set_value);
            lv_anim_pause(current_anim_a);
            lv_bar_set_value(guider_ui.Control_bar_temp, 0, LV_ANIM_OFF);
        }
        break;
    }
    default:
        break;
    }
}

static void Control_slider_humidity_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_VALUE_CHANGED:
    {
        humidity = lv_slider_get_value(guider_ui.Control_slider_humidity);
        lv_label_set_text_fmt(guider_ui.Control_label_humidity_nul, "%"LV_PRId32, humidity);
        break;
    }
    case LV_EVENT_RELEASED:
    {
        if (humidity != current_humidity) {
            humidity_task = lv_timer_create(humidity_timer_cb, 800, &guider_ui);
            lv_obj_set_y(guider_ui.Control_img_humi, 3);
            lv_obj_add_state(guider_ui.Control_sw_humidity, LV_STATE_CHECKED);
            ui_animation(guider_ui.Control_img_humi, 1000, 0, lv_obj_get_y(guider_ui.Control_img_humi), 8, &lv_anim_path_linear, -1, 0, 1000, 0, (lv_anim_exec_xcb_t)lv_obj_set_y, NULL, NULL, NULL);
        } else {
            lv_timer_del(humidity_task);
            lv_obj_clear_state(guider_ui.Control_sw_humidity, LV_STATE_CHECKED);
            lv_anim_t * current_anim_a = lv_anim_get(guider_ui.Control_img_humi, (lv_anim_exec_xcb_t)lv_obj_set_y);
            lv_anim_pause(current_anim_a);
            lv_obj_set_y(guider_ui.Control_img_humi, 3);
        }
        break;
    }
    default:
        break;
    }
}

static void Control_slider_solar_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_VALUE_CHANGED:
    {
        lux = lv_slider_get_value(guider_ui.Control_slider_solar);
        lv_label_set_text_fmt(guider_ui.Control_label_solar_nul, "%"LV_PRId32, lux);
        break;
    }
    case LV_EVENT_RELEASED:
    {
        if (lux != current_lux) {
            lux_task = lv_timer_create(lux_timer_cb, 10, &guider_ui);
            lv_image_set_rotation(guider_ui.Control_img_lux, 0);
            lv_obj_add_state(guider_ui.Control_sw_solar, LV_STATE_CHECKED);
            lv_image_set_pivot(guider_ui.Control_img_lux, 15, 15);
            ui_animation(guider_ui.Control_img_lux, 1000, 0, lv_image_get_rotation(guider_ui.Control_img_lux), 360*10, &lv_anim_path_linear, -1, 0, 1000, 0, (lv_anim_exec_xcb_t)lv_image_set_rotation, NULL, NULL, NULL);
        } else {
            lv_timer_del(lux_task);
            lv_obj_clear_state(guider_ui.Control_sw_solar, LV_STATE_CHECKED);
            lv_anim_t * current_anim_a = lv_anim_get(guider_ui.Control_img_lux, (lv_anim_exec_xcb_t)lv_image_set_rotation);
            lv_anim_pause(current_anim_a);
            lv_image_set_rotation(guider_ui.Control_img_lux, 0);
        }
        break;
    }
    default:
        break;
    }
}

static void Control_btn_home_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Home, guider_ui.Home_del, &guider_ui.Control_del, setup_scr_Home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_Control (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->Control, Control_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Control_slider_temp, Control_slider_temp_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Control_slider_humidity, Control_slider_humidity_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Control_slider_solar, Control_slider_solar_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Control_btn_home, Control_btn_home_event_handler, LV_EVENT_ALL, ui);
}

static void Monitor_btn_home_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Home, guider_ui.Home_del, &guider_ui.Monitor_del, setup_scr_Home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

void events_init_Monitor (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->Monitor_btn_home, Monitor_btn_home_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}
