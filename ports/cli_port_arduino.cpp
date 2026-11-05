/*
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 Junbo Zheng
 *
 * OpenCli reference port for Arduino: routes the port layer to the
 * board's default 'Serial' object. Copy this file into your sketch and
 * add OpenCli/src to the include path (the Arduino library layout does
 * not compile ports/). Swap the Serial object for a different UART or
 * transport if your wiring needs it.
 */
#include <Arduino.h>

#include "cli_port.h"

extern "C" {

int cli_port_getchar(void)
{
    while (!Serial.available()) {
        delay(1);
    }
    return Serial.read();
}

void cli_port_putchar(char c)
{
    Serial.write(c);
}

void cli_port_puts(const char* s)
{
    Serial.write(s);
}

void cli_port_flush(void)
{
    Serial.flush();
}

void cli_port_raw_mode(void)
{
    /* raw UART -- nothing to do */
}

void cli_port_restore_mode(void)
{
    /* raw UART -- nothing to do */
}

}
