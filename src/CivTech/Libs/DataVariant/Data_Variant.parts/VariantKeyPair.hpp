#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Data {

template<unsigned int KeyNameSize>
struct VariantKeyPair {
    ::Data::VariantKey m_key;
    char m_szKeyName[KeyNameSize];
    // XP2 declaration 0x28ec3b0
    ::Data::VariantKey GetKey() const;
    const char * GetKeyName() const;
};

} // namespace Data
