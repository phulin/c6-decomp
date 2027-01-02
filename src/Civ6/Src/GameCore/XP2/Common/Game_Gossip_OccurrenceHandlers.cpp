#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "CivTech/Libs/Types/Types_ptr64.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"

namespace GameCore::Game::Gossip {

#define GOSSIP_DESCRIPTION(DataType, Event) \
    template<> bool OccurrenceInstance<DataType, GossipTypes::GOSSIP_##Event>::GetDescription( \
        Localization::String& text, const Player::Instance& player, Localization::String& civ) const

#define NAMED_GOSSIP(DataType, Event, Field) \
    GOSSIP_DESCRIPTION(DataType, Event) { \
        const char* name = Types::GetDisplayName(data.Field); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << name; \
        return true; \
    }

#define PLAYER_GOSSIP(DataType, Event, Field) \
    GOSSIP_DESCRIPTION(DataType, Event) { \
        const auto& other = Context::Globals::GetPlayer(data.Field); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << other.GetConfiguration().GetCivilizationShortDescription(); \
        return true; \
    }

#define CITY_GOSSIP(Event) \
    GOSSIP_DESCRIPTION(CityData, Event) { \
        const char* city = GossipCityName(player, data.cityID); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << city; \
        return true; \
    }

#define SPY_GOSSIP(Event, Key) \
    GOSSIP_DESCRIPTION(SpyData, Event) { \
        const char* city = GossipCityName(player, data.cityID); \
        if (data.bDetected) { \
            text = Localization::Lookup("LOC_GOSSIP_" #Key "_DETECTED"); \
            text << civ << city; \
            text << Context::Globals::GetPlayer(data.eSpyPlayer).GetConfiguration().GetCivilizationShortDescription(); \
        } else { \
            text = Localization::Lookup("LOC_GOSSIP_" #Key "_UNDETECTED"); \
            text << civ << city; \
        } \
        return true; \
    }

#define ATTACK_DESCRIPTION(Event, Key) \
    GOSSIP_DESCRIPTION(OtherPlayerData, Event) { \
        const auto& config = Context::Globals::GetContext()->GetConfiguration(); \
        const auto& definitions = Definitions::GetCivilizationDefinitions(); \
        const auto type = config.GetPlayerConfiguration(static_cast<uint>(data.eOtherPlayer)).GetCivilizationTypeID(); \
        const auto* info = definitions.Find(static_cast<uint>(type)); \
        if (!info) return false; \
        text = Localization::Lookup(Key); \
        text << civ; \
        text << info->GetName(); \
        return true; \
    }

#define DEFINITION_DESCRIPTION(DataType, Event, Collection, Field) \
    GOSSIP_DESCRIPTION(DataType, Event) { \
        const auto& definitions = Definitions::Collection(); \
        const auto* info = definitions.At(static_cast<uint>(data.Field)); \
        if (!info) return false; \
        const char* name = info->GetName(); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << name; \
        return true; \
    }

#define SPY_DESCRIPTION(Event) \
    GOSSIP_DESCRIPTION(SpyData, Event) { \
        const char* city = GossipCityName(player, data.cityID); \
        if (data.bDetected) { \
            text = Localization::Lookup("LOC_GOSSIP_" #Event "_DETECTED"); \
            text << civ << city; \
            text << Context::Globals::GetPlayer(data.eSpyPlayer).GetConfiguration().GetCivilizationShortDescription(); \
        } else { \
            text = Localization::Lookup("LOC_GOSSIP_" #Event "_UNDETECTED"); \
            text << civ << city; \
        } \
        return true; \
    }

} // namespace GameCore::Game::Gossip

namespace Serialization {

IStream& operator>>(IStream&, GameCore::GossipTypes&);

IStream& operator>>(IStream&, GameCore::PlayerTypes&);

OStream& operator<<(OStream&, const GameCore::GossipTypes&);

OStream& operator<<(OStream&, const GameCore::PlayerTypes&);

} // namespace Serialization

namespace GameCore::Game::Gossip {

namespace AgendaKudos {

using Item = OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_KUDOS>;

} // namespace AgendaKudos

namespace AgendaWarning {

using Item = OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_WARNING>;

} // namespace AgendaWarning

namespace Allied {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ALLIED>;

} // namespace Allied

namespace AnarchyBegins {

using Item = OccurrenceInstance<AnarchyData, GossipTypes::GOSSIP_ANARCHY_BEGINS>;

} // namespace AnarchyBegins

namespace CityStateInfluence {

using Item = OccurrenceInstance<CityStateData, GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>;

} // namespace CityStateInfluence

namespace DeclaredFriendship {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>;

} // namespace DeclaredFriendship

namespace Delegation {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DELEGATION>;

} // namespace Delegation

namespace Denounced {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DENOUNCED>;

} // namespace Denounced

namespace DOWMade {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_MAKE_DOW>;

} // namespace DOWMade

namespace DOWReceived {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RECEIVE_DOW>;

} // namespace DOWReceived

namespace Embassy {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_EMBASSY>;

} // namespace Embassy

namespace GovernmentChanged {

using Item = OccurrenceInstance<GovernmentData, GossipTypes::GOSSIP_CHANGE_GOVERNMENT>;

} // namespace GovernmentChanged

namespace PolicyEnacted {

using Item = OccurrenceInstance<PolicyData, GossipTypes::GOSSIP_POLICY_ENACTED>;

} // namespace PolicyEnacted

namespace ResearchAgreement {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RESEARCH_AGREEMENT>;

} // namespace ResearchAgreement

namespace TradeDeal {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>;

} // namespace TradeDeal

namespace TradeRenege {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>;

} // namespace TradeRenege

namespace ArtifactExtracted {

using Item = OccurrenceInstance<ArtifactData, GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>;

} // namespace ArtifactExtracted

namespace CampDestroyed {

using Item = OccurrenceInstance<UnitImprovementData, GossipTypes::GOSSIP_CLEAR_CAMP>;

} // namespace CampDestroyed

namespace GreatPersonCreated {

using Item = OccurrenceInstance<GreatPersonData, GossipTypes::GOSSIP_GREATPERSON_CREATED>;

} // namespace GreatPersonCreated

namespace LandUnitPromoted {

using Item = OccurrenceInstance<UnitPromotionData, GossipTypes::GOSSIP_LAND_UNIT_LEVEL>;

} // namespace LandUnitPromoted

namespace NavalUnitPromoted {

using Item = OccurrenceInstance<UnitPromotionData, GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>;

} // namespace NavalUnitPromoted

namespace Pillage {

using Item = OccurrenceInstance<UnitImprovementBuildingData, GossipTypes::GOSSIP_PILLAGE>;

} // namespace Pillage

namespace SettlerCreated {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_TRAIN_SETTLER>;

} // namespace SettlerCreated

namespace UnitCreated {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_TRAIN_UNIT>;

} // namespace UnitCreated

namespace WMDBuilt {

using Item = OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>;

} // namespace WMDBuilt

namespace WMDCityStrike {

using Item = OccurrenceInstance<WMDStrikeData, GossipTypes::GOSSIP_WMD_CITY_STRIKE>;

} // namespace WMDCityStrike

namespace WMDStrike {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_WMD_STRIKE>;

} // namespace WMDStrike

} // namespace GameCore::Game::Gossip

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

namespace GameCore::Game::Gossip {

namespace BarbarianInvasionStarted {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>;

} // namespace BarbarianInvasionStarted

namespace BarbarianRaidStarted {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>;

} // namespace BarbarianRaidStarted

namespace BuildingConstructed {

using Item = OccurrenceInstance<CityBuildingData, GossipTypes::GOSSIP_CONSTRUCT_BUILDING>;

} // namespace BuildingConstructed

namespace CityBesieged {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_CITY_BESIEGED>;

} // namespace CityBesieged

namespace CityFounded {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_FOUND_CITY>;

} // namespace CityFounded

namespace CityLiberated {

using Item = OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CITY_LIBERATED>;

} // namespace CityLiberated

namespace CityRazed {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_CITY_RAZED>;

} // namespace CityRazed

namespace ConquerCity {

using Item = OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>;

} // namespace ConquerCity

namespace DistrictConstructed {

using Item = OccurrenceInstance<CityDistrictData, GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>;

} // namespace DistrictConstructed

namespace PoweredCity {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_POWERED_CITY>;

} // namespace PoweredCity

namespace ProjectStarted {

using Item = OccurrenceInstance<ProjectData, GossipTypes::GOSSIP_PROJECT_STARTED>;

} // namespace ProjectStarted

namespace SpaceRaceProjectCompleted {

using Item = OccurrenceInstance<ProjectData, GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>;

} // namespace SpaceRaceProjectCompleted

namespace WonderStarted {

using Item = OccurrenceInstance<CityBuildingData, GossipTypes::GOSSIP_WONDER_STARTED>;

} // namespace WonderStarted

namespace BeachResortCreated {

using Item = OccurrenceInstance<PlotData, GossipTypes::GOSSIP_BEACH_RESORT_CREATED>;

} // namespace BeachResortCreated

namespace CulturevateCivic {

using Item = OccurrenceInstance<PlayerCivicData, GossipTypes::GOSSIP_CULTUREVATE_CIVIC>;

} // namespace CulturevateCivic

namespace EraChanged {

using Item = OccurrenceInstance<PlayerEraData, GossipTypes::GOSSIP_ERA_CHANGED>;

} // namespace EraChanged

namespace NationalParkCreated {

using Item = OccurrenceInstance<PlotData, GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>;

} // namespace NationalParkCreated

namespace NaturalWonderFound {

using Item = OccurrenceInstance<PlayerFeatureData, GossipTypes::GOSSIP_FIND_NATURAL_WONDER>;

} // namespace NaturalWonderFound

namespace RandomEvent {

using Item = OccurrenceInstance<RandomEventData, GossipTypes::GOSSIP_RANDOM_EVENT>;

} // namespace RandomEvent

namespace RelicReceived {

using Item = OccurrenceInstance<ArtifactData, GossipTypes::GOSSIP_RELIC_RECEIVED>;

} // namespace RelicReceived

namespace ResearchedTech {

using Item = OccurrenceInstance<PlayerTechData, GossipTypes::GOSSIP_RESEARCH_TECH>;

} // namespace ResearchedTech

namespace LaunchingAttack {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ATTACK_LAUNCHED>;

} // namespace LaunchingAttack

namespace VictoryStrategyChanged {

using Item = OccurrenceInstance<StrategyData, GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>;

} // namespace VictoryStrategyChanged

namespace WarPreparation {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_WAR_PREPARATION>;

} // namespace WarPreparation

namespace InquisitionLaunched {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_INQUISITION_LAUNCHED>;

} // namespace InquisitionLaunched

namespace NewReligiousMajority {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>;

} // namespace NewReligiousMajority

namespace PantheonCreated {

using Item = OccurrenceInstance<PlayerBeliefData, GossipTypes::GOSSIP_CREATE_PANTHEON>;

} // namespace PantheonCreated

namespace ReligionFounded {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_FOUND_RELIGION>;

} // namespace ReligionFounded

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip::RockConcert {

using Concert = OccurrenceInstance<RockConcertData, GossipTypes::GOSSIP_ROCK_CONCERT>;

} // namespace GameCore::Game::Gossip::RockConcert

namespace GameCore::Game::Gossip {

namespace SpyBreachDam {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_BREACH_DAM>;

} // namespace SpyBreachDam

namespace SpyCaptured {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>;

} // namespace SpyCaptured

namespace SpyDisruptRocketry {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>;

} // namespace SpyDisruptRocketry

namespace SpyFomentUnrest {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_FOMENT_UNREST>;

} // namespace SpyFomentUnrest

namespace SpyGreatWorkHeist {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>;

} // namespace SpyGreatWorkHeist

namespace SpyNeutralizeGovernor {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>;

} // namespace SpyNeutralizeGovernor

namespace SpyRecruitPartisans {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>;

} // namespace SpyRecruitPartisans

namespace SpySabotageProduction {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>;

} // namespace SpySabotageProduction

namespace SpySiphonFunds {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>;

} // namespace SpySiphonFunds

namespace SpyStealTechBoost {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>;

} // namespace SpyStealTechBoost

} // namespace GameCore::Game::Gossip

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x29b5d30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AgendaData& value) {
    stream << CurrentVersion;
    stream << static_cast<int>(value.eAgendaLeader);
    stream << static_cast<int>(value.eOtherLeader);
    stream << static_cast<int>(value.eOtherPlayer);
    stream << value.uiModifierHash;
    return stream;
}

// Linux XP2 RVA 0x29b5da0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::AgendaData& value) {
    int version;
    stream >> version;
    int leader;
    stream >> leader;
    value.eAgendaLeader = static_cast<GameCore::LeaderTypes>(leader);
    stream >> leader;
    value.eOtherLeader = static_cast<GameCore::LeaderTypes>(leader);
    ReadVersioned(stream, value.eOtherPlayer, version, 5, GameCore::PlayerTypes::NO_PLAYER);
    stream >> value.uiModifierHash;
    return stream;
}

// Linux XP2 RVA 0x29b5e30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AnarchyData& value) {
    stream << CurrentVersion;
    stream << value.eOldGov;
    stream << value.eNewGov;
    stream << value.iTurns;
    return stream;
}

// Linux XP2 RVA 0x29b5e80
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::AnarchyData& value) {
    int version;
    stream >> version;
    stream >> value.eNewGov;
    stream >> value.eOldGov;
    stream >> value.iTurns;
    return stream;
}

