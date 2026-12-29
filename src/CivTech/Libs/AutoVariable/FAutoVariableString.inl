#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline AutoVariableString::AutoVariableString(const char* s) : eastl::string(s) {}
inline AutoVariableString::AutoVariableString(const AutoVariableString&) = default;
