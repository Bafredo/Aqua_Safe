#ifndef WEBUI_H
#define WEBUI_H

#include <Arduino.h>

class WebUI {
public:
    static void StartAP();
    static void HandleClient();
};

#endif
