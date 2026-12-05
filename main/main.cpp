#include "Application.h"
#include "Console.h"
#include "board/Relay.h"
#include "support.h"

LOG_TAG(main);

// The relay is off at boot (docs/high-level-design.md, decision 5). Nothing drives RELAY_GPIO while
// the chip is in reset (docs/hardware-bring-up.md), so the pin is driven low before anything else
// runs, esp-mdm included.
static void drive_relay_off() {
    Relay::begin();

    ESP_LOGI(TAG, "Relay driven off (pin reads %d)", Relay::get_level());
}

extern "C" void app_main(void) {
    drive_relay_off();

    static Application application;
    application.begin();

    static Console console(&application);
    ESP_ERROR_CHECK(console.begin());

    // app_main returns: the app task and the console's task run the firmware from here.
}
