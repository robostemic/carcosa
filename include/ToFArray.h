#pragma once
#include "SensorHubConfig.h"

struct ToFFrame {
    uint8_t sensor_index;
    const char* frame_id;
    uint32_t timestamp_us;
    uint8_t num_zones;
    int16_t distance_mm[MAX_ZONES];
    uint8_t target_status[MAX_ZONES];
    uint32_t signal_per_spad[MAX_ZONES];
    uint8_t reflectance[MAX_ZONES];
    uint16_t range_sigma_mm[MAX_ZONES];
};

class ToFArray {
public:
    bool begin(const SensorHubConfig& config);
    bool pollSensor(uint8_t idx, ToFFrame& out_frame);
    uint8_t count() const {
        return count_;
    }
    bool isOnline(uint8_t idx) const {
        return (idx < count_) && online_[idx];
    }
private:
    uint8_t count_ = 0;
    uint8_t num_zones_ = 16;
    ToFSensorSpec specs_[MAX_TOF_SENSORS]{};
    VL53L8CX* drivers_[MAX_TOF_SENSORS]{};
    bool online_[MAX_TOF_SENSORS]{};
};