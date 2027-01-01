#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <vl53l8cx.h>

constexpr uint8_t MAX_TOF_SENSORS = 4;
constexpr uint8_t MAX_ENCODERS = 2;
constexpr uint8_t MAX_ZONES = 64;

// Setting hardware pins here to ensure sensors remain safe during reset
constexpr uint8_t BOARD_ALL_CS[MAX_TOF_SENSORS] = {10, 9, 8, 24};
constexpr uint8_t BOARD_ALL_LP[MAX_TOF_SENSORS] = {2, 5, 6, 25};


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
    // NOTE: 1-60 Hz (4x4) or 1-15 Hz (8x8)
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
        config.spi_clock_hz = 2500000;
        config.tof_resolution = VL53L8CX_RESOLUTION_4X4;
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
        config.spi_clock_hz = 2500000;
        config.tof_resolution = VL53L8CX_RESOLUTION_8X8;
        config.tof_frequency_hz = 15;
        config.num_encoders = 0;
        config.i2c_clock_hz = 400000;
        config.serial_baud = 921600;
        return config;
    }

    static SensorHubConfig makeWallops() {
        SensorHubConfig config{};
        config.profile_name = "wallops";
        config.num_tof = 4;
        config.tof[0] = {10, 2,  "tof_0_optical_frame"};
        config.tof[1] = {9,  4,  "tof_1_optical_frame"};
        config.tof[2] = {8,  6,  "tof_2_optical_frame"};
        config.tof[3] = {24, 25, "tof_3_optical_frame"};
        config.spi_clock_hz = 2500000;
        config.tof_resolution = VL53L8CX_RESOLUTION_8X8;
        config.tof_frequency_hz = 15;

        config.num_encoders = 2;
        config.encoders[0] = {&Wire,  0x36, "pan_joint",  true};
        config.encoders[1] = {&Wire1, 0x36, "tilt_joint", true};
        config.spi_clock_hz = 400000;
        config.serial_baud = 921600;
        return config;
    }
};