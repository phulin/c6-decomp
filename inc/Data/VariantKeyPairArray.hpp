#pragma once

#include "Libraries.hpp"

#include "Data/VariantKeyPair.hpp"
#include "uint.hpp"

namespace Data {

template<unsigned int ArraySize, unsigned int MaxNameSize>
struct VariantKeyPairArray {
    using KeyPair = ::Data::VariantKeyPair<ArraySize>;
    VariantKeyPairArray::KeyPair m_keys[ArraySize];
    // XP2 declaration 0x28ec3e0
    VariantKeyPairArray(uint uiCount, const char * pszBaseKey);
    // XP2 declaration 0x28ec3a0
    const VariantKeyPairArray::KeyPair & operator[](uint uiIndex) const;
};

} // namespace Data
