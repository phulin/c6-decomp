#include "AutoVariableString.hpp"
#include "FAutoVariableBase.hpp"

// Linux Civ6 VA 0x3c49f58
AutoVariableString& operator<<(AutoVariableString& saveTo, const unsigned char& readFrom) {
    saveTo.reserve(saveTo.size() + 4);
    saveTo.append_sprintf("%u", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c49fa4
AutoVariableString& operator<<(AutoVariableString& saveTo, const char& readFrom) {
    saveTo.reserve(saveTo.size() + 5);
    saveTo.append_sprintf("%c", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c49ff0
AutoVariableString& operator<<(AutoVariableString& saveTo, const unsigned short& readFrom) {
    saveTo.reserve(saveTo.size() + 7);
    saveTo.append_sprintf("%hu", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a03c
AutoVariableString& operator<<(AutoVariableString& saveTo, const short& readFrom) {
    saveTo.reserve(saveTo.size() + 8);
    saveTo.append_sprintf("%hi", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a088
AutoVariableString& operator<<(AutoVariableString& saveTo, const unsigned int& readFrom) {
    saveTo.reserve(saveTo.size() + 11);
    saveTo.append_sprintf("%u", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a0d3
AutoVariableString& operator<<(AutoVariableString& saveTo, const uint64& readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%u", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a11e
AutoVariableString& operator<<(AutoVariableString& saveTo, const int& readFrom) {
    saveTo.reserve(saveTo.size() + 12);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a169
AutoVariableString& operator<<(AutoVariableString& saveTo, const float& readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%f", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a1b6
AutoVariableString& operator<<(AutoVariableString& saveTo, const double& readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%f", readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a203
AutoVariableString& operator<<(AutoVariableString& saveTo, const bool& readFrom) {
    static const eastl::string s_true("true");
    static const eastl::string s_false("false");
    saveTo.append(readFrom ? s_true : s_false);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a350
AutoVariableString& operator<<(AutoVariableString& saveTo, const AutoVariableString& readFrom) {
    saveTo.append(readFrom);
    return saveTo;
}

// Linux Civ6 VA 0x3c4a368
AutoVariableString& operator<<(AutoVariableString& saveTo, const FAutoVariableBase& readFrom) {
    saveTo.append(readFrom.toString());
    return saveTo;
}
