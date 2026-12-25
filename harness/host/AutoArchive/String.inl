#pragma once

#include "AutoVariableString.hpp"

inline AutoVariableString::AutoVariableString() = default;
inline AutoVariableString::AutoVariableString(const char* s) : eastl::string(s) {}
inline AutoVariableString::AutoVariableString(const eastl::string& s) : eastl::string(s) {}
inline AutoVariableString::AutoVariableString(const AutoVariableString&) = default;
