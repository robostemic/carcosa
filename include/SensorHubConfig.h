#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <vl53l8cx.h>

constexpr uint8_t MAX_TOF_SENSORS = 4;
constexpr uint8_t MAX_ENCODERS = 2;
constexpr uint8_t MAX_ZONES = 64;

struct ToFSensorSpec {
    uint8_t cs_pin;
    uint8_t lp_pin;
    const char* frame_id;
};

struct EncoderSpec {
    TwoWire* bus;
    uint8_t i2c_addr;
    const char* joint_name;
    bool enabled;
};

struct SensorHubConfig {
    const char* profile_name;
    uint8_t num_tof;
    ToFSensorSpec tof[MAX_TOF_SENSORS];
    uint32_t spi_clock_hz;
    uint8_t tof_resolution;
    uint8_t tof_frequency_hz;

    uint8_t num_encoders;
    EncoderSpec encoders[MAX_ENCODERS];
    uint32_t i2c_clock_hz;
    uint32_t serial_baud;

    static SensorHubConfig makeBenchie(){
        SensorHubConfig config{};
        config.profile_name = "benchie";
        config.num_tof = 1;
        config.tof[0] = {10, 2, "tof_benchie_0_optical_frame"};
        config.spi_clock_hz = 1000000;
        config.tof_resolution = VL53L8CX_RESOLUTION_8X8;
        config.tof_frequency_hz = 15;
        config.num_encoders = 0;
        config.i2c_clock_hz = 400000;
        config.serial_baud = 921600;
        return config;
    }

    static SensorHubConfig makeSemi(){
        SensorHubConfig config{};
        config.profile_name = "semi";
        config.num_tof = 2;
        config.tof[0] = {10, 2, "tof_left_optical_frame"};
        config.tof[1] = {9, 4, "tof_right_optical_frame"};
        config.spi_clock_hz = 4000000;
        config.tof_resolution = VL53L8CX_RESOLUTION_8X8;
        config.tof_frequency_hz = 15;
        config.num_encoders = 0;
        config.i2c_clock_hz = 400000;
        config.serial_baud = 921600;
        return config;
    }

    static SensorHubConfig makeSemi(){
        SensorHubConfig config{};
        config.profile_name = "semi";
        config.num_tof = 2;
        config.tof[0] = {10, 2, "tof_left_optical_frame"};
        config.tof[1] = {9, 4, "tof_right_optical_frame"};
        config.spi_clock_hz = 4000000;
        config.tof_resolution = VL53L8CX_RESOLUTION_8X8;
        config.tof_frequency_hz = 15;
        config.num_encoders = 0;
        config.i2c_clock_hz = 400000;
        config.serial_baud = 921600;
        return config;
    }
};