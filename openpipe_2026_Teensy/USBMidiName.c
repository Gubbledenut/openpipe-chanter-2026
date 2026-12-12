// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include "usb_names.h"

// Teensy LC, 3.x and 4.x use the USB product string as their MIDI device name.
#define OPENPIPE_MIDI_NAME_LENGTH 12

struct usb_string_descriptor_struct usb_string_product_name = {
    2 + OPENPIPE_MIDI_NAME_LENGTH * 2,
    3,
    {'O', 'p', 'e', 'n', 'P', 'i', 'p', 'e', '2', '0', '2', '6'}
};
