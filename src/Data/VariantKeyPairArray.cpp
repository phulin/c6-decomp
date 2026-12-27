#include "Data/VariantKeyPairArray.hpp"

#include "Data/VariantManager.hpp"
#include "Platform/String.hpp"
#include "au/Data/VariantKeyPairArray.cpp.h"

namespace Data {

// Linux XP2 RVA 0x28ec3e0
template<unsigned Size, unsigned MaxNameSize>
VariantKeyPairArray<Size, MaxNameSize>::VariantKeyPairArray(uint count, const char* baseKey) {
    for (unsigned index = 0; index < count && index < Size; ++index) {
        Platform::snprintf(m_keys[index].m_szKeyName, MaxNameSize, "%s%d", baseKey, index);
        m_keys[index].m_key = VariantManager::DefaultKeyCreator(m_keys[index].m_szKeyName);
    }
}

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
