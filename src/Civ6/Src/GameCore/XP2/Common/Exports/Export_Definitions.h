#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IFeatureDefinition1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDefinitions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDefinitions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class Definitions : public GameCore::Interfaces::IDefinitions1, public GameCore::Interfaces::IDefinitions2 {
public:
    // XP2 declaration 0x2c7ea60
    Definitions();
    // XP2 declaration 0x2c7ea90
    ~Definitions();
    // XP2 declaration 0x2c7eaa0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7eb40
    virtual uint GetTypeHash(GameCore::UnitTypes eType);
    // XP2 declaration 0x2c7eb70
    virtual uint GetTypeIndex(GameCore::UnitTypes eType);
    // XP2 declaration 0x2c7eba0
    virtual const char * GetTypeName(GameCore::UnitTypes eType);
    // XP2 declaration 0x2c7ebd0
    virtual const char * GetTypeDisplayName(GameCore::UnitTypes eType);
    // XP2 declaration 0x2c7ec00
    virtual uint GetTypeCount_Units();
    // XP2 declaration 0x2c7ec20
    virtual uint GetTypeHash(GameCore::BuildingTypes eType);
    // XP2 declaration 0x2c7ec50
    virtual uint GetTypeIndex(GameCore::BuildingTypes eType);
    // XP2 declaration 0x2c7ec80
    virtual const char * GetTypeName(GameCore::BuildingTypes eType);
    // XP2 declaration 0x2c7ecb0
    virtual const char * GetTypeDisplayName(GameCore::BuildingTypes eType);
    // XP2 declaration 0x2c7ece0
    virtual uint GetTypeCount_Buildings();
    // XP2 declaration 0x2c7ed00
    virtual uint GetTypeHash(GameCore::CivilizationTypes eType);
    // XP2 declaration 0x2c7ed30
    virtual uint GetTypeIndex(GameCore::CivilizationTypes eType);
    // XP2 declaration 0x2c7ed60
    virtual const char * GetTypeName(GameCore::CivilizationTypes eType);
    // XP2 declaration 0x2c7ed90
    virtual const char * GetTypeDisplayName(GameCore::CivilizationTypes eType);
    // XP2 declaration 0x2c7edc0
    virtual uint GetTypeCount_Civilizations();
    // XP2 declaration 0x2c7ede0
    virtual uint GetTypeHash(GameCore::LeaderTypes eType);
    // XP2 declaration 0x2c7ee10
    virtual uint GetTypeIndex(GameCore::LeaderTypes eType);
    // XP2 declaration 0x2c7ee40
    virtual const char * GetTypeName(GameCore::LeaderTypes eType);
    // XP2 declaration 0x2c7ee70
    virtual const char * GetTypeDisplayName(GameCore::LeaderTypes eType);
    // XP2 declaration 0x2c7eea0
    virtual uint GetTypeCount_Leaders();
    // XP2 declaration 0x2c7eec0
    virtual uint GetTypeHash(GameCore::ImprovementTypes eType);
    // XP2 declaration 0x2c7eef0
    virtual uint GetTypeIndex(GameCore::ImprovementTypes eType);
    // XP2 declaration 0x2c7ef20
    virtual const char * GetTypeName(GameCore::ImprovementTypes eType);
    // XP2 declaration 0x2c7ef50
    virtual const char * GetTypeDisplayName(GameCore::ImprovementTypes eType);
    // XP2 declaration 0x2c7ef80
    virtual uint GetTypeCount_Improvements();
    // XP2 declaration 0x2c7efa0
    virtual uint GetTypeHash(GameCore::FeatureTypes eType);
    // XP2 declaration 0x2c7efd0
    virtual uint GetTypeIndex(GameCore::FeatureTypes eType);
    // XP2 declaration 0x2c7f000
    virtual const char * GetTypeName(GameCore::FeatureTypes eType);
    // XP2 declaration 0x2c7f030
    virtual const char * GetTypeDisplayName(GameCore::FeatureTypes eType);
    // XP2 declaration 0x2c7f060
    virtual uint GetTypeCount_Features();
    // XP2 declaration 0x2c7f080
    virtual uint GetTypeHash(GameCore::ResourceTypes eType);
    // XP2 declaration 0x2c7f0b0
    virtual uint GetTypeIndex(GameCore::ResourceTypes eType);
    // XP2 declaration 0x2c7f0e0
    virtual const char * GetTypeName(GameCore::ResourceTypes eType);
    // XP2 declaration 0x2c7f110
    virtual const char * GetTypeDisplayName(GameCore::ResourceTypes eType);
    // XP2 declaration 0x2c7f140
    virtual uint GetTypeCount_Resources();
    // XP2 declaration 0x2c7f160
    virtual uint GetTypeHash(GameCore::YieldTypes eType);
    // XP2 declaration 0x2c7f190
    virtual uint GetTypeIndex(GameCore::YieldTypes eType);
    // XP2 declaration 0x2c7f1c0
    virtual const char * GetTypeName(GameCore::YieldTypes eType);
    // XP2 declaration 0x2c7f1f0
    virtual const char * GetTypeDisplayName(GameCore::YieldTypes eType);
    // XP2 declaration 0x2c7f220
    virtual uint GetTypeCount_Yields();
    // XP2 declaration 0x2c7f240
    virtual uint GetTypeHash(GameCore::PolicyTypes eType);
    // XP2 declaration 0x2c7f270
    virtual uint GetTypeIndex(GameCore::PolicyTypes eType);
    // XP2 declaration 0x2c7f2a0
    virtual const char * GetTypeName(GameCore::PolicyTypes eType);
    // XP2 declaration 0x2c7f2d0
    virtual const char * GetTypeDisplayName(GameCore::PolicyTypes eType);
    // XP2 declaration 0x2c7f300
    virtual uint GetTypeCount_Policies();
    // XP2 declaration 0x2c7f320
    virtual uint GetTypeHash(GameCore::DistrictTypes eType);
    // XP2 declaration 0x2c7f350
    virtual uint GetTypeIndex(GameCore::DistrictTypes eType);
    // XP2 declaration 0x2c7f380
    virtual const char * GetTypeName(GameCore::DistrictTypes eType);
    // XP2 declaration 0x2c7f3b0
    virtual const char * GetTypeDisplayName(GameCore::DistrictTypes eType);
    // XP2 declaration 0x2c7f3e0
    virtual uint GetTypeCount_Districts();
    // XP2 declaration 0x2c7f400
    virtual uint GetTypeHash(GameCore::TerrainTypes eType);
    // XP2 declaration 0x2c7f430
    virtual uint GetTypeIndex(GameCore::TerrainTypes eType);
    // XP2 declaration 0x2c7f460
    virtual const char * GetTypeName(GameCore::TerrainTypes eType);
    // XP2 declaration 0x2c7f490
    virtual const char * GetTypeDisplayName(GameCore::TerrainTypes eType);
    // XP2 declaration 0x2c7f4c0
    virtual uint GetTypeCount_Terrain();
    // XP2 declaration 0x2c7f4e0
    virtual uint GetTypeHash(GameCore::TerrainClassTypes eType);
    // XP2 declaration 0x2c7f510
    virtual uint GetTypeIndex(GameCore::TerrainClassTypes eType);
    // XP2 declaration 0x2c7f540
    virtual const char * GetTypeName(GameCore::TerrainClassTypes eType);
    // XP2 declaration 0x2c7f570
    virtual const char * GetTypeDisplayName(GameCore::TerrainClassTypes eType);
    // XP2 declaration 0x2c7f5a0
    virtual uint GetTypeCount_TerrainClass();
    // XP2 declaration 0x2c7f5c0
    virtual uint GetTypeHash(GameCore::EraTypes eType);
    // XP2 declaration 0x2c7f5f0
    virtual uint GetTypeIndex(GameCore::EraTypes eType);
    // XP2 declaration 0x2c7f620
    virtual const char * GetTypeName(GameCore::EraTypes eType);
    // XP2 declaration 0x2c7f650
    virtual const char * GetTypeDisplayName(GameCore::EraTypes eType);
    // XP2 declaration 0x2c7f680
    virtual uint GetTypeCount_Eras();
    // XP2 declaration 0x2c7f6a0
    virtual uint GetTypeHash(GameCore::GoodyHutTypes eType);
    // XP2 declaration 0x2c7f6d0
    virtual uint GetTypeIndex(GameCore::GoodyHutTypes eType);
    // XP2 declaration 0x2c7f700
    virtual const char * GetTypeName(GameCore::GoodyHutTypes eType);
    // XP2 declaration 0x2c7f730
    virtual const char * GetTypeDisplayName(GameCore::GoodyHutTypes eType);
    // XP2 declaration 0x2c7f760
    virtual uint GetTypeCount_GoodyHuts();
    // XP2 declaration 0x2c7f780
    virtual uint GetTypeHash(GameCore::GameSpeedTypes eType);
    // XP2 declaration 0x2c7f7b0
    virtual uint GetTypeIndex(GameCore::GameSpeedTypes eType);
    // XP2 declaration 0x2c7f7e0
    virtual const char * GetTypeName(GameCore::GameSpeedTypes eType);
    // XP2 declaration 0x2c7f810
    virtual const char * GetTypeDisplayName(GameCore::GameSpeedTypes eType);
    // XP2 declaration 0x2c7f840
    virtual uint GetTypeCount_GameSpeeds();
    // XP2 declaration 0x2c7f860
    virtual uint GetTypeHash(GameCore::MapSizeTypes eType);
    // XP2 declaration 0x2c7f890
    virtual uint GetTypeIndex(GameCore::MapSizeTypes eType);
    // XP2 declaration 0x2c7f8c0
    virtual const char * GetTypeName(GameCore::MapSizeTypes eType);
    // XP2 declaration 0x2c7f8f0
    virtual const char * GetTypeDisplayName(GameCore::MapSizeTypes eType);
    // XP2 declaration 0x2c7f920
    virtual uint GetTypeCount_MapSizes();
    // XP2 declaration 0x2c7f940
    virtual uint GetTypeHash(GameCore::RouteTypes eType);
    // XP2 declaration 0x2c7f970
    virtual uint GetTypeIndex(GameCore::RouteTypes eType);
    // XP2 declaration 0x2c7f9a0
    virtual const char * GetTypeName(GameCore::RouteTypes eType);
    // XP2 declaration 0x2c7f9d0
    virtual const char * GetTypeDisplayName(GameCore::RouteTypes eType);
    // XP2 declaration 0x2c7fa00
    virtual uint GetTypeCount_Routes();
    // XP2 declaration 0x2c7fa20
    virtual uint GetTypeHash(GameCore::Notifications::Types eType);
    // XP2 declaration 0x2c7fa50
    virtual uint GetTypeIndex(GameCore::Notifications::Types eType);
    // XP2 declaration 0x2c7fa80
    virtual const char * GetTypeName(GameCore::Notifications::Types eType);
    // XP2 declaration 0x2c7fab0
    virtual const char * GetTypeDisplayName(GameCore::Notifications::Types eType);
    // XP2 declaration 0x2c7fae0
    virtual uint GetTypeCount_Notifications();
    // XP2 declaration 0x2c7fb00
    virtual uint GetTypeHash(GameCore::UnitPromotionTypes eType);
    // XP2 declaration 0x2c7fb30
    virtual uint GetTypeIndex(GameCore::UnitPromotionTypes eType);
    // XP2 declaration 0x2c7fb60
    virtual const char * GetTypeName(GameCore::UnitPromotionTypes eType);
    // XP2 declaration 0x2c7fb90
    virtual const char * GetTypeDisplayName(GameCore::UnitPromotionTypes eType);
    // XP2 declaration 0x2c7fbc0
    virtual uint GetTypeCount_UnitPromotions();
    // XP2 declaration 0x2c7fbe0
    virtual uint GetTypeHash(GameCore::HandicapTypes eType);
    // XP2 declaration 0x2c7fc10
    virtual uint GetTypeIndex(GameCore::HandicapTypes eType);
    // XP2 declaration 0x2c7fc40
    virtual const char * GetTypeName(GameCore::HandicapTypes eType);
    // XP2 declaration 0x2c7fc70
    virtual const char * GetTypeDisplayName(GameCore::HandicapTypes eType);
    // XP2 declaration 0x2c7fca0
    virtual uint GetTypeCount_Handicaps();
    // XP2 declaration 0x2c7fcc0
    virtual uint GetTypeHash(GameCore::VictoryTypes eType);
    // XP2 declaration 0x2c7fcf0
    virtual uint GetTypeIndex(GameCore::VictoryTypes eType);
    // XP2 declaration 0x2c7fd20
    virtual const char * GetTypeName(GameCore::VictoryTypes eType);
    // XP2 declaration 0x2c7fd50
    virtual const char * GetTypeDisplayName(GameCore::VictoryTypes eType);
    // XP2 declaration 0x2c7fd80
    virtual uint GetTypeCount_Victories();
    // XP2 declaration 0x2c7fda0
    virtual uint GetTypeHash(GameCore::AgendaTypes eType);
    // XP2 declaration 0x2c7fdd0
    virtual uint GetTypeIndex(GameCore::AgendaTypes eType);
    // XP2 declaration 0x2c7fe00
    virtual const char * GetTypeName(GameCore::AgendaTypes eType);
    // XP2 declaration 0x2c7fe30
    virtual const char * GetTypeDisplayName(GameCore::AgendaTypes eType);
    // XP2 declaration 0x2c7fe60
    virtual uint GetTypeCount_Agendas();
    // XP2 declaration 0x2c7fe80
    virtual uint GetTypeHash(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2c7feb0
    virtual uint GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2c7fee0
    virtual const char * GetTypeName(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2c7ff10
    virtual const char * GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2c7ff40
    virtual uint GetTypeCount_DealItems();
    // XP2 declaration 0x2c7ff60
    virtual uint GetTypeHash(GameCore::GossipTypes eType);
    // XP2 declaration 0x2c7ff90
    virtual uint GetTypeIndex(GameCore::GossipTypes eType);
    // XP2 declaration 0x2c7ffc0
    virtual const char * GetTypeName(GameCore::GossipTypes eType);
    // XP2 declaration 0x2c7fff0
    virtual const char * GetTypeDisplayName(GameCore::GossipTypes eType);
    // XP2 declaration 0x2c80020
    virtual uint GetTypeCount_Gossips();
    // XP2 declaration 0x2c80040
    virtual uint GetTypeHash(GameCore::MomentTypes eType);
    // XP2 declaration 0x2c80070
    virtual uint GetTypeIndex(GameCore::MomentTypes eType);
    // XP2 declaration 0x2c800a0
    virtual const char * GetTypeName(GameCore::MomentTypes eType);
    // XP2 declaration 0x2c800d0
    virtual const char * GetTypeDisplayName(GameCore::MomentTypes eType);
    // XP2 declaration 0x2c80100
    virtual uint GetTypeCount_Moments();
    // XP2 declaration 0x2c80120
    virtual uint GetTypeHash(GameCore::WMDTypes eType);
    // XP2 declaration 0x2c80150
    virtual uint GetTypeIndex(GameCore::WMDTypes eType);
    // XP2 declaration 0x2c80180
    virtual const char * GetTypeName(GameCore::WMDTypes eType);
    // XP2 declaration 0x2c801b0
    virtual const char * GetTypeDisplayName(GameCore::WMDTypes eType);
    // XP2 declaration 0x2c801e0
    virtual uint GetTypeCount_WMDs();
    // XP2 declaration 0x2c80200
    virtual uint GetTypeHash(GameCore::ContinentTypes eType);
    // XP2 declaration 0x2c80230
    virtual uint GetTypeIndex(GameCore::ContinentTypes eType);
    // XP2 declaration 0x2c80260
    virtual const char * GetTypeName(GameCore::ContinentTypes eType);
    // XP2 declaration 0x2c80290
    virtual const char * GetTypeDisplayName(GameCore::ContinentTypes eType);
    // XP2 declaration 0x2c802c0
    virtual uint GetTypeCount_Continents();
    // XP2 declaration 0x2c802e0
    virtual uint GetTypeHash(GameCore::GovernmentTypes eType);
    // XP2 declaration 0x2c80310
    virtual uint GetTypeIndex(GameCore::GovernmentTypes eType);
    // XP2 declaration 0x2c80340
    virtual const char * GetTypeName(GameCore::GovernmentTypes eType);
    // XP2 declaration 0x2c80370
    virtual const char * GetTypeDisplayName(GameCore::GovernmentTypes eType);
    // XP2 declaration 0x2c803a0
    virtual uint GetTypeCount_Governments();
    // XP2 declaration 0x2c803c0
    virtual uint GetTypeHash(GameCore::CivicTypes eType);
    // XP2 declaration 0x2c803f0
    virtual uint GetTypeIndex(GameCore::CivicTypes eType);
    // XP2 declaration 0x2c80420
    virtual const char * GetTypeName(GameCore::CivicTypes eType);
    // XP2 declaration 0x2c80450
    virtual const char * GetTypeDisplayName(GameCore::CivicTypes eType);
    // XP2 declaration 0x2c80480
    virtual uint GetTypeCount_Civics();
    // XP2 declaration 0x2c804a0
    virtual uint GetTypeHash(GameCore::TechTypes eType);
    // XP2 declaration 0x2c804d0
    virtual uint GetTypeIndex(GameCore::TechTypes eType);
    // XP2 declaration 0x2c80500
    virtual const char * GetTypeName(GameCore::TechTypes eType);
    // XP2 declaration 0x2c80530
    virtual const char * GetTypeDisplayName(GameCore::TechTypes eType);
    // XP2 declaration 0x2c80560
    virtual uint GetTypeCount_Techs();
    // XP2 declaration 0x2c80580
    virtual uint GetTypeHash(GameCore::ReligionTypes eType);
    // XP2 declaration 0x2c805b0
    virtual uint GetTypeIndex(GameCore::ReligionTypes eType);
    // XP2 declaration 0x2c805e0
    virtual const char * GetTypeName(GameCore::ReligionTypes eType);
    // XP2 declaration 0x2c80610
    virtual const char * GetTypeDisplayName(GameCore::ReligionTypes eType);
    // XP2 declaration 0x2c80640
    virtual uint GetTypeCount_Religions();
    // XP2 declaration 0x2c80660
    virtual uint GetTypeHash(GameCore::BeliefTypes eType);
    // XP2 declaration 0x2c80690
    virtual uint GetTypeIndex(GameCore::BeliefTypes eType);
    // XP2 declaration 0x2c806c0
    virtual const char * GetTypeName(GameCore::BeliefTypes eType);
    // XP2 declaration 0x2c806f0
    virtual const char * GetTypeDisplayName(GameCore::BeliefTypes eType);
    // XP2 declaration 0x2c80720
    virtual uint GetTypeCount_Beliefs();
    // XP2 declaration 0x2c80740
    virtual uint GetTypeHash(GameCore::ProjectTypes eType);
    // XP2 declaration 0x2c80770
    virtual uint GetTypeIndex(GameCore::ProjectTypes eType);
    // XP2 declaration 0x2c807a0
    virtual const char * GetTypeName(GameCore::ProjectTypes eType);
    // XP2 declaration 0x2c807d0
    virtual const char * GetTypeDisplayName(GameCore::ProjectTypes eType);
    // XP2 declaration 0x2c80800
    virtual uint GetTypeCount_Projects();
    // XP2 declaration 0x2c80820
    virtual uint GetTypeHash(GameCore::GreatPersonIndividualTypes eType);
    // XP2 declaration 0x2c80850
    virtual uint GetTypeIndex(GameCore::GreatPersonIndividualTypes eType);
    // XP2 declaration 0x2c80880
    virtual const char * GetTypeName(GameCore::GreatPersonIndividualTypes eType);
    // XP2 declaration 0x2c808b0
    virtual const char * GetTypeDisplayName(GameCore::GreatPersonIndividualTypes eType);
    // XP2 declaration 0x2c808e0
    virtual uint GetTypeCount_GreatPersonIndividuals();
    // XP2 declaration 0x2c80900
    virtual uint GetTypeHash(GameCore::TurnTimerTypes eType);
    // XP2 declaration 0x2c80930
    virtual uint GetTypeIndex(GameCore::TurnTimerTypes eType);
    // XP2 declaration 0x2c80960
    virtual const char * GetTypeName(GameCore::TurnTimerTypes eType);
    // XP2 declaration 0x2c80990
    virtual const char * GetTypeDisplayName(GameCore::TurnTimerTypes eType);
    // XP2 declaration 0x2c809c0
    virtual uint GetTypeCount_TurnTimers();
    // XP2 declaration 0x2c809e0
    virtual uint GetTypeHash(GameCore::RandomEventTypes eType);
    // XP2 declaration 0x2c80a10
    virtual uint GetTypeIndex(GameCore::RandomEventTypes eType);
    // XP2 declaration 0x2c80a40
    virtual const char * GetTypeName(GameCore::RandomEventTypes eType);
    // XP2 declaration 0x2c80a70
    virtual const char * GetTypeDisplayName(GameCore::RandomEventTypes eType);
    // XP2 declaration 0x2c80aa0
    virtual uint GetTypeCount_RandomEvents();
    // XP2 declaration 0x2c80ac0
    virtual uint GetTypeHash(GameCore::UnitAbilityTypes eType);
    // XP2 declaration 0x2c80b00
    virtual uint GetTypeIndex(GameCore::UnitAbilityTypes eType);
    // XP2 declaration 0x2c80b40
    virtual const char * GetTypeName(GameCore::UnitAbilityTypes eType);
    // XP2 declaration 0x2c80b80
    virtual const char * GetTypeDisplayName(GameCore::UnitAbilityTypes eType);
    // XP2 declaration 0x2c80bc0
    virtual uint GetTypeCount_UnitAbilityTypes();
    // XP2 declaration 0x2c80bf0
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes eType);
protected:
    // XP2 declaration 0x2c7eb20
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7ea40
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ea50
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
