#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reporting {

class Value {
public:
    // XP2 declaration 0x2d4b2a0
    unsigned int GetKey() const;
    // XP2 declaration 0x2d4c920
    ~Value();
    // XP2 declaration 0x2d4c970
    Value(unsigned int key, bool bValue);
    // XP2 declaration 0x2d4c9b0
    Value(unsigned int key, int32_t iValue);
    // XP2 declaration 0x2d4c9f0
    Value(unsigned int key, uint32_t uiValue);
    // XP2 declaration 0x2d4ca30
    Value(unsigned int key, float fValue);
    // XP2 declaration 0x2d4ca80
    Value(unsigned int key, int64_t iValue);
    // XP2 declaration 0x2d4cac0
    Value(unsigned int key, uint64_t uiValue);
    // XP2 declaration 0x2d4cb00
    Value(unsigned int key, const char * pszString);
    // XP2 declaration 0x2d4cb40
    // DWARF: Value(uint key, const char16 * pszString);
    Value(unsigned int key, const xp2::Type<"char16"> * pszString);
    // XP2 declaration 0x2d4cb90
    Value(unsigned int key, const bool * pbValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cbe0
    Value(unsigned int key, const int32_t * piValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cc30
    Value(unsigned int key, const uint32_t * puiValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cc80
    Value(unsigned int key, const int64_t * piValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4ccd0
    Value(unsigned int key, const uint64_t * puiValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cd20
    Value(unsigned int key, const float * pfValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4ce30
    // DWARF: Value(uint key, const Data::TypedVariant & kVariant);
    Value(unsigned int key, const xp2::Type<"Data::TypedVariant"> & kVariant);
    // XP2 declaration 0x2d4ce80
    // DWARF: Value(uint key, Data::TypedVariant * pkVariant);
    Value(unsigned int key, xp2::Type<"Data::TypedVariant"> * pkVariant);
private:
    unsigned int m_uiKey;  // 0x0
    xp2::Type<"Data::TypedVariant"> m_kVariant;  // 0x8
};

} // namespace xp2::GameCore::Reporting
