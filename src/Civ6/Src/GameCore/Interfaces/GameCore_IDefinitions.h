#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IFeatureDefinition1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"

#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IDefinitions1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c50
    static ::Types::GUID GetInterfaceId();
    virtual uint GetTypeHash(GameCore::UnitTypes) = 0;
    virtual uint GetTypeIndex(GameCore::UnitTypes) = 0;
    virtual const char * GetTypeName(GameCore::UnitTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::UnitTypes) = 0;
    virtual uint GetTypeCount_Units() = 0;
    virtual uint GetTypeHash(GameCore::BuildingTypes) = 0;
    virtual uint GetTypeIndex(GameCore::BuildingTypes) = 0;
    virtual const char * GetTypeName(GameCore::BuildingTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::BuildingTypes) = 0;
    virtual uint GetTypeCount_Buildings() = 0;
    virtual uint GetTypeHash(GameCore::CivilizationTypes) = 0;
    virtual uint GetTypeIndex(GameCore::CivilizationTypes) = 0;
    virtual const char * GetTypeName(GameCore::CivilizationTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::CivilizationTypes) = 0;
    virtual uint GetTypeCount_Civilizations() = 0;
    virtual uint GetTypeHash(GameCore::LeaderTypes) = 0;
    virtual uint GetTypeIndex(GameCore::LeaderTypes) = 0;
    virtual const char * GetTypeName(GameCore::LeaderTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::LeaderTypes) = 0;
    virtual uint GetTypeCount_Leaders() = 0;
    virtual uint GetTypeHash(GameCore::ImprovementTypes) = 0;
    virtual uint GetTypeIndex(GameCore::ImprovementTypes) = 0;
    virtual const char * GetTypeName(GameCore::ImprovementTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::ImprovementTypes) = 0;
    virtual uint GetTypeCount_Improvements() = 0;
    virtual uint GetTypeHash(GameCore::FeatureTypes) = 0;
    virtual uint GetTypeIndex(GameCore::FeatureTypes) = 0;
    virtual const char * GetTypeName(GameCore::FeatureTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::FeatureTypes) = 0;
    virtual uint GetTypeCount_Features() = 0;
    virtual uint GetTypeHash(GameCore::ResourceTypes) = 0;
    virtual uint GetTypeIndex(GameCore::ResourceTypes) = 0;
    virtual const char * GetTypeName(GameCore::ResourceTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::ResourceTypes) = 0;
    virtual uint GetTypeCount_Resources() = 0;
    virtual uint GetTypeHash(GameCore::YieldTypes) = 0;
    virtual uint GetTypeIndex(GameCore::YieldTypes) = 0;
    virtual const char * GetTypeName(GameCore::YieldTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::YieldTypes) = 0;
    virtual uint GetTypeCount_Yields() = 0;
    virtual uint GetTypeHash(GameCore::PolicyTypes) = 0;
    virtual uint GetTypeIndex(GameCore::PolicyTypes) = 0;
    virtual const char * GetTypeName(GameCore::PolicyTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::PolicyTypes) = 0;
    virtual uint GetTypeCount_Policies() = 0;
    virtual uint GetTypeHash(GameCore::DistrictTypes) = 0;
    virtual uint GetTypeIndex(GameCore::DistrictTypes) = 0;
    virtual const char * GetTypeName(GameCore::DistrictTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::DistrictTypes) = 0;
    virtual uint GetTypeCount_Districts() = 0;
    virtual uint GetTypeHash(GameCore::TerrainTypes) = 0;
    virtual uint GetTypeIndex(GameCore::TerrainTypes) = 0;
    virtual const char * GetTypeName(GameCore::TerrainTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::TerrainTypes) = 0;
    virtual uint GetTypeCount_Terrain() = 0;
    virtual uint GetTypeHash(GameCore::TerrainClassTypes) = 0;
    virtual uint GetTypeIndex(GameCore::TerrainClassTypes) = 0;
    virtual const char * GetTypeName(GameCore::TerrainClassTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::TerrainClassTypes) = 0;
    virtual uint GetTypeCount_TerrainClass() = 0;
    virtual uint GetTypeHash(GameCore::EraTypes) = 0;
    virtual uint GetTypeIndex(GameCore::EraTypes) = 0;
    virtual const char * GetTypeName(GameCore::EraTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::EraTypes) = 0;
    virtual uint GetTypeCount_Eras() = 0;
    virtual uint GetTypeHash(GameCore::GoodyHutTypes) = 0;
    virtual uint GetTypeIndex(GameCore::GoodyHutTypes) = 0;
    virtual const char * GetTypeName(GameCore::GoodyHutTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::GoodyHutTypes) = 0;
    virtual uint GetTypeCount_GoodyHuts() = 0;
    virtual uint GetTypeHash(GameCore::GameSpeedTypes) = 0;
    virtual uint GetTypeIndex(GameCore::GameSpeedTypes) = 0;
    virtual const char * GetTypeName(GameCore::GameSpeedTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::GameSpeedTypes) = 0;
    virtual uint GetTypeCount_GameSpeeds() = 0;
    virtual uint GetTypeHash(GameCore::MapSizeTypes) = 0;
    virtual uint GetTypeIndex(GameCore::MapSizeTypes) = 0;
    virtual const char * GetTypeName(GameCore::MapSizeTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::MapSizeTypes) = 0;
    virtual uint GetTypeCount_MapSizes() = 0;
    virtual uint GetTypeHash(GameCore::RouteTypes) = 0;
    virtual uint GetTypeIndex(GameCore::RouteTypes) = 0;
    virtual const char * GetTypeName(GameCore::RouteTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::RouteTypes) = 0;
    virtual uint GetTypeCount_Routes() = 0;
    virtual uint GetTypeHash(GameCore::Notifications::Types) = 0;
    virtual uint GetTypeIndex(GameCore::Notifications::Types) = 0;
    virtual const char * GetTypeName(GameCore::Notifications::Types) = 0;
    virtual const char * GetTypeDisplayName(GameCore::Notifications::Types) = 0;
    virtual uint GetTypeCount_Notifications() = 0;
    virtual uint GetTypeHash(GameCore::UnitPromotionTypes) = 0;
    virtual uint GetTypeIndex(GameCore::UnitPromotionTypes) = 0;
    virtual const char * GetTypeName(GameCore::UnitPromotionTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::UnitPromotionTypes) = 0;
    virtual uint GetTypeCount_UnitPromotions() = 0;
    virtual uint GetTypeHash(GameCore::HandicapTypes) = 0;
    virtual uint GetTypeIndex(GameCore::HandicapTypes) = 0;
    virtual const char * GetTypeName(GameCore::HandicapTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::HandicapTypes) = 0;
    virtual uint GetTypeCount_Handicaps() = 0;
    virtual uint GetTypeHash(GameCore::VictoryTypes) = 0;
    virtual uint GetTypeIndex(GameCore::VictoryTypes) = 0;
    virtual const char * GetTypeName(GameCore::VictoryTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::VictoryTypes) = 0;
    virtual uint GetTypeCount_Victories() = 0;
    virtual uint GetTypeHash(GameCore::AgendaTypes) = 0;
    virtual uint GetTypeIndex(GameCore::AgendaTypes) = 0;
    virtual const char * GetTypeName(GameCore::AgendaTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::AgendaTypes) = 0;
    virtual uint GetTypeCount_Agendas() = 0;
    virtual uint GetTypeHash(GameCore::Diplomacy::Deal::Item::Types) = 0;
    virtual uint GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types) = 0;
    virtual const char * GetTypeName(GameCore::Diplomacy::Deal::Item::Types) = 0;
    virtual const char * GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types) = 0;
    virtual uint GetTypeCount_DealItems() = 0;
    virtual uint GetTypeHash(GameCore::GossipTypes) = 0;
    virtual uint GetTypeIndex(GameCore::GossipTypes) = 0;
    virtual const char * GetTypeName(GameCore::GossipTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::GossipTypes) = 0;
    virtual uint GetTypeCount_Gossips() = 0;
    virtual uint GetTypeHash(GameCore::MomentTypes) = 0;
    virtual uint GetTypeIndex(GameCore::MomentTypes) = 0;
    virtual const char * GetTypeName(GameCore::MomentTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::MomentTypes) = 0;
    virtual uint GetTypeCount_Moments() = 0;
    virtual uint GetTypeHash(GameCore::WMDTypes) = 0;
    virtual uint GetTypeIndex(GameCore::WMDTypes) = 0;
    virtual const char * GetTypeName(GameCore::WMDTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::WMDTypes) = 0;
    virtual uint GetTypeCount_WMDs() = 0;
    virtual uint GetTypeHash(GameCore::ContinentTypes) = 0;
    virtual uint GetTypeIndex(GameCore::ContinentTypes) = 0;
    virtual const char * GetTypeName(GameCore::ContinentTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::ContinentTypes) = 0;
    virtual uint GetTypeCount_Continents() = 0;
    virtual uint GetTypeHash(GameCore::GovernmentTypes) = 0;
    virtual uint GetTypeIndex(GameCore::GovernmentTypes) = 0;
    virtual const char * GetTypeName(GameCore::GovernmentTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::GovernmentTypes) = 0;
    virtual uint GetTypeCount_Governments() = 0;
    virtual uint GetTypeHash(GameCore::CivicTypes) = 0;
    virtual uint GetTypeIndex(GameCore::CivicTypes) = 0;
    virtual const char * GetTypeName(GameCore::CivicTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::CivicTypes) = 0;
    virtual uint GetTypeCount_Civics() = 0;
    virtual uint GetTypeHash(GameCore::TechTypes) = 0;
    virtual uint GetTypeIndex(GameCore::TechTypes) = 0;
    virtual const char * GetTypeName(GameCore::TechTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::TechTypes) = 0;
    virtual uint GetTypeCount_Techs() = 0;
    virtual uint GetTypeHash(GameCore::ReligionTypes) = 0;
    virtual uint GetTypeIndex(GameCore::ReligionTypes) = 0;
    virtual const char * GetTypeName(GameCore::ReligionTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::ReligionTypes) = 0;
    virtual uint GetTypeCount_Religions() = 0;
    virtual uint GetTypeHash(GameCore::BeliefTypes) = 0;
    virtual uint GetTypeIndex(GameCore::BeliefTypes) = 0;
    virtual const char * GetTypeName(GameCore::BeliefTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::BeliefTypes) = 0;
    virtual uint GetTypeCount_Beliefs() = 0;
    virtual uint GetTypeHash(GameCore::ProjectTypes) = 0;
    virtual uint GetTypeIndex(GameCore::ProjectTypes) = 0;
    virtual const char * GetTypeName(GameCore::ProjectTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::ProjectTypes) = 0;
    virtual uint GetTypeCount_Projects() = 0;
    virtual uint GetTypeHash(GameCore::GreatPersonIndividualTypes) = 0;
    virtual uint GetTypeIndex(GameCore::GreatPersonIndividualTypes) = 0;
    virtual const char * GetTypeName(GameCore::GreatPersonIndividualTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::GreatPersonIndividualTypes) = 0;
    virtual uint GetTypeCount_GreatPersonIndividuals() = 0;
    virtual uint GetTypeHash(GameCore::TurnTimerTypes) = 0;
    virtual uint GetTypeIndex(GameCore::TurnTimerTypes) = 0;
    virtual const char * GetTypeName(GameCore::TurnTimerTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::TurnTimerTypes) = 0;
    virtual uint GetTypeCount_TurnTimers() = 0;
    virtual uint GetTypeHash(GameCore::RandomEventTypes) = 0;
    virtual uint GetTypeIndex(GameCore::RandomEventTypes) = 0;
    virtual const char * GetTypeName(GameCore::RandomEventTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::RandomEventTypes) = 0;
    virtual uint GetTypeCount_RandomEvents() = 0;
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes) = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces { class IFeatureDefinition1; }

namespace GameCore::Interfaces {

class IDefinitions2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c70
    static ::Types::GUID GetInterfaceId();
    virtual uint GetTypeHash(GameCore::UnitAbilityTypes) = 0;
    virtual uint GetTypeIndex(GameCore::UnitAbilityTypes) = 0;
    virtual const char * GetTypeName(GameCore::UnitAbilityTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::UnitAbilityTypes) = 0;
    virtual uint GetTypeCount_UnitAbilityTypes() = 0;
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes) = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {
inline ::Types::GUID IDefinitions1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9157dce6, 0x2688, 0x4137,
            {0x88, 0x84, 0xc5, 0x24, 0xf5, 0xac, 0xff, 0xdd}};
    return id;
}
}

namespace GameCore::Interfaces {
inline ::Types::GUID IDefinitions2::GetInterfaceId() {
    static const ::Types::GUID id = {0x53a1c1f0, 0x4f86, 0x4b0d,
            {0xa6, 0xd6, 0x9d, 0xff, 0xba, 0x0a, 0xf3, 0x22}};
    return id;
}
}
