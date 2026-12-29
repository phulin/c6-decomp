#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Localization { class String; }

namespace Localization {

class ParameterArgument {
    enum Type { ARGTYPE_NULL = 0, ARGTYPE_INT = 1, ARGTYPE_INT64 = 2, ARGTYPE_FLOAT = 3, ARGTYPE_DOUBLE = 4, ARGTYPE_STRING = 5, };
public:
    union {
        int i;
        int64_t i64;
        float f;
        double d;
    } m_value;
    std::shared_ptr<Localization::String> m_str;
    std::string m_Name;
    unsigned int m_StringForm;
    Localization::ParameterArgument::Type m_type;
    ParameterArgument(const Localization::ParameterArgument &);
    ParameterArgument(Localization::ParameterArgument &&);
    ParameterArgument(const Localization::String &);
    ParameterArgument(const int);
    ParameterArgument(const int64_t);
    ParameterArgument(const float);
    ParameterArgument(const double);
};

} // namespace Localization

#include <memory>
#include <string>
#include <vector>

namespace Localization {

class Language;
class SingleFormString;
class ParameterArgument;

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

C6_ASSERT(sizeof(SharedString) == 0x20);

// Civ6 VA 0x3be0160 constructs both shared values. The cleanups at
// 0x3be0800 identify both vector types. GetLanguage at 0x3be0b30
// returns the final pointer. Access and field names are inferred.
// The vector element types can stay incomplete until a member operation is used.
class __declspec(dllimport) String {
public:
    // XP2 0x2d04210 loads String::Empty through the GOT at 0x3b12018.
#ifdef _WIN32
    static String Empty;
#else
    static const String Empty;
#endif

    String();
    String(const char*);
    String(const char*, unsigned int);
    String(const SingleFormString&);
    String(const String&);
    String(String&&);
    virtual ~String();
    String& operator=(const String&);
    // XP2 imports copy assignment (PLT 0x1fb7c20) for temporaries too.
    String& operator=(const char*);
    // XP2 call at 0x26acd65 tests the byte result.
    bool IsEmpty() const;
    // XP2 0x23ef8ae passes the result directly to char_traits<char>::length.
    const char* toUTF8();
    // Civ6 VA 0x3be0ae0. XP2 checks the result at 0x29e0f3f.
    bool Compose(unsigned int);
    // Civ6 VA 0x3be1a60 appends the argument and returns true in al.
    bool PushArgument(int);
    // Civ6 0x3be1ae0, 0x3be1b60, 0x3be1be0 and 0x3be1c60.
    bool PushArgument(std::int64_t);
    bool PushArgument(float);
    bool PushArgument(double);
    bool PushArgument(String);
    // Civ6 0x3be0b20 and 0x3be1920. Both may return null.
    const char* GetBaseString(unsigned int& length) const;
    const ParameterArgument* GetArgument(unsigned int index) const;
    // Civ6 VAs 0x3be1950, 0x3be1900 and 0x3be1dd0. XP2 0x23805f0
    // names the newly appended argument using its one-based index.
    bool PushArgument(const char*);
    // Civ6 VA 0x3be19d0. String literals carry an explicit length.
    bool PushArgument(const char*, unsigned int);
    unsigned int GetArgumentCount() const;
    void NameArgument(unsigned int, const char*);

private:
    SharedString base;                         // 0x08
    SharedString composed;                     // 0x28
    std::vector<ParameterArgument> arguments;  // 0x48
    std::vector<SingleFormString> forms;       // 0x60
    Language* language;                        // 0x78
};

C6_ASSERT(sizeof(String) == 0x80);

} // namespace Localization

#include <utility>

namespace Localization {

// Imported from the host at XP2 PLT 0x1efe2d0.
__declspec(dllimport) String Lookup(const char* key);

} // namespace Localization

// XP2 passes values by copy (0x241c9a0) and preserves literal sizes
// for the length-aware PushArgument overload (0x2da5ca0).
template<class T>
Localization::String& operator<<(Localization::String& text, T value) {
    text.PushArgument(std::move(value));
    return text;
}

template<unsigned int N>
Localization::String& operator<<(Localization::String& text, const char (&value)[N]) {
    text.PushArgument(value, N - 1);
    return text;
}
