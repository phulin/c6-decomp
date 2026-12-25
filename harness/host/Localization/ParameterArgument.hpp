#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace Localization {

class String;

class ParameterArgument {
    enum Type { ARGTYPE_NULL, ARGTYPE_INT, ARGTYPE_INT64, ARGTYPE_FLOAT, ARGTYPE_DOUBLE, ARGTYPE_STRING };

public:
    union {
        int i;
        std::int64_t i64;
        float f;
        double d;
    } m_value;
    std::shared_ptr<String> m_str;
    std::string m_Name;
    unsigned int m_StringForm;
    Type m_type;

    ParameterArgument();
    ParameterArgument(const ParameterArgument& other);
    ParameterArgument(ParameterArgument&& other);
    ParameterArgument(int value);
    ParameterArgument(float value);
    ParameterArgument(std::int64_t value);
    ParameterArgument(double value);
    ParameterArgument(const String& value);
    ParameterArgument(String&& value);
    ParameterArgument(const char* value);
    ParameterArgument(const char* value, unsigned int length);
    ParameterArgument& operator=(const ParameterArgument& other);
    ParameterArgument& operator=(ParameterArgument&& other);
};

} // namespace Localization