// Linux XP2 RVA 0x29b5ed0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ArtifactData& value) {
    stream << CurrentVersion;
    stream << value.eGreatWork;
    return stream;
}

// Linux XP2 RVA 0x29b5f00
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ArtifactData& value) {
    int version;
    stream >> version;
    stream >> value.eGreatWork;
    return stream;
}

// Linux XP2 RVA 0x29b5f30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityData& value) {
    stream << CurrentVersion;
    stream << value.cityID;
    return stream;
}

// Linux XP2 RVA 0x29b5f60
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    return stream;
}

// Linux XP2 RVA 0x29b5f90
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityBuildingData& value) {
    stream << CurrentVersion;
    stream << value.cityID;
    stream << value.eBuilding;
    return stream;
}

// Linux XP2 RVA 0x29b5fd0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    stream >> value.eBuilding;
    return stream;
}

// Linux XP2 RVA 0x29b6010
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityDistrictData& value) {
    stream << CurrentVersion;
    stream << value.cityID;
    stream << value.eDistrict;
    return stream;
}

// Linux XP2 RVA 0x29b6050
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityDistrictData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    stream >> value.eDistrict;
    return stream;
}

// Linux XP2 RVA 0x29b6090
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityStateData& value) {
    stream << CurrentVersion;
    stream << value.eCityState;
    stream << value.iInfluenceAdded;
    return stream;
}

// Linux XP2 RVA 0x29b60d0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityStateData& value) {
    int version;
    stream >> version;
    stream >> value.eCityState;
    stream >> value.iInfluenceAdded;
    return stream;
}

// Linux XP2 RVA 0x29b6110
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ConquerCityData& value) {
    stream << CurrentVersion;
    stream << value.eOldOwner;
    stream << value.newCityID;
    return stream;
}

// Linux XP2 RVA 0x29b6150
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ConquerCityData& value) {
    int version;
    stream >> version;
    stream >> value.eOldOwner;
    stream >> value.newCityID;
    return stream;
}

// Linux XP2 RVA 0x29b6190
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::GovernmentData& value) {
    stream << CurrentVersion;
    stream << value.eGovernment;
    return stream;
}

// Linux XP2 RVA 0x29b61c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::GovernmentData& value) {
    int version;
    stream >> version;
    stream >> value.eGovernment;
    return stream;
}

// Linux XP2 RVA 0x29b61f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::GreatPersonData& value) {
    stream << CurrentVersion;
    stream << value.eUnitType;
    stream << value.eGreatPersonClassType;
    stream << value.eGreatPersonIndividualType;
    return stream;
}

// Linux XP2 RVA 0x29b6240
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::GreatPersonData& value) {
    int version;
    stream >> version;
    stream >> value.eUnitType;
    stream >> value.eGreatPersonClassType;
    stream >> value.eGreatPersonIndividualType;
    return stream;
}

// Linux XP2 RVA 0x29b6290
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OtherPlayerData& value) {
    stream << CurrentVersion;
    stream << value.eOtherPlayer;
    return stream;
}

// Linux XP2 RVA 0x29b62c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OtherPlayerData& value) {
    int version;
    stream >> version;
    stream >> value.eOtherPlayer;
    return stream;
}

// Linux XP2 RVA 0x29b62f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerBeliefData& value) {
    stream << CurrentVersion;
    stream << value.eBelief;
    return stream;
}

// Linux XP2 RVA 0x29b6320
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerBeliefData& value) {
    int version;
    stream >> version;
    stream >> value.eBelief;
    return stream;
}

// Linux XP2 RVA 0x29b6350
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerCivicData& value) {
    stream << CurrentVersion;
    stream << value.eCivic;
    return stream;
}

// Linux XP2 RVA 0x29b6380
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerCivicData& value) {
    int version;
    stream >> version;
    stream >> value.eCivic;
    return stream;
}

// Linux XP2 RVA 0x29b63b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerEraData& value) {
    stream << CurrentVersion;
    stream << value.eOldEra;
    stream << value.eNewEra;
    return stream;
}

// Linux XP2 RVA 0x29b63f0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerEraData& value) {
    int version;
    stream >> version;
    stream >> value.eOldEra;
    stream >> value.eNewEra;
    return stream;
}

// Linux XP2 RVA 0x29b6430
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerFeatureData& value) {
    stream << CurrentVersion;
    stream << value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x29b6460
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerFeatureData& value) {
    int version;
    stream >> version;
    stream >> value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x29b6490
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerReligionData& value) {
    stream << CurrentVersion;
    stream << value.eReligion;
    return stream;
}

// Linux XP2 RVA 0x29b64c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerReligionData& value) {
    int version;
    stream >> version;
    stream >> value.eReligion;
    return stream;
}

// Linux XP2 RVA 0x29b64f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerTechData& value) {
    stream << CurrentVersion;
    stream << value.eTech;
    return stream;
}

// Linux XP2 RVA 0x29b6520
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerTechData& value) {
    int version;
    stream >> version;
    stream >> value.eTech;
    return stream;
}

// Linux XP2 RVA 0x29b6550
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlotData& value) {
    stream << CurrentVersion;
    stream << value.kCoord;
    return stream;
}

// Linux XP2 RVA 0x29b6580
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlotData& value) {
    int version;
    stream >> version;
    stream >> value.kCoord;
    return stream;
}

// Linux XP2 RVA 0x29b65b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PolicyData& value) {
    stream << CurrentVersion;
    stream << value.ePolicy;
    return stream;
}

// Linux XP2 RVA 0x29b65e0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PolicyData& value) {
    int version;
    stream >> version;
    stream >> value.ePolicy;
    return stream;
}

// Linux XP2 RVA 0x29b6610
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ProjectData& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eProject), GameCore::Definitions::GetProjectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6650
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ProjectData& value) {
    int version;
    stream >> version;
    value.eProject = static_cast<GameCore::ProjectTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetProjectDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x29b6690
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RandomEventData& value) {
    stream << CurrentVersion;
    stream << value.eEvent;
    return stream;
}

// Linux XP2 RVA 0x29b66c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RandomEventData& value) {
    int version;
    stream >> version;
    stream >> value.eEvent;
    return stream;
}

// Linux XP2 RVA 0x29b66f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RockConcertData& value) {
    stream << CurrentVersion;
    stream << value.eBandPlayer;
    stream << value.cityID;
    stream << value.szBandName;
    stream << value.eResult;
    return stream;
}

// Linux XP2 RVA 0x29b6750
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RockConcertData& value) {
    int version;
    stream >> version;
    stream >> value.eBandPlayer;
    stream >> value.cityID;
    stream >> value.szBandName;
    stream >> value.eResult;
    return stream;
}

// Linux XP2 RVA 0x29b67b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::SpyData& value) {
    stream << CurrentVersion;
    stream << value.eSpyPlayer;
    stream << value.cityID;
    stream << value.bDetected;
    return stream;
}

// Linux XP2 RVA 0x29b6800
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::SpyData& value) {
    int version;
    stream >> version;
    stream >> value.eSpyPlayer;
    stream >> value.cityID;
    stream >> value.bDetected;
    return stream;
}

// Linux XP2 RVA 0x29b6850
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::StrategyData& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.iStrategy), GameCore::Definitions::GetStrategyDefinitions());
    stream << value.bStarted;
    return stream;
}

// Linux XP2 RVA 0x29b68a0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::StrategyData& value) {
    int version;
    stream >> version;
    value.iStrategy = static_cast<int>(ReadHashToIndex(stream, GameCore::Definitions::GetStrategyDefinitions()));
    stream >> value.bStarted;
    return stream;
}

// Linux XP2 RVA 0x29b68e0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::WMDData& value) {
    stream << CurrentVersion;
    stream << value.count;
    return stream;
}

// Linux XP2 RVA 0x29b6910
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::WMDData& value) {
    int version;
    stream >> version;
    stream >> value.count;
    return stream;
}

// Linux XP2 RVA 0x29b6940
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::WMDStrikeData& value) {
    stream << CurrentVersion;
    stream << value.eWMD;
    return stream;
}

// Linux XP2 RVA 0x29b6970
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::WMDStrikeData& value) {
    int version;
    stream >> version;
    stream >> value.eWMD;
    return stream;
}

// Linux XP2 RVA 0x29b69a0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    return stream;
}

// Linux XP2 RVA 0x29b69d0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    return stream;
}

// Linux XP2 RVA 0x29b6a00
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    stream << value.eImprovement;
    return stream;
}

// Linux XP2 RVA 0x29b6a40
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    stream >> value.eImprovement;
    return stream;
}

// Linux XP2 RVA 0x29b6a80
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eImprovement), GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eBuilding), GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6af0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    value.eImprovement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetImprovementDefinitions(), version, 6, -1));
    value.eBuilding = static_cast<GameCore::BuildingTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetBuildingDefinitions(), version, 6, -1));
    value.eDistrict = static_cast<GameCore::DistrictTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetDistrictDefinitions(), version, 6, -1));
    if (version < 6) {
        stream >> value.eImprovement;
        stream >> value.eBuilding;
    }
    return stream;
}

// Linux XP2 RVA 0x29b6be0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitPromotionData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    stream << value.ePromotion;
    return stream;
}

// Linux XP2 RVA 0x29b6c20
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitPromotionData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    stream >> value.ePromotion;
    return stream;
}

