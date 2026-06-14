#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 5 秒录音复读应用。
 *
 * 调用 delayed_repeat_app_start() 后：
 * - 初始化 INMP441 麦克风驱动。
 * - 初始化 MAX98357 功放驱动。
 * - 创建 FreeRTOS 音频任务。
 * - 播放 1 秒提示音。
 * - 只录音 5 秒。
 * - 暂停麦克风并播放刚录到的 5 秒音频，避免循环反馈。
 */

esp_err_t delayed_repeat_app_start(void);

#ifdef __cplusplus
}
#endif
