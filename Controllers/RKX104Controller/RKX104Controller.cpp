#include "RKX104Controller.h"
#include <cstring>

RKX104Controller::RKX104Controller(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev         = dev_handle;
    location    = path;
    name        = dev_name;
}

RKX104Controller::~RKX104Controller()
{
    hid_close(dev);
}

std::string RKX104Controller::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string RKX104Controller::GetNameString()
{
    return(name);
}

std::string RKX104Controller::GetSerialString()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    std::wstring return_wstring = serial_string;
    std::string return_string(return_wstring.begin(), return_wstring.end());

    return(return_string);
}

void RKX104Controller::SetColor(unsigned char red, unsigned char green, unsigned char blue)
{
    unsigned char buf[RK_X104_PACKET_SIZE];

    /*-----------------------------------------------------*\
    | Enviar paquete de vista previa en vivo (85 06 00 R G B)|
    \*-----------------------------------------------------*/
    memset(buf, 0x00, RK_X104_PACKET_SIZE);
    buf[0] = 0x00; // Report ID
    buf[1] = 0x85;
    buf[2] = 0x06;
    buf[3] = 0x00;
    buf[4] = red;
    buf[5] = green;
    buf[6] = blue;
    hid_write(dev, buf, RK_X104_PACKET_SIZE);

    /*-----------------------------------------------------*\
    | Enviar actualización de estado de color (85 04 R G B) |
    \*-----------------------------------------------------*/
    memset(buf, 0x00, RK_X104_PACKET_SIZE);
    buf[0] = 0x00; // Report ID
    buf[1] = 0x85;
    buf[2] = 0x04;
    buf[3] = red;
    buf[4] = green;
    buf[5] = blue;
    hid_write(dev, buf, RK_X104_PACKET_SIZE);
}
