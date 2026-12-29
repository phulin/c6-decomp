#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKeyPairArray.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Reconstruction/src/Platform/String.hpp"

namespace Data {

// Linux XP2 RVA 0x28ec3e0
template<unsigned Size, unsigned MaxNameSize>
VariantKeyPairArray<Size, MaxNameSize>::VariantKeyPairArray(uint count, const char* baseKey) {
    for (unsigned index = 0; index < count && index < Size; ++index) {
        Platform::snprintf(m_keys[index].m_szKeyName, MaxNameSize, "%s%d", baseKey, index);
        m_keys[index].m_key = VariantManager::DefaultKeyCreator(m_keys[index].m_szKeyName);
    }
}

} // namespace Data