// Linux XP2 RVA 0x29b6c60
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OccurrenceList& items) {
    stream << static_cast<unsigned>(items.size());
    for (auto it = items.begin(); it != items.end(); ++it) {
        const auto* item = (*it).get();
        stream << static_cast<unsigned>(item->GetType());
        item->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x29b6d30
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OccurrenceList& items) {
    unsigned count;
    stream >> count;
    auto& manager = GameCore::Game::Gossip::Manager::Edit();
    for (; count; --count) {
        unsigned type;
        stream >> type;
        auto* item = manager.CreateOccurrence(static_cast<GameCore::GossipTypes>(type));
        item->Read(stream);
        // XP2 constructs the shared_ptr from Occurrence*, whose vtable has no
        // destructor. Deleting a derived occurrence through this base is unsafe.
        const std::shared_ptr<GameCore::Game::Gossip::Occurrence> occurrence(item);
        items.push_back(occurrence);
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Game::Gossip {

NAMED_GOSSIP(AnarchyData, ANARCHY_BEGINS, eNewGov)
NAMED_GOSSIP(ArtifactData, ARTIFACT_EXTRACTED, eGreatWork)
NAMED_GOSSIP(ArtifactData, RELIC_RECEIVED, eGreatWork)
NAMED_GOSSIP(GovernmentData, CHANGE_GOVERNMENT, eGovernment)
NAMED_GOSSIP(PlayerFeatureData, FIND_NATURAL_WONDER, eFeature)
NAMED_GOSSIP(PlayerReligionData, INQUISITION_LAUNCHED, eReligion)
NAMED_GOSSIP(PlayerTechData, RESEARCH_TECH, eTech)
NAMED_GOSSIP(UnitData, TRAIN_SETTLER, eUnit)
#undef NAMED_GOSSIP

GOSSIP_DESCRIPTION(PlayerCivicData, CULTUREVATE_CIVIC) {
    const char* name = Types::GetDisplayName(data.eCivic);
    text = Localization::Lookup("LOC_GOSSIP_CULTURVATE_CIVIC");
    text << civ << name;
    return true;
}

GOSSIP_DESCRIPTION(PlayerBeliefData, CREATE_PANTHEON) {
    const char* name = Types::GetDisplayName(data.eBelief);
    text = Localization::Lookup("LOC_GOSSIP_CREATE_PANTHEON");
    text << civ << (name ? name : "");
    return true;
}

GOSSIP_DESCRIPTION(PlayerEraData, ERA_CHANGED) {
    const char* oldEra = Types::GetDisplayName(data.eOldEra);
    const char* newEra = Types::GetDisplayName(data.eNewEra);
    text = Localization::Lookup("LOC_GOSSIP_ERA_CHANGED");
    text << civ << oldEra << newEra;
    return true;
}

GOSSIP_DESCRIPTION(GreatPersonData, GREATPERSON_CREATED) {
    const char* unit = Types::GetDisplayName(data.eUnitType);
    const char* person = Types::GetDisplayName(data.eGreatPersonIndividualType);
    text = Localization::Lookup("LOC_GOSSIP_GREATPERSON_CREATED");
    text << civ << unit << person;
    return true;
}

GOSSIP_DESCRIPTION(UnitImprovementData, CLEAR_CAMP) {
    const char* improvement = Types::GetDisplayName(data.eImprovement);
    const char* unit = Types::GetDisplayName(data.eUnit);
    if (!unit) return false;
    text = Localization::Lookup("LOC_GOSSIP_CLEAR_CAMP");
    text << civ << unit << improvement;
    return true;
}

GOSSIP_DESCRIPTION(UnitPromotionData, LAND_UNIT_LEVEL) {
    const char* promotion = Types::GetDisplayName(data.ePromotion);
    const char* unit = Types::GetDisplayName(data.eUnit);
    text = Localization::Lookup("LOC_GOSSIP_LAND_UNIT_LEVEL");
    text << civ << unit << promotion;
    return true;
}

GOSSIP_DESCRIPTION(UnitPromotionData, NAVAL_UNIT_LEVEL) {
    const char* promotion = Types::GetDisplayName(data.ePromotion);
    const char* unit = Types::GetDisplayName(data.eUnit);
    text = Localization::Lookup("LOC_GOSSIP_NAVAL_UNIT_LEVEL");
    text << civ << unit << promotion;
    return true;
}

PLAYER_GOSSIP(CityStateData, CITY_STATE_INFLUENCE, eCityState)
PLAYER_GOSSIP(OtherPlayerData, TRADE_DEAL, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, DENOUNCED, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, ALLIED, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, DELEGATION, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, DECLARED_FRIENDSHIP, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, RESEARCH_AGREEMENT, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, CITY_RAZED, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, RECEIVE_DOW, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, MAKE_DOW, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, EMBASSY, eOtherPlayer)
#undef PLAYER_GOSSIP

static const char* GossipCityName(const Player::Instance& player, IDType id) {
    const auto* city = player.GetCities().Find(id);
    return city ? city->GetName() : "LOC_GOSSIP_LOST_CITY";
}

CITY_GOSSIP(BARBARIAN_RAID_STARTED)
CITY_GOSSIP(BARBARIAN_INVASION_STARTED)
CITY_GOSSIP(FOUND_CITY)
CITY_GOSSIP(POWERED_CITY)
#undef CITY_GOSSIP

GOSSIP_DESCRIPTION(CityData, CITY_BESIEGED) {
    const char* city = GossipCityName(player, data.cityID);
    text = Localization::Lookup("LOC_GOSSIP_CITY_BESIEGED");
    text << city;
    return true;
}

GOSSIP_DESCRIPTION(CityBuildingData, WONDER_STARTED) {
    const char* building = Types::GetDisplayName(data.eBuilding);
    const auto* city = player.GetCities().Find(data.cityID);
    const char* name = "LOC_GOSSIP_LOST_CITY";
    if (city) name = city->GetName();
    text = Localization::Lookup("LOC_GOSSIP_WONDER_STARTED");
    text << civ << name << building;
    return true;
}

GOSSIP_DESCRIPTION(CityBuildingData, CONSTRUCT_BUILDING) {
    const char* building = Types::GetDisplayName(data.eBuilding);
    const auto* instance = player.GetCities().Find(data.cityID);
    const char* city = instance ? instance->GetName() : "LOC_GOSSIP_LOST_CITY";
    text = Localization::Lookup("LOC_GOSSIP_CONSTRUCT_BUILDING");
    text << civ << building << city;
    return true;
}

GOSSIP_DESCRIPTION(CityDistrictData, CONSTRUCT_DISTRICT) {
    const char* district = Types::GetDisplayName(data.eDistrict);
    const auto* instance = player.GetCities().Find(data.cityID);
    const char* city = instance ? instance->GetName() : "LOC_GOSSIP_LOST_CITY";
    text = Localization::Lookup("LOC_GOSSIP_CONSTRUCT_DISTRICT");
    text << civ << district << city;
    return true;
}

SPY_GOSSIP(SPY_SIPHON_FUNDS, SPY_SIPHON_FUNDS)
SPY_GOSSIP(SPY_DISRUPT_ROCKETRY, SPY_DISRUPT_ROCKETRY)
SPY_GOSSIP(SPY_SABOTAGE_PRODUCTION, SPY_SABOTAGE_PRODUCTION)
SPY_GOSSIP(SPY_STEAL_TECH_BOOST, SPY_STEAL_TECH_BOOST)
SPY_GOSSIP(SPY_BREACH_DAM, SPY_DAM_BREACHED)
SPY_GOSSIP(SPY_RECRUIT_PARTISANS, SPY_RECRUIT_PARTISANS)
SPY_GOSSIP(SPY_GREAT_WORK_HEIST, SPY_GREAT_WORK_HEIST)
#undef SPY_GOSSIP

#define AGENDA_DESCRIPTION(Event) \
    GOSSIP_DESCRIPTION(AgendaData, Event) { \
        const auto& leaders = Definitions::GetLeaderDefinitions(); \
        const auto* first = leaders.Find(static_cast<uint>(data.eAgendaLeader)); \
        const auto* second = leaders.Find(static_cast<uint>(data.eOtherLeader)); \
        const auto* modifier = Diplomacy::Manager::GetKeyName(data.uiModifierHash); \
        const auto* agenda = Rules::Players::Get().GetAgendaName(modifier); \
        if (!first || !second || !modifier || !agenda) return false; \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << first->GetName(); \
        text << second->GetName(); \
        text << agenda; \
        return true; \
    }

AGENDA_DESCRIPTION(AGENDA_KUDOS)
AGENDA_DESCRIPTION(AGENDA_WARNING)
#undef AGENDA_DESCRIPTION

GOSSIP_DESCRIPTION(ConquerCityData, CONQUER_CITY) {
    const auto* city = player.GetCities().Find(data.newCityID);
    const char* name;
    if (city) {
        name = city->GetName();
        const bool capital = city->IsOriginalCapital();
        const char* adjective = Context::Globals::GetPlayer(data.eOldOwner).GetCivilizationAdjective();
        if (capital) {
            text = Localization::Lookup("LOC_GOSSIP_CONQUER_CAPITAL_CITY");
            text << civ << adjective;
            return true;
        }
    } else {
        name = "LOC_GOSSIP_LOST_CITY";
    }
    text = Localization::Lookup("LOC_GOSSIP_CONQUER_CITY");
    text << civ << name;
    return true;
}

GOSSIP_DESCRIPTION(ConquerCityData, CITY_LIBERATED) {
    const auto& owner = Context::Globals::GetPlayer(data.eOldOwner);
    const auto* city = owner.GetCities().Find(data.newCityID);
    const char* name = city ? city->GetName() : "LOC_GOSSIP_LOST_CITY";
    text = Localization::Lookup("LOC_GOSSIP_CITY_LIBERATED");
    text << civ << name << owner.GetConfiguration().GetCivilizationShortDescription();
    return true;
}

ATTACK_DESCRIPTION(WAR_PREPARATION, "LOC_GOSSIP_WAR_PREPARATION")
ATTACK_DESCRIPTION(ATTACK_LAUNCHED, "LOC_GOSSIP_LAUNCHING_ATTACK")
#undef ATTACK_DESCRIPTION

GOSSIP_DESCRIPTION(OtherPlayerData, TRADE_RENEGE) {
    const auto& other = Context::Globals::GetPlayer(data.eOtherPlayer);
    text = Localization::Lookup("LOC_GOSSIP_TRADE_DEAL");
    text << civ << other.GetConfiguration().GetCivilizationShortDescription();
    return true;
}

GOSSIP_DESCRIPTION(PlayerReligionData, FOUND_RELIGION) {
    const auto* religion = Religion::Get().GetReligionCreatedByPlayer(player.GetID());
    const Definition::Religion* def = nullptr;
    const char* name;
    if (religion && (def = Definitions::GetReligionDefinitions().At(static_cast<uint>(religion->m_eReligion))) != nullptr
        && def->IsRequiresCustomName()) {
        name = religion->m_szCustomName.c_str();
    } else {
        name = Types::GetDisplayName(data.eReligion);
    }
    text = Localization::Lookup("LOC_GOSSIP_FOUND_RELIGION");
    text << civ << name;
    return true;
}

GOSSIP_DESCRIPTION(PlayerReligionData, NEW_RELIGIOUS_MAJORITY) {
    if (data.eReligion == ReligionTypes(-1) || !Context::Globals::GetGame()) return false;
    const auto* religion = Religion::Get().GetReligion(data.eReligion);
    if (!religion) return false;
    const auto name = religion->GetName();
    text = Localization::Lookup("LOC_GOSSIP_NEW_RELIGIOUS_MAJORITY");
    text << civ << name.c_str();
    return true;
}

GOSSIP_DESCRIPTION(PlotData, NATIONAL_PARK_CREATED) {
    auto name = NationalParks::Get().GetNationalParkName(data.kCoord);
    text = Localization::Lookup("LOC_GOSSIP_NATIONAL_PARK_CREATED");
    text << civ;
    text << name;
    return true;
}

GOSSIP_DESCRIPTION(PlotData, BEACH_RESORT_CREATED) {
    const City::Instance* city = nullptr;
    if (Context::Globals::GetMap()->GetPlot(data.kCoord)) {
        const auto attributes = City::CManager::GetAttributes(data.kCoord);
        city = City::CManager::GetCity(attributes.GetOwningCity());
    }
    const char* name = city ? city->GetName() : "LOC_GOSSIP_LOST_CITY";
    text = Localization::Lookup("LOC_GOSSIP_BEACH_RESORT_CREATED");
    text << civ << name;
    return true;
}

GOSSIP_DESCRIPTION(PolicyData, POLICY_ENACTED) {
    const auto& policies = Definitions::GetPolicyDefinitions();
    const auto& slots = Definitions::GetGovernmentSlotDefinitions();
    const auto* policy = policies.At(static_cast<uint>(data.ePolicy));
    if (!policy) return false;
    const auto* slot = slots.At(policy->GetSlotReference()->GetCollectionIndex());
    const char* slotName = slot->GetName();
    const char* name = policy->GetName();
    text = Localization::Lookup("LOC_GOSSIP_POLICY_ENACTED");
    text << civ << slotName << name;
    return true;
}

DEFINITION_DESCRIPTION(ProjectData, PROJECT_STARTED, GetProjectDefinitions, eProject)
DEFINITION_DESCRIPTION(ProjectData, SPACE_RACE_PROJECT_COMPLETED, GetProjectDefinitions, eProject)
DEFINITION_DESCRIPTION(RandomEventData, RANDOM_EVENT, GetRandomEventDefinitions, eEvent)
#undef DEFINITION_DESCRIPTION

GOSSIP_DESCRIPTION(RockConcertData, ROCK_CONCERT) {
    const auto& results = Definitions::GetUnit_RockbandResult_XP2Definitions();
    const auto* result = results.At(static_cast<uint>(data.eResult));
    if (!result) return false;
    const auto* city = GossipCityName(player, data.cityID);
    text = Localization::Lookup("LOC_GOSSIP_ROCK_CONCERT");
    text << city;
    text << result->GetName();
    text << data.szBandName.c_str();
    return true;
}

SPY_DESCRIPTION(SPY_FOMENT_UNREST)
SPY_DESCRIPTION(SPY_NEUTRALIZE_GOVERNOR)
#undef SPY_DESCRIPTION

GOSSIP_DESCRIPTION(SpyData, SPY_CAPTURED) {
    const char* city = GossipCityName(player, data.cityID);
    text = Localization::Lookup("LOC_GOSSIP_SPY_CAPTURED");
    text << civ << city << Context::Globals::GetPlayer(data.eSpyPlayer).GetConfiguration().GetCivilizationShortDescription();
    return true;
}

GOSSIP_DESCRIPTION(StrategyData, VICTORY_STRATEGY_CHANGED) {
    const auto* strategy = Definitions::GetStrategyDefinitions().At(data.iStrategy);
    if (!strategy || !strategy->GetVictoryReference()) return false;
    const char* name = strategy->GetVictoryReference()->GetName();
    text = Localization::Lookup(data.bStarted ? "LOC_GOSSIP_START_VICTORY_STRATEGY" : "LOC_GOSSIP_STOP_VICTORY_STRATEGY");
    text << civ << name;
    return true;
}

GOSSIP_DESCRIPTION(UnitData, TRAIN_UNIT) {
    const auto& units = Definitions::GetUnitDefinitions();
    const auto* unit = units.At(static_cast<uint>(data.eUnit));
    if (!unit) return false;
    const char* name = unit->GetName();
    if (unit->GetTraitType()) {
        text = Localization::Lookup("LOC_GOSSIP_TRAIN_UNIQUE_UNIT");
        text << civ << name;
    } else {
        text = Localization::Lookup("LOC_GOSSIP_TRAIN_UNIT");
        text << civ << name;
    }
    return true;
}

GOSSIP_DESCRIPTION(UnitImprovementBuildingData, PILLAGE) {
    const char* unit = Types::GetDisplayName(data.eUnit);
    if (data.eImprovement != ImprovementTypes(-1)) {
        const char* target = Types::GetDisplayName(data.eImprovement);
        text = Localization::Lookup("LOC_GOSSIP_PILLAGE");
        text << civ << target << unit;
    } else {
        const char* target = data.eBuilding != BuildingTypes(-1) ? Types::GetDisplayName(data.eBuilding) :
                             Types::GetDisplayName(data.eDistrict);
        text = Localization::Lookup("LOC_GOSSIP_PILLAGE");
        text << civ << target << unit;
    }
    return true;
}

GOSSIP_DESCRIPTION(WMDData, WMD_BUILT) {
    text = Localization::Lookup("LOC_GOSSIP_WMD_BUILT");
    text << civ << data.count;
    return true;
}

GOSSIP_DESCRIPTION(UnitData, WMD_STRIKE) {
    int index = static_cast<int>(data.eUnit);
    if (index > 1) index = 0;
    const auto* wmd = Definitions::GetWMDDefinitions().At(index);
    text = Localization::Lookup("LOC_GOSSIP_WMD_STRIKE");
    text << civ;
    text << wmd->GetName();
    return true;
}

GOSSIP_DESCRIPTION(WMDStrikeData, WMD_CITY_STRIKE) {
    const auto* wmd = Definitions::GetWMDDefinitions().At(data.eWMD);
    text = Localization::Lookup("LOC_GOSSIP_WMD_STRIKE");
    text << civ;
    text << wmd->GetName();
    return true;
}

// Despite its name this event updates the viewing player's known weapon count.
template<>
void OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>::SendGossipToAi(Player::Instance& player) const {
    auto& builder = Context::Globals::EditPlayer(m_eViewedPlayer);
    player.EditStats().OnPlayerBuiltWMD(&builder, data.count);
}

} // namespace GameCore::Game::Gossip

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_KUDOS>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_KUDOS>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_KUDOS>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_WARNING>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_WARNING>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_WARNING>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GossipTypes::GOSSIP_ANARCHY_BEGINS>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GossipTypes::GOSSIP_ANARCHY_BEGINS>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GossipTypes::GOSSIP_ANARCHY_BEGINS>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_RELIC_RECEIVED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_RELIC_RECEIVED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_RELIC_RECEIVED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_BUILDING>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_BUILDING>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_BUILDING>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_WONDER_STARTED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_WONDER_STARTED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_WONDER_STARTED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_CITY_BESIEGED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_CITY_BESIEGED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_CITY_BESIEGED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_FOUND_CITY>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_FOUND_CITY>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_FOUND_CITY>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_POWERED_CITY>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_POWERED_CITY>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_POWERED_CITY>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CITY_LIBERATED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CITY_LIBERATED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CITY_LIBERATED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CONQUER_CITY>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CONQUER_CITY>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CONQUER_CITY>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GossipTypes::GOSSIP_CHANGE_GOVERNMENT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GossipTypes::GOSSIP_CHANGE_GOVERNMENT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GossipTypes::GOSSIP_CHANGE_GOVERNMENT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GossipTypes::GOSSIP_GREATPERSON_CREATED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GossipTypes::GOSSIP_GREATPERSON_CREATED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GossipTypes::GOSSIP_GREATPERSON_CREATED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ALLIED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ALLIED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ALLIED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ATTACK_LAUNCHED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ATTACK_LAUNCHED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ATTACK_LAUNCHED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_CITY_RAZED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_CITY_RAZED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_CITY_RAZED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DELEGATION>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DELEGATION>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DELEGATION>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DENOUNCED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DENOUNCED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DENOUNCED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_EMBASSY>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_EMBASSY>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_EMBASSY>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_MAKE_DOW>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_MAKE_DOW>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_MAKE_DOW>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RECEIVE_DOW>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RECEIVE_DOW>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RECEIVE_DOW>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RESEARCH_AGREEMENT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RESEARCH_AGREEMENT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RESEARCH_AGREEMENT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_DEAL>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_DEAL>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_DEAL>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_RENEGE>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_RENEGE>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_RENEGE>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_WAR_PREPARATION>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_WAR_PREPARATION>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_WAR_PREPARATION>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GossipTypes::GOSSIP_CREATE_PANTHEON>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GossipTypes::GOSSIP_CREATE_PANTHEON>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GossipTypes::GOSSIP_CREATE_PANTHEON>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GossipTypes::GOSSIP_CULTUREVATE_CIVIC>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GossipTypes::GOSSIP_CULTUREVATE_CIVIC>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GossipTypes::GOSSIP_CULTUREVATE_CIVIC>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GossipTypes::GOSSIP_ERA_CHANGED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GossipTypes::GOSSIP_ERA_CHANGED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GossipTypes::GOSSIP_ERA_CHANGED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GossipTypes::GOSSIP_FIND_NATURAL_WONDER>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GossipTypes::GOSSIP_FIND_NATURAL_WONDER>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GossipTypes::GOSSIP_FIND_NATURAL_WONDER>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_FOUND_RELIGION>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_FOUND_RELIGION>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_FOUND_RELIGION>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_INQUISITION_LAUNCHED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_INQUISITION_LAUNCHED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_INQUISITION_LAUNCHED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GossipTypes::GOSSIP_RESEARCH_TECH>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GossipTypes::GOSSIP_RESEARCH_TECH>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GossipTypes::GOSSIP_RESEARCH_TECH>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_BEACH_RESORT_CREATED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_BEACH_RESORT_CREATED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_BEACH_RESORT_CREATED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GossipTypes::GOSSIP_POLICY_ENACTED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GossipTypes::GOSSIP_POLICY_ENACTED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GossipTypes::GOSSIP_POLICY_ENACTED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_PROJECT_STARTED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_PROJECT_STARTED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_PROJECT_STARTED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GossipTypes::GOSSIP_RANDOM_EVENT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GossipTypes::GOSSIP_RANDOM_EVENT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GossipTypes::GOSSIP_RANDOM_EVENT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GossipTypes::GOSSIP_ROCK_CONCERT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GossipTypes::GOSSIP_ROCK_CONCERT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GossipTypes::GOSSIP_ROCK_CONCERT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_BREACH_DAM>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_BREACH_DAM>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_BREACH_DAM>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_CAPTURED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_CAPTURED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_CAPTURED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_FOMENT_UNREST>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_FOMENT_UNREST>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_FOMENT_UNREST>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_SETTLER>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_SETTLER>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_SETTLER>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_UNIT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_UNIT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_UNIT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_WMD_STRIKE>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_WMD_STRIKE>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_WMD_STRIKE>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GossipTypes::GOSSIP_PILLAGE>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GossipTypes::GOSSIP_PILLAGE>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GossipTypes::GOSSIP_PILLAGE>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GossipTypes::GOSSIP_CLEAR_CAMP>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GossipTypes::GOSSIP_CLEAR_CAMP>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GossipTypes::GOSSIP_CLEAR_CAMP>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_LAND_UNIT_LEVEL>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_LAND_UNIT_LEVEL>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_LAND_UNIT_LEVEL>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GossipTypes::GOSSIP_WMD_BUILT>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GossipTypes::GOSSIP_WMD_BUILT>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GossipTypes::GOSSIP_WMD_BUILT>::CreateBase();

template GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GossipTypes::GOSSIP_WMD_CITY_STRIKE>* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GossipTypes::GOSSIP_WMD_CITY_STRIKE>::Create(GameCore::PlayerTypes);

template GameCore::Game::Gossip::Occurrence* GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GossipTypes::GOSSIP_WMD_CITY_STRIKE>::CreateBase();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_KUDOS>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GossipTypes::GOSSIP_AGENDA_WARNING>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GossipTypes::GOSSIP_ANARCHY_BEGINS>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GossipTypes::GOSSIP_RELIC_RECEIVED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_BUILDING>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GossipTypes::GOSSIP_WONDER_STARTED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_CITY_BESIEGED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_FOUND_CITY>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GossipTypes::GOSSIP_POWERED_CITY>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CITY_LIBERATED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GossipTypes::GOSSIP_CONQUER_CITY>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GossipTypes::GOSSIP_CHANGE_GOVERNMENT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GossipTypes::GOSSIP_GREATPERSON_CREATED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ALLIED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_ATTACK_LAUNCHED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_CITY_RAZED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DELEGATION>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_DENOUNCED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_EMBASSY>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_MAKE_DOW>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RECEIVE_DOW>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_RESEARCH_AGREEMENT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_DEAL>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_TRADE_RENEGE>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GossipTypes::GOSSIP_WAR_PREPARATION>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GossipTypes::GOSSIP_CREATE_PANTHEON>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GossipTypes::GOSSIP_CULTUREVATE_CIVIC>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GossipTypes::GOSSIP_ERA_CHANGED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GossipTypes::GOSSIP_FIND_NATURAL_WONDER>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_FOUND_RELIGION>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_INQUISITION_LAUNCHED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GossipTypes::GOSSIP_RESEARCH_TECH>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_BEACH_RESORT_CREATED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GossipTypes::GOSSIP_POLICY_ENACTED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_PROJECT_STARTED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GossipTypes::GOSSIP_RANDOM_EVENT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GossipTypes::GOSSIP_ROCK_CONCERT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_BREACH_DAM>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_CAPTURED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_FOMENT_UNREST>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_SETTLER>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_TRAIN_UNIT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GossipTypes::GOSSIP_WMD_STRIKE>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GossipTypes::GOSSIP_PILLAGE>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GossipTypes::GOSSIP_CLEAR_CAMP>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_LAND_UNIT_LEVEL>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GossipTypes::GOSSIP_WMD_BUILT>::GetInstanceType();

template GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GossipTypes::GOSSIP_WMD_CITY_STRIKE>::GetInstanceType();

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b6df0
void Occurrence::Read(Serialization::IStream& loadFrom) {
    Serialization::operator>>(loadFrom, m_eType);
    loadFrom >> m_iGameTurn;
    Serialization::operator>>(loadFrom, m_eViewedPlayer);
}

// Linux XP2 RVA 0x29b6e30
void Occurrence::Write(Serialization::OStream& saveTo) const {
    Serialization::operator<<(saveTo, m_eType);
    saveTo << m_iGameTurn;
    Serialization::operator<<(saveTo, m_eViewedPlayer);
}

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace AgendaKudos {

// Linux XP2 RVA 0x29b6e70
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint modifierHash) {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eAgendaLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerA->GetID())).GetLeaderTypeID();
    gossip->data.eOtherLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerB->GetID())).GetLeaderTypeID();
    gossip->data.eOtherPlayer = playerB->GetID();
    gossip->data.uiModifierHash = modifierHash;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace AgendaKudos

