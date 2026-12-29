#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKeyPair.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Data {

template<unsigned int ArraySize, unsigned int MaxNameSize>
struct VariantKeyPairArray {
    using KeyPair = ::Data::VariantKeyPair<ArraySize>;
    KeyPair m_keys[ArraySize];
    // XP2 declaration 0x28ec3e0
    VariantKeyPairArray(uint uiCount, const char * pszBaseKey);
    // XP2 declaration 0x28ec3a0
    const KeyPair & operator[](uint uiIndex) const;
};

} // namespace Data
