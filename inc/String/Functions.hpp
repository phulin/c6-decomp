#pragma once

#include "Libraries.hpp"

#include "String/Base.hpp"

namespace String {

// XP2 declaration 0x20f3400
const bool operator==(const ::String::Base<::String::ASCII>::CharType * szLhs, const ::String::Base<::String::ASCII> & sRhs);

} // namespace String
