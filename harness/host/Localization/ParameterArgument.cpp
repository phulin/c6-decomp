#include "Localization/ParameterArgument.hpp"
#include "Localization/String.hpp"

namespace Localization {

// Linux Civ6 VA 0x3bebbe0
ParameterArgument::ParameterArgument() : m_StringForm(1), m_type(ARGTYPE_NULL) {}

// Linux Civ6 VA 0x3bebc00
ParameterArgument::ParameterArgument(const ParameterArgument& other)
    : m_value(other.m_value), m_str(other.m_str), m_Name(other.m_Name), m_StringForm(other.m_StringForm), m_type(other.m_type) {}

// Linux Civ6 VA 0x3bebc70
ParameterArgument::ParameterArgument(ParameterArgument&& other)
    : m_value(other.m_value), m_str(std::move(other.m_str)), m_Name(std::move(other.m_Name)), m_StringForm(other.m_StringForm), m_type(other.m_type) {
    other.m_value.i = 0;
    other.m_StringForm = 1;
    other.m_type = ARGTYPE_NULL;
    other.m_str.reset();
    other.m_Name.clear();
}

// Linux Civ6 VA 0x3bebd40
ParameterArgument::ParameterArgument(int value) : m_StringForm(1), m_type(ARGTYPE_INT) { m_value.i = value; }

// Linux Civ6 VA 0x3bebd70
ParameterArgument::ParameterArgument(float value) : m_StringForm(1), m_type(ARGTYPE_FLOAT) { m_value.f = value; }

// Linux Civ6 VA 0x3bebda0
ParameterArgument::ParameterArgument(std::int64_t value) : m_StringForm(1), m_type(ARGTYPE_INT64) { m_value.i64 = value; }

// Linux Civ6 VA 0x3bebdd0
ParameterArgument::ParameterArgument(double value) : m_StringForm(1), m_type(ARGTYPE_DOUBLE) { m_value.d = value; }

// Linux Civ6 VA 0x3bebe00
ParameterArgument::ParameterArgument(const String& value) : m_StringForm(1), m_type(ARGTYPE_STRING) {
    m_str.reset(new String(value));
}

// Linux Civ6 VA 0x3bebec0
ParameterArgument::ParameterArgument(String&& value) : m_StringForm(1), m_type(ARGTYPE_STRING) {
    m_str.reset(new String(std::move(value)));
}

// Linux Civ6 VA 0x3bebf80
ParameterArgument::ParameterArgument(const char* value) : m_StringForm(1), m_type(ARGTYPE_STRING) {
    m_str.reset(new String(value));
}

// Linux Civ6 VA 0x3bec040
ParameterArgument::ParameterArgument(const char* value, unsigned int length) : m_StringForm(1), m_type(ARGTYPE_STRING) {
    m_str.reset(new String(value, length));
}

// Linux Civ6 VA 0x3bec110
ParameterArgument& ParameterArgument::operator=(const ParameterArgument& other) {
    m_type = other.m_type;
    m_str = other.m_str;
    m_value = other.m_value;
    m_StringForm = other.m_StringForm;
    m_Name = other.m_Name;
    return *this;
}

} // namespace Localization
