#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace Localization {

class Language;
class String;

// XP2 imports these values from Civ6. Host addresses and the limits of the
// recovered member names are documented in docs/localization.md.
struct SharedString {
    std::shared_ptr<char> buffer;
    unsigned int bufferLength = 0;
    unsigned int offset = 0;
    unsigned int length = 0;
};

struct ParameterArgument {
    union {
        int integer;
        long longInteger;
        float single;
        double real;
    };
    std::shared_ptr<String> text;
    std::string name;
    std::uint32_t field30 = 1;
    std::uint32_t kind = 0;
};

struct StringParameter {
    // The host copies seven 32-bit values, then three pairs of shared owners.
    // Their individual meanings are outside the value-copy path.
    std::uint32_t field00 = 0, field04 = 0, field08 = 0, field0c = 0;
    std::uint32_t field10 = 0, field14 = 0, field18 = 0;
    struct Binding {
        std::shared_ptr<ParameterArgument> argument;
        std::shared_ptr<StringParameter> parameter;
    };
    Binding bindings[3];
    std::vector<StringParameter> children;
};

struct SingleFormString {
    virtual ~SingleFormString() = default;
    SharedString base;
    SharedString composed;
    unsigned int plurality = 1;
    std::uint32_t gender = 1;
    std::vector<SharedString> traits;
    std::vector<StringParameter> parameters;
    bool field80 = false;
    bool parsed = false;
};

class String {
public:
    String() = default;
    String(const String&) = default;
    String(String&&) = default;
    virtual ~String() = default;
    String& operator=(const String&) = default;

    SharedString base;
    SharedString composed;
    std::vector<ParameterArgument> arguments;
    std::vector<SingleFormString> forms;
    Language* language = nullptr;
};

// Gameplay records keep the source key and arguments without composing text.
String Lookup(const char* key);
String& operator<<(String&, int);
String& operator<<(String&, float);
String& operator<<(String&, const char*);

static_assert(sizeof(SharedString) == 0x20);
static_assert(sizeof(String) == 0x80);

} // namespace Localization

namespace Serialization {
std::ostream& Write(std::ostream&, const Localization::String&);
std::istream& Read(std::istream&, Localization::String&);
} // namespace Serialization
