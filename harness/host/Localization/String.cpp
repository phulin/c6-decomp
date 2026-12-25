#include "Localization/String.hpp"

#include <cstddef>
#include <cstring>
#include <string>

namespace Platform { int snprintf(char* destination, std::size_t size, const char* format, ...); }

namespace Localization {

void LogError(const char* message);

// Linux Civ6 VA 0x3be0160
String::String() : language(nullptr) {}

// Linux Civ6 VA 0x3be01c0
String::String(const char* text) : language(nullptr) {
    const std::size_t length = text ? std::strlen(text) : 0;
    if (text && length) {
        base = SharedString(text, length);
        ParseBaseString();
    } else {
        base = SharedString("", 0);
    }
}

// Linux Civ6 VA 0x3be04c0
String::String(const char* text, unsigned int length) : language(nullptr) {
    if (text && length) {
        base = SharedString(text, length);
        ParseBaseString();
    } else {
        base = SharedString("", 0);
    }
}

// Linux Civ6 VA 0x3be05d0
String::String(const SingleFormString& form) : language(nullptr) {
    base = form.GetBaseString();
    forms.push_back(form);
}

// Linux Civ6 VA 0x3be06a0
String::String(const String& other)
    : base(other.base), composed(other.composed), arguments(other.arguments), forms(other.forms), language(other.language) {}

// Linux Civ6 VA 0x3be0740
String::String(String&& other)
    : base(std::move(other.base)), composed(std::move(other.composed)), arguments(std::move(other.arguments)),
      forms(std::move(other.forms)), language(other.language) {}

// Linux Civ6 VA 0x3be0800
String::~String() {}

// Linux Civ6 VA 0x3be0860
String& String::operator=(const String& other) {
    base = other.base;
    composed = other.composed;
    arguments = other.arguments;
    forms = other.forms;
    language = other.language;
    return *this;
}

// Linux Civ6 VA 0x3be08d0
String& String::operator=(const String&& other) {
    base = other.base;
    composed = other.composed;
    arguments = other.arguments;
    forms = other.forms;
    language = other.language;
    return *this;
}

// Linux Civ6 VA 0x3be0940
String& String::operator=(const char* text) {
    const std::size_t length = std::strlen(text);
    if (length) base = SharedString(text, length);
    else base = SharedString();
    ParseBaseString();
    return *this;
}

// Linux Civ6 VA 0x3be09d0
bool String::IsEmpty() const {
    unsigned int length = 0;
    base.GetString(length);
    return length == 0;
}

// Linux Civ6 VA 0x3be0a00
const char* String::toUTF8() {
    if (composed.GetLength() == 0) {
        unsigned int length = 0;
        const char* text = toUTF8(length, 1);
        composed = SharedString(text, length);
    }
    unsigned int length = 0;
    return composed.GetString(length);
}

// Linux Civ6 VA 0x3be0b20
const char* String::GetBaseString(unsigned int& length) const { return base.GetString(length); }

// Linux Civ6 VA 0x3be0b30
Language* String::GetLanguage() const { return language; }

// Linux Civ6 VA 0x3be0b40
bool String::SetLanguage(Language* language) {
    this->language = language;
    return true;
}

// Linux Civ6 VA 0x3be0b90
unsigned int String::GetNumForms() const { return forms.size(); }

// Linux Civ6 VA 0x3be1900
unsigned int String::GetArgumentCount() const { return arguments.size(); }

// Linux Civ6 VA 0x3be1920
const ParameterArgument* String::GetArgument(unsigned int index) const {
    if (index < arguments.size()) return &arguments[index];
    return nullptr;
}

// Linux Civ6 VA 0x3be1950
bool String::PushArgument(const char* value) {
    arguments.emplace_back(value);
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be19d0
bool String::PushArgument(const char* value, unsigned int length) {
    arguments.emplace_back(value, length);
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1a60
bool String::PushArgument(int value) {
    arguments.emplace_back(value);
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1ae0
bool String::PushArgument(std::int64_t value) {
    arguments.emplace_back(value);
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1b60
bool String::PushArgument(float value) {
    arguments.emplace_back(value);
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1be0
bool String::PushArgument(double value) {
    arguments.emplace_back(value);
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1c60
bool String::PushArgument(String value) {
    arguments.emplace_back(std::move(value));
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1cd0
bool String::PushArgument(ParameterArgument value) {
    arguments.push_back(std::move(value));
    composed = SharedString();
    return true;
}

// Linux Civ6 VA 0x3be1d40
void String::ClearArguments() {
    arguments.clear();
    composed = SharedString();
}

// Arguments are numbered from one.
// Linux Civ6 VA 0x3be1dd0
void String::NameArgument(unsigned int index, const char* name) {
    if (!name || !*name) {
        LogError("Argument name must be non-zero length.");
        return;
    }
    const unsigned int position = index - 1;
    if (position < arguments.size()) {
        if (arguments[position].m_Name.empty()) {
            std::string wanted(name);
            for (const ParameterArgument& argument : arguments) {
                if (wanted == argument.m_Name) {
                    char message[512] = {};
                    Platform::snprintf(message, sizeof message, "An argument already exists with that name (%s).", wanted.c_str());
                    LogError(message);
                    return;
                }
            }
            arguments[position].m_Name = name;
            composed = SharedString();
        } else {
            char message[512] = {};
            Platform::snprintf(message, sizeof message, "Argument (%i) already has name (%s)", index, arguments[position].m_Name.c_str());
            LogError(message);
        }
    } else {
        char message[512] = {};
        Platform::snprintf(message, sizeof message, "Invalid argument index - %i", index);
        LogError(message);
    }
}

// Linux Civ6 VA 0x3be2090
const char* String::GetName(unsigned int index) const {
    const unsigned int position = index - 1;
    if (position < arguments.size()) {
        const char* name = arguments[position].m_Name.c_str();
        return *name ? name : nullptr;
    }
    char message[512] = {};
    Platform::snprintf(message, sizeof message, "Invalid argument index - %i", index);
    LogError(message);
    return nullptr;
}

} // namespace Localization
