#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <vl53l8cx.h>

constexpr uint8_t MAX_TOF_SENSORS = 8;
constexpr uint8_t MAX_ENCODERS = 4;

struct ToFPinConfig {
    uint8_t csPin;
    uint8_t lpnPin;
    uint8_t rstPin;
    const char* frameId;
};

struct EncoderChannelConfig {
    // NOTE: &Wire, &Wire1, &Wire2
    TwoWire* bus;
    // NOTE: "pan" or "tilt"
    const char* label;
};

struct SensorHubConfig {
    const char* profileName = "custom";

    // VL53L8CX
    SPIClass* spiBus = &SPI;
    uint8_t tofCount = 0;
    ToFPinConfig tofPins[MAX_TOF_SENSORS] = {};
    uint8_t tofResolution = VL53L8CX_RESOLUTION_4X4;
    uint8_t tofFreqHz = 15;

    // AS5600
    uint8_t encoderCount = 0;
    EncoderChannelConfig encoders[MAX_ENCODERS] = {};
    uint16_t encoderRateHz = 100;


    // NOTE: Single sensor bench test
    static SensorHubConfig benchSingleToF(){
        SensorHubConfig config;
        config.tofCount = 1;
        config.tofPins[0] = {10, 2, 3, "tof_bench_link"};
        config.encoderCount = 0;
        return config;
    }

    // For Watcher's Semantic Navigation prototype
    static SensorHubConfig semi() {
        SensorHubConfig config;
        config.profileName = "semi";
        config.tofCount = 2;
        config.tofPins[0] = {10, 2, 3, "tof_left_link"};
        config.tofPins[1] = {9, 4, 5, "tof_right_link"};
        config.encoderCount = 0;
        return config;
    }

    static SensorHubConfig wallops() {
        SensorHubConfig config;
        config.profileName = "wallops";
        config.tofCount = 4;
        config.tofPins[0] = {10, 2, 3, "tof_array_0_link"};
        config.tofPins[1] = {9, 4, 5, "tof_array_1_link"};
        config.tofPins[2] = {8, 6, 7, "tof_array_2_link"};
        config.tofPins[3] = {24, 25, 26, "tof_array_3_link"};
        config.encoderCount = 2;
        config.encoders[0] = {&Wire, "pan_joint"};
        config.encoders[1] = {&Wire1, "tilt_joint"};
        return config;
    }
};