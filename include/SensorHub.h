#pragma once
#include "ToFArray.h"
#include "AS5600Array.h"

class SensorHub{
public:
    bool begin(const SensorHubConfig& config);
    void update();
private:
    void publishToFrame(const ToFFrame& frame, const EncoderReading encoders[MAX_ENCODERS]);

    SensorHubConfig config_{};
    ToFArray tof_{};
    AS5600Array encoders_{};
    ToFFrame frame_buf_{};
    EncoderReading enc_buf_[MAX_ENCODERS]{};
};