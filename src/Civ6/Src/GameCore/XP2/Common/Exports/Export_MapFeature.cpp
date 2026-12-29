#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.parts/MapFeature.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeature.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_FeatureLayout.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "au/GameCore/Exports/MapFeature.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ae00
void MapFeature::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8ae40
GameCore::DirectionTypes MapFeature::GetDirection() const {
    if (m_kFeature.IsValid()) return m_kFeature.GetDirection();
    return static_cast<GameCore::DirectionTypes>(-1);
}

// Linux XP2 RVA 0x2c8ae10
GameCore::FeatureTypes MapFeature::GetType() const {
    if (m_kFeature.IsValid()) return m_kFeature.GetType();
    return static_cast<GameCore::FeatureTypes>(-1);
}

// Linux XP2 RVA 0x2c8ada0
void * MapFeature::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IMapFeature1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ae70
const GameCore::Interfaces::IFeatureLayout1 * MapFeature::GetFeatureLayout() const {
    if (m_kFeature.IsValid()) {
        auto* layout = m_kFeature.GetLayout();
        if (layout) return new GameCore::Exports::FeatureLayout(const_cast<GameCore::Map::FeatureLayout *>(layout));
        return nullptr;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8af50
unsigned int MapFeature::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

const GameCore::Interfaces::IMapFeature1::PropertyMap & MapFeature::GetProperties() const {
    if (m_kFeature.IsValid()) return m_kFeature.GetProperties();
    return ms_kEmptyProperties;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ad60
MapFeature::MapFeature(GameCore::Map::Feature::Instance kFeature) : m_kFeature(kFeature), m_uiRefCount(1) {}

} // namespace GameCore::Exports
