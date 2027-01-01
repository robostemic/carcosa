#include "SensorHub.h"

bool SensorHub::begin(const SensorHubConfig& config) {
    config_ = config;
    bool enc_ok = encoders_.begin(config_);
    bool tof_ok = tof_.begin(config_);
    Serial.printf("{\"event\":\"boot\",\"profile\":\"%s\",\"tof_ok\":%d,\"enc_ok\":%d}\n",
                config_.profile_name, tof_ok ? 1 : 0, enc_ok ? 1 : 0);
  return tof_ok && enc_ok;
}

void SensorHub::update(){
    if (encoders_.count() > 0) {
        encoders_.readAll(enc_buf_);
    }

    for (uint8_t i = 0; i < tof_.count(); i++) {
        if (tof_.pollSensor(i, frame_buf_)) {
            publishToFrame(frame_buf_, enc_buf_);
        }
    }
}

void SensorHub::publishToFrame(const ToFFrame& f, const EncoderReading enc[MAX_ENCODERS]) {
    Serial.printf("{\"t_us\":%lu,\"frame_id\":\"%s\",\"zones\":%u",
            f.timestamp_us, f.frame_id, f.num_zones);

    if (encoders_.count() >= 2) {
        Serial.printf(",\"pan_rad\":%.5f,\"tilt_rad\":%.5f", enc[0].angle_rad, enc[1].angle_rad);
    }

    Serial.print(",\"d\":[");
    for (uint8_t z = 0; z < f.num_zones; z++) {
        Serial.printf("%d%s", f.distance_mm[z], (z + 1 < f.num_zones) ? "," : "");
    }
    Serial.print("],\"st\":[");
    for (uint8_t z = 0; z < f.num_zones; z++) {
        Serial.printf("%u%s", f.target_status[z], (z + 1 < f.num_zones) ? "," : "");
    }
    Serial.print("],\"sig\":[");
    for (uint8_t z = 0; z < f.num_zones; z++) {
        Serial.printf("%lu%s", f.signal_per_spad[z], (z + 1 < f.num_zones) ? "," : "");
    }
    Serial.print("],\"refl\":[");
    for (uint8_t z = 0; z < f.num_zones; z++) {
        Serial.printf("%u%s", f.reflectance[z], (z + 1 < f.num_zones) ? "," : "");
    }
    Serial.print("],\"sig_mm\":[");
    for (uint8_t z = 0; z < f.num_zones; z++) {
        Serial.printf("%u%s", f.range_sigma_mm[z], (z + 1 < f.num_zones) ? "," : "");
    }
    Serial.println("]}");
}