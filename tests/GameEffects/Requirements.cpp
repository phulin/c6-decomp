#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceCityHasRouteBetweenAllies.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Ally.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AttackerPlotImprovementDefenseStrength.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AttackerPlotImprovementTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityConverted.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasCounterspy.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasGovernor.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasGovernorWithXTitles.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasSpecificGovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityIsProducingProject.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityLiberated.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityOccupied.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityOwnerAllyIsAtWar.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityRazed.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DeclaredFriend.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DefensivePact.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Delegation.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DemandReceived.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Denounced.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DenouncedFriend.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_EraIs.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_EspionageIntrusionDetected.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_FriendlyCityOccupied.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_GameClimateChangeLevelAtLeast.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameEraAtLeast.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GameEraAtLeastExpansion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GameEraAtMostExpansion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GameEraIs.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameTurnAtLeast.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GreatPersonTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_HadFriendlyMeeting.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_NearCultureBorder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_OpenBorders.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentEraAgeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentEraAtLeast.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentWasKilled.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerBuiltWonder.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerCanEverEarnGreatPersonClass.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerCivilized.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerConqueredXCityStates.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerDealEnacted.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDominationVictory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEnvironment.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEraAtLeast.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerExploitation.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerGotGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasAtLeastNumBuildings.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCompStompVictory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasGoldenHordeVictory.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasHighestRankInAnyVictory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasHighestScore.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostPromotionClass.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostReligionFollowers.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasPantheon.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerHasScienceVP.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsCloseToVictory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsNotWarmonger.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSameReligion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSharingInfo.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerLeaderTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerLeaderTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerMeetsScoreThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerStandingArmyLead.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTurnStarted.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerWallThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerWithShieldOrOnIt.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentBuildingTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentDistrictTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentFeatureTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentFriendlyTerritory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentFriendlyUnitTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentFriendlyUnitTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentImprovementTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentResourceClassTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToCoast.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToLake.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToMountain.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToNaturalWonder.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentToOwnerAtWar.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToRiver.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentUnitTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotDistrictIsFunctioning.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotDistrictTagMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotDistrictTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotFeatureTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotFeatureTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotHasAnyDistrict.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotHasAnyFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotHasAnyImprovement.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotHasAnyResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects_Requirements_PlotImprovedResourceClassTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotIsCoast.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotIsFreshWater.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotIsHills.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotIsImpassable.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotIsMountain.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotIsOwnerCapitalContinent.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotNearbyFriendlyUnitTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotPropertyMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceClassTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceVisible.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotTerrainClassMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitCityHasAnyDistrict.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitCityHasDistrictSameOwner.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitEmbarked.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotUnitFlanked.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotUnitTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_ResidentEmbassy.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_SpecificLeaderEliminated.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamConqueredXCityStates.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_TeamDiplomaticVictory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasAncientRivalsVictory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostPromotionClass.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostReligionFollowers.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostTerritory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TouristsExceedStaycationers.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitAdjacentToOwnerTerritory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitDeathXTurnsAgo.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_UnitEmbarked.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasAbility.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_UnitInOwningEmergencyTargetTerritory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitInEnemyTerritory.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitInFormation.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitInOwnerTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_UnitIsLevied.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitNearReligiousCity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitOnCoast.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitOnHomeContinent.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_UnitPlotHasNationalPark.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <cassert>
#include <string_view>

using namespace GameEffects;
using namespace GameEffects::Requirements;
using namespace std::literals;

