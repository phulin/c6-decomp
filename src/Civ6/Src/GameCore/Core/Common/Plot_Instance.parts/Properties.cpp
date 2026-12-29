#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "au/GameCore/Map/Plot/Properties.cpp.h"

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
    if (eType == Properties::Dynamic) {
        return GetDynamicProperties();
    } else {
        const Data::TypedVariant& kValue = GetDynamicProperties().GetVariant(static_cast<uint>(eType));
        const PropertyMap* pkProperties = kValue;
        if (pkProperties != nullptr) {
            return *pkProperties;
        }
    }
    return ms_kEmptyMap;
}

} // namespace GameCore::Map::Plot
