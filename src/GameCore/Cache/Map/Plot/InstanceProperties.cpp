#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "au/GameCore/Cache/Map/Plot/InstanceProperties.cpp.h"

namespace GameCore::Cache::Map::Plot {

// The empty map uses the host's constructor and destructor. Keep its
// static initialization with the two accessors that return it.
static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

// Linux XP2 RVA 0x27f8bf0
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetCachedProperties() const {
    return m_pkCachedProperties ? *m_pkCachedProperties : ms_kEmptyProperties;
}

// Linux XP2 RVA 0x27f8c10
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetCachedProperties(uint hKey) const {
    if (m_pkCachedProperties) {
        auto* variant = m_pkCachedProperties->FindVariant(hKey);
        if (variant) {
            auto* properties = static_cast<::Data::TypedVariantKeyedContainer*>(*variant);
            if (properties) return *properties;
        }
    }
    return ms_kEmptyProperties;
}

} // namespace GameCore::Cache::Map::Plot
