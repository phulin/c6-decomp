#include "Data/TypedVariantVectorMap.hpp"
#include "auto/GameCore/Exports/MapFeature.inl"
#include "auto/GameCore/Map/Feature/Instance.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IMapFeature1.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IFeatureLayout1.hpp"
#include "GameCore/Exports/FeatureLayout.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Exports/MapFeature.hpp"
#include "au/GameCore/Exports/MapFeature.cpp.h"

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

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
