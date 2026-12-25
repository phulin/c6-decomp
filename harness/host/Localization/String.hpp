#pragma once

#include "Localization/ParameterArgument.hpp"
#include "Localization/SharedString.hpp"
#include "Localization/SingleFormString.hpp"

#include <vector>

namespace Localization {

class Language;

// A text key with arguments, or plain text. The forms come from the text database.
class String {
public:
    static const String Empty;

    String();
    String(const char* text);
    String(const char* text, unsigned int length);
    String(const SingleFormString& form);
    String(const String& other);
    String(String&& other);
    virtual ~String();
    String& operator=(const String& other);
    String& operator=(const String&& other);
    String& operator=(const char* text);
    bool IsEmpty() const;
    const char* toUTF8();
    const char* toUTF8(unsigned int& length, int form);
    bool Compose(unsigned int form);
    const char* GetBaseString(unsigned int& length) const;
    Language* GetLanguage() const;
    bool SetLanguage(Language* language);
    unsigned int GetNumForms() const;
    unsigned int GetArgumentCount() const;
    const ParameterArgument* GetArgument(unsigned int index) const;
    bool PushArgument(const char* value);
    bool PushArgument(const char* value, unsigned int length);
    bool PushArgument(int value);
    bool PushArgument(std::int64_t value);
    bool PushArgument(float value);
    bool PushArgument(double value);
    bool PushArgument(String value);
    bool PushArgument(ParameterArgument value);
    void ClearArguments();
    void NameArgument(unsigned int index, const char* name);
    const char* GetName(unsigned int index) const;

private:
    bool ParseBaseString();

    SharedString base;
    SharedString composed;
    std::vector<ParameterArgument> arguments;
    std::vector<SingleFormString> forms;
    Language* language;
};

static_assert(sizeof(String) == 0x80);

String Lookup(const char* key);

} // namespace Localization
