#include "GameCore/Definition/Project.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Types {

// Linux XP2 RVA 0x2951490
std::uint32_t GetHash(UnitTypes type) {
    return GetTypeHashT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x29514b0
UnitTypes GetIndex(UnitTypes type) {
    return GetTypeIndexT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x29514d0
const char* GetName(UnitTypes type) {
    return GetTypeNameT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x29514f0
const char* GetDisplayName(UnitTypes type) {
    return GetTypeDisplayNameT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x2951510
std::uint32_t GetHash(UnitAbilityTypes type) {
    return GetTypeHashT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951530
UnitAbilityTypes GetIndex(UnitAbilityTypes type) {
    return GetTypeIndexT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951550
const char* GetName(UnitAbilityTypes type) {
    return GetTypeNameT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951590
std::uint32_t GetHash(BuildingTypes type) {
    return GetTypeHashT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x29515b0
BuildingTypes GetIndex(BuildingTypes type) {
    return GetTypeIndexT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x29515d0
const char* GetName(BuildingTypes type) {
    return GetTypeNameT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x29515f0
const char* GetDisplayName(BuildingTypes type) {
    return GetTypeDisplayNameT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x2951610
std::uint32_t GetHash(CivilizationTypes type) {
    return GetTypeHashT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951630
CivilizationTypes GetIndex(CivilizationTypes type) {
    return GetTypeIndexT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951650
const char* GetName(CivilizationTypes type) {
    return GetTypeNameT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951690
std::uint32_t GetHash(CivilizationLevelTypes type) {
    return GetTypeHashT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29516b0
CivilizationLevelTypes GetIndex(CivilizationLevelTypes type) {
    return GetTypeIndexT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29516d0
const char* GetName(CivilizationLevelTypes type) {
    return GetTypeNameT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2951710
std::uint32_t GetHash(LeaderTypes type) {
    return GetTypeHashT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951730
LeaderTypes GetIndex(LeaderTypes type) {
    return GetTypeIndexT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951750
const char* GetName(LeaderTypes type) {
    return GetTypeNameT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951790
std::uint32_t GetHash(ImprovementTypes type) {
    return GetTypeHashT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x29517b0
ImprovementTypes GetIndex(ImprovementTypes type) {
    return GetTypeIndexT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x29517d0
const char* GetName(ImprovementTypes type) {
    return GetTypeNameT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x2951810
std::uint32_t GetHash(FeatureTypes type) {
    return GetTypeHashT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951830
FeatureTypes GetIndex(FeatureTypes type) {
    return GetTypeIndexT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951850
const char* GetName(FeatureTypes type) {
    return GetTypeNameT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951890
std::uint32_t GetHash(ResourceTypes type) {
    return GetTypeHashT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x29518b0
ResourceTypes GetIndex(ResourceTypes type) {
    return GetTypeIndexT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x29518d0
const char* GetName(ResourceTypes type) {
    return GetTypeNameT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x29518f0
const char* GetDisplayName(ResourceTypes type) {
    return GetTypeDisplayNameT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x2951910
std::uint32_t GetHash(YieldTypes type) {
    return GetTypeHashT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951930
YieldTypes GetIndex(YieldTypes type) {
    return GetTypeIndexT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951950
const char* GetName(YieldTypes type) {
    return GetTypeNameT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951990
std::uint32_t GetHash(PolicyTypes type) {
    return GetTypeHashT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x29519b0
PolicyTypes GetIndex(PolicyTypes type) {
    return GetTypeIndexT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x29519d0
const char* GetName(PolicyTypes type) {
    return GetTypeNameT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x2951a10
std::uint32_t GetHash(DistrictTypes type) {
    return GetTypeHashT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a30
DistrictTypes GetIndex(DistrictTypes type) {
    return GetTypeIndexT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a50
const char* GetName(DistrictTypes type) {
    return GetTypeNameT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a90
std::uint32_t GetHash(TerrainTypes type) {
    return GetTypeHashT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951ab0
TerrainTypes GetIndex(TerrainTypes type) {
    return GetTypeIndexT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951ad0
const char* GetName(TerrainTypes type) {
    return GetTypeNameT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951b10
std::uint32_t GetHash(TerrainClassTypes type) {
    return GetTypeHashT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b30
TerrainClassTypes GetIndex(TerrainClassTypes type) {
    return GetTypeIndexT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b50
const char* GetName(TerrainClassTypes type) {
    return GetTypeNameT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b90
std::uint32_t GetHash(EraTypes type) {
    return GetTypeHashT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951bb0
EraTypes GetIndex(EraTypes type) {
    return GetTypeIndexT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951bd0
const char* GetName(EraTypes type) {
    return GetTypeNameT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951c10
std::uint32_t GetHash(MapSizeTypes type) {
    return GetTypeHashT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c30
MapSizeTypes GetIndex(MapSizeTypes type) {
    return GetTypeIndexT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c50
const char* GetName(MapSizeTypes type) {
    return GetTypeNameT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c90
std::uint32_t GetHash(ContinentTypes type) {
    return GetTypeHashT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951cb0
ContinentTypes GetIndex(ContinentTypes type) {
    return GetTypeIndexT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951cd0
const char* GetName(ContinentTypes type) {
    return GetTypeNameT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d10
std::uint32_t GetHash(GovernmentTypes type) {
    return GetTypeHashT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d30
GovernmentTypes GetIndex(GovernmentTypes type) {
    return GetTypeIndexT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d50
const char* GetName(GovernmentTypes type) {
    return GetTypeNameT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d90
std::uint32_t GetHash(CivicTypes type) {
    return GetTypeHashT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951db0
CivicTypes GetIndex(CivicTypes type) {
    return GetTypeIndexT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951dd0
const char* GetName(CivicTypes type) {
    return GetTypeNameT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951e10
std::uint32_t GetHash(GameSpeedTypes type) {
    return GetTypeHashT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e30
GameSpeedTypes GetIndex(GameSpeedTypes type) {
    return GetTypeIndexT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e50
const char* GetName(GameSpeedTypes type) {
    return GetTypeNameT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e90
std::uint32_t GetHash(RouteTypes type) {
    return GetTypeHashT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951eb0
RouteTypes GetIndex(RouteTypes type) {
    return GetTypeIndexT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951ed0
const char* GetName(RouteTypes type) {
    return GetTypeNameT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951f10
std::uint32_t GetHash(UnitPromotionTypes type) {
    return GetTypeHashT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f30
UnitPromotionTypes GetIndex(UnitPromotionTypes type) {
    return GetTypeIndexT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f50
const char* GetName(UnitPromotionTypes type) {
    return GetTypeNameT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f90
std::uint32_t GetHash(GossipTypes type) {
    return GetTypeHashT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2951fb0
GossipTypes GetIndex(GossipTypes type) {
    return GetTypeIndexT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2951fd0
const char* GetName(GossipTypes type) {
    return GetTypeNameT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2952010
std::uint32_t GetHash(MomentTypes type) {
    return GetTypeHashT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2952030
MomentTypes GetIndex(MomentTypes type) {
    return GetTypeIndexT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2952050
const char* GetName(MomentTypes type) {
    return GetTypeNameT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2956490
template std::uint32_t GetTypeHashT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::WMD>&, WMDTypes);
// Linux XP2 RVA 0x29564f0
template WMDTypes GetTypeIndexT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::WMD>&, WMDTypes);
// Linux XP2 RVA 0x2956550
template const char* GetTypeNameT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::WMD>&, WMDTypes);

// Linux XP2 RVA 0x2952090
std::uint32_t GetHash(WMDTypes type) {
    return GetTypeHashT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x29520b0
WMDTypes GetIndex(WMDTypes type) {
    return GetTypeIndexT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x29520d0
const char* GetName(WMDTypes type) {
    return GetTypeNameT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x2952110
std::uint32_t GetHash(AgendaTypes type) {
    return GetTypeHashT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952130
AgendaTypes GetIndex(AgendaTypes type) {
    return GetTypeIndexT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952150
const char* GetName(AgendaTypes type) {
    return GetTypeNameT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952190
std::uint32_t GetHash(HandicapTypes type) {
    return GetTypeHashT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x29521b0
HandicapTypes GetIndex(HandicapTypes type) {
    return GetTypeIndexT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x29521d0
const char* GetName(HandicapTypes type) {
    return GetTypeNameT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x2952210
std::uint32_t GetHash(TechTypes type) {
    return GetTypeHashT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952230
TechTypes GetIndex(TechTypes type) {
    return GetTypeIndexT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952250
const char* GetName(TechTypes type) {
    return GetTypeNameT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952270
const char* GetDisplayName(TechTypes type) {
    return GetTypeDisplayNameT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952290
std::uint32_t GetHash(ReligionTypes type) {
    return GetTypeHashT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x29522b0
ReligionTypes GetIndex(ReligionTypes type) {
    return GetTypeIndexT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x29522d0
const char* GetName(ReligionTypes type) {
    return GetTypeNameT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x2952310
std::uint32_t GetHash(BeliefTypes type) {
    return GetTypeHashT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952330
BeliefTypes GetIndex(BeliefTypes type) {
    return GetTypeIndexT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952350
const char* GetName(BeliefTypes type) {
    return GetTypeNameT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952390
std::uint32_t GetHash(AllianceTypes type) {
    return GetTypeHashT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x29523b0
AllianceTypes GetIndex(AllianceTypes type) {
    return GetTypeIndexT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x29523d0
const char* GetName(AllianceTypes type) {
    return GetTypeNameT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x29523f0
const char* GetDisplayName(AllianceTypes type) {
    return GetTypeDisplayNameT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952410
std::uint32_t GetHash(EmergencyTypes type) {
    return GetTypeHashT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952430
EmergencyTypes GetIndex(EmergencyTypes type) {
    return GetTypeIndexT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952450
const char* GetName(EmergencyTypes type) {
    return GetTypeNameT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952490
std::uint32_t GetHash(AI::AiEvent type) {
    return GetTypeHashT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x29524b0
AI::AiEvent GetIndex(AI::AiEvent type) {
    return GetTypeIndexT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x29524d0
const char* GetName(AI::AiEvent type) {
    return GetTypeNameT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x2952510
std::uint32_t GetHash(AI::CitySiteConditions type) {
    return GetTypeHashT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952530
AI::CitySiteConditions GetIndex(AI::CitySiteConditions type) {
    return GetTypeIndexT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952550
const char* GetName(AI::CitySiteConditions type) {
    return GetTypeNameT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952590
std::uint32_t GetHash(AI::CitySettlementPreferences type) {
    return GetTypeHashT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x29525b0
AI::CitySettlementPreferences GetIndex(AI::CitySettlementPreferences type) {
    return GetTypeIndexT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x29525d0
const char* GetName(AI::CitySettlementPreferences type) {
    return GetTypeNameT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x2952610
std::uint32_t GetHash(AI::AiScoutUseType type) {
    return GetTypeHashT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952630
AI::AiScoutUseType GetIndex(AI::AiScoutUseType type) {
    return GetTypeIndexT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952650
const char* GetName(AI::AiScoutUseType type) {
    return GetTypeNameT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952690
std::uint32_t GetHash(AI::AiTargetType type) {
    return GetTypeHashT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29526b0
AI::AiTargetType GetIndex(AI::AiTargetType type) {
    return GetTypeIndexT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29526d0
const char* GetName(AI::AiTargetType type) {
    return GetTypeNameT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952710
std::uint32_t GetHash(AI::DiplomaticActions type) {
    return GetTypeHashT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952730
AI::DiplomaticActions GetIndex(AI::DiplomaticActions type) {
    return GetTypeIndexT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952750
const char* GetName(AI::DiplomaticActions type) {
    return GetTypeNameT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952770
const char* GetDisplayName(AI::DiplomaticActions type) {
    return GetTypeDisplayNameT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952790
std::uint32_t GetHash(AI::DiplomaticStates type) {
    return GetTypeHashT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x29527b0
AI::DiplomaticStates GetIndex(AI::DiplomaticStates type) {
    return GetTypeIndexT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x29527d0
const char* GetName(AI::DiplomaticStates type) {
    return GetTypeNameT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x2952810
std::uint32_t GetHash(AI::MoveType type) {
    return GetTypeHashT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952830
AI::MoveType GetIndex(AI::MoveType type) {
    return GetTypeIndexT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952850
const char* GetName(AI::MoveType type) {
    return GetTypeNameT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952890
std::uint32_t GetHash(PseudoYieldTypes type) {
    return GetTypeHashT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x29528b0
PseudoYieldTypes GetIndex(PseudoYieldTypes type) {
    return GetTypeIndexT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x29528d0
const char* GetName(PseudoYieldTypes type) {
    return GetTypeNameT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2952910
std::uint32_t GetHash(AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeHashT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952930
AI::BehaviorTree::NODE_TYPE GetIndex(AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeIndexT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952950
const char* GetName(AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeNameT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952990
std::uint32_t GetHash(GreatWorkTypes type) {
    return GetTypeHashT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x29529b0
GreatWorkTypes GetIndex(GreatWorkTypes type) {
    return GetTypeIndexT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x29529d0
const char* GetName(GreatWorkTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x29529f0
const char* GetDisplayName(GreatWorkTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x2952a10
std::uint32_t GetHash(GreatPersonIndividualTypes type) {
    return GetTypeHashT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a30
GreatPersonIndividualTypes GetIndex(GreatPersonIndividualTypes type) {
    return GetTypeIndexT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a50
const char* GetName(GreatPersonIndividualTypes type) {
    return GetTypeNameT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a90
std::uint32_t GetHash(ProjectTypes type) {
    return GetTypeHashT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952ab0
ProjectTypes GetIndex(ProjectTypes type) {
    return GetTypeIndexT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952ad0
const char* GetName(ProjectTypes type) {
    return GetTypeNameT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952b10
std::uint32_t GetHash(DefeatTypes type) {
    return GetTypeHashT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b30
DefeatTypes GetIndex(DefeatTypes type) {
    return GetTypeIndexT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b50
const char* GetName(DefeatTypes type) {
    return GetTypeNameT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b90
std::uint32_t GetHash(VictoryTypes type) {
    return GetTypeHashT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952bb0
VictoryTypes GetIndex(VictoryTypes type) {
    return GetTypeIndexT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952bd0
const char* GetName(VictoryTypes type) {
    return GetTypeNameT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952c10
std::uint32_t GetHash(UnitOperationTypes type) {
    return GetTypeHashT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c30
UnitOperationTypes GetIndex(UnitOperationTypes type) {
    return GetTypeIndexT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c50
const char* GetName(UnitOperationTypes type) {
    return GetTypeNameT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c90
std::uint32_t GetHash(GovernmentBonusTypes type) {
    return GetTypeHashT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952cb0
GovernmentBonusTypes GetIndex(GovernmentBonusTypes type) {
    return GetTypeIndexT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952cd0
const char* GetName(GovernmentBonusTypes type) {
    return GetTypeNameT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952d10
std::uint32_t GetHash(UnitCommandTypes type) {
    return GetTypeHashT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d30
UnitCommandTypes GetIndex(UnitCommandTypes type) {
    return GetTypeIndexT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d50
const char* GetName(UnitCommandTypes type) {
    return GetTypeNameT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d90
std::uint32_t GetHash(GreatWorkSlotTypes type) {
    return GetTypeHashT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952db0
GreatWorkSlotTypes GetIndex(GreatWorkSlotTypes type) {
    return GetTypeIndexT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952dd0
const char* GetName(GreatWorkSlotTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e10
std::uint32_t GetHash(GreatWorkObjectTypes type) {
    return GetTypeHashT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e30
GreatWorkObjectTypes GetIndex(GreatWorkObjectTypes type) {
    return GetTypeIndexT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e50
const char* GetName(GreatWorkObjectTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e90
std::uint32_t GetHash(QuestTypes type) {
    return GetTypeHashT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952eb0
QuestTypes GetIndex(QuestTypes type) {
    return GetTypeIndexT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952ed0
const char* GetName(QuestTypes type) {
    return GetTypeNameT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952f10
std::uint32_t GetHash(WarTypes type) {
    return GetTypeHashT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f30
WarTypes GetIndex(WarTypes type) {
    return GetTypeIndexT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f50
const char* GetName(WarTypes type) {
    return GetTypeNameT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f90
std::uint32_t GetHash(TurnSegmentTypes type) {
    return GetTypeHashT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2952fb0
TurnSegmentTypes GetIndex(TurnSegmentTypes type) {
    return GetTypeIndexT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2952fd0
const char* GetName(TurnSegmentTypes type) {
    return GetTypeNameT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2953010
std::uint32_t GetHash(GovernorTypes type) {
    return GetTypeHashT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953030
GovernorTypes GetIndex(GovernorTypes type) {
    return GetTypeIndexT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953050
const char* GetName(GovernorTypes type) {
    return GetTypeNameT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953090
std::uint32_t GetHash(GovernorPromotionTypes type) {
    return GetTypeHashT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x29530b0
GovernorPromotionTypes GetIndex(GovernorPromotionTypes type) {
    return GetTypeIndexT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x29530d0
const char* GetName(GovernorPromotionTypes type) {
    return GetTypeNameT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2953110
std::uint32_t GetHash(HappinessTypes type) {
    return GetTypeHashT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953130
HappinessTypes GetIndex(HappinessTypes type) {
    return GetTypeIndexT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953150
const char* GetName(HappinessTypes type) {
    return GetTypeNameT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953190
std::uint32_t GetHash(CommemorationTypes type) {
    return GetTypeHashT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29531b0
CommemorationTypes GetIndex(CommemorationTypes type) {
    return GetTypeIndexT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29531d0
const char* GetName(CommemorationTypes type) {
    return GetTypeNameT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2953210
std::uint32_t GetHash(LoyaltyLevels type) {
    return GetTypeHashT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953230
LoyaltyLevels GetIndex(LoyaltyLevels type) {
    return GetTypeIndexT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953250
const char* GetName(LoyaltyLevels type) {
    return GetTypeNameT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2959c10
template std::uint32_t GetTypeHashT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::SecretSociety>&, SecretSocietyTypes);
// Linux XP2 RVA 0x2959c70
template SecretSocietyTypes GetTypeIndexT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::SecretSociety>&, SecretSocietyTypes);
// Linux XP2 RVA 0x2959cd0
template const char* GetTypeNameT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::SecretSociety>&, SecretSocietyTypes);

// Linux XP2 RVA 0x2953290
std::uint32_t GetHash(SecretSocietyTypes type) {
    return GetTypeHashT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x29532b0
SecretSocietyTypes GetIndex(SecretSocietyTypes type) {
    return GetTypeIndexT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x29532d0
const char* GetName(SecretSocietyTypes type) {
    return GetTypeNameT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x2959dd0
template std::uint32_t GetTypeHashT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::HeroClass>&, HeroClassTypes);
// Linux XP2 RVA 0x2959e30
template HeroClassTypes GetTypeIndexT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::HeroClass>&, HeroClassTypes);
// Linux XP2 RVA 0x2959e90
template const char* GetTypeNameT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::HeroClass>&, HeroClassTypes);

// Linux XP2 RVA 0x2953310
std::uint32_t GetHash(HeroClassTypes type) {
    return GetTypeHashT(Definitions::GetHeroClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953330
HeroClassTypes GetIndex(HeroClassTypes type) {
    return GetTypeIndexT(Definitions::GetHeroClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953350
const char* GetName(HeroClassTypes type) {
    return GetTypeNameT(Definitions::GetHeroClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953390
std::uint32_t GetHash(RandomEventTypes type) {
    return GetTypeHashT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x29533b0
RandomEventTypes GetIndex(RandomEventTypes type) {
    return GetTypeIndexT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x29533d0
const char* GetName(RandomEventTypes type) {
    return GetTypeNameT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x2953410
std::uint32_t GetHash(NamedDesertTypes type) {
    return GetTypeHashT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953430
NamedDesertTypes GetIndex(NamedDesertTypes type) {
    return GetTypeIndexT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953450
const char* GetName(NamedDesertTypes type) {
    return GetTypeNameT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953490
std::uint32_t GetHash(NamedMountainTypes type) {
    return GetTypeHashT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x29534b0
NamedMountainTypes GetIndex(NamedMountainTypes type) {
    return GetTypeIndexT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x29534d0
const char* GetName(NamedMountainTypes type) {
    return GetTypeNameT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x2953510
std::uint32_t GetHash(NamedRiverTypes type) {
    return GetTypeHashT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953530
NamedRiverTypes GetIndex(NamedRiverTypes type) {
    return GetTypeIndexT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953550
const char* GetName(NamedRiverTypes type) {
    return GetTypeNameT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953590
std::uint32_t GetHash(NamedVolcanoTypes type) {
    return GetTypeHashT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x29535b0
NamedVolcanoTypes GetIndex(NamedVolcanoTypes type) {
    return GetTypeIndexT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x29535d0
const char* GetName(NamedVolcanoTypes type) {
    return GetTypeNameT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x2953610
std::uint32_t GetHash(RealismSettingTypes type) {
    return GetTypeHashT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953630
RealismSettingTypes GetIndex(RealismSettingTypes type) {
    return GetTypeIndexT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953650
const char* GetName(RealismSettingTypes type) {
    return GetTypeNameT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953690
std::uint32_t GetHash(ResolutionTypes type) {
    return GetTypeHashT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x29536b0
ResolutionTypes GetIndex(ResolutionTypes type) {
    return GetTypeIndexT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x29536d0
const char* GetName(ResolutionTypes type) {
    return GetTypeNameT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x2953710
std::uint32_t GetHash(DiscussionTypes type) {
    return GetTypeHashT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953730
DiscussionTypes GetIndex(DiscussionTypes type) {
    return GetTypeIndexT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953750
const char* GetName(DiscussionTypes type) {
    return GetTypeNameT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953790
std::uint32_t GetHash(RockBandResultTypes type) {
    return GetTypeHashT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x29537b0
RockBandResultTypes GetIndex(RockBandResultTypes type) {
    return GetTypeIndexT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x29537d0
const char* GetName(RockBandResultTypes type) {
    return GetTypeNameT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x2953810
std::uint32_t GetHash(GreatPersonClassTypes type) {
    return GetTypeHashT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953830
GreatPersonClassTypes GetIndex(GreatPersonClassTypes type) {
    return GetTypeIndexT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953850
const char* GetName(GreatPersonClassTypes type) {
    return GetTypeNameT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953890
std::uint32_t GetHash(UnitPromotionClassTypes type) {
    return GetTypeHashT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x29538b0
UnitPromotionClassTypes GetIndex(UnitPromotionClassTypes type) {
    return GetTypeIndexT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x29538d0
const char* GetName(UnitPromotionClassTypes type) {
    return GetTypeNameT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953910
std::uint32_t GetHash(MinorCivBonusTypes type) {
    return GetTypeHashT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953930
MinorCivBonusTypes GetIndex(MinorCivBonusTypes type) {
    return GetTypeIndexT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953950
const char* GetName(MinorCivBonusTypes type) {
    return GetTypeNameT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953990
std::uint32_t GetHash(DeforestationTypes type) {
    return GetTypeHashT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29539b0
DeforestationTypes GetIndex(DeforestationTypes type) {
    return GetTypeIndexT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29539d0
const char* GetName(DeforestationTypes type) {
    return GetTypeNameT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953a10
std::uint32_t GetHash(DeforestationEffectTypes type) {
    return GetTypeHashT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a30
DeforestationEffectTypes GetIndex(DeforestationEffectTypes type) {
    return GetTypeIndexT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a50
const char* GetName(DeforestationEffectTypes type) {
    return GetTypeNameT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a90
std::uint32_t GetHash(CoastalLowlandTypes type) {
    return GetTypeHashT(Definitions::GetCoastalLowlandDefinitions(), type);
}

// Linux XP2 RVA 0x2953ab0
CoastalLowlandTypes GetIndex(CoastalLowlandTypes type) {
    return GetTypeIndexT(Definitions::GetCoastalLowlandDefinitions(), type);
}

// Linux XP2 RVA 0x2953ad0
const char* GetName(CoastalLowlandTypes type) {
    return GetTypeNameT(Definitions::GetCoastalLowlandDefinitions(), type);
}

} // namespace GameCore::Types
