#pragma once
#include "SensorHubConfig.h"

struct EncoderReading {
    const char* joint_name;
    float angle_rad;
    uint16_t raw_counts;
    bool valid;
};

class AS5600Array {
public:
    bool begin(const SensorHubConfig& config);
    bool readAll(EncoderReading out_reading[MAX_ENCODERS]);
    uint8_t count() const { 
        return count_; 
    }
private:
    uint8_t count_ = 0;
    EncoderSpec specs_[MAX_ENCODERS]{};
    bool online_[MAX_ENCODERS]{};
};