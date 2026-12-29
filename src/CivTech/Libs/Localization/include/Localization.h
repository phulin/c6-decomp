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