// Linux XP2 RVA 0x29b7030
template<>
PlayerTypes OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_KUDOS>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

// These five handlers have distinct bodies, still pending. Exclude them
// from the empty primary implementation.
template<>
void OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>::SendGossipToAi(
    Player::Instance&) const;

template<>
void OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>::SendGossipToAi(
    Player::Instance&) const;

template<>
void OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>::SendGossipToAi(
    Player::Instance&) const;

template<>
void OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>::SendGossipToAi(
    Player::Instance&) const;

template<>
void OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>::SendGossipToAi(
    Player::Instance&) const;

// Linux XP2 template Gossip.SendGossipToAi
// Linux XP2 RVA 0x29b7040
// Linux XP2 RVA 0x29b7380
// Linux XP2 RVA 0x29b78e0
// Linux XP2 RVA 0x29b7ba0
// Linux XP2 RVA 0x29be370
// Linux XP2 RVA 0x29b8830
// Linux XP2 RVA 0x29c3850
// Linux XP2 RVA 0x29b7e80
// Linux XP2 RVA 0x29b8160
// Linux XP2 RVA 0x29b8db0
// Linux XP2 RVA 0x29b9080
// Linux XP2 RVA 0x29bddd0
// Linux XP2 RVA 0x29bac20
// Linux XP2 RVA 0x29b9920
// Linux XP2 RVA 0x29b9370
// Linux XP2 RVA 0x29bbc90
// Linux XP2 RVA 0x29bb9f0
// Linux XP2 RVA 0x29b7640
// Linux XP2 RVA 0x29bc290
// Linux XP2 RVA 0x29b9630
// Linux XP2 RVA 0x29ba2c0
// Linux XP2 RVA 0x29ba590
// Linux XP2 RVA 0x29ba850
// Linux XP2 RVA 0x29bb480
// Linux XP2 RVA 0x29baee0
// Linux XP2 RVA 0x29bb1b0
// Linux XP2 RVA 0x29be910
// Linux XP2 RVA 0x29c3560
// Linux XP2 RVA 0x29bd400
// Linux XP2 RVA 0x29ba000
// Linux XP2 RVA 0x29bb730
// Linux XP2 RVA 0x29bcaf0
// Linux XP2 RVA 0x29be650
// Linux XP2 RVA 0x29bc520
// Linux XP2 RVA 0x29bd170
// Linux XP2 RVA 0x29bec50
// Linux XP2 RVA 0x29b84a0
// Linux XP2 RVA 0x29bc840
// Linux XP2 RVA 0x29bdb00
// Linux XP2 RVA 0x29be0c0
// Linux XP2 RVA 0x29bf580
// Linux XP2 RVA 0x29bef50
// Linux XP2 RVA 0x29bf2a0
// Linux XP2 RVA 0x29bf920
// Linux XP2 RVA 0x29bfff0
// Linux XP2 RVA 0x29c0390
// Linux XP2 RVA 0x29c0730
// Linux XP2 RVA 0x29c0ad0
// Linux XP2 RVA 0x29c0e70
// Linux XP2 RVA 0x29c1210
// Linux XP2 RVA 0x29c15b0
// Linux XP2 RVA 0x29c1950
// Linux XP2 RVA 0x29c2a00
// Linux XP2 RVA 0x29c22b0
// Linux XP2 RVA 0x29c2670
// Linux XP2 RVA 0x29c3270
// Linux XP2 RVA 0x29bd7b0
// Linux XP2 RVA 0x29b8b30
// Linux XP2 RVA 0x29bbfa0
// Linux XP2 RVA 0x29bce00
// Linux XP2 RVA 0x29c2fa0
template<class T, GossipTypes idTypeT>
void OccurrenceInstance<T, idTypeT>::SendGossipToAi(Player::Instance&) const {}

namespace AgendaKudos {

Message::Handle ms_hMessage;

} // namespace AgendaKudos

namespace AgendaWarning {

Message::Handle ms_hMessage;

} // namespace AgendaWarning

namespace Allied {

Message::Handle ms_hMessage;

} // namespace Allied

namespace AnarchyBegins {

Message::Handle ms_hMessage;

} // namespace AnarchyBegins

namespace CityStateInfluence {

Message::Handle ms_hMessage;

} // namespace CityStateInfluence

namespace DeclaredFriendship {

Message::Handle ms_hMessage;

} // namespace DeclaredFriendship

namespace Delegation {

Message::Handle ms_hMessage;

} // namespace Delegation

namespace Denounced {

Message::Handle ms_hMessage;

} // namespace Denounced

namespace DOWMade {

Message::Handle ms_hMessage;

} // namespace DOWMade

namespace DOWReceived {

Message::Handle ms_hMessage;

} // namespace DOWReceived

namespace Embassy {

Message::Handle ms_hMessage;

} // namespace Embassy

namespace GovernmentChanged {

Message::Handle ms_hMessage;

} // namespace GovernmentChanged

namespace PolicyEnacted {

Message::Handle ms_hMessage;

} // namespace PolicyEnacted

namespace ResearchAgreement {

Message::Handle ms_hMessage;

} // namespace ResearchAgreement

namespace TradeDeal {

Message::Handle ms_hMessage;

} // namespace TradeDeal

namespace TradeRenege {

Message::Handle ms_hMessage;

} // namespace TradeRenege

namespace ArtifactExtracted {

Message::Handle ms_hMessage;

} // namespace ArtifactExtracted

namespace CampDestroyed {

Message::Handle ms_hMessage;

} // namespace CampDestroyed

namespace GreatPersonCreated {

Message::Handle ms_hMessage;

} // namespace GreatPersonCreated

namespace LandUnitPromoted {

Message::Handle ms_hMessage;

} // namespace LandUnitPromoted

namespace NavalUnitPromoted {

Message::Handle ms_hMessage;

} // namespace NavalUnitPromoted

namespace Pillage {

Message::Handle ms_hMessage;

} // namespace Pillage

namespace SettlerCreated {

Message::Handle ms_hMessage;

} // namespace SettlerCreated

namespace UnitCreated {

Message::Handle ms_hMessage;

} // namespace UnitCreated

namespace WMDBuilt {

Message::Handle ms_hMessage;

} // namespace WMDBuilt

namespace WMDCityStrike {

Message::Handle ms_hMessage;

} // namespace WMDCityStrike

namespace WMDStrike {

Message::Handle ms_hMessage;

} // namespace WMDStrike

namespace BarbarianInvasionStarted {

Message::Handle ms_hMessage;

} // namespace BarbarianInvasionStarted

namespace BarbarianRaidStarted {

Message::Handle ms_hMessage;

} // namespace BarbarianRaidStarted

namespace BuildingConstructed {

Message::Handle ms_hMessage;

} // namespace BuildingConstructed

namespace CityBesieged {

Message::Handle ms_hMessage;

} // namespace CityBesieged

namespace CityFounded {

Message::Handle ms_hMessage;

} // namespace CityFounded

namespace CityLiberated {

Message::Handle ms_hMessage;

} // namespace CityLiberated

namespace CityRazed {

Message::Handle ms_hMessage;

} // namespace CityRazed

namespace ConquerCity {

Message::Handle ms_hMessage;

} // namespace ConquerCity

namespace DistrictConstructed {

Message::Handle ms_hMessage;

} // namespace DistrictConstructed

namespace PoweredCity {

Message::Handle ms_hMessage;

} // namespace PoweredCity

namespace ProjectStarted {

Message::Handle ms_hMessage;

} // namespace ProjectStarted

namespace SpaceRaceProjectCompleted {

Message::Handle ms_hMessage;

} // namespace SpaceRaceProjectCompleted

namespace WonderStarted {

Message::Handle ms_hMessage;

} // namespace WonderStarted

namespace BeachResortCreated {

Message::Handle ms_hMessage;

} // namespace BeachResortCreated

namespace CulturevateCivic {

Message::Handle ms_hMessage;

} // namespace CulturevateCivic

namespace EraChanged {

Message::Handle ms_hMessage;

} // namespace EraChanged

namespace NationalParkCreated {

Message::Handle ms_hMessage;

} // namespace NationalParkCreated

namespace NaturalWonderFound {

Message::Handle ms_hMessage;

} // namespace NaturalWonderFound

namespace RandomEvent {

Message::Handle ms_hMessage;

} // namespace RandomEvent

namespace RelicReceived {

Message::Handle ms_hMessage;

} // namespace RelicReceived

namespace ResearchedTech {

Message::Handle ms_hMessage;

} // namespace ResearchedTech

namespace LaunchingAttack {

Message::Handle ms_hMessage;

} // namespace LaunchingAttack

namespace VictoryStrategyChanged {

Message::Handle ms_hMessage;

} // namespace VictoryStrategyChanged

namespace WarPreparation {

Message::Handle ms_hMessage;

} // namespace WarPreparation

namespace InquisitionLaunched {

Message::Handle ms_hMessage;

} // namespace InquisitionLaunched

namespace NewReligiousMajority {

Message::Handle ms_hMessage;

} // namespace NewReligiousMajority

namespace PantheonCreated {

Message::Handle ms_hMessage;

} // namespace PantheonCreated

