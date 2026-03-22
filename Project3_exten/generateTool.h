#pragma once
#include<cmath>
#include<iostream>
// 此次double 均为正数

#define SAMPLE_RATE 500 //采样率
#define INFOMATION_TIME 100// 最长时长
#define SAMPLE_COUNT  SAMPLE_RATE*INFOMATION_TIME // 总采样点
#define COVER_FREQ 100 // 载波频率
#define ANALOG_FREQ 40 // 模拟信号频率
#define BPS 10 // 数字信号
#define PI  cos(-1)


// 函数声明
int generate_cover_signal(double* cover, const int size); // 生成载波信号
int simulate_digital_modulation_signal(unsigned char* message, const int size); // 生成数字信号
int simulate_analog_modulation_signal(double* message, const int size); // 生成模拟信号
int modulate_digital_frequency(double* cover, const int cover_len, const unsigned char* message, const int msg_len); // FM
int modulate_analog_frequency(double* cover, const int cover_len, const  double* message, const int msg_len); // FSK
int modulate_digital_amplitude(double* cover, const int cover_len, const unsigned char* message, const int msg_len); // AM
int modulate_analog_amplitude(double* cover, const int cover_len, const double* message, const int msg_len); // ASK
int modulate_digital_phase(double* cover, const int cover_len, const unsigned char* message, const int msg_len); // PM
int modulate_analog_phase(double* cover, const int cover_len, const double* message, const int msg_len); // PSK