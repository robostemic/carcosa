#include "ToFArray.h"

bool ToFArray::begin(const SensorHubConfig& config) {
    count_ = min(config.num_tof, MAX_TOF_SENSORS);
    num_zones_ = (config.tof_resolution == VL53L8CX_RESOLUTION_8X8) ? 64 : 16;

    SPI.begin();

    for (uint8_t i = 0; i < count_; i++) {
        specs_[i] = config.tof[i];
        online_[i] = false;
        pinMode(specs_[i].lp_pin, OUTPUT);
        digitalWrite(specs_[i].lp_pin, LOW);
        pinMode(specs_[i].cs_pin, OUTPUT);
        digitalWrite(specs_[i].cs_pin, HIGH);
    }

    delay(20);

    bool all_ok = true;

    for (uint8_t i = 0; i < count_; i++) {
        digitalWrite(specs_[i].lp_pin, HIGH);
        delay(15);

        drivers_[i] = new VL53L8CX(&SPI, specs_[i].cs_pin,  config.spi_clock_hz);
        drivers_[i]->begin();

        if (drivers_[i]->init() != 0) {
            all_ok = false;
            continue;
        }

        drivers_[i]->set_resolution(config.tof_resolution);
        drivers_[i]->set_ranging_frequency_hz(config.tof_frequency_hz);

        if (drivers_[i]->start_ranging() == 0) {
            online_[i] = true;
        } else {
            all_ok = false;
        }
    }

    return all_ok;
}

bool ToFArray::pollSensor(uint8_t idx, ToFFrame& out_frame) {
    if (idx >= count_ || !online_[idx]) {
        return false;
    }

    uint8_t ready = 0;
    drivers_[idx]->check_data_ready(&ready);
    
    if (!ready) {
        return false;
    }

    VL53L8CX_ResultsData raw{};
    if (drivers_[idx]->get_ranging_data(&raw) != 0) {
        return false;
    }

    out_frame.sensor_index = idx;
    out_frame.frame_id = specs_[idx].frame_id;
    out_frame.timestamp_us = micros();
    out_frame.num_zones = num_zones_;

    for (uint8_t z = 0;  z < num_zones_; z++) {
        out_frame.distance_mm[z] = raw.distance_mm[z];
        out_frame.target_status[z] = raw.target_status[z];
        out_frame.signal_per_spad[z] = raw.signal_per_spad[z];
        out_frame.reflectance[z] = raw.reflectance[z];
        out_frame.range_sigma_mm[z] = raw.range_sigma_mm[z];
    }

    return true;
}