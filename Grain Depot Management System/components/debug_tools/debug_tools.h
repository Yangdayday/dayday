#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 调试诊断层。
 *
 * 这里放“验证硬件链路”的工具函数：
 * 1. 麦克风链路：分析采集到的 PCM 是否有振幅。
 * 2. 功放链路：生成标准正弦波，绕过麦克风，直接验证 MAX98357 和喇叭。
 */

void debug_print_pcm_amplitude(uint8_t *buf, size_t len);

void debug_play_sine_wave(void);

#ifdef __cplusplus
}
#endif
