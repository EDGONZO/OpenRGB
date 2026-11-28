#pragma once

#include <string>
#include <hidapi.h>
#include "RGBController.h"

#define RK_X104_PACKET_SIZE 65 // 1 byte Report ID (0x00) + 64 bytes payload

class RKX104Controller
{
public:
    RKX104Controller(hid_device* dev_handle, const char* path, std::string dev_name);
    ~RKX104Controller();

    std::string GetDeviceLocation();
    std::string GetNameString();
    std::string GetSerialString();

    void SetColor(unsigned char red, unsigned char green, unsigned char blue);

private:
    hid_device* dev;
    std::string location;
    std::string name;
};
