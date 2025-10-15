#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H


String Getinput_blocking(bool display = true);
String Getinput_quick(bool display = true, int8_t end_char = 0x1B, const String &exit_word = "");

#endif