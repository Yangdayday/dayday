/*
* Copyright 2025 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/


/*********************
 *      INCLUDES
 *********************/
#include <stdio.h>
#include <stdlib.h>
#include "lvgl.h"
#include "custom.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**
 * Create a demo application
 */
int32_t current_temperature = 10;
int32_t current_humidity = 40;
int32_t current_lux = 1000;
int32_t temperature = 10;
int32_t humidity = 40;
int32_t lux = 1000;

void temperature_timer_cb(lv_timer_t * t)
{
    lv_ui * gui = lv_timer_get_user_data(t);

    if (temperature == current_temperature) {
    	lv_timer_pause(t);
    	lv_obj_clear_state(gui->Control_sw_air, LV_STATE_CHECKED);
        lv_anim_pause(lv_anim_get(gui->Control_bar_temp, (lv_anim_exec_xcb_t)lv_bar_set_value));
        lv_bar_set_value(gui->Control_bar_temp, 0, LV_ANIM_OFF);
    } else {
    	const int32_t absolute_step = (temperature - current_temperature) / abs(temperature - current_temperature);
    	const int32_t _length = lv_obj_get_width(gui->Control_label_temp_progress);
    	static int32_t absolute_length = 1;
    	if (_length == 100) {
    		absolute_length = -1;
    	} else if (_length == 1) {
    		absolute_length = 1;
    	}
    	current_temperature += absolute_step;

	    lv_obj_set_width(gui->Control_label_temp_progress, _length + absolute_length);
	    lv_label_set_text_fmt(gui->Control_label_temp, "%"LV_PRId32, current_temperature);
    }
}

void humidity_timer_cb(lv_timer_t * t)
{
    lv_ui * gui = lv_timer_get_user_data(t);

    if (humidity == current_humidity) {
    	lv_timer_pause(t);
    	lv_obj_clear_state(gui->Control_sw_humidity, LV_STATE_CHECKED);
    	lv_anim_pause(lv_anim_get(gui->Control_img_humi, (lv_anim_exec_xcb_t)lv_obj_set_y));
    	lv_obj_set_y(gui->Control_img_humi, 3);
    } else {
    	const int32_t absolute_step = (humidity - current_humidity) / abs(humidity - current_humidity);
    	const int32_t _length = lv_obj_get_width(gui->Control_label_humi_progress);
    	static int32_t absolute_length = 1;
    	if (_length == 100) {
    		absolute_length = -1;
    	} else if (_length == 1) {
    		absolute_length = 1;
    	}
    	current_humidity += absolute_step;

	    lv_obj_set_width(gui->Control_label_humi_progress, _length + absolute_length);
	    lv_label_set_text_fmt(gui->Control_label_humi, "%"LV_PRId32, current_humidity);
    }
}

void lux_timer_cb(lv_timer_t * t)
{
    lv_ui * gui = lv_timer_get_user_data(t);

    if (lux == current_lux) {
    	lv_timer_pause(t);
    	lv_obj_clear_state(gui->Control_sw_solar, LV_STATE_CHECKED);
    	lv_anim_pause(lv_anim_get(gui->Control_img_lux, (lv_anim_exec_xcb_t)lv_image_set_rotation));
    	lv_image_set_rotation(gui->Control_img_lux, 0);
    } else {
    	const int32_t absolute_step = (lux - current_lux) / abs(lux - current_lux);
    	const int32_t _length = lv_obj_get_width(gui->Control_label_lux_progress);
    	static int32_t absolute_length = 1;
    	if (_length == 100) {
    		absolute_length = -1;
    	} else if (_length == 1) {
    		absolute_length = 1;
    	}
    	current_lux += absolute_step;

	    lv_obj_set_width(gui->Control_label_lux_progress, _length + absolute_length);
	    lv_label_set_text_fmt(gui->Control_label_lux_num, "%"LV_PRId32, current_lux);
    }
}

void dot1_deleted_callback () {
	lv_obj_add_flag(guider_ui.Home_img_dot_move, LV_OBJ_FLAG_HIDDEN);
	lv_obj_remove_flag(guider_ui.Home_img_dot_move_2, LV_OBJ_FLAG_HIDDEN);
}

void dot3_start_callback () {
	lv_obj_remove_flag(guider_ui.Home_img_dot_move_3, LV_OBJ_FLAG_HIDDEN);
}

void dot4_start_callback () {
	lv_obj_remove_flag(guider_ui.Home_img_dot_move_4, LV_OBJ_FLAG_HIDDEN);
}

void dot_point_delete_callback () {
	lv_obj_remove_flag(guider_ui.Control_img_bottom, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(guider_ui.Control_img_top, LV_OBJ_FLAG_HIDDEN);
}

void custom_init(lv_ui *ui)
{
    /* Add your codes here */
}