namespace ReligionFounded {

Message::Handle ms_hMessage;

} // namespace ReligionFounded

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip::RockConcert {

Message::Handle ms_hMessage;

} // namespace GameCore::Game::Gossip::RockConcert

namespace GameCore::Game::Gossip {

namespace SpyBreachDam {

Message::Handle ms_hMessage;

} // namespace SpyBreachDam

namespace SpyCaptured {

Message::Handle ms_hMessage;

} // namespace SpyCaptured

namespace SpyDisruptRocketry {

Message::Handle ms_hMessage;

} // namespace SpyDisruptRocketry

namespace SpyFomentUnrest {

Message::Handle ms_hMessage;

} // namespace SpyFomentUnrest

namespace SpyGreatWorkHeist {

Message::Handle ms_hMessage;

} // namespace SpyGreatWorkHeist

namespace SpyNeutralizeGovernor {

Message::Handle ms_hMessage;

} // namespace SpyNeutralizeGovernor

namespace SpyRecruitPartisans {

Message::Handle ms_hMessage;

} // namespace SpyRecruitPartisans

namespace SpySabotageProduction {

Message::Handle ms_hMessage;

} // namespace SpySabotageProduction

namespace SpySiphonFunds {

Message::Handle ms_hMessage;

} // namespace SpySiphonFunds

namespace SpyStealTechBoost {

Message::Handle ms_hMessage;

} // namespace SpyStealTechBoost

namespace AgendaKudos {

// Linux XP2 RVA 0x29b7050
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnKudoSent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b70e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnKudoSent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

} // namespace AgendaKudos

// Linux XP2 template Gossip.Read
// Linux XP2 RVA 0x29b7120
// Linux XP2 RVA 0x29b7460
// Linux XP2 RVA 0x29b79c0
// Linux XP2 RVA 0x29b7c80
// Linux XP2 RVA 0x29be450
// Linux XP2 RVA 0x29b8910
// Linux XP2 RVA 0x29c3930
// Linux XP2 RVA 0x29b7f60
// Linux XP2 RVA 0x29b8240
// Linux XP2 RVA 0x29b8e90
// Linux XP2 RVA 0x29b9160
// Linux XP2 RVA 0x29bdeb0
// Linux XP2 RVA 0x29bad00
// Linux XP2 RVA 0x29b9a00
// Linux XP2 RVA 0x29b9450
// Linux XP2 RVA 0x29b9da0
// Linux XP2 RVA 0x29bbd70
// Linux XP2 RVA 0x29bbad0
// Linux XP2 RVA 0x29b7720
// Linux XP2 RVA 0x29bc370
// Linux XP2 RVA 0x29b9710
// Linux XP2 RVA 0x29ba3a0
// Linux XP2 RVA 0x29ba670
// Linux XP2 RVA 0x29ba930
// Linux XP2 RVA 0x29bb560
// Linux XP2 RVA 0x29bafc0
// Linux XP2 RVA 0x29bb290
// Linux XP2 RVA 0x29be9f0
// Linux XP2 RVA 0x29c1d90
// Linux XP2 RVA 0x29c20b0
// Linux XP2 RVA 0x29c3640
// Linux XP2 RVA 0x29bd4e0
// Linux XP2 RVA 0x29ba0e0
// Linux XP2 RVA 0x29bb810
// Linux XP2 RVA 0x29bcbd0
// Linux XP2 RVA 0x29be730
// Linux XP2 RVA 0x29bc600
// Linux XP2 RVA 0x29bd250
// Linux XP2 RVA 0x29bed30
// Linux XP2 RVA 0x29b8580
// Linux XP2 RVA 0x29bc920
// Linux XP2 RVA 0x29bdbe0
// Linux XP2 RVA 0x29be1a0
// Linux XP2 RVA 0x29bf660
// Linux XP2 RVA 0x29bf030
// Linux XP2 RVA 0x29bfa00
// Linux XP2 RVA 0x29bfd30
// Linux XP2 RVA 0x29c00d0
// Linux XP2 RVA 0x29c0470
// Linux XP2 RVA 0x29c0810
// Linux XP2 RVA 0x29c0bb0
// Linux XP2 RVA 0x29c0f50
// Linux XP2 RVA 0x29c12f0
// Linux XP2 RVA 0x29c1690
// Linux XP2 RVA 0x29c1a30
// Linux XP2 RVA 0x29c2ae0
// Linux XP2 RVA 0x29c2390
// Linux XP2 RVA 0x29c2750
// Linux XP2 RVA 0x29c3350
// Linux XP2 RVA 0x29bd890
// Linux XP2 RVA 0x29b8c10
// Linux XP2 RVA 0x29bc080
// Linux XP2 RVA 0x29bcee0
// Linux XP2 RVA 0x29c2db0
// Linux XP2 RVA 0x29c3080
// Linux XP2 RVA 0x29bf380
template<class T, GossipTypes idTypeT>
void OccurrenceInstance<T, idTypeT>::Read(::Serialization::IStream& input) {
    Occurrence::Read(input);
    ::Serialization::operator>>(input, data);
}

// Linux XP2 template Gossip.Write
// Linux XP2 RVA 0x29b7150
// Linux XP2 RVA 0x29b7490
// Linux XP2 RVA 0x29b79f0
// Linux XP2 RVA 0x29b7cb0
// Linux XP2 RVA 0x29be480
// Linux XP2 RVA 0x29b8940
// Linux XP2 RVA 0x29c3960
// Linux XP2 RVA 0x29b7f90
// Linux XP2 RVA 0x29b8270
// Linux XP2 RVA 0x29b8ec0
// Linux XP2 RVA 0x29b9190
// Linux XP2 RVA 0x29bdee0
// Linux XP2 RVA 0x29bad30
// Linux XP2 RVA 0x29b9a30
// Linux XP2 RVA 0x29b9480
// Linux XP2 RVA 0x29b9dd0
// Linux XP2 RVA 0x29bbda0
// Linux XP2 RVA 0x29bbb00
// Linux XP2 RVA 0x29b7750
// Linux XP2 RVA 0x29bc3a0
// Linux XP2 RVA 0x29b9740
// Linux XP2 RVA 0x29ba3d0
// Linux XP2 RVA 0x29ba6a0
// Linux XP2 RVA 0x29ba960
// Linux XP2 RVA 0x29bb590
// Linux XP2 RVA 0x29baff0
// Linux XP2 RVA 0x29bb2c0
// Linux XP2 RVA 0x29bea20
// Linux XP2 RVA 0x29c1dc0
// Linux XP2 RVA 0x29c20e0
// Linux XP2 RVA 0x29c3670
// Linux XP2 RVA 0x29bd510
// Linux XP2 RVA 0x29ba110
// Linux XP2 RVA 0x29bb840
// Linux XP2 RVA 0x29bcc00
// Linux XP2 RVA 0x29be760
// Linux XP2 RVA 0x29bc630
// Linux XP2 RVA 0x29bd280
// Linux XP2 RVA 0x29bed60
// Linux XP2 RVA 0x29b85b0
// Linux XP2 RVA 0x29bc950
// Linux XP2 RVA 0x29bdc10
// Linux XP2 RVA 0x29be1d0
// Linux XP2 RVA 0x29bf690
// Linux XP2 RVA 0x29bf060
// Linux XP2 RVA 0x29bfa30
// Linux XP2 RVA 0x29bfd60
// Linux XP2 RVA 0x29c0100
// Linux XP2 RVA 0x29c04a0
// Linux XP2 RVA 0x29c0840
// Linux XP2 RVA 0x29c0be0
// Linux XP2 RVA 0x29c0f80
// Linux XP2 RVA 0x29c1320
// Linux XP2 RVA 0x29c16c0
// Linux XP2 RVA 0x29c1a60
// Linux XP2 RVA 0x29c2b10
// Linux XP2 RVA 0x29c23c0
// Linux XP2 RVA 0x29c2780
// Linux XP2 RVA 0x29c3380
// Linux XP2 RVA 0x29bd8c0
// Linux XP2 RVA 0x29b8c40
// Linux XP2 RVA 0x29bc0b0
// Linux XP2 RVA 0x29bcf10
// Linux XP2 RVA 0x29c2de0
// Linux XP2 RVA 0x29c30b0
// Linux XP2 RVA 0x29bf3b0
template<class T, GossipTypes idTypeT>
void OccurrenceInstance<T, idTypeT>::Write(::Serialization::OStream& output) const {
    Occurrence::Write(output);
    ::Serialization::operator<<(output, data);
}

namespace AgendaKudos {

// Linux XP2 RVA 0x29b7180
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AgendaKudos

namespace AgendaWarning {

// Linux XP2 RVA 0x29b71b0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint modifierHash) {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eAgendaLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerA->GetID())).GetLeaderTypeID();
    gossip->data.eOtherLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerB->GetID())).GetLeaderTypeID();
    gossip->data.eOtherPlayer = playerB->GetID();
    gossip->data.uiModifierHash = modifierHash;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace AgendaWarning

// Linux XP2 RVA 0x29b7370
template<>
PlayerTypes OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_WARNING>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace AgendaWarning {

// Linux XP2 RVA 0x29b7390
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarningSent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7420
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarningSent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b74c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AgendaWarning

namespace Allied {

// Linux XP2 RVA 0x29b74f0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace Allied

// Linux XP2 RVA 0x29b7630
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ALLIED>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace Allied {

// Linux XP2 RVA 0x29b7650
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAllianceDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b76e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAllianceDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7780
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Allied

namespace AnarchyBegins {

// Linux XP2 RVA 0x29b77b0
void Handler(const Player::Instance* player, GovernmentTypes newGov, GovernmentTypes, int) {
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eNewGov = newGov;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b78f0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAnarchyBegins.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7980
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAnarchyBegins.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7a20
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AnarchyBegins

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace ArtifactExtracted {

// Linux XP2 RVA 0x29b7a50
void Handler(Unit::Instance* unit, Map::Plot::Instance*, GreatWorkTypes work) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eGreatWork = work;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7bb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnArtifactExtracted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7c40
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnArtifactExtracted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7ce0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ArtifactExtracted

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace BarbarianInvasionStarted {

// Linux XP2 RVA 0x29b7d10
void Handler(BarbarianNameTypes, const City::Instance* target) {
    if (!Context::Globals::GetPlayer(target->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(target->GetOwner());
    gossip->data.cityID = target->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7e90
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBarbarianInvasionStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7f20
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBarbarianInvasionStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7fc0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BarbarianInvasionStarted

namespace BarbarianRaidStarted {

// Linux XP2 RVA 0x29b7ff0
void Handler(BarbarianNameTypes, const City::Instance* target) {
    if (!Context::Globals::GetPlayer(target->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(target->GetOwner());
    gossip->data.cityID = target->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8170
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBarbarianRaidStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8200
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBarbarianRaidStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b82a0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BarbarianRaidStarted

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace BeachResortCreated {

// Linux XP2 RVA 0x29b82d0
void Handler(Map::Plot::Instance* plot, const ImprovementInitializationParameters& params) {
    const auto& definitions = Definitions::GetImprovementDefinitions();
    const auto* resort = definitions.Find(Utilities::MakeHash("IMPROVEMENT_BEACH_RESORT"));
    if (resort && static_cast<uint>(params.m_eType) != resort->GetCollectionIndex()) return;
    auto* gossip = Item::Create(plot->GetOwner());
    gossip->data.kCoord = plot->GetLocation();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b84b0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnImprovementConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8540
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnImprovementConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b85e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BeachResortCreated

namespace BuildingConstructed {

// Linux XP2 RVA 0x29b8610
void Handler(const City::Instance* city, BuildingTypes building, int, bool originalConstruction) {
    if (!originalConstruction || !Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (!row || row->IsInternalOnly()) return;
    const uint type = Utilities::MakeHash("GOSSIP_CONSTRUCT_BUILDING");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int limit = definition->GetErasUntilObsolete();
        if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(building)) <= static_cast<int>(Context::Globals::GetPlayer(city->GetOwner()).GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    gossip->data.eBuilding = building;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8840
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBuildingConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b88d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBuildingConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8970
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BuildingConstructed

namespace CampDestroyed {

// Linux XP2 RVA 0x29b89a0
void Handler(ImprovementTypes improvement, const Unit::Instance* unit) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    if (!Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))->IsBarbarianCamp()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.eImprovement = improvement;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8b40
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnImprovementDestroyedByUnit.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8bd0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnImprovementDestroyedByUnit.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8c70
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CampDestroyed

namespace CityBesieged {

// Linux XP2 RVA 0x29b8ca0
void Handler(const City::Instance* newCity) {
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.cityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8dc0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityBesieged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8e50
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityBesieged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8ef0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityBesieged

namespace CityFounded {

// Linux XP2 RVA 0x29b8f20
void Handler(const City::Instance* newCity, bool copiedCity) {
    if (copiedCity) return;
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.cityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9090
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityBuilt.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9120
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityBuilt.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b91c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityFounded

namespace CityLiberated {

// Linux XP2 RVA 0x29b91f0
void Handler(PlayerTypes liberator, const City::Instance* liberatedCity) {
    auto* gossip = Item::Create(liberator);
    gossip->data.eOldOwner = liberatedCity->GetOwner();
    gossip->data.newCityID = liberatedCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9380
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityLiberated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9410
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityLiberated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b94b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityLiberated

namespace CityRazed {

// Linux XP2 RVA 0x29b94e0
void Handler(PlayerTypes previousOwner, const City::Instance* razedCity) {
    auto* gossip = Item::Create(razedCity->GetOwner());
    gossip->data.eOtherPlayer = previousOwner;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace CityRazed

// Linux XP2 RVA 0x29b9620
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_CITY_RAZED>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace CityRazed {

// Linux XP2 RVA 0x29b9640
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityRazed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b96d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityRazed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9770
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityRazed

namespace CityStateInfluence {

// Linux XP2 RVA 0x29b97a0
void Handler(Player::Instance* player1, Player::Instance* player2, int, PlayerTypes, bool) {
    if (!player1->IsMajor()) return;
    const auto& tokens = player2->GetInfluence();
    if (tokens.GetTokensReceived(player1->GetID()) < tokens.GetMostTokensReceived()) return;
    auto* gossip = Item::Create(player1->GetID());
    gossip->data.eCityState = player2->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9930
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b99c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9a60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityStateInfluence

namespace ConquerCity {

// Linux XP2 RVA 0x29b9a90
void Handler(PlayerTypes oldOwner, const City::Instance* newCity) {
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.eOldOwner = oldOwner;
    gossip->data.newCityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9cd0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityConquered.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9d60
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityConquered.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9e00
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ConquerCity

namespace CulturevateCivic {

// Linux XP2 RVA 0x29b9e30
void Handler(const Player::Instance* player, CivicTypes civic) {
    if (!player->IsMajor()) return;
    const auto& eras = Definitions::GetEraDefinitions();
    const uint type = Utilities::MakeHash("GOSSIP_CULTUREVATE_CIVIC");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const auto* row = Definitions::GetCivicDefinitions().At(static_cast<uint>(civic));
    if (definition && row) {
        const int age = eras.Find(Utilities::MakeHash(row->GetEraType()))->GetChronologyIndex();
        const int limit = definition->GetErasUntilObsolete();
        if (age <= static_cast<int>(player->GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eCivic = civic;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba010
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCivicCulturevated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba0a0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCivicCulturevated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba140
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CulturevateCivic

namespace DeclaredFriendship {

// Linux XP2 RVA 0x29ba170
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace DeclaredFriendship

// Linux XP2 RVA 0x29ba2b0
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace DeclaredFriendship {

// Linux XP2 RVA 0x29ba2d0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnFriendshipDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba360
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnFriendshipDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba400
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DeclaredFriendship

namespace Delegation {

// Linux XP2 RVA 0x29ba430
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace Delegation

// Linux XP2 RVA 0x29ba580
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DELEGATION>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace Delegation {

// Linux XP2 RVA 0x29ba5a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDelegationEstablished.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba630
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDelegationEstablished.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba6d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Delegation

namespace Denounced {

// Linux XP2 RVA 0x29ba700
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace Denounced

// Linux XP2 RVA 0x29ba840
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DENOUNCED>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace Denounced {

// Linux XP2 RVA 0x29ba860
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerDenounced.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba8f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerDenounced.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba990
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Denounced

namespace DistrictConstructed {

// Linux XP2 RVA 0x29ba9c0
void Handler(const District::Instance* district, bool originalConstruction) {
    if (!originalConstruction) return;
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (!Context::Globals::GetPlayer(district->GetCity()->GetOwner()).IsMajor()) return;
    if (districts.At(static_cast<uint>(district->GetType()))->IsInternalOnly()) return;
    if (districts.At(static_cast<uint>(district->GetType()))->IsCityCenter()) return;
    const uint type = Utilities::MakeHash("GOSSIP_CONSTRUCT_DISTRICT");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const int limit = definition->GetErasUntilObsolete();
    if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(district->GetType())) <= static_cast<int>(Context::Globals::GetPlayer(district->GetCity()->GetOwner()).GetEra()) - limit) return;
    auto* gossip = Item::Create(district->GetCity()->GetOwner());
    gossip->data.cityID = district->GetCityID();
    gossip->data.eDistrict = district->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bac30
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDistrictConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bacc0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDistrictConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bad60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DistrictConstructed

namespace DOWMade {

// Linux XP2 RVA 0x29bad90
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, WarTypes, bool) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace DOWMade

// Linux XP2 RVA 0x29baed0
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_MAKE_DOW>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace DOWMade {

// Linux XP2 RVA 0x29baef0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29baf80
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb020
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DOWMade

namespace DOWReceived {

// Linux XP2 RVA 0x29bb050
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, WarTypes, bool) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace DOWReceived

// Linux XP2 RVA 0x29bb1a0
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RECEIVE_DOW>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace DOWReceived {

// Linux XP2 RVA 0x29bb1c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb250
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb2f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DOWReceived

namespace Embassy {

// Linux XP2 RVA 0x29bb320
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace Embassy

// Linux XP2 RVA 0x29bb470
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_EMBASSY>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace Embassy {

// Linux XP2 RVA 0x29bb490
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnEmbassyEstablished.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb520
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnEmbassyEstablished.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb5c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Embassy

namespace EraChanged {

// Linux XP2 RVA 0x29bb5f0
void Handler(PlayerTypes player, EraTypes oldEra, EraTypes newEra) {
    auto* gossip = Item::Create(player);
    gossip->data.eOldEra = oldEra;
    gossip->data.eNewEra = newEra;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb740
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerChangeEra.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb7d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerChangeEra.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb870
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace EraChanged

namespace GreatPersonCreated {

// Linux XP2 RVA 0x29bb8a0
void Handler(Unit::Instance* unit, GreatPersonIndividualTypes greatPerson, YieldTypes, int) {
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnitType = unit->GetType();
    gossip->data.eGreatPersonIndividualType = greatPerson;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bba00
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnGreatPersonCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bba90
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnGreatPersonCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bbb30
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GreatPersonCreated

namespace GovernmentChanged {

// Linux XP2 RVA 0x29bbb60
void Handler(const Player::Instance* player, GovernmentTypes government) {
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eGovernment = government;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bbca0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnGovernmentEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bbd30
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnGovernmentEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bbdd0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GovernmentChanged

namespace LandUnitPromoted {

// Linux XP2 RVA 0x29bbe00
void Handler(const Unit::Instance* unit, UnitPromotionTypes promotion) {
    if (unit->GetDomain() != DomainTypes::DOMAIN_LAND) return;
    const uint type = Utilities::MakeHash("GOSSIP_LAND_UNIT_LEVEL");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int required = definition->GetLevelRequired();
        if (unit->GetExperience().GetLevel() < required) return;
    }
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.ePromotion = promotion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bbfb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitPromotionEarned.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc040
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitPromotionEarned.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc0e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace LandUnitPromoted

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace LaunchingAttack {

// Linux XP2 RVA 0x29bc110
void Handler(const Player::Instance& player, PlayerTypes opponent, const char*) {
    if (!player.IsMajor()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.eOtherPlayer = opponent;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc2a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiBeginMilitaryOperation.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc330
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiBeginMilitaryOperation.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc3d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace LaunchingAttack

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace InquisitionLaunched {

// Linux XP2 RVA 0x29bc400
void Handler(PlayerTypes player, ReligionTypes religion) {
    auto* gossip = Item::Create(player);
    gossip->data.eReligion = religion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc530
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnInquisitionLaunched.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc5c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnInquisitionLaunched.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc660
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace InquisitionLaunched

namespace NationalParkCreated {

// Linux XP2 RVA 0x29bc690
void Handler(PlayerTypes player, PlotCoord coord) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.kCoord = coord;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc850
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnNationalParkConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc8e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnNationalParkConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc980
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NationalParkCreated

namespace NaturalWonderFound {

// Linux XP2 RVA 0x29bc9b0
void Handler(PlayerTypes player, FeatureTypes feature, PlotCoord) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.eFeature = feature;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bcb00
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnFindWonder.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bcb90
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnFindWonder.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bcc30
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NaturalWonderFound

namespace NavalUnitPromoted {

// Linux XP2 RVA 0x29bcc60
void Handler(const Unit::Instance* unit, UnitPromotionTypes promotion) {
    if (unit->GetDomain() != DomainTypes::DOMAIN_SEA) return;
    const uint type = Utilities::MakeHash("GOSSIP_NAVAL_UNIT_LEVEL");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int required = definition->GetLevelRequired();
        if (unit->GetExperience().GetLevel() < required) return;
    }
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.ePromotion = promotion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bce10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitPromotionEarned.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bcea0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitPromotionEarned.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bcf40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NavalUnitPromoted

namespace NewReligiousMajority {

// Linux XP2 RVA 0x29bcf70
void Handler(City::Instance* city, ReligionTypes, ReligionTypes newReligion) {
    if (newReligion == ReligionTypes::NO_RELIGION) return;
    const auto& owner = Context::Globals::GetPlayer(city->GetOwner());
    if (owner.GetReligion().GetReligionInMajorityOfCities() != newReligion) return;
    // Only report the city that made the majority.
    if ((owner.GetStats().GetNumMyCitiesFollowingSpecificReligion(newReligion) - 1) > owner.GetStats().GetNumCities() / 2) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eReligion = newReligion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd180
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityChangesReligion.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd210
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityChangesReligion.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd2b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NewReligiousMajority

namespace PantheonCreated {

// Linux XP2 RVA 0x29bd2e0
void Handler(PlayerTypes player, BeliefTypes belief) {
    auto* gossip = Item::Create(player);
    gossip->data.eBelief = belief;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd410
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPantheonFounded.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd4a0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPantheonFounded.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd540
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PantheonCreated

namespace Pillage {

// Linux XP2 RVA 0x29bd570
void Handler(const Unit::Instance* unit, ImprovementTypes improvement, BuildingTypes building, DistrictTypes district, int) {
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.eImprovement = improvement;
    gossip->data.eBuilding = building;
    gossip->data.eDistrict = district;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd7c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPillage.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd850
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPillage.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd8f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Pillage

namespace PolicyEnacted {

// Linux XP2 RVA 0x29bd920
void Handler(Player::Instance* player, PolicyTypes policy) {
    const uint type = Utilities::MakeHash("GOSSIP_POLICY_ENACTED");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int limit = definition->GetErasUntilObsolete();
        const auto age = Rules::Era::Get().GetEraOfPrereqs(policy);
        if (static_cast<int>(age) <= static_cast<int>(player->GetEra()) - limit) return;
    }
    Definitions::GetPolicyDefinitions();
    auto* gossip = Item::Create(player->GetID());
    gossip->data.ePolicy = policy;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bdb10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPolicyEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bdba0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPolicyEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bdc40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PolicyEnacted

namespace PoweredCity {

// Linux XP2 RVA 0x29bdc70
void Handler(const City::Instance* city, bool firstTime) {
    if (!firstTime) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bdde0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityPowerChanged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bde70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityPowerChanged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bdf10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PoweredCity

namespace ProjectStarted {

// Linux XP2 RVA 0x29bdf40
void Handler(const City::Instance* city, ProjectTypes project) {
    const auto& projects = Definitions::GetProjectDefinitions();
    if (!projects.At(static_cast<uint>(project))) return;
    if (!projects.At(static_cast<uint>(project))->GetMaxPlayerInstances().IsValid()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eProject = project;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be0d0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnProjectStartedInCity.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be160
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnProjectStartedInCity.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be200
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ProjectStarted

namespace RelicReceived {

// Linux XP2 RVA 0x29be230
void Handler(PlayerTypes player, GreatWorkTypes work) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.eGreatWork = work;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be380
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnRelicReceived.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be410
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnRelicReceived.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be4b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace RelicReceived

namespace ReligionFounded {

// Linux XP2 RVA 0x29be4e0
void Handler(PlayerTypes player, ReligionTypes religion) {
    auto* gossip = Item::Create(player);
    gossip->data.eReligion = religion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be660
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnReligionFounded.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be6f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnReligionFounded.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be790
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ReligionFounded

namespace ResearchAgreement {

// Linux XP2 RVA 0x29be7c0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace ResearchAgreement

// Linux XP2 RVA 0x29be900
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RESEARCH_AGREEMENT>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace ResearchAgreement {

// Linux XP2 RVA 0x29be920
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnResearchAgreementDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be9b0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnResearchAgreementDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bea50
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ResearchAgreement

namespace ResearchedTech {

// Linux XP2 RVA 0x29bea80
void Handler(Player::Instance* player, TechTypes tech) {
    if (!player->IsMajor()) return;
    const auto& eras = Definitions::GetEraDefinitions();
    const uint type = Utilities::MakeHash("GOSSIP_RESEARCH_TECH");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const auto* row = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(tech));
    if (definition && row) {
        const int age = eras.Find(Utilities::MakeHash(row->GetEraType()))->GetChronologyIndex();
        const int limit = definition->GetErasUntilObsolete();
        if (age <= static_cast<int>(player->GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eTech = tech;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bec60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnTechnologyResearched.Subscribe(&Handler); }

// Linux XP2 RVA 0x29becf0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnTechnologyResearched.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bed90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ResearchedTech

namespace RandomEvent {

// Linux XP2 RVA 0x29bedc0
void Handler(RandomEventTypes event, PlayerTypes player, uint tiles, uint population, uint units) {
    // Population counts double.
    const double damage = tiles * 0.5 + population + units;
    if (!(damage > Context::Globals::GetParameters()->WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN())) return;
    auto* gossip = Item::Create(player);
    gossip->data.eEvent = event;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bef60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerHitByRandomEvent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29beff0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerHitByRandomEvent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf090
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace RandomEvent

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip::RockConcert {

// Linux XP2 RVA 0x29bf0c0
void Handler(Unit::Instance* band, PlotCoord location, int, RockBandResultTypes result) {
    const auto owner = Context::Globals::GetMap()->GetPlot(location)->GetOwner();
    if (owner == PlayerTypes::NO_PLAYER) return;

    auto* item = Concert::Create(owner);
    item->data.eBandPlayer = band->GetOwner();
    item->data.szBandName = band->GetExperience().GetVeteranName().c_str();
    item->data.eResult = result;
    item->data.cityID = Context::Globals::GetMap()->GetPlot(location)
                            ->GetCityAttributes().GetOwningCity().GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(item));
}

// Linux XP2 RVA 0x29bf2b0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitTourismBomb.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf340
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitTourismBomb.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf3e0
void Register(Manager& manager) {
    manager.RegisterType(Concert::GetInstanceType(), &Concert::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GameCore::Game::Gossip::RockConcert

namespace GameCore::Game::Gossip {

namespace SpaceRaceProjectCompleted {

// Linux XP2 RVA 0x29bf410
void Handler(const City::Instance* city, ProjectTypes project) {
    const auto& projects = Definitions::GetProjectDefinitions();
    if (!projects.At(static_cast<uint>(project))) return;
    if (!projects.At(static_cast<uint>(project))->IsSpaceRace()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eProject = project;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bf590
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnProjectAdvancedInCity.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf620
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnProjectAdvancedInCity.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf6c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpaceRaceProjectCompleted

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.

namespace GameCore::Game::Gossip {

namespace SpyBreachDam {

// Linux XP2 RVA 0x29bf6f0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bf930
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyBreachDam.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf9c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyBreachDam.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bfa60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyBreachDam

namespace SpyCaptured {

// Linux XP2 RVA 0x29bfa90
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bfc60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyCaptured.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bfcf0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyCaptured.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bfd90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyCaptured

namespace SpyDisruptRocketry {

// Linux XP2 RVA 0x29bfdc0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0000
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyDisruptRocketry.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0090
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyDisruptRocketry.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0130
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyDisruptRocketry

namespace SpyFomentUnrest {

// Linux XP2 RVA 0x29c0160
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c03a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyFomentUnrest.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0430
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyFomentUnrest.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c04d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyFomentUnrest

namespace SpyGreatWorkHeist {

// Linux XP2 RVA 0x29c0500
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0740
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyGreatWorkHeist.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c07d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyGreatWorkHeist.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0870
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyGreatWorkHeist

namespace SpyNeutralizeGovernor {

// Linux XP2 RVA 0x29c08a0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0ae0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyNeutralizeGovernor.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0b70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyNeutralizeGovernor.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0c10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyNeutralizeGovernor

namespace SpyRecruitPartisans {

// Linux XP2 RVA 0x29c0c40
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0e80
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyRecruitPartisans.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0f10
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyRecruitPartisans.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0fb0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyRecruitPartisans

namespace SpySabotageProduction {

// Linux XP2 RVA 0x29c0fe0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1220
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpySabotageProduction.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c12b0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpySabotageProduction.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1350
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpySabotageProduction

namespace SpySiphonFunds {

// Linux XP2 RVA 0x29c1380
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c15c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpySiphonFunds.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c1650
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpySiphonFunds.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c16f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpySiphonFunds

namespace SpyStealTechBoost {

// Linux XP2 RVA 0x29c1720
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1960
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyStealTechBoost.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c19f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyStealTechBoost.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1a90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyStealTechBoost

namespace TradeDeal {

// Linux XP2 RVA 0x29c1ac0
void Handler(PlayerTypes playerA, PlayerTypes playerB, const Diplomacy::Deal::Instance&) {
    if (!Player::Manager::GetInstance().GetPlayer(playerA).IsMajor()) return;
    auto* gossip = Item::Create(playerA);
    gossip->data.eOtherPlayer = playerB;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

} // namespace TradeDeal

// Linux XP2 RVA 0x29c1cb0
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>::GetOtherPlayer() const {
    return data.eOtherPlayer;
}

namespace TradeDeal {

// Linux XP2 RVA 0x29c1cc0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDealEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c1d50
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDealEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1df0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace TradeDeal

namespace TradeRenege {

// Linux XP2 RVA 0x29c1e20
void Handler(PlayerTypes playerA, PlayerTypes playerB, const Diplomacy::Deal::Item::Instance&) {
    if (!Player::Manager::GetInstance().GetPlayer(playerA).IsMajor()) return;
    auto* gossip = Item::Create(playerA);
    gossip->data.eOtherPlayer = playerB;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1fe0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDealItemReneged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2070
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDealItemReneged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2110
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace TradeRenege

namespace SettlerCreated {

// Linux XP2 RVA 0x29c2140
void Handler(const Unit::Instance* unit, const City::Instance*) {
    if (Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) {
        const auto& kUnits = Definitions::GetUnitDefinitions();
        if (kUnits.At(static_cast<uint>(unit->GetType()))->IsFoundCity()) {
            auto* pkItem = Item::Create(unit->GetOwner());
            pkItem->data.eUnit = unit->GetType();
            Manager::Edit().AddGossipItem(OccurrenceRef(pkItem));
        }
    }
}

// Linux XP2 RVA 0x29c22c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2350
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c23f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SettlerCreated

namespace UnitCreated {

// Linux XP2 RVA 0x29c2420
void Handler(const Unit::Instance* unit, const City::Instance*) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    const uint type = Utilities::MakeHash("GOSSIP_TRAIN_UNIT");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const int limit = definition->GetErasUntilObsolete();
    if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(unit->GetType())) <= static_cast<int>(Context::Globals::GetPlayer(unit->GetOwner()).GetEra()) - limit) return;
    // Only the world's first unit of its kind is news.
    if (Stats::Get().GetNumUnitsConstructed(unit->GetType()) != 1) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2680
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2710
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c27b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace UnitCreated

namespace VictoryStrategyChanged {

// Linux XP2 RVA 0x29c27e0
void Handler(const Player::Instance& player, int strategy, bool started) {
    if (!player.IsMajor()) return;
    Utilities::MakeHash("GOSSIP_WAR_PREPARATION");
    Utilities::MakeHash("GOSSIP_ATTACK_LAUNCHED");
    const auto* definition = Definitions::GetStrategyDefinitions().At(static_cast<uint>(strategy));
    if (!definition || !definition->GetVictoryReference()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.iStrategy = definition->GetCollectionIndex();
    gossip->data.bStarted = started;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2a10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiStrategyChange.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2aa0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiStrategyChange.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2b40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace VictoryStrategyChanged

namespace WMDBuilt {

// Linux XP2 RVA 0x29c2b70
void Handler(Player::Instance* builder, int count) {
    if (!builder->IsMajor()) return;
    auto* gossip = Item::Create(builder->GetID());
    gossip->data.count = count;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2ce0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWMDBuilt.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2d70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWMDBuilt.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2e10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDBuilt

namespace WMDCityStrike {

// Linux XP2 RVA 0x29c2e40
void Handler(City::Instance* city, const Map::Plot::Instance*, WMDTypes wMD) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eWMD = static_cast<int>(wMD);
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2fb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityWMDStrike.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3040
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityWMDStrike.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c30e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDCityStrike

namespace WMDStrike {

// Linux XP2 RVA 0x29c3110
void Handler(Unit::Instance* unit, const Map::Plot::Instance*, WMDTypes wMD) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = static_cast<UnitTypes>(wMD);
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3280
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitWMDStrike.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3310
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitWMDStrike.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c33b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDStrike

namespace WarPreparation {

// Linux XP2 RVA 0x29c33e0
void Handler(const Player::Instance& player, PlayerTypes opponent) {
    if (!player.IsMajor()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.eOtherPlayer = opponent;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3570
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiBeginWarPreparation.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3600
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiBeginWarPreparation.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c36a0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WarPreparation

namespace WonderStarted {

// Linux XP2 RVA 0x29c36d0
void Handler(const City::Instance* city, BuildingTypes building) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    gossip->data.eBuilding = building;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3860
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWonderStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c38f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWonderStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c3990
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WonderStarted

#undef GOSSIP_DESCRIPTION

} // namespace GameCore::Game::Gossip
