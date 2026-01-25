#if defined(CONTROLLER_USB_KEYBOARD)

#include <M5Unified.h>
#include <USB.h>
#include <USBHIDKeyboard.h>

#include <map>
#include <string>

#include "app/controller.h"

// Maximum simultaneous notes
static constexpr int MAX_SIMULTANEOUS_NOTES = 6;

// Mapping names
static const std::string mappingNames[] = {
    "15 keys (2 rows)",
    "22 keys",
    "22 keys +",
};

// Mapping table
static const std::map<int, char> mappings[] = {
    // Mapping 1: 15 keys
    /*
    asdfghj
    zxcvbnm
    */
    {
        {0, 'a'}, // C4
        {2, 's'}, // D4
        {4, 'd'}, // E4
        {5, 'f'}, // F4
        {7, 'g'}, // G4
        {9, 'h'}, // A4
        {11, 'j'}, // B4
        {12, 'q'}, // C5
        {14, 'w'}, // D5
        {16, 'e'}, // E5
        {17, 'r'}, // F5
        {19, 't'}, // G5
        {21, 'y'}, // A5
        {23, 'u'}, // B5
        {24, 'i'}, // C6
    },
    // Mapping 2: 22 keys
    /*
    qwertyui
    asdfghj
    zxcvbnm
    */
    {
        {0, 'z'}, // C3
        {2, 'x'}, // D3
        {4, 'c'}, // E3
        {5, 'v'}, // F3
        {7, 'b'}, // G3
        {9, 'n'}, // A3
        {11, 'm'}, // B3
        {12, 'a'}, // C4
        {14, 's'}, // D4
        {16, 'd'}, // E4
        {17, 'f'}, // F4
        {19, 'g'}, // G4
        {21, 'h'}, // A4
        {23, 'j'}, // B4
        {24, 'q'}, // C5
        {26, 'w'}, // D5
        {28, 'e'}, // E5
        {29, 'r'}, // F5
        {31, 't'}, // G5
        {33, 'y'}, // A5
        {35, 'u'}, // B5
        {36, 'i'}, // C6
    },
    // Mapping 3: 22 keys with semitones
    /*
     l ;   0 - =   s d   g h j   2 3   5 6 7
    , . / o p [ ] z x c v b n m q w e r t y u i
    */
    {
        {0, ','}, // C3
        {1, 'l'}, // C3#
        {2, '.'}, // D3
        {3, ';'}, // D3#
        {4, '/'}, // E3
        {5, 'o'}, // F3
        {6, '0'}, // F3#
        {7, 'p'}, // G3
        {8, '-'}, // G3#
        {9, '['}, // A3
        {10, '='}, // A3#
        {11, ']'}, // B3
        {12, 'z'}, // C4
        {13, 's'}, // C4#
        {14, 'x'}, // D4
        {15, 'd'}, // D4#
        {16, 'c'}, // E4
        {17, 'v'}, // F4
        {18, 'g'}, // F4#
        {19, 'b'}, // G4
        {20, 'h'}, // G4#
        {21, 'n'}, // A4
        {22, 'j'}, // A4#
        {23, 'm'}, // B4
        {24, 'q'}, // C5
        {25, '2'}, // C5#
        {26, 'w'}, // D5
        {27, '3'}, // D5#
        {28, 'e'}, // E5
        {29, 'r'}, // F5
        {30, '5'}, // F5#
        {31, 't'}, // G5
        {32, '6'}, // G5#
        {33, 'y'}, // A5
        {34, '7'}, // A5#
        {35, 'u'}, // B5
        {36, 'i'}, // C6
    },
};

// keyboard device instance
static USBHIDKeyboard keyboard;

// Filter to prevent old notes from reappearing
static NotesFilter noteFilter;

// Previous state
static Notes prevNotes{37};

static void applyMIDIToUSBKeyboard(const Notes& notes, const int mapping)
{
    // Get mapping
    const std::map<int, char>& currentMapping = mappings[mapping - 1];

    // Limit to latest keys for USB keyboard
    const Notes latestNotes = noteFilter.latest(notes, MAX_SIMULTANEOUS_NOTES);

    for (const auto& [noteIndex, key] : currentMapping) {
        const bool currentState = latestNotes.get(noteIndex) != 0;
        const bool prevState = prevNotes.get(noteIndex) != 0;

        // Send key event only when state changes
        if (currentState && !prevState) {
            // Key pressed
            keyboard.press(key);
        } else if (!currentState && prevState) {
            // Key released
            keyboard.release(key);
        }
    }

    // Update previous state
    prevNotes = notes;
}

void updateController(const Notes& notes, const int mapping)
{
    M5.Display.setCursor(0, 0);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.println("USB Keyboard");

    // MIDI to keyboard processing
    applyMIDIToUSBKeyboard(notes, mapping);
}

void setupController()
{
    // Initialize USB keyboard
    keyboard.begin();
    USB.begin();
    delay(3000);
}

std::string getMappingName(int mapping)
{
    return mappingNames[mapping - 1];
}

#endif // defined(CONTROLLER_USB_KEYBOARD)
