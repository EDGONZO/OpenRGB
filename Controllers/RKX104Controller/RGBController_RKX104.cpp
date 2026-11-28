#include "RGBController_RKX104.h"

RGBController_RKX104::RGBController_RKX104(RKX104Controller* controller_ptr)
{
    controller              = controller_ptr;

    name                    = controller->GetNameString();
    vendor                  = "Royal Kludge";
    type                    = DEVICE_TYPE_KEYBOARD;
    description             = "Royal Kludge RK X104 RGB Keyboard";
    location                = controller->GetDeviceLocation();
    serial                  = controller->GetSerialString();

    mode Direct;
    Direct.name             = "Direct";
    Direct.value            = 0;
    Direct.flags            = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode       = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();
}

RGBController_RKX104::~RGBController_RKX104()
{
    delete controller;
}

void RGBController_RKX104::SetupZones()
{
    zone keyboard_zone;
    keyboard_zone.name          = "Keyboard";
    keyboard_zone.type          = ZONE_TYPE_SINGLE;
    keyboard_zone.leds_min      = 1;
    keyboard_zone.leds_max      = 1;
    keyboard_zone.leds_count    = 1;
    keyboard_zone.matrix_map    = NULL;
    zones.push_back(keyboard_zone);

    led keyboard_led;
    keyboard_led.name           = "All Keys";
    leds.push_back(keyboard_led);

    SetupColors();
}

void RGBController_RKX104::ResizeZone(int /*zone*/, int /*new_size*/)
{
}

void RGBController_RKX104::DeviceUpdateLEDs()
{
    RGBColor color = colors[0];
    controller->SetColor(RGBGetRValue(color), RGBGetGValue(color), RGBGetBValue(color));
}

void RGBController_RKX104::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_RKX104::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_RKX104::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}
