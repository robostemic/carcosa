#include "AS5600Array.h"

namespace{
    constexpr uint8_t REG_RAW_ANGLE = 0x0C;
    constexpr float COUNTS_TO_RAD = (2.0f * PI) / 4096.0f;
}

bool AS5600Array::begin(const SensorHubConfig& config){
    count_ = min(config.num_encoders, MAX_ENCODERS);
    bool all_ok = true;

    for (uint8_t i = 0; i < count_; i++){
        specs_[i] = config.encoders[i];
        online_[i] = false;

        if (!specs_[i].enabled || !specs_[i].bus) {
            continue;
        }

        specs_[i].bus->begin();
        specs_[i].bus->setClock(config.i2c_clock_hz);
        specs_[i].bus->beginTransmission(specs_[i].i2c_addr);

        if (specs_[i].bus->endTransmission() == 0) {
            online_[i] = true;
        } else {
            all_ok = false;
        }
    }
    return all_ok;
}  

bool AS5600Array::readAll(EncoderReading out_readings[MAX_ENCODERS]) {
    bool any_valid = false;

    for (uint8_t i = 0; i < count_; i++) {
        out_readings[i] = {specs_[i].joint_name, 0.0f, 0, false};

        if (!online_[i]){
            continue;
        }

        TwoWire* bus = specs_[i].bus;
        bus->beginTransmission(specs_[i].i2c_addr);
        bus->write(REG_RAW_ANGLE);
        if (bus->endTransmission(false) != 0) {
            continue;
        }
        
        if (bus->requestFrom(specs_[i].i2c_addr, (uint8_t)2) != 2){
            continue;
        }

        uint16_t raw = (((uint16_t)bus->read() << 8) | bus->read()) & 0x0FFF;
        out_readings[i].raw_counts = raw;
        out_readings[i].angle_rad = raw * COUNTS_TO_RAD;
        out_readings[i].valid = true;

        any_valid = true;
    }

    return any_valid;
}
