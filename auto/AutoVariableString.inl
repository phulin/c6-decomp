#pragma once
#include "AutoVariableString.hpp"
inline AutoVariableString::AutoVariableString(const char* s) : eastl::string(s) {}
inline AutoVariableString::AutoVariableString(const AutoVariableString&) = default;
