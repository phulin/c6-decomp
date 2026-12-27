#pragma once

#include "Libraries.hpp"

#include "Data/VariantKey.hpp"
#include "uint.hpp"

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
