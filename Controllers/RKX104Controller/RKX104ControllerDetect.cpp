#include "DetectionManager.h"
#include "RKX104Controller.h"
#include "RGBController.h"
#include "RGBController_RKX104.h"
#include <hidapi.h>

#define RK_X104_VID             0x0603
#define RK_X104_PID             0x0095

DetectedControllers DetectRKX104Controllers(hid_device_info* info, const std::string& name)
{
    DetectedControllers controllers;
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        RKX104Controller*     controller     = new RKX104Controller(dev, info->path, name);
        RGBController_RKX104* rgb_controller = new RGBController_RKX104(controller);

        controllers.push_back(rgb_controller);
    }

    return controllers;
}

REGISTER_HID_DETECTOR_PU("Royal Kludge RK X104", DetectRKX104Controllers, RK_X104_VID, RK_X104_PID, 0xFF00, 0x01);
