#pragma once

#include <memory>
#include <string>
#include <vector>

namespace Localization {

class Language;
class SingleFormString;
class String;

// GetArgument (Civ6 0x3be1920) returns a pointer into 0x38-byte records.
// The numeric constructors at 0x3bebd40 through 0x3bebdd0 share the first
// word. XP2 0x2d4e515 reads the tag and 0x2d4e59f inspects the name.
class ParameterArgument {
public:
    union {
        int integer;
        long longInteger;
        float single;
        double real;
    };
    std::shared_ptr<String> text;
    std::string name;
    unsigned int field30;
    unsigned int kind;
};

static_assert(sizeof(ParameterArgument) == 0x38);

// Civ6 VAs 0x3bdfe00, 0x3bdfef0 and 0x3be0080. The array deleter is
// stored with the shared owner. Field names follow docs/localization.md.
class SharedString {
public:
    SharedString();
    SharedString(const char*, unsigned int);
    SharedString(const SharedString&);
    SharedString(SharedString&&);
    ~SharedString();

private:
    std::shared_ptr<char> buffer;
    unsigned int bufferLength;
    unsigned int offset;
    unsigned int length;
};

static_assert(sizeof(SharedString) == 0x20);

// Civ6 VA 0x3be0160 constructs both shared values. The cleanups at
// 0x3be0800 identify both vector types. GetLanguage at 0x3be0b30
// returns the final pointer. Access and field names are inferred.
// The vector element types can stay incomplete until a member operation is used.
class String {
public:
    // XP2 0x2d04210 loads String::Empty through the GOT at 0x3b12018.
    static const String Empty;

    String();
    String(const char*);
    String(const char*, unsigned int);
    String(const SingleFormString&);
    String(const String&);
    String(String&&);
    virtual ~String();
    String& operator=(const String&);
    String& operator=(const String&&);
    String& operator=(const char*);
    // XP2 call at 0x26acd65 tests the byte result.
    bool IsEmpty() const;
    // XP2 0x23ef8ae passes the result directly to char_traits<char>::length.
    const char* toUTF8();
    // Civ6 VA 0x3be1a60 appends the argument and returns true in al.
    bool PushArgument(int);
    // Civ6 0x3be1ae0, 0x3be1b60, 0x3be1be0 and 0x3be1c60.
    bool PushArgument(long);
    bool PushArgument(float);
    bool PushArgument(double);
    bool PushArgument(String);
    // Civ6 0x3be0b20 and 0x3be1920. Both may return null.
    const char* GetBaseString(unsigned int& length) const;
    const ParameterArgument* GetArgument(unsigned int index) const;
    // Civ6 VAs 0x3be1950, 0x3be1900 and 0x3be1dd0. XP2 0x23805f0
    // names the newly appended argument using its one-based index.
    bool PushArgument(const char*);
    unsigned int GetArgumentCount() const;
    void NameArgument(unsigned int, const char*);

private:
    SharedString base;                         // 0x08
    SharedString composed;                     // 0x28
    std::vector<ParameterArgument> arguments;  // 0x48
    std::vector<SingleFormString> forms;       // 0x60
    Language* language;                        // 0x78
};

static_assert(sizeof(String) == 0x80);

} // namespace Localization
