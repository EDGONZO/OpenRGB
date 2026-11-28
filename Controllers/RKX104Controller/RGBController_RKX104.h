#pragma once

#include "RGBController.h"
#include "RKX104Controller.h"

class RGBController_RKX104 : public RGBController
{
public:
    RGBController_RKX104(RKX104Controller* controller_ptr);
    ~RGBController_RKX104();

    void SetupZones();
    void ResizeZone(int zone, int new_size);

    void DeviceUpdateLEDs();
    void UpdateZoneLEDs(int zone);
    void UpdateSingleLED(int led);

    void DeviceUpdateMode();

private:
    RKX104Controller* controller;
};
