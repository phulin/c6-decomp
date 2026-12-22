#include "GameCore/Map/Plot/Instance.hpp"
#include "Data/TypedVariantMap.hpp"

namespace GameCore::Map {

// The shared fallback for plots without a property map (XP2 0x3c066e0).
static Data::TypedVariantMap ms_kEmptyMap;

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca7f0
const Instance::PropertyMap& Instance::GetDynamicProperties() const {
    return m_pkProperties ? *m_pkProperties : GameCore::Map::ms_kEmptyMap;
}

// Linux XP2 RVA 0x2bca810
const Instance::PropertyMap& Instance::GetDynamicProperties(GameCore::Map::Properties::Types eType) const {
    const auto& properties = GetDynamicProperties();
    if (eType == GameCore::Map::Properties::Dynamic) return properties;
    const Data::TypedVariant& kValue = properties.GetVariant(static_cast<uint>(eType));
    const auto* pkProperties = static_cast<const Data::TypedVariantKeyedContainer*>(kValue);
    if (!pkProperties) pkProperties = &GameCore::Map::ms_kEmptyMap;
    return *pkProperties;
}

} // namespace GameCore::Map::Plot
