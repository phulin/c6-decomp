#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeature.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_FeatureLayout.h"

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

// Linux XP2 RVA 0x2c8ae70
const GameCore::Interfaces::IFeatureLayout1 * MapFeature::GetFeatureLayout() const {
    if (m_kFeature.IsValid()) {
        auto* layout = m_kFeature.GetLayout();
        if (layout) {
            return new GameCore::Exports::FeatureLayout(const_cast<GameCore::Map::FeatureLayout *>(layout));
        }
    }
    return nullptr;
}

static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

// Linux XP2 RVA 0x2c8aee0
const GameCore::Interfaces::IMapFeature1::PropertyMap & MapFeature::GetProperties() const {
    if (m_kFeature.IsValid()) return m_kFeature.GetProperties();
    return ms_kEmptyProperties;
}

// Linux XP2 RVA 0x2c8ad60
MapFeature::MapFeature(GameCore::Map::Feature::Instance kFeature) : m_kFeature(kFeature), m_uiRefCount(1) {}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void MapFeature::operator delete(void* p) { Context::Free(p); }

MapFeature::~MapFeature() = default;

// Linux XP2 RVA 0x2c8ad50
void* MapFeature::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