int main() {
    assert(AllianceCityHasRouteBetweenAllies::GetTypeName() == "REQUIREMENT_ALLIANCE_CITY_HAS_TRADE_ROUTE_WITH_ALLY"sv);
    assert(Ally::GetTypeName() == "REQUIREMENT_ALLY"sv);
    assert(AttackerPlotImprovementDefenseStrength::GetTypeName() == "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_DEFENSE_STRENGTH"sv);
    assert(AttackerPlotImprovementTypeMatches::GetTypeName() == "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_TYPE_MATCHES"sv);
    assert(CityConverted::GetTypeName() == "REQUIREMENT_CITY_CONVERTED"sv);
    assert(CityHasAnyWonder::GetTypeName() == "REQUIREMENT_CITY_HAS_ANY_WONDER"sv);
    assert(CityHasCounterspy::GetTypeName() == "REQUIREMENT_CITY_HAS_COUNTERSPY"sv);
    assert(CityHasGovernor::GetTypeName() == "REQUIREMENT_CITY_HAS_GOVERNOR"sv);
    assert(CityHasGovernorWithXTitles::GetTypeName() == "REQUIREMENT_CITY_HAS_GOVERNOR_WITH_X_TITLES"sv);
    assert(CityHasResourceTypeImproved::GetTypeName() == "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED"sv);
    assert(CityHasSpecificGovernorPromotion::GetTypeName() == "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE"sv);
    assert(CityIsProducingProject::GetTypeName() == "REQUIREMENT_CITY_IS_PRODUCING_PROJECT"sv);
    assert(CityLiberated::GetTypeName() == "REQUIREMENT_CITY_LIBERATED"sv);
    assert(CityOccupied::GetTypeName() == "REQUIREMENT_CITY_OCCUPIED"sv);
    assert(CityOwnerAllyIsAtWar::GetTypeName() == "REQUIREMENT_CITY_OWNER_ALLY_AT_WAR"sv);
    assert(CityRazed::GetTypeName() == "REQUIREMENT_CITY_RAZED"sv);
    assert(DeclaredFriend::GetTypeName() == "REQUIREMENT_DECLARED_FRIEND"sv);
    assert(DefensivePact::GetTypeName() == "REQUIREMENT_DEFENSIVE_PACT"sv);
    assert(Delegation::GetTypeName() == "REQUIREMENT_DELEGATION"sv);
    assert(DemandReceived::GetTypeName() == "REQUIREMENT_DEMAND_RECEIVED"sv);
    assert(Denounced::GetTypeName() == "REQUIREMENT_DENOUNCED"sv);
    assert(DenouncedFriend::GetTypeName() == "REQUIREMENT_DENOUNCED_FRIEND"sv);
    assert(EraIs::GetTypeName() == "REQUIREMENT_ERA_IS"sv);
    assert(EspionageIntrusionDetected::GetTypeName() == "REQUIREMENT_ESPIONAGE_DETECTED"sv);
    assert(FriendlyCityOccupied::GetTypeName() == "REQUIREMENT_CITY_OCCUPIED_FRIEND"sv);
    assert(GameClimateLevelAtLeast::GetTypeName() == "REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST"sv);
    assert(GameEraAtLeast::GetTypeName() == "REQUIREMENT_GAME_ERA_ATLEAST"sv);
    assert(GameEraAtLeastExpansion::GetTypeName() == "REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION"sv);
    assert(GameEraAtMostExpansion::GetTypeName() == "REQUIREMENT_GAME_ERA_ATMOST_EXPANSION"sv);
    assert(GameEraIs::GetTypeName() == "REQUIREMENT_GAME_ERA_IS"sv);
    assert(GameTurnAtLeast::GetTypeName() == "REQUIREMENT_GAME_TURN_ATLEAST"sv);
    assert(GreatPersonTypeMatches::GetTypeName() == "REQUIREMENT_GREAT_PERSON_TYPE_MATCHES"sv);
    assert(HadFriendlyMeeting::GetTypeName() == "REQUIREMENT_HAD_FRIENDLY_MEETING"sv);
    assert(NearCultureBorder::GetTypeName() == "REQUIREMENT_NEAR_CULTURE_BORDER"sv);
    assert(OpenBorders::GetTypeName() == "REQUIREMENT_OPEN_BORDERS"sv);
    assert(PlayerBuiltWonder::GetTypeName() == "REQUIREMENT_PLAYER_BUILT_WONDER"sv);
    assert(PlayerCanEverEarnGreatPersonClass::GetTypeName() == "REQUIREMENT_PLAYER_CAN_EVER_EARN_GREAT_PERSON_CLASS"sv);
    assert(PlayerCivilized::GetTypeName() == "REQUIREMENT_PLAYER_CIVILIZED"sv);
    assert(PlayerConqueredXCityStates::GetTypeName() == "REQUIREMENT_PLAYER_CONQUERED_X_CITY_STATES"sv);
    assert(PlayerDealEnacted::GetTypeName() == "REQUIREMENT_PLAYER_DEAL_ENACTED"sv);
    assert(PlayerDistrictThreshold::GetTypeName() == "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD"sv);
    assert(PlayerDominationVictory::GetTypeName() == "REQUIREMENT_PLAYER_DOMINATION_VICTORY"sv);
    assert(PlayerEnvironment::GetTypeName() == "REQUIREMENT_PLAYER_ENVIRONMENT"sv);
    assert(PlayerEraAtLeast::GetTypeName() == "REQUIREMENT_PLAYER_ERA_AT_LEAST"sv);
    assert(PlayerExploitation::GetTypeName() == "REQUIREMENT_PLAYER_EXPLOITATION"sv);
    assert(PlayerGotGreatPerson::GetTypeName() == "REQUIREMENT_PLAYER_GOT_GREAT_PERSON"sv);
    assert(PlayerHasAtLeastNumBuildings::GetTypeName() == "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS"sv);
    assert(PlayerHasCompStompVictory::GetTypeName() == "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY"sv);
    assert(PlayerHasFeature::GetTypeName() == "REQUIREMENT_PLAYER_HAS_FEATURE"sv);
    assert(PlayerHasGoldenHordeVictory::GetTypeName() == "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY"sv);
    assert(PlayerHasGreatPerson::GetTypeName() == "REQUIREMENT_PLAYER_HAS_GREAT_PERSON"sv);
    assert(PlayerHasHighestRankInAnyVictory::GetTypeName() == "REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY"sv);
    assert(PlayerHasHighestScore::GetTypeName() == "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE"sv);
    assert(PlayerHasImprovement::GetTypeName() == "REQUIREMENT_PLAYER_HAS_IMPROVEMENT"sv);
    assert(PlayerHasMostPromotionClass::GetTypeName() == "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS"sv);
    assert(PlayerHasMostReligionFollowers::GetTypeName() == "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS"sv);
    assert(PlayerHasScienceVP::GetTypeName() == "REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS"sv);
    assert(PlayerIsCloseToVictory::GetTypeName() == "REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY"sv);
    assert(PlayerIsNotWarmonger::GetTypeName() == "REQUIREMENT_PLAYER_IS_NOT_WARMONGER"sv);
    assert(PlayerIsSameReligion::GetTypeName() == "REQUIREMENT_PLAYER_IS_SAME_RELIGION"sv);
    assert(PlayerIsSharingInfo::GetTypeName() == "REQUIREMENT_PLAYER_IS_SHARING_INFO"sv);
    assert(PlayerIsSuzerainOfX::GetTypeName() == "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X"sv);
    assert(PlayerMeetsScoreThreshold::GetTypeName() == "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD"sv);
    assert(PlayerStandingArmyLead::GetTypeName() == "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD"sv);
    assert(PlayerTurnStarted::GetTypeName() == "REQUIREMENT_PLAYER_TURN_STARTED"sv);
    assert(PlayerWallThreshold::GetTypeName() == "REQUIREMENT_PLAYER_AVERAGE_WALL_LEVEL_THRESHOLD"sv);
    assert(PlayerWithShieldOrOnIt::GetTypeName() == "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT"sv);
    assert(PlotAdjacentBuildingTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES"sv);
    assert(PlotAdjacentDistrictTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES"sv);
    assert(PlotAdjacentFeatureTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES"sv);
    assert(PlotAdjacentFriendlyTerritory::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_TERRITORY"sv);
    assert(PlotAdjacentFriendlyUnitTagMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES"sv);
    assert(PlotAdjacentFriendlyUnitTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES"sv);
    assert(PlotAdjacentImprovementTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES"sv);
    assert(PlotAdjacentResourceClassTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES"sv);
    assert(PlotAdjacentTerrainTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES"sv);
    assert(PlotAdjacentToCoast::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_COAST"sv);
    assert(PlotAdjacentToLake::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_LAKE"sv);
    assert(PlotAdjacentToMountain::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_MOUNTAIN"sv);
    assert(PlotAdjacentToNaturalWonder::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_NATURAL_WONDER"sv);
    assert(PlotAdjacentToOwnerAtWar::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR"sv);
    assert(PlotAdjacentToRiver::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_RIVER"sv);
    assert(PlotAdjacentToWonder::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_TO_WONDER"sv);
    assert(PlotAdjacentUnitTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_ADJACENT_UNIT_TYPE_MATCHES"sv);
    assert(PlotAnyAdjacentResource::GetTypeName() == "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE"sv);
    assert(PlotDistrictIsFunctioning::GetTypeName() == "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING"sv);
    assert(PlotDistrictTagMatches::GetTypeName() == "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES"sv);
    assert(PlotDistrictTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES"sv);
    assert(PlotFeatureTagMatches::GetTypeName() == "REQUIREMENT_PLOT_FEATURE_TAG_MATCHES"sv);
    assert(PlotFeatureTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES"sv);
    assert(PlotHasAnyDistrict::GetTypeName() == "REQUIREMENT_PLOT_HAS_ANY_DISTRICT"sv);
    assert(PlotHasAnyFeature::GetTypeName() == "REQUIREMENT_PLOT_HAS_ANY_FEATURE"sv);
    assert(PlotHasAnyImprovement::GetTypeName() == "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT"sv);
    assert(PlotHasAnyResource::GetTypeName() == "REQUIREMENT_PLOT_HAS_ANY_RESOURCE"sv);
    assert(PlotImprovedResourceClassTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES"sv);
    assert(PlotImprovementTagMatches::GetTypeName() == "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES"sv);
    assert(PlotImprovementTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES"sv);
    assert(PlotIsCoast::GetTypeName() == "REQUIREMENT_PLOT_IS_COAST"sv);
    assert(PlotIsFreshWater::GetTypeName() == "REQUIREMENT_PLOT_IS_FRESH_WATER"sv);
    assert(PlotIsHills::GetTypeName() == "REQUIREMENT_PLOT_IS_HILLS"sv);
    assert(PlotIsImpassable::GetTypeName() == "REQUIREMENT_PLOT_IS_IMPASSABLE"sv);
    assert(PlotIsMountain::GetTypeName() == "REQUIREMENT_PLOT_IS_MOUNTAIN"sv);
    assert(PlotIsOwnerCapitalContinent::GetTypeName() == "REQUIREMENT_PLOT_IS_OWNER_CAPITAL_CONTINENT"sv);
    assert(PlotNearCapital::GetTypeName() == "REQUIREMENT_PLOT_NEAR_CAPITAL"sv);
    assert(PlotNearbyFriendlyUnitTagMatches::GetTypeName() == "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES"sv);
    assert(PlotPropertyMatches::GetTypeName() == "REQUIREMENT_PLOT_PROPERTY_MATCHES"sv);
    assert(PlotResourceClassTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES"sv);
    assert(PlotResourceTagMatches::GetTypeName() == "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES"sv);
    assert(PlotResourceTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES"sv);
    assert(PlotResourceVisible::GetTypeName() == "REQUIREMENT_PLOT_RESOURCE_VISIBLE"sv);
    assert(PlotTerrainClassMatches::GetTypeName() == "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES"sv);
    assert(PlotTerrainTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES"sv);
    assert(PlotUnitCityHasAnyDistrict::GetTypeName() == "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT"sv);
    assert(PlotUnitCityHasDistrictSameOwner::GetTypeName() == "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER"sv);
    assert(PlotUnitEmbarked::GetTypeName() == "REQUIREMENT_PLOT_UNIT_EMBARKED"sv);
    assert(PlotUnitFlanked::GetTypeName() == "REQUIREMENT_PLOT_UNIT_FLANKED"sv);
    assert(PlotUnitTypeMatches::GetTypeName() == "REQUIREMENT_PLOT_UNIT_TYPE_MATCHES"sv);
    assert(PlotWonderEra::GetTypeName() == "REQUIREMENT_PLOT_WONDER_IS_ERA"sv);
    assert(ResidentEmbassy::GetTypeName() == "REQUIREMENT_RESIDENT_EMBASSY"sv);
    assert(SpecificLeaderEliminated::GetTypeName() == "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED"sv);
    assert(TeamConqueredXCityStates::GetTypeName() == "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES"sv);
    assert(TeamHasAncientRivalsVictory::GetTypeName() == "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY"sv);
    assert(TeamHasMostPromotionClass::GetTypeName() == "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS"sv);
    assert(TeamHasMostReligionFollowers::GetTypeName() == "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS"sv);
    assert(TeamHasMostTerritory::GetTypeName() == "REQUIREMENT_TEAM_HAS_MOST_TERRITORY"sv);
    assert(TouristsExceedStaycationers::GetTypeName() == "REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS"sv);
    assert(UnitAdjacentToOwnerTerritory::GetTypeName() == "REQUIREMENT_UNIT_ADJACENT_TO_OWNER_TERRITORY"sv);
    assert(UnitDeathXTurnsAgo::GetTypeName() == "REQUIREMENT_UNITDEATH_X_TURNS_AGO"sv);
    assert(UnitEmbarked::GetTypeName() == "REQUIREMENT_UNIT_EMBARKED"sv);
    assert(UnitHasAbility::GetTypeName() == "REQUIREMENT_UNIT_HAS_ABILITY"sv);
    assert(UnitInEmergencyTargetTerritory::GetTypeName() == "REQUIREMENT_UNIT_IN_EMERGENCY_TARGET_TERRITORY"sv);
    assert(UnitInEnemyTerritory::GetTypeName() == "REQUIREMENT_UNIT_IN_ENEMY_TERRITORY"sv);
    assert(UnitInFormation::GetTypeName() == "REQUIREMENT_UNIT_IN_FORMATION"sv);
    assert(UnitInOwnerTerritory::GetTypeName() == "REQUIREMENT_UNIT_IN_OWNER_TERRITORY"sv);
    assert(UnitIsLevied::GetTypeName() == "REQUIREMENT_UNIT_IS_LEVIED"sv);
    assert(UnitNearReligiousCity::GetTypeName() == "REQUIREMENT_NEAR_RELIGIOUS_CITY"sv);
    assert(UnitOnCoast::GetTypeName() == "REQUIREMENT_UNIT_ON_COAST"sv);
    assert(UnitOnHomeContinent::GetTypeName() == "REQUIREMENT_UNIT_ON_HOME_CONTINENT"sv);
    assert(UnitPlotHasNationalPark::GetTypeName() == "REQUIREMENT_UNIT_PLOT_HAS_NATIONAL_PARK"sv);

    {
        TypeInfo info;
        OpponentEraAgeMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 1);
        assert(args[0].GetName() == "Type"sv);
    }

    {
        TypeInfo info;
        OpponentEraAtLeast::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 1);
        assert(args[0].GetName() == "MinimumEra"sv);
    }

    {
        TypeInfo info;
        OpponentWasKilled::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 0);
    }

    {
        TypeInfo info;
        PlayerHasPantheon::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 0);
    }

    {
        TypeInfo info;
        PlayerLeaderTagMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 1);
        assert(args[0].GetName() == "Tag"sv);
    }

    {
        TypeInfo info;
        PlayerLeaderTypeMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 1);
        assert(args[0].GetName() == "LeaderType"sv);
    }

    {
        TypeInfo info;
        PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 2);
        assert(args[0].GetName() == "Tag"sv);
        assert(args[1].GetName() == "IncludeCenter"sv);
    }

    {
        TypeInfo info;
        PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 2);
        assert(args[0].GetName() == "UnitType"sv);
        assert(args[1].GetName() == "IncludeCenter"sv);
    }

    {
        TypeInfo info;
        PlotDistrictIsFunctioning::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 0);
    }

    {
        TypeInfo info;
        PlotDistrictTagMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 2);
        assert(args[0].GetName() == "Tag"sv);
        assert(args[1].GetName() == "MustBeFunctioning"sv);
    }

    {
        TypeInfo info;
        PlotDistrictTypeMatches::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 3);
        assert(args[0].GetName() == "DistrictType"sv);
        assert(args[1].GetName() == "ExactMatch"sv);
        assert(args[2].GetName() == "MustBeFunctioning"sv);
    }

    {
        TypeInfo info;
        PlotHasAnyDistrict::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 1);
        assert(args[0].GetName() == "MustBeFunctioning"sv);
    }

    {
        TypeInfo info;
        PlotNearCapital::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 2);
        assert(args[0].GetName() == "MinDistance"sv);
        assert(args[1].GetName() == "MaxDistance"sv);
        assert(args[0].GetIsRequired() && args[0].GetDefaultValue() == "0"sv);
        assert(args[1].GetIsRequired() && args[1].GetDefaultValue() == "999"sv);
        assert(info.GetSubjectInterfaces() ==
               "{B653A88B-121D-43AF-8917-2EADA2D39F84},{3BCA4C49-F422-44AE-8A10-857B3ECEFD3A}"sv);
    }

    {
        TypeInfo info;
        PlotUnitCityHasAnyDistrict::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 1);
        assert(args[0].GetName() == "MustBeFunctioning"sv);
    }

    {
        TypeInfo info;
        PlotUnitCityHasDistrictSameOwner::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 3);
        assert(args[0].GetName() == "DistrictType"sv);
        assert(args[1].GetName() == "ExactMatch"sv);
        assert(args[2].GetName() == "MustBeFunctioning"sv);
    }

    {
        TypeInfo info;
        TeamDiplomaticVictory::GetTypeInfo(info);
        assert(info.HasSubjectInterfaces());
        const auto& args = info.GetArguments();
        assert(args.size() == 0);
    }
}
