# Releases reach the device over the air

A push to `main` runs Firmware/ToiletAutomation, which releases the firmware to IoT Support. A
push that changes only docs releases too. Every device with OTA on installs the release when it
next boots.

A release that breaks the boot-time update check cannot be fixed over the air, because the check
is what would fetch the fix. Each device then needs a USB flash. On 2026-11-28, an Intercom
release built on the same esp-libs overflowed the main task's stack in that check and left every
intercom in a reset loop.

Before you push a change to the firmware, or to the esp-libs components it uses, suggest a bench
OTA check to the operator:

- flash the build onto the bench board, with OTA on for it in IoT Support;
- let it get through the update check, install the release over the air, and reach
  `Application: Ready`.

A bench test with OTA off never runs the update check. The WC Speaker has had OTA off since it was
provisioned.
