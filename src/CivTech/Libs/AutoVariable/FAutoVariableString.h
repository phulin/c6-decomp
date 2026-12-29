#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class YouMustImplementAToStringOperatorForThisTypeError;

class AutoVariableString : public eastl::string {
public:
    // XP2 declaration 0x1fcc9b0
    AutoVariableString() {}
    // XP2 declaration 0x1fe2b40
    AutoVariableString(const char * s);
    AutoVariableString(const eastl::string &);
    // XP2 declaration 0x1fe8dc0
    AutoVariableString(const AutoVariableString & rhs);
private:
    void Error_ToStringOperator_Missing(YouMustImplementAToStringOperatorForThisTypeError &);
};

inline AutoVariableString::AutoVariableString(const char* s) : eastl::string(s) {}
inline AutoVariableString::AutoVariableString(const AutoVariableString&) = default;

inline AutoVariableString::AutoVariableString(const eastl::string& s) : eastl::string(s) {}
