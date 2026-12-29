#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKeyPairArray.inl"
#include "au/Data/VariantKeyPairArray.cpp.h"

namespace Data {

// Linux XP2 RVA 0x28ec3a0
template<unsigned Size, unsigned MaxNameSize>
auto VariantKeyPairArray<Size, MaxNameSize>::operator[](uint index) const -> const KeyPair& {
    return m_keys[index];
}

// Linux XP2 RVA 0x28ec3b0
template<unsigned KeyNameSize>
VariantKey VariantKeyPair<KeyNameSize>::GetKey() const { return m_key; }

template struct VariantKeyPairArray<64, 64>;
template struct VariantKeyPair<64>;

} // namespace Data
