#include "GameCore/AI/AdjustBlockUnitEntryEffect.hpp"
#include "GameCore/AI/AdjustExtraUnitEffect.hpp"
#include "GameCore/AI/AdjustHealingFromDispersalEffect.hpp"
#include "GameCore/AI/AdjustPlayerPropertyEffect.hpp"
#include "GameCore/AI/AdjustSpyBonusEffect.hpp"
#include "GameCore/AI/AdjustUnitChargesEffect.hpp"
#include "GameCore/AI/AdjustUnitPropertyEffect.hpp"
#include "GameCore/AI/AdjustUnitRockBandTourismBomValuePeaceEffect.hpp"
#include "GameCore/AI/AdjustWmdCountEffect.hpp"
#include "GameCore/AI/ExploreMapEffect.hpp"
#include "GameCore/AI/GrantUnitEffect.hpp"
#include "GameCore/AI/AdjustBanResourceEffect.hpp"
#include "GameCore/AI/AdjustFullAccessStrategicEffect.hpp"
#include "GameCore/AI/AdjustNoCapResourceEffect.hpp"
#include "GameCore/AI/AdjustPlayerBuffUnitProductionYieldEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldEffect.hpp"
#include "GameCore/AI/AdjustResourcePowerGovernorEffect.hpp"
#include "GameCore/AI/GovernorCopyLuxuriesEffect.hpp"
#include "GameCore/AI/GovernorCopyStrategicsEffect.hpp"
#include "GameCore/AI/GovernorGrantEnvoysEffect.hpp"
#include "GameCore/AI/GovernorIncreaseEnvoysEffect.hpp"
#include "GameCore/AI/GrantCityYieldEffect.hpp"
#include "GameCore/AI/GrantFreeResourceExtractionEffect.hpp"
#include "GameCore/AI/GrantFreeResourceVisibilityEffect.hpp"
#include "GameCore/AI/GrantYieldEffect.hpp"
#include "GameCore/AI/GrantYieldFromYieldRateEffect.hpp"
#include "GameCore/AI/RecommissionReactorEffect.hpp"
#include "GameCore/AI/AddReligiousBuildingEffect.hpp"
#include "GameCore/AI/AddReligiousBuildingMultEffect.hpp"
#include "GameCore/AI/AddReligiousUnitEffect.hpp"
#include "GameCore/AI/AdjustFaithDispersalEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonPatronageEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonPtsEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonPtsPercentEffect.hpp"
#include "GameCore/AI/AdjustNoGreatPersonPtsEffect.hpp"
#include "GameCore/AI/AdjustPlayerReligiousTourismEffect.hpp"
#include "GameCore/AI/AdjustUnitNoForeignSpreadEffect.hpp"
#include "GameCore/AI/EnableUnitFaithPurchaseEffect.hpp"
#include "GameCore/AI/GrantFaithFromFeature.hpp"
#include "GameCore/AI/GrantFaithFromHarvest.hpp"
#include "GameCore/AI/GrantGreatPersonEffect.hpp"
#include "GameCore/AI/TerrainAdjacencyEffect.hpp"
#include "GameCore/AI/GrantInfluenceWonderEffect.hpp"
#include "GameCore/AI/GrantBuildingEffect.hpp"
#include "GameCore/AI/FeatureAdjacencyEffect.hpp"
#include "GameCore/AI/CityDistrictProductionEffect.hpp"
#include "GameCore/AI/AdjustWonderFeaturesEffect.hpp"
#include "GameCore/AI/AdjustRiverWonderEffect.hpp"
#include "GameCore/AI/AdjustRiverDistrictEffect.hpp"
#include "GameCore/AI/AdjustPurchasePlotEffect.hpp"
#include "GameCore/AI/AdjustPlayerValidBuildingEffect.hpp"
#include "GameCore/AI/AdjustDistrictYieldAppealEffect.hpp"
#include "GameCore/AI/AdjustDistrictFeaturesEffect.hpp"
#include "GameCore/AI/AdjustDistrictCreationEffect.hpp"
#include "GameCore/AI/AdjustBuildingYieldModifier.hpp"
#include "GameCore/AI/AdjustBanCityProductionEffect.hpp"
#include "GameCore/AI/AdjustCivicBoostEffect.hpp"
#include "GameCore/AI/AdjustEraScoreCivicBoostEffect.hpp"
#include "GameCore/AI/AdjustEraScoreTechBoostEffect.hpp"
#include "GameCore/AI/AdjustGovernmentSlotsAllPlayersEffect.hpp"
#include "GameCore/AI/AdjustGovernmentSlotsEffect.hpp"
#include "GameCore/AI/AdjustNumberStolenTechsEffect.hpp"
#include "GameCore/AI/AdjustProjectProductionEffect.hpp"
#include "GameCore/AI/AdjustScienceVictoryPointsEffect.hpp"
#include "GameCore/AI/AdjustSpaceRaceProductionEffect.hpp"
#include "GameCore/AI/AdjustTechBoostEffect.hpp"
#include "GameCore/AI/GrantAllTechBoostByEra.hpp"
#include "GameCore/AI/GrantRandomCivicBoostEffect.hpp"
#include "GameCore/AI/GrantRandomTechBoostEffect.hpp"
#include "GameCore/AI/NearCultureBorderRequirement.hpp"
#include "GameCore/AI/PlotAppealBetween.hpp"
#include "GameCore/AI/PlotResourceTagRequirement.hpp"
#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"
#include "GameCore/AI/PlotResourceClassRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToWonderRequirement.hpp"
#include "GameCore/AI/AdjustCityYieldPerTerrainClassEffect.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"

#include "GameCore/AI/AdjustCityGrowthEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationEffect.hpp"
#include "GameCore/AI/AdjustCityEntertainmentEffect.hpp"
#include "GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.hpp"
#include "GameCore/AI/AdjustBuildingHousingEffect.hpp"
#include "GameCore/AI/AdjustPolicyAmenityEffect.hpp"
#include "GameCore/AI/AdjustPolicyHousingEffect.hpp"
#include "GameCore/AI/AdjustBuildingProductionEffect.hpp"
#include "GameCore/AI/AdjustBuildingYieldForDistrictEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonBonusEffect.hpp"
#include "GameCore/AI/AdjustCityTradeYieldPerDestLuxuryInternational.hpp"
#include "GameCore/AI/AdjustCityTradeYieldPerDestStrategicInternational.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteFavorEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteTourismEffect.hpp"
#include "GameCore/AI/AllianceTradeRouteRequirement.hpp"
#include "GameCore/AI/PlayerTokenForTradeRouteEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteDestinationAllyEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteOriginAllyEffect.hpp"
#include "GameCore/AI/AdjustCityExtraAccumulationEffect.hpp"
#include "GameCore/AI/CityHasGovernorRequirement.hpp"
#include "GameCore/AI/CityHasGarrisonRequirement.hpp"
#include "GameCore/AI/AdjustImprovementHousingEffect.hpp"
#include "GameCore/AI/AdjustCityProductionBuilding.hpp"
#include "GameCore/AI/AdjustCityProductionDistrict.hpp"
#include "GameCore/AI/AdjustCityProductionUnit.hpp"
#include "GameCore/AI/AdjustCityCorpsArmyProductionEffect.hpp"
#include "GameCore/AI/AdjustCityEraTagUnitProductionEffect.hpp"
#include "GameCore/AI/AdjustPlayerResourceStockpileCapEffect.hpp"
#include "GameCore/AI/AdjustResourceAccumulationEffect.hpp"
#include "GameCore/AI/AdjustUnitStrengthReductionEffect.hpp"
#include "GameCore/AI/PlayerDistrictsAnalyzer.hpp"
#include "GameCore/AI/CityHasBuildingRequirement.hpp"
#include "GameCore/AI/CityHasDistrictRequirement.hpp"
#include "GameCore/AI/CityHasDistrictsRequirement.hpp"
#include "GameCore/AI/CityHasGoodDistrictRequirement.hpp"
#include "GameCore/AI/AdjustPlotYieldEffect.hpp"
#include "GameCore/AI/CityPlotYieldAnalyzer.hpp"
#include "GameCore/AI/PlayerPlotYieldsAnalyzer.hpp"
#include "GameCore/AI/SinglePlotYieldsAnalyzer.hpp"
#include "GameCore/AI/AdjustMoveAndAttackEffect.hpp"
#include "GameCore/AI/AdjustSeeThroughEffect.hpp"
#include "GameCore/AI/AdjustUnitAttackWallEffect.hpp"
#include "GameCore/AI/AdjustUnitBypassWallEffect.hpp"
#include "GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.hpp"
#include "GameCore/AI/AdjustUnitSpyOperationTimeEffect.hpp"
#include "GameCore/AI/AdjustUnitCannotAttackEffect.hpp"
#include "GameCore/AI/AdjustUnitGrantExperienceEffect.hpp"
#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "GameCore/AI/AdjustParadropEffect.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "GameCore/AI/AdjustUnitExtraMovesEffect.hpp"
#include "GameCore/AI/AdjustUnitProductionEffect.hpp"
#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "GameCore/AI/AdjustUnitSeaMovesEffect.hpp"
#include "GameCore/AI/AdjustUnitMaintenanceDiscount.hpp"
#include "GameCore/AI/AdjustBarbarianCombatEffect.hpp"
#include "GameCore/AI/AdjustCityAmenetiesEffect.hpp"
#include "GameCore/AI/AdjustCityAmenetiesGovEffect.hpp"
#include "GameCore/AI/AdjustCityGreatPersonEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationGoldEffect.hpp"
#include "GameCore/AI/AdjustCityPropertyEffect.hpp"
#include "GameCore/AI/AdjustCityReligiousPressureEffect.hpp"
#include "GameCore/AI/AdjustCityTourismImprovementsEffect.hpp"
#include "GameCore/AI/AdjustCityTourismInEraEffect.hpp"
#include "GameCore/AI/AdjustCityTourismPerFeatureEffect.hpp"
#include "GameCore/AI/AdjustCityAirDefenseEffect.hpp"
#include "GameCore/AI/AdjustCityAttacksEffect.hpp"
#include "GameCore/AI/AdjustCityCombatBonusEffect.hpp"
#include "GameCore/AI/AdjustCityBorderEffect.hpp"
#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"
#include "GameCore/AI/AdjustCitySiegeProtectionEffect.hpp"
#include "GameCore/AI/AdjustCitySpyDefenseEffect.hpp"
#include "GameCore/AI/AdjustCitySpyYieldEffect.hpp"
#include "GameCore/AI/AdjustCityInnerDefenseEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.hpp"
#include "GameCore/AI/AdjustCityUnitDomainProductionEffect.hpp"
#include "GameCore/AI/AdjustUnitPurchaseCostEffect.hpp"
#include "GameCore/AI/GrantInfluenceTokenEffect.hpp"
#include "GameCore/AI/AdjustCityUnitProductionEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteYieldOtherEffect.hpp"
#include "GameCore/AI/AdjustCityOuterDefenseEffect.hpp"
#include "GameCore/AI/AdjustCityRangeStrikeEffect.hpp"
#include "GameCore/AI/AdjustPlayerWarWearinessModEffect.hpp"
#include "GameCore/AI/AdjustPlayerDistrictPilliageModEffect.hpp"
#include "GameCore/AI/AdjustPillageImprovementModEffect.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "GameCore/AI/GrantAbilityEffect.hpp"
#include "GameCore/AI/UnitTagRequirement.hpp"
#include "GameCore/AI/UnitTypeRequirement.hpp"
#include "GameCore/AI/AllUnitsAnalyzer.hpp"
#include "GameCore/AI/CityTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/AdjustUnitSightEffect.hpp"
#include "GameCore/AI/CombatTypeMatchesRequirement.hpp"
#include "GameCore/AI/DistrictMatchesRequirement.hpp"
#include "GameCore/AI/OpponentIsDistrictRequirement.hpp"
#include "GameCore/AI/OpponentIsFortifiedRequirement.hpp"
#include "GameCore/AI/OpponentPromotionClassRequirement.hpp"
#include "GameCore/AI/OpponentUnitDomainRequirement.hpp"
#include "GameCore/AI/PlayerAttackingRequirement.hpp"
#include "GameCore/AI/PlayerUnitStrengthEffect.hpp"
#include "GameCore/AI/PlayerUnitsAnalyzer.hpp"
#include "GameCore/AI/PlotAdjacentToOwnerRequirement.hpp"
#include "GameCore/AI/PlotHasDistrict.hpp"
#include "GameCore/AI/PlotTerrainMatchRequirement.hpp"
#include "GameCore/AI/PlotFeatureRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToCoastRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToLakeRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToRiverRequirement.hpp"
#include "GameCore/AI/PlotIsCoastRequirement.hpp"
#include "GameCore/AI/PlotIsHillsRequirement.hpp"
#include "GameCore/AI/AdjustCityFreePowerEffect.hpp"
#include "GameCore/AI/MountainTunnelEffect.hpp"
#include "GameCore/AI/PlotHasImprovement.hpp"
#include "GameCore/AI/PlotResourceVisibleRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"
#include "GameCore/AI/PlotImprovementTypeRequirement.hpp"
#include "GameCore/AI/AlwaysMetRequirement.hpp"
#include "GameCore/AI/CityHasPantheonRequirement.hpp"
#include "GameCore/AI/CityHasReligionRequirement.hpp"
#include "GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"
#include "GameCore/AI/DeclaredFriendRequirement.hpp"
#include "GameCore/AI/HadFriendlyMeetingRequirement.hpp"
#include "GameCore/AI/HasDelegationRequirement.hpp"
#include "GameCore/AI/HasDenouncedRequirement.hpp"
#include "GameCore/AI/NeverMetRequirement.hpp"
#include "GameCore/AI/OpponentIsBarbarianRequirement.hpp"
#include "GameCore/AI/PlayerHasPantheonRequirement.hpp"
#include "GameCore/AI/PlayerInGoldenAgeRequirement.hpp"
#include "GameCore/AI/PlayerIsMinorCivRequirement.hpp"
#include "GameCore/AI/PlayerIsReligionFounderRequirement.hpp"
#include "GameCore/AI/PlotDistrictTypeRequirement.hpp"
#include "GameCore/AI/PlotResourceTypeRequirement.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/UnitPromotionClassMatchesRequirement.hpp"
#include "GameCore/AI/AdjustBuildingYieldEffect.hpp"
#include "GameCore/AI/AdjustCityYieldEffect.hpp"
#include "GameCore/AI/AdjustCityYieldModifierEffect.hpp"
#include "GameCore/AI/AdjustCityDistrictYieldEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationYieldEffect.hpp"
#include "GameCore/AI/AdjustDistrictAmenityEffect.hpp"
#include "GameCore/AI/AdjustDistrictHousingEffect.hpp"
#include "GameCore/AI/AdjustDistrictProductionEffect.hpp"
#include "GameCore/AI/AdjustDistrictGreatPersonEffect.hpp"
#include "GameCore/AI/AdjustDistrictBaseYieldEffect.hpp"
#include "GameCore/AI/AdjustDistrictYieldChangeEffect.hpp"
#include "GameCore/AI/AdjustDistrictYieldModifierEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteCapacityEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteYieldEffect.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteDomesticEffect.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteForeignEffect.hpp"
#include "GameCore/AI/AdjustCityTourismEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorEffect.hpp"
#include "GameCore/AI/AdjustAllianceEnvoysEffect.hpp"
#include "GameCore/AI/AdjustAlliancePlayerStrengthEffect.hpp"
#include "GameCore/AI/AdjustAllianceResearchAgreementEffect.hpp"
#include "GameCore/AI/AdjustAllianceScienceEffect.hpp"
#include "GameCore/AI/AdjustAllianceTourismEffect.hpp"
#include "GameCore/AI/AdjustAllianceYieldFromReligionEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticBuildingFavorPerTurnEffect.hpp"
#include "GameCore/AI/AdjustGrievanceGenerationEffect.hpp"
#include "GameCore/AI/AdjustOpenBordersInfluenceEffect.hpp"
#include "GameCore/AI/DisableGrievanceDecayEffect.hpp"
#include "GameCore/AI/PlayerSuzerainFavorMultiplierEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticPointsEffect.hpp"
#include "GameCore/AI/AdjustGovernorPointsEffect.hpp"
#include "GameCore/AI/PlayerTourismEffect.hpp"
#include "GameCore/AI/GrantCombatAdjacencyEffect.hpp"
#include "GameCore/AI/GrantSpyEffect.hpp"
#include "GameCore/AI/AdjustInfluencePointsPerTurnEffect.hpp"
#include "GameCore/AI/AdjustDuplicateFirstInfluenceTokenEffect.hpp"
#include "GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerToken.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryModEffect.hpp"
#include "GameCore/AI/CityDistrictsAnalyzer.hpp"
#include "GameCore/AI/AdjustImprovementAmenityEffect.hpp"
#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"
#include "GameCore/AI/AllCitiesAnalyzer.hpp"
#include "GameCore/AI/AllianceCitiesAnalyzer.hpp"
#include "GameCore/AI/AllianceCombatsAnalyzer.hpp"
#include "GameCore/AI/AlliancePlayersAnalyzer.hpp"
#include "GameCore/AI/AllianceTradeRoutesAnalyzer.hpp"
#include "GameCore/AI/AllianceTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/AllianceUnitsAnalyzer.hpp"
#include "GameCore/AI/MajorPlayersAnalyzer.hpp"
#include "GameCore/AI/AllPlayersAnalyzer.hpp"
#include "GameCore/AI/AttachModifierEffect.hpp"
#include "GameCore/AI/CityHasPopulationRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/OwnerAnalyzer.hpp"
#include "GameCore/AI/PlayerAtPeaceRequirement.hpp"
#include "GameCore/AI/PlayerCapitalCityAnalyzer.hpp"
#include "GameCore/AI/PlayerCitiesAnalyzer.hpp"
#include "GameCore/AI/PlayerGaveInfluenceRequirement.hpp"
#include "GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e4650
GameEffectAnalyzer::GameEffectAnalyzer() {
    /* XP2 assembly
    0x20e4650: push   rbp
    0x20e4651: push   r15
    0x20e4653: push   r14
    0x20e4655: push   r13
    0x20e4657: push   r12
    0x20e4659: push   rbx
    0x20e465a: push   rax
    0x20e465b: mov    rbp,rdi
    0x20e465e: call   1e0fdb0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::unordered_map()@plt>
    0x20e4663: lea    r14,[rbp+0x48]
    0x20e4667: mov    rdi,r14
    0x20e466a: call   1e2b6e0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::unordered_map()@plt>
    0x20e466f: lea    r15,[rbp+0x90]
    0x20e4676: mov    rdi,r15
    0x20e4679: call   1e45b80 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::unordered_map()@plt>
    0x20e467e: lea    r12,[rbp+0xd8]
    0x20e4685: mov    rdi,r12
    0x20e4688: call   1f111e0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> > >::unordered_map()@plt>
    0x20e468d: lea    rdi,[rip+0xd2d4b7]        # 2e11b4b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9b>
    0x20e4694: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4699: mov    DWORD PTR [rsp+0x4],eax
    0x20e469d: lea    rsi,[rsp+0x4]
    0x20e46a2: mov    rdi,rbp
    0x20e46a5: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e46aa: mov    rcx,QWORD PTR [rip+0x1a2bb8f]        # 3b10240 <GameCore::AI::AI_CityDistrictProduction-0xef700>
    0x20e46b1: mov    QWORD PTR [rax],rcx
    0x20e46b4: lea    rdi,[rip+0xd2d4b7]        # 2e11b72 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc2>
    0x20e46bb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e46c0: mov    DWORD PTR [rsp+0x4],eax
    0x20e46c4: lea    rsi,[rsp+0x4]
    0x20e46c9: mov    rdi,rbp
    0x20e46cc: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e46d1: mov    rbx,QWORD PTR [rip+0x1a22318]        # 3b069f0 <GameCore::AI::AI_AttachModifier-0xf8f58>
    0x20e46d8: mov    QWORD PTR [rax],rbx
    0x20e46db: lea    rdi,[rip+0xd2d4a7]        # 2e11b89 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd9>
    0x20e46e2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e46e7: mov    DWORD PTR [rsp+0x4],eax
    0x20e46eb: lea    rsi,[rsp+0x4]
    0x20e46f0: mov    rdi,rbp
    0x20e46f3: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e46f8: mov    QWORD PTR [rax],rbx
    0x20e46fb: lea    rdi,[rip+0xd2d4ac]        # 2e11bae <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfe>
    0x20e4702: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4707: mov    DWORD PTR [rsp+0x4],eax
    0x20e470b: lea    rsi,[rsp+0x4]
    0x20e4710: mov    rdi,rbp
    0x20e4713: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4718: mov    rcx,QWORD PTR [rip+0x1a320f9]        # 3b16818 <GameCore::AI::AI_AddReligiousBuilding-0xe8b98>
    0x20e471f: mov    QWORD PTR [rax],rcx
    0x20e4722: lea    rdi,[rip+0xd2d4a3]        # 2e11bcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c>
    0x20e4729: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e472e: mov    DWORD PTR [rsp+0x4],eax
    0x20e4732: lea    rsi,[rsp+0x4]
    0x20e4737: mov    rdi,rbp
    0x20e473a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e473f: mov    rcx,QWORD PTR [rip+0x1a3c2ca]        # 3b20a10 <GameCore::AI::AI_AddReligiousBuildingMult-0xde9a8>
    0x20e4746: mov    QWORD PTR [rax],rcx
    0x20e4749: lea    rdi,[rip+0xd2d4a5]        # 2e11bf5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145>
    0x20e4750: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4755: mov    DWORD PTR [rsp+0x4],eax
    0x20e4759: lea    rsi,[rsp+0x4]
    0x20e475e: mov    rdi,rbp
    0x20e4761: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4766: mov    rcx,QWORD PTR [rip+0x1a218c3]        # 3b06030 <GameCore::AI::AI_AddReligiousUnit-0xf9390>
    0x20e476d: mov    QWORD PTR [rax],rcx
    0x20e4770: lea    rdi,[rip+0xd2d498]        # 2e11c0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15f>
    0x20e4777: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e477c: mov    DWORD PTR [rsp+0x4],eax
    0x20e4780: lea    rsi,[rsp+0x4]
    0x20e4785: mov    rdi,rbp
    0x20e4788: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e478d: mov    rcx,QWORD PTR [rip+0x1a2576c]        # 3b09f00 <GameCore::AI::AI_BuildingHousing-0xf54d0>
    0x20e4794: mov    QWORD PTR [rax],rcx
    0x20e4797: lea    rdi,[rip+0xd2d490]        # 2e11c2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17e>
    0x20e479e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e47a3: mov    DWORD PTR [rsp+0x4],eax
    0x20e47a7: lea    rsi,[rsp+0x4]
    0x20e47ac: mov    rdi,rbp
    0x20e47af: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e47b4: mov    rcx,QWORD PTR [rip+0x1a30d0d]        # 3b154c8 <GameCore::AI::AI_BuildingProduction-0xe9f10>
    0x20e47bb: mov    QWORD PTR [rax],rcx
    0x20e47be: lea    rdi,[rip+0xd2d48b]        # 2e11c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a0>
    0x20e47c5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e47ca: mov    DWORD PTR [rsp+0x4],eax
    0x20e47ce: lea    rsi,[rsp+0x4]
    0x20e47d3: mov    rdi,rbp
    0x20e47d6: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e47db: mov    rcx,QWORD PTR [rip+0x1a2406e]        # 3b08850 <GameCore::AI::AI_BuildingYieldChange-0xf6b98>
    0x20e47e2: mov    QWORD PTR [rax],rcx
    0x20e47e5: lea    rdi,[rip+0xd2d488]        # 2e11c74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c4>
    0x20e47ec: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e47f1: mov    DWORD PTR [rsp+0x4],eax
    0x20e47f5: lea    rsi,[rsp+0x4]
    0x20e47fa: mov    rdi,rbp
    0x20e47fd: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4802: mov    rcx,QWORD PTR [rip+0x1a21c67]        # 3b06470 <GameCore::AI::AI_BuildingYieldModifier-0xf8f80>
    0x20e4809: mov    QWORD PTR [rax],rcx
    0x20e480c: lea    rdi,[rip+0xd2d487]        # 2e11c9a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea>
    0x20e4813: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4818: mov    DWORD PTR [rsp+0x4],eax
    0x20e481c: lea    rsi,[rsp+0x4]
    0x20e4821: mov    rdi,rbp
    0x20e4824: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4829: mov    rcx,QWORD PTR [rip+0x1a25e08]        # 3b0a638 <GameCore::AI::AI_BuildingYieldForDistrictModifier-0xf4dc0>
    0x20e4830: mov    QWORD PTR [rax],rcx
    0x20e4833: lea    rdi,[rip+0xd2d494]        # 2e11cce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e>
    0x20e483a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e483f: mov    DWORD PTR [rsp+0x4],eax
    0x20e4843: lea    rsi,[rsp+0x4]
    0x20e4848: mov    rdi,rbp
    0x20e484b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4850: mov    rcx,QWORD PTR [rip+0x1a2f669]        # 3b13ec0 <GameCore::AI::AI_CityAirDefense-0xeb540>
    0x20e4857: mov    QWORD PTR [rax],rcx
    0x20e485a: lea    rdi,[rip+0xd2d492]        # 2e11cf3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x243>
    0x20e4861: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4866: mov    DWORD PTR [rsp+0x4],eax
    0x20e486a: lea    rsi,[rsp+0x4]
    0x20e486f: mov    rdi,rbp
    0x20e4872: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4877: mov    rcx,QWORD PTR [rip+0x1a27c7a]        # 3b0c4f8 <GameCore::AI::AI_CityUnitProduction-0xf3038>
    0x20e487e: mov    QWORD PTR [rax],rcx
    0x20e4881: lea    rdi,[rip+0xd2d49c]        # 2e11d24 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x274>
    0x20e4888: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e488d: mov    DWORD PTR [rsp+0x4],eax
    0x20e4891: lea    rsi,[rsp+0x4]
    0x20e4896: mov    rdi,rbp
    0x20e4899: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e489e: mov    rcx,QWORD PTR [rip+0x1a3d46b]        # 3b21d10 <GameCore::AI::AI_CityUnitDomainProduction-0xdd828>
    0x20e48a5: mov    QWORD PTR [rax],rcx
    0x20e48a8: lea    rdi,[rip+0xd2d49a]        # 2e11d49 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x299>
    0x20e48af: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e48b4: mov    DWORD PTR [rsp+0x4],eax
    0x20e48b8: lea    rsi,[rsp+0x4]
    0x20e48bd: mov    rdi,rbp
    0x20e48c0: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e48c5: mov    rcx,QWORD PTR [rip+0x1a3200c]        # 3b168d8 <GameCore::AI::AI_CityAmeneties-0xe8b30>
    0x20e48cc: mov    QWORD PTR [rax],rcx
    0x20e48cf: lea    rdi,[rip+0xd2d49e]        # 2e11d74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c4>
    0x20e48d6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e48db: mov    DWORD PTR [rsp+0x4],eax
    0x20e48df: lea    rsi,[rsp+0x4]
    0x20e48e4: mov    rdi,rbp
    0x20e48e7: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e48ec: mov    rcx,QWORD PTR [rip+0x1a364a5]        # 3b1ad98 <GameCore::AI::AI_CityAmenetiesGov-0xe4678>
    0x20e48f3: mov    QWORD PTR [rax],rcx
    0x20e48f6: lea    rdi,[rip+0xd2d4a3]        # 2e11da0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2f0>
    0x20e48fd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4902: mov    DWORD PTR [rsp+0x4],eax
    0x20e4906: lea    rsi,[rsp+0x4]
    0x20e490b: mov    rdi,rbp
    0x20e490e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4913: mov    rcx,QWORD PTR [rip+0x1a23d7e]        # 3b08698 <GameCore::AI::AI_CityAttacks-0xf6d80>
    0x20e491a: mov    QWORD PTR [rax],rcx
    0x20e491d: lea    rdi,[rip+0xd2d4a0]        # 2e11dc4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x314>
    0x20e4924: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4929: mov    DWORD PTR [rsp+0x4],eax
    0x20e492d: lea    rsi,[rsp+0x4]
    0x20e4932: mov    rdi,rbp
    0x20e4935: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e493a: mov    rcx,QWORD PTR [rip+0x1a3bc77]        # 3b205b8 <GameCore::AI::AI_CityCombatBonus-0xdee68>
    0x20e4941: mov    QWORD PTR [rax],rcx
    0x20e4944: lea    rdi,[rip+0xd2d499]        # 2e11de4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x334>
    0x20e494b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4950: mov    DWORD PTR [rsp+0x4],eax
    0x20e4954: lea    rsi,[rsp+0x4]
    0x20e4959: mov    rdi,rbp
    0x20e495c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4961: mov    rcx,QWORD PTR [rip+0x1a327a0]        # 3b17108 <GameCore::AI::AI_CityCorpsArmyProduction-0xe8320>
    0x20e4968: mov    QWORD PTR [rax],rcx
    0x20e496b: lea    rdi,[rip+0xd2d49b]        # 2e11e0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x35d>
    0x20e4972: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4977: mov    DWORD PTR [rsp+0x4],eax
    0x20e497b: lea    rsi,[rsp+0x4]
    0x20e4980: mov    rdi,rbp
    0x20e4983: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4988: mov    rcx,QWORD PTR [rip+0x1a2af91]        # 3b0f920 <GameCore::AI::AI_BorderGrowth-0xefb10>
    0x20e498f: mov    QWORD PTR [rax],rcx
    0x20e4992: lea    rdi,[rip+0xd2d4a0]        # 2e11e39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x389>
    0x20e4999: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e499e: mov    DWORD PTR [rsp+0x4],eax
    0x20e49a2: lea    rsi,[rsp+0x4]
    0x20e49a7: mov    rdi,rbp
    0x20e49aa: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e49af: mov    rcx,QWORD PTR [rip+0x1a3c8aa]        # 3b21260 <GameCore::AI::AI_AdjustCityEntertainment-0xde1d8>
    0x20e49b6: mov    QWORD PTR [rax],rcx
    0x20e49b9: lea    rdi,[rip+0xd2d49a]        # 2e11e5a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3aa>
    0x20e49c0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e49c5: mov    DWORD PTR [rsp+0x4],eax
    0x20e49c9: lea    rsi,[rsp+0x4]
    0x20e49ce: mov    rdi,rbp
    0x20e49d1: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e49d6: mov    rcx,QWORD PTR [rip+0x1a2288b]        # 3b07268 <GameCore::AI::AI_AdjustCityExtraAccumulation-0xf81d8>
    0x20e49dd: mov    QWORD PTR [rax],rcx
    0x20e49e0: lea    rdi,[rip+0xd2d499]        # 2e11e80 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3d0>
    0x20e49e7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e49ec: mov    DWORD PTR [rsp+0x4],eax
    0x20e49f0: lea    rsi,[rsp+0x4]
    0x20e49f5: mov    rdi,rbp
    0x20e49f8: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e49fd: mov    rcx,QWORD PTR [rip+0x1a2af64]        # 3b0f968 <GameCore::AI::AI_AdjustCityExtraAmenityForLuxuryDiversity-0xefae0>
    0x20e4a04: mov    QWORD PTR [rax],rcx
    0x20e4a07: lea    rdi,[rip+0xd2d4a8]        # 2e11eb6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x406>
    0x20e4a0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4a13: mov    DWORD PTR [rsp+0x4],eax
    0x20e4a17: lea    rsi,[rsp+0x4]
    0x20e4a1c: mov    rdi,rbp
    0x20e4a1f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4a24: mov    rcx,QWORD PTR [rip+0x1a3775d]        # 3b1c188 <GameCore::AI::AI_CityFreePower-0xe32c8>
    0x20e4a2b: mov    QWORD PTR [rax],rcx
    0x20e4a2e: lea    rdi,[rip+0xd2d49f]        # 2e11ed4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x424>
    0x20e4a35: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4a3a: mov    DWORD PTR [rsp+0x4],eax
    0x20e4a3e: lea    rsi,[rsp+0x4]
    0x20e4a43: mov    rdi,rbp
    0x20e4a46: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4a4b: mov    rcx,QWORD PTR [rip+0x1a2e696]        # 3b130e8 <GameCore::AI::AI_CityGreatPersonPoints-0xec370>
    0x20e4a52: mov    QWORD PTR [rax],rcx
    0x20e4a55: lea    rdi,[rip+0xd2d4a8]        # 2e11f04 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x454>
    0x20e4a5c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4a61: mov    DWORD PTR [rsp+0x4],eax
    0x20e4a65: lea    rsi,[rsp+0x4]
    0x20e4a6a: mov    rdi,rbp
    0x20e4a6d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4a72: mov    rcx,QWORD PTR [rip+0x1a2aa3f]        # 3b0f4b8 <GameCore::AI::AI_CityPopulationGold-0xeffb8>
    0x20e4a79: mov    QWORD PTR [rax],rcx
    0x20e4a7c: lea    rdi,[rip+0xd2d4a7]        # 2e11f2a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x47a>
    0x20e4a83: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4a88: mov    DWORD PTR [rsp+0x4],eax
    0x20e4a8c: lea    rsi,[rsp+0x4]
    0x20e4a91: mov    rdi,rbp
    0x20e4a94: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4a99: mov    rcx,QWORD PTR [rip+0x1a38c98]        # 3b1d738 <GameCore::AI::AI_CityGrowth-0xe1d60>
    0x20e4aa0: mov    QWORD PTR [rax],rcx
    0x20e4aa3: lea    rdi,[rip+0xd2d49a]        # 2e11f44 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x494>
    0x20e4aaa: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4aaf: mov    DWORD PTR [rsp+0x4],eax
    0x20e4ab3: lea    rsi,[rsp+0x4]
    0x20e4ab8: mov    rdi,rbp
    0x20e4abb: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4ac0: mov    rcx,QWORD PTR [rip+0x1a36a51]        # 3b1b518 <GameCore::AI::AI_IgnoreStrategics-0xe3f88>
    0x20e4ac7: mov    QWORD PTR [rax],rcx
    0x20e4aca: lea    rdi,[rip+0xd2d4ad]        # 2e11f7e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ce>
    0x20e4ad1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4ad6: mov    DWORD PTR [rsp+0x4],eax
    0x20e4ada: lea    rsi,[rsp+0x4]
    0x20e4adf: mov    rdi,rbp
    0x20e4ae2: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4ae7: mov    rcx,QWORD PTR [rip+0x1a38cf2]        # 3b1d7e0 <GameCore::AI::AI_InnerDefenses-0xe1cc8>
    0x20e4aee: mov    QWORD PTR [rax],rcx
    0x20e4af1: lea    rdi,[rip+0xd2d4a7]        # 2e11f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ef>
    0x20e4af8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4afd: mov    DWORD PTR [rsp+0x4],eax
    0x20e4b01: lea    rsi,[rsp+0x4]
    0x20e4b06: mov    rdi,rbp
    0x20e4b09: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4b0e: mov    rcx,QWORD PTR [rip+0x1a24563]        # 3b09078 <GameCore::AI::AI_OuterDefenses-0xf6438>
    0x20e4b15: mov    QWORD PTR [rax],rcx
    0x20e4b18: lea    rdi,[rip+0xd2d4a1]        # 2e11fc0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x510>
    0x20e4b1f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4b24: mov    DWORD PTR [rsp+0x4],eax
    0x20e4b28: lea    rsi,[rsp+0x4]
    0x20e4b2d: mov    rdi,rbp
    0x20e4b30: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4b35: mov    rcx,QWORD PTR [rip+0x1a229bc]        # 3b074f8 <GameCore::AI::AI_CityPopulation-0xf7fc0>
    0x20e4b3c: mov    QWORD PTR [rax],rcx
    0x20e4b3f: lea    rdi,[rip+0xd2d498]        # 2e11fde <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52e>
    0x20e4b46: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4b4b: mov    DWORD PTR [rsp+0x4],eax
    0x20e4b4f: lea    rsi,[rsp+0x4]
    0x20e4b54: mov    rdi,rbp
    0x20e4b57: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4b5c: mov    rcx,QWORD PTR [rip+0x1a24005]        # 3b08b68 <GameCore::AI::AI_CityProductionBuilding-0xf6958>
    0x20e4b63: mov    QWORD PTR [rax],rcx
    0x20e4b66: lea    rdi,[rip+0xd2d498]        # 2e12005 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x555>
    0x20e4b6d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4b72: mov    DWORD PTR [rsp+0x4],eax
    0x20e4b76: lea    rsi,[rsp+0x4]
    0x20e4b7b: mov    rdi,rbp
    0x20e4b7e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4b83: mov    rcx,QWORD PTR [rip+0x1a3465e]        # 3b191e8 <GameCore::AI::AI_CityProductionDistrict-0xe62e0>
    0x20e4b8a: mov    QWORD PTR [rax],rcx
    0x20e4b8d: lea    rdi,[rip+0xd2d498]        # 2e1202c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x57c>
    0x20e4b94: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4b99: mov    DWORD PTR [rsp+0x4],eax
    0x20e4b9d: lea    rsi,[rsp+0x4]
    0x20e4ba2: mov    rdi,rbp
    0x20e4ba5: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4baa: mov    rcx,QWORD PTR [rip+0x1a33727]        # 3b182d8 <GameCore::AI::AI_CityProductionUnit-0xe71f8>
    0x20e4bb1: mov    QWORD PTR [rax],rcx
    0x20e4bb4: lea    rdi,[rip+0xd2d494]        # 2e1204f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x59f>
    0x20e4bbb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4bc0: mov    DWORD PTR [rsp+0x4],eax
    0x20e4bc4: lea    rsi,[rsp+0x4]
    0x20e4bc9: mov    rdi,rbp
    0x20e4bcc: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4bd1: mov    rcx,QWORD PTR [rip+0x1a3a508]        # 3b1f0e0 <GameCore::AI::AI_CityProperty-0xe03f8>
    0x20e4bd8: mov    QWORD PTR [rax],rcx
    0x20e4bdb: lea    rdi,[rip+0xd2d489]        # 2e1206b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5bb>
    0x20e4be2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4be7: mov    DWORD PTR [rsp+0x4],eax
    0x20e4beb: lea    rsi,[rsp+0x4]
    0x20e4bf0: mov    rdi,rbp
    0x20e4bf3: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4bf8: mov    rcx,QWORD PTR [rip+0x1a3b8b1]        # 3b204b0 <GameCore::AI::AI_CityRangeStrike-0xdf030>
    0x20e4bff: mov    QWORD PTR [rax],rcx
    0x20e4c02: lea    rdi,[rip+0xd2d483]        # 2e1208c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5dc>
    0x20e4c09: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4c0e: mov    DWORD PTR [rsp+0x4],eax
    0x20e4c12: lea    rsi,[rsp+0x4]
    0x20e4c17: mov    rdi,rbp
    0x20e4c1a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4c1f: mov    rcx,QWORD PTR [rip+0x1a3622a]        # 3b1ae50 <GameCore::AI::AI_CityReligiousPressure-0xe4698>
    0x20e4c26: mov    QWORD PTR [rax],rcx
    0x20e4c29: lea    rdi,[rip+0xd2d481]        # 2e120b1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x601>
    0x20e4c30: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4c35: mov    DWORD PTR [rsp+0x4],eax
    0x20e4c39: lea    rsi,[rsp+0x4]
    0x20e4c3e: mov    rdi,rbp
    0x20e4c41: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4c46: mov    rcx,QWORD PTR [rip+0x1a33d53]        # 3b189a0 <GameCore::AI::AI_CitySiegeProtection-0xe6b50>
    0x20e4c4d: mov    QWORD PTR [rax],rcx
    0x20e4c50: lea    rdi,[rip+0xd2d47e]        # 2e120d5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x625>
    0x20e4c57: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4c5c: mov    DWORD PTR [rsp+0x4],eax
    0x20e4c60: lea    rsi,[rsp+0x4]
    0x20e4c65: mov    rdi,rbp
    0x20e4c68: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4c6d: mov    rcx,QWORD PTR [rip+0x1a3268c]        # 3b17300 <GameCore::AI::AI_CitySpyDefense-0xe81f8>
    0x20e4c74: mov    QWORD PTR [rax],rcx
    0x20e4c77: lea    rdi,[rip+0xd2d474]        # 2e120f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x642>
    0x20e4c7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4c83: mov    DWORD PTR [rsp+0x4],eax
    0x20e4c87: lea    rsi,[rsp+0x4]
    0x20e4c8c: mov    rdi,rbp
    0x20e4c8f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4c94: mov    rcx,QWORD PTR [rip+0x1a375a5]        # 3b1c240 <GameCore::AI::AI_CityTourism-0xe32c0>
    0x20e4c9b: mov    QWORD PTR [rax],rcx
    0x20e4c9e: lea    rdi,[rip+0xd2d468]        # 2e1210d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x65d>
    0x20e4ca5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4caa: mov    DWORD PTR [rsp+0x4],eax
    0x20e4cae: lea    rsi,[rsp+0x4]
    0x20e4cb3: mov    rdi,rbp
    0x20e4cb6: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4cbb: mov    rcx,QWORD PTR [rip+0x1a2f5c6]        # 3b14288 <GameCore::AI::AI_CityTourismImprovement-0xeb280>
    0x20e4cc2: mov    QWORD PTR [rax],rcx
    0x20e4cc5: lea    rdi,[rip+0xd2d468]        # 2e12134 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x684>
    0x20e4ccc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4cd1: mov    DWORD PTR [rsp+0x4],eax
    0x20e4cd5: lea    rsi,[rsp+0x4]
    0x20e4cda: mov    rdi,rbp
    0x20e4cdd: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4ce2: mov    rcx,QWORD PTR [rip+0x1a32cff]        # 3b179e8 <GameCore::AI::AI_CityTourismInEra-0xe7b28>
    0x20e4ce9: mov    QWORD PTR [rax],rcx
    0x20e4cec: lea    rdi,[rip+0xd2d466]        # 2e12159 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a9>
    0x20e4cf3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4cf8: mov    DWORD PTR [rsp+0x4],eax
    0x20e4cfc: lea    rsi,[rsp+0x4]
    0x20e4d01: mov    rdi,rbp
    0x20e4d04: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4d09: mov    rcx,QWORD PTR [rip+0x1a35438]        # 3b1a148 <GameCore::AI::AI_CityTourismPerFeature-0xe53d0>
    0x20e4d10: mov    QWORD PTR [rax],rcx
    0x20e4d13: lea    rdi,[rip+0xd2d466]        # 2e12180 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6d0>
    0x20e4d1a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4d1f: mov    DWORD PTR [rsp+0x4],eax
    0x20e4d23: lea    rsi,[rsp+0x4]
    0x20e4d28: mov    rdi,rbp
    0x20e4d2b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4d30: mov    rcx,QWORD PTR [rip+0x1a33b09]        # 3b18840 <GameCore::AI::AI_CityTradeYieldPerDestLuxuryInternational-0xe6ce0>
    0x20e4d37: mov    QWORD PTR [rax],rcx
    0x20e4d3a: lea    rdi,[rip+0xd2d496]        # 2e121d7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x727>
    0x20e4d41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4d46: mov    DWORD PTR [rsp+0x4],eax
    0x20e4d4a: lea    rsi,[rsp+0x4]
    0x20e4d4f: mov    rdi,rbp
    0x20e4d52: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4d57: mov    rcx,QWORD PTR [rip+0x1a2cf72]        # 3b11cd0 <GameCore::AI::AI_CityTradeYieldPerDestStrategicInternational-0xed858>
    0x20e4d5e: mov    QWORD PTR [rax],rcx
    0x20e4d61: lea    rdi,[rip+0xd2d4c9]        # 2e12231 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x781>
    0x20e4d68: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4d6d: mov    DWORD PTR [rsp+0x4],eax
    0x20e4d71: lea    rsi,[rsp+0x4]
    0x20e4d76: mov    rdi,rbp
    0x20e4d79: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4d7e: mov    rcx,QWORD PTR [rip+0x1a23973]        # 3b086f8 <GameCore::AI::AI_CityYieldChange-0xf6e48>
    0x20e4d85: mov    QWORD PTR [rax],rcx
    0x20e4d88: lea    rdi,[rip+0xd2d4c2]        # 2e12251 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7a1>
    0x20e4d8f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4d94: mov    DWORD PTR [rsp+0x4],eax
    0x20e4d98: lea    rsi,[rsp+0x4]
    0x20e4d9d: mov    rdi,rbp
    0x20e4da0: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4da5: mov    rcx,QWORD PTR [rip+0x1a3075c]        # 3b15508 <GameCore::AI::AI_CityYieldModifier-0xea040>
    0x20e4dac: mov    QWORD PTR [rax],rcx
    0x20e4daf: lea    rdi,[rip+0xd2d4bd]        # 2e12273 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7c3>
    0x20e4db6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4dbb: mov    DWORD PTR [rsp+0x4],eax
    0x20e4dbf: lea    rsi,[rsp+0x4]
    0x20e4dc4: mov    rdi,rbp
    0x20e4dc7: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4dcc: mov    rcx,QWORD PTR [rip+0x1a2be5d]        # 3b10c30 <GameCore::AI::AI_CityDistrictYield-0xee830>
    0x20e4dd3: mov    QWORD PTR [rax],rcx
    0x20e4dd6: lea    rdi,[rip+0xd2d4bc]        # 2e12299 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7e9>
    0x20e4ddd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4de2: mov    DWORD PTR [rsp+0x4],eax
    0x20e4de6: lea    rsi,[rsp+0x4]
    0x20e4deb: mov    rdi,rbp
    0x20e4dee: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4df3: mov    rcx,QWORD PTR [rip+0x1a3211e]        # 3b16f18 <GameCore::AI::AI_CityPopulationYield-0xe8550>
    0x20e4dfa: mov    QWORD PTR [rax],rcx
    0x20e4dfd: lea    rdi,[rip+0xd2d4bd]        # 2e122c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x811>
    0x20e4e04: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4e09: mov    DWORD PTR [rsp+0x4],eax
    0x20e4e0d: lea    rsi,[rsp+0x4]
    0x20e4e12: mov    rdi,rbp
    0x20e4e15: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4e1a: mov    rcx,QWORD PTR [rip+0x1a32507]        # 3b17328 <GameCore::AI::AI_CityYieldPerTerrianClass-0xe8150>
    0x20e4e21: mov    QWORD PTR [rax],rcx
    0x20e4e24: lea    rdi,[rip+0xd2d4d4]        # 2e122ff <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x84f>
    0x20e4e2b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4e30: mov    DWORD PTR [rsp+0x4],eax
    0x20e4e34: lea    rsi,[rsp+0x4]
    0x20e4e39: mov    rdi,rbp
    0x20e4e3c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4e41: mov    rcx,QWORD PTR [rip+0x1a22280]        # 3b070c8 <GameCore::AI::AI_CivicBoost-0xf83b8>
    0x20e4e48: mov    QWORD PTR [rax],rcx
    0x20e4e4b: lea    rdi,[rip+0xd2d4c7]        # 2e12319 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x869>
    0x20e4e52: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4e57: mov    DWORD PTR [rsp+0x4],eax
    0x20e4e5b: lea    rsi,[rsp+0x4]
    0x20e4e60: mov    rdi,rbp
    0x20e4e63: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4e68: mov    rcx,QWORD PTR [rip+0x1a36261]        # 3b1b0d0 <GameCore::AI::AI_TechBoost-0xe43b8>
    0x20e4e6f: mov    QWORD PTR [rax],rcx
    0x20e4e72: lea    rdi,[rip+0xd2d4bf]        # 2e12338 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x888>
    0x20e4e79: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4e7e: mov    DWORD PTR [rsp+0x4],eax
    0x20e4e82: lea    rsi,[rsp+0x4]
    0x20e4e87: mov    rdi,rbp
    0x20e4e8a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4e8f: mov    rcx,QWORD PTR [rip+0x1a3924a]        # 3b1e0e0 <GameCore::AI::AI_Diplomacy-0xe1470>
    0x20e4e96: mov    QWORD PTR [rax],rcx
    0x20e4e99: lea    rdi,[rip+0xd2d4b7]        # 2e12357 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8a7>
    0x20e4ea0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4ea5: mov    DWORD PTR [rsp+0x4],eax
    0x20e4ea9: lea    rsi,[rsp+0x4]
    0x20e4eae: mov    rdi,rbp
    0x20e4eb1: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4eb6: mov    rcx,QWORD PTR [rip+0x1a27ec3]        # 3b0cd80 <GameCore::AI::AI_DistrictAmenity-0xf2818>
    0x20e4ebd: mov    QWORD PTR [rax],rcx
    0x20e4ec0: lea    rdi,[rip+0xd2d4af]        # 2e12376 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8c6>
    0x20e4ec7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4ecc: mov    DWORD PTR [rsp+0x4],eax
    0x20e4ed0: lea    rsi,[rsp+0x4]
    0x20e4ed5: mov    rdi,rbp
    0x20e4ed8: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4edd: mov    rcx,QWORD PTR [rip+0x1a272fc]        # 3b0c1e0 <GameCore::AI::AI_DistrictGreatPersonPoints-0xf33c8>
    0x20e4ee4: mov    QWORD PTR [rax],rcx
    0x20e4ee7: lea    rdi,[rip+0xd2d4b3]        # 2e123a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8f1>
    0x20e4eee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4ef3: mov    DWORD PTR [rsp+0x4],eax
    0x20e4ef7: lea    rsi,[rsp+0x4]
    0x20e4efc: mov    rdi,rbp
    0x20e4eff: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4f04: mov    rcx,QWORD PTR [rip+0x1a3a61d]        # 3b1f528 <GameCore::AI::AI_DistrictHousing-0xe0088>
    0x20e4f0b: mov    QWORD PTR [rax],rcx
    0x20e4f0e: lea    rdi,[rip+0xd2d4ab]        # 2e123c0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x910>
    0x20e4f15: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4f1a: mov    DWORD PTR [rsp+0x4],eax
    0x20e4f1e: lea    rsi,[rsp+0x4]
    0x20e4f23: mov    rdi,rbp
    0x20e4f26: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4f2b: mov    rcx,QWORD PTR [rip+0x1a35bb6]        # 3b1aae8 <GameCore::AI::AI_DistrictProduction-0xe4ad0>
    0x20e4f32: mov    QWORD PTR [rax],rcx
    0x20e4f35: lea    rdi,[rip+0xd2d4a6]        # 2e123e2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x932>
    0x20e4f3c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4f41: mov    DWORD PTR [rsp+0x4],eax
    0x20e4f45: lea    rsi,[rsp+0x4]
    0x20e4f4a: mov    rdi,rbp
    0x20e4f4d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4f52: mov    rcx,QWORD PTR [rip+0x1a26ea7]        # 3b0be00 <GameCore::AI::AI_DistrictProperty-0xf37c0>
    0x20e4f59: mov    QWORD PTR [rax],rcx
    0x20e4f5c: lea    rdi,[rip+0xd2d49f]        # 2e12402 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x952>
    0x20e4f63: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4f68: mov    DWORD PTR [rsp+0x4],eax
    0x20e4f6c: lea    rsi,[rsp+0x4]
    0x20e4f71: mov    rdi,rbp
    0x20e4f74: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4f79: mov    rcx,QWORD PTR [rip+0x1a39b60]        # 3b1eae0 <GameCore::AI::AI_DistrictYieldAppealChange-0xe0ae8>
    0x20e4f80: mov    QWORD PTR [rax],rcx
    0x20e4f83: lea    rdi,[rip+0xd2d4a5]        # 2e1242f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x97f>
    0x20e4f8a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4f8f: mov    DWORD PTR [rsp+0x4],eax
    0x20e4f93: lea    rsi,[rsp+0x4]
    0x20e4f98: mov    rdi,rbp
    0x20e4f9b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4fa0: mov    rcx,QWORD PTR [rip+0x1a290e1]        # 3b0e088 <GameCore::AI::AI_DistrictBaseYieldChange-0xf1548>
    0x20e4fa7: mov    QWORD PTR [rax],rcx
    0x20e4faa: lea    rdi,[rip+0xd2d4a7]        # 2e12458 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9a8>
    0x20e4fb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4fb6: mov    DWORD PTR [rsp+0x4],eax
    0x20e4fba: lea    rsi,[rsp+0x4]
    0x20e4fbf: mov    rdi,rbp
    0x20e4fc2: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4fc7: mov    rcx,QWORD PTR [rip+0x1a3099a]        # 3b15968 <GameCore::AI::AI_DistrictYieldChange-0xe9c70>
    0x20e4fce: mov    QWORD PTR [rax],rcx
    0x20e4fd1: lea    rdi,[rip+0xd2d4a4]        # 2e1247c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9cc>
    0x20e4fd8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4fdd: mov    DWORD PTR [rsp+0x4],eax
    0x20e4fe1: lea    rsi,[rsp+0x4]
    0x20e4fe6: mov    rdi,rbp
    0x20e4fe9: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e4fee: mov    rcx,QWORD PTR [rip+0x1a37043]        # 3b1c038 <GameCore::AI::AI_DistrictYieldModifier-0xe35a8>
    0x20e4ff5: mov    QWORD PTR [rax],rcx
    0x20e4ff8: lea    rdi,[rip+0xd2d4a3]        # 2e124a2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9f2>
    0x20e4fff: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5004: mov    DWORD PTR [rsp+0x4],eax
    0x20e5008: lea    rsi,[rsp+0x4]
    0x20e500d: mov    rdi,rbp
    0x20e5010: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5015: mov    rcx,QWORD PTR [rip+0x1a2c8c4]        # 3b118e0 <GameCore::AI::AI_DuplicateFirstInfluenceToken-0xedd08>
    0x20e501c: mov    QWORD PTR [rax],rcx
    0x20e501f: lea    rdi,[rip+0xd2d4aa]        # 2e124d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa20>
    0x20e5026: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e502b: mov    DWORD PTR [rsp+0x4],eax
    0x20e502f: lea    rsi,[rsp+0x4]
    0x20e5034: mov    rdi,rbp
    0x20e5037: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e503c: mov    rcx,QWORD PTR [rip+0x1a2fa75]        # 3b14ab8 <GameCore::AI::AI_DuplicateInfluenceTokenWhenRivalGovernment-0xeab38>
    0x20e5043: mov    QWORD PTR [rax],rcx
    0x20e5046: lea    rdi,[rip+0xd2d4c1]        # 2e1250e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa5e>
    0x20e504d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5052: mov    DWORD PTR [rsp+0x4],eax
    0x20e5056: lea    rsi,[rsp+0x4]
    0x20e505b: mov    rdi,rbp
    0x20e505e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5063: mov    rcx,QWORD PTR [rip+0x1a390c6]        # 3b1e130 <GameCore::AI::AI_GreatPersonPatronage-0xe14c8>
    0x20e506a: mov    QWORD PTR [rax],rcx
    0x20e506d: lea    rdi,[rip+0xd2d4d0]        # 2e12544 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa94>
    0x20e5074: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5079: mov    DWORD PTR [rsp+0x4],eax
    0x20e507d: lea    rsi,[rsp+0x4]
    0x20e5082: mov    rdi,rbp
    0x20e5085: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e508a: mov    rcx,QWORD PTR [rip+0x1a39ef7]        # 3b1ef88 <GameCore::AI::AI_PlayerBuffUnitProductionYield-0xe0678>
    0x20e5091: mov    QWORD PTR [rax],rcx
    0x20e5094: lea    rdi,[rip+0xd2d4d9]        # 2e12574 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xac4>
    0x20e509b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e50a0: mov    DWORD PTR [rsp+0x4],eax
    0x20e50a4: lea    rsi,[rsp+0x4]
    0x20e50a9: mov    rdi,rbp
    0x20e50ac: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e50b1: mov    rcx,QWORD PTR [rip+0x1a21d80]        # 3b06e38 <GameCore::AI::AI_EraScorePerCivicBoost-0xf87d0>
    0x20e50b8: mov    QWORD PTR [rax],rcx
    0x20e50bb: lea    rdi,[rip+0xd2d4e1]        # 2e125a3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xaf3>
    0x20e50c2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e50c7: mov    DWORD PTR [rsp+0x4],eax
    0x20e50cb: lea    rsi,[rsp+0x4]
    0x20e50d0: mov    rdi,rbp
    0x20e50d3: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e50d8: mov    rcx,QWORD PTR [rip+0x1a22ca9]        # 3b07d88 <GameCore::AI::AI_EraScorePerTechBoost-0xf7888>
    0x20e50df: mov    QWORD PTR [rax],rcx
    0x20e50e2: lea    rdi,[rip+0xd2d4e8]        # 2e125d1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb21>
    0x20e50e9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e50ee: mov    DWORD PTR [rsp+0x4],eax
    0x20e50f2: lea    rsi,[rsp+0x4]
    0x20e50f7: mov    rdi,rbp
    0x20e50fa: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e50ff: mov    rcx,QWORD PTR [rip+0x1a30362]        # 3b15468 <GameCore::AI::AI_PlayerResourceStockpileCap-0xea1b0>
    0x20e5106: mov    QWORD PTR [rax],rcx
    0x20e5109: lea    rdi,[rip+0xd2d4ed]        # 2e125fd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb4d>
    0x20e5110: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5115: mov    DWORD PTR [rsp+0x4],eax
    0x20e5119: lea    rsi,[rsp+0x4]
    0x20e511e: mov    rdi,rbp
    0x20e5121: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5126: mov    rcx,QWORD PTR [rip+0x1a24073]        # 3b091a0 <GameCore::AI::AI_PlayerValidBuilding-0xf6480>
    0x20e512d: mov    QWORD PTR [rax],rcx
    0x20e5130: lea    rdi,[rip+0xd2d4ea]        # 2e12621 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb71>
    0x20e5137: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e513c: mov    DWORD PTR [rsp+0x4],eax
    0x20e5140: lea    rsi,[rsp+0x4]
    0x20e5145: mov    rdi,rbp
    0x20e5148: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e514d: mov    rcx,QWORD PTR [rip+0x1a3540c]        # 3b1a560 <GameCore::AI::AI_ExtraUnits-0xe50c8>
    0x20e5154: mov    QWORD PTR [rax],rcx
    0x20e5157: lea    rdi,[rip+0xd2d4e1]        # 2e1263f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb8f>
    0x20e515e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5163: mov    DWORD PTR [rsp+0x4],eax
    0x20e5167: lea    rsi,[rsp+0x4]
    0x20e516c: mov    rdi,rbp
    0x20e516f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5174: mov    rcx,QWORD PTR [rip+0x1a2aaed]        # 3b0fc68 <GameCore::AI::AI_GreatPersonBonus-0xef9f8>
    0x20e517b: mov    QWORD PTR [rax],rcx
    0x20e517e: lea    rdi,[rip+0xd2d4d3]        # 2e12658 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xba8>
    0x20e5185: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e518a: mov    DWORD PTR [rsp+0x4],eax
    0x20e518e: lea    rsi,[rsp+0x4]
    0x20e5193: mov    rdi,rbp
    0x20e5196: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e519b: mov    rcx,QWORD PTR [rip+0x1a2f9f6]        # 3b14b98 <GameCore::AI::AI_FullAccessOneStrategic-0xeaa98>
    0x20e51a2: mov    QWORD PTR [rax],rcx
    0x20e51a5: lea    rdi,[rip+0xd2d4d4]        # 2e12680 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbd0>
    0x20e51ac: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e51b1: mov    DWORD PTR [rsp+0x4],eax
    0x20e51b5: lea    rsi,[rsp+0x4]
    0x20e51ba: mov    rdi,rbp
    0x20e51bd: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e51c2: mov    rcx,QWORD PTR [rip+0x1a3a5ef]        # 3b1f7b8 <GameCore::AI::AI_GameProperty-0xdfe88>
    0x20e51c9: mov    QWORD PTR [rax],rcx
    0x20e51cc: lea    rdi,[rip+0xd2d4c9]        # 2e1269c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbec>
    0x20e51d3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e51d8: mov    DWORD PTR [rsp+0x4],eax
    0x20e51dc: lea    rsi,[rsp+0x4]
    0x20e51e1: mov    rdi,rbp
    0x20e51e4: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e51e9: mov    rcx,QWORD PTR [rip+0x1a2e068]        # 3b13258 <GameCore::AI::AI_GreatPeoplePts-0xec410>
    0x20e51f0: mov    QWORD PTR [rax],rcx
    0x20e51f3: lea    rdi,[rip+0xd2d4c4]        # 2e126be <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc0e>
    0x20e51fa: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e51ff: mov    DWORD PTR [rsp+0x4],eax
    0x20e5203: lea    rsi,[rsp+0x4]
    0x20e5208: mov    rdi,rbp
    0x20e520b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5210: mov    rcx,QWORD PTR [rip+0x1a21379]        # 3b06590 <GameCore::AI::AI_GreatPeoplePtsPercent-0xf90e0>
    0x20e5217: mov    QWORD PTR [rax],rcx
    0x20e521a: lea    rdi,[rip+0xd2d4c7]        # 2e126e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc38>
    0x20e5221: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5226: mov    DWORD PTR [rsp+0x4],eax
    0x20e522a: lea    rsi,[rsp+0x4]
    0x20e522f: mov    rdi,rbp
    0x20e5232: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5237: mov    rcx,QWORD PTR [rip+0x1a31fda]        # 3b17218 <GameCore::AI::AI_GovernmentSlots-0xe8460>
    0x20e523e: mov    QWORD PTR [rax],rcx
    0x20e5241: lea    rdi,[rip+0xd2d4bf]        # 2e12707 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc57>
    0x20e5248: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e524d: mov    DWORD PTR [rsp+0x4],eax
    0x20e5251: lea    rsi,[rsp+0x4]
    0x20e5256: mov    rdi,rbp
    0x20e5259: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e525e: mov    rcx,QWORD PTR [rip+0x1a2e3bb]        # 3b13620 <GameCore::AI::AI_ImprovementAmenity-0xec060>
    0x20e5265: mov    QWORD PTR [rax],rcx
    0x20e5268: lea    rdi,[rip+0xd2d4ba]        # 2e12729 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc79>
    0x20e526f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5274: mov    DWORD PTR [rsp+0x4],eax
    0x20e5278: lea    rsi,[rsp+0x4]
    0x20e527d: mov    rdi,rbp
    0x20e5280: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5285: mov    rcx,QWORD PTR [rip+0x1a394b4]        # 3b1e740 <GameCore::AI::AI_ImprovementProperty-0xe0f70>
    0x20e528c: mov    QWORD PTR [rax],rcx
    0x20e528f: lea    rdi,[rip+0xd2d4b6]        # 2e1274c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc9c>
    0x20e5296: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e529b: mov    DWORD PTR [rsp+0x4],eax
    0x20e529f: lea    rsi,[rsp+0x4]
    0x20e52a4: mov    rdi,rbp
    0x20e52a7: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e52ac: mov    rcx,QWORD PTR [rip+0x1a2172d]        # 3b069e0 <GameCore::AI::AI_ImprovementHousing-0xf8cd8>
    0x20e52b3: mov    QWORD PTR [rax],rcx
    0x20e52b6: lea    rdi,[rip+0xd2d4b1]        # 2e1276e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xcbe>
    0x20e52bd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e52c2: mov    DWORD PTR [rsp+0x4],eax
    0x20e52c6: lea    rsi,[rsp+0x4]
    0x20e52cb: mov    rdi,rbp
    0x20e52ce: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e52d3: mov    rcx,QWORD PTR [rip+0x1a2d9b6]        # 3b12c90 <GameCore::AI::AI_InfluencePointsPerTurn-0xeca30>
    0x20e52da: mov    QWORD PTR [rax],rcx
    0x20e52dd: lea    rdi,[rip+0xd2d4b2]        # 2e12796 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xce6>
    0x20e52e4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e52e9: mov    DWORD PTR [rsp+0x4],eax
    0x20e52ed: lea    rsi,[rsp+0x4]
    0x20e52f2: mov    rdi,rbp
    0x20e52f5: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e52fa: mov    rcx,QWORD PTR [rip+0x1a29f4f]        # 3b0f250 <GameCore::AI::AI_NoGreatPeoplePts-0xf0478>
    0x20e5301: mov    QWORD PTR [rax],rcx
    0x20e5304: lea    rdi,[rip+0xd2d4b0]        # 2e127bb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd0b>
    0x20e530b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5310: mov    DWORD PTR [rsp+0x4],eax
    0x20e5314: lea    rsi,[rsp+0x4]
    0x20e5319: mov    rdi,rbp
    0x20e531c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5321: mov    rcx,QWORD PTR [rip+0x1a33d48]        # 3b19070 <GameCore::AI::AI_PlayerFullReligiousTourism-0xe66a0>
    0x20e5328: mov    QWORD PTR [rax],rcx
    0x20e532b: lea    rdi,[rip+0xd2d4bc]        # 2e127ee <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd3e>
    0x20e5332: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5337: mov    DWORD PTR [rsp+0x4],eax
    0x20e533b: lea    rsi,[rsp+0x4]
    0x20e5340: mov    rdi,rbp
    0x20e5343: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5348: mov    rcx,QWORD PTR [rip+0x1a2d581]        # 3b128d0 <GameCore::AI::AI_TradeRoutePlunderFavor-0xece50>
    0x20e534f: mov    QWORD PTR [rax],rcx
    0x20e5352: lea    rdi,[rip+0xd2d4c2]        # 2e1281b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd6b>
    0x20e5359: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e535e: mov    DWORD PTR [rsp+0x4],eax
    0x20e5362: lea    rsi,[rsp+0x4]
    0x20e5367: mov    rdi,rbp
    0x20e536a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e536f: mov    rcx,QWORD PTR [rip+0x1a2bd2a]        # 3b110a0 <GameCore::AI::AI_TradeRouteFavor-0xee678>
    0x20e5376: mov    QWORD PTR [rax],rcx
    0x20e5379: lea    rdi,[rip+0xd2d4c6]        # 2e12846 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd96>
    0x20e5380: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5385: mov    DWORD PTR [rsp+0x4],eax
    0x20e5389: lea    rsi,[rsp+0x4]
    0x20e538e: mov    rdi,rbp
    0x20e5391: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5396: mov    rcx,QWORD PTR [rip+0x1a218cb]        # 3b06c68 <GameCore::AI::AI_BanCityProduction-0xf88f0>
    0x20e539d: mov    QWORD PTR [rax],rcx
    0x20e53a0: lea    rdi,[rip+0xd2d4c8]        # 2e1286f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xdbf>
    0x20e53a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e53ac: mov    DWORD PTR [rsp+0x4],eax
    0x20e53b0: lea    rsi,[rsp+0x4]
    0x20e53b5: mov    rdi,rbp
    0x20e53b8: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e53bd: mov    rcx,QWORD PTR [rip+0x1a264b4]        # 3b0b878 <GameCore::AI::AI_BanResource-0xf3ce8>
    0x20e53c4: mov    QWORD PTR [rax],rcx
    0x20e53c7: lea    rdi,[rip+0xd2d4c3]        # 2e12891 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xde1>
    0x20e53ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e53d3: mov    DWORD PTR [rsp+0x4],eax
    0x20e53d7: lea    rsi,[rsp+0x4]
    0x20e53dc: mov    rdi,rbp
    0x20e53df: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e53e4: mov    rcx,QWORD PTR [rip+0x1a384dd]        # 3b1d8c8 <GameCore::AI::AI_PlayerBlockUnitEntry-0xe1ca0>
    0x20e53eb: mov    QWORD PTR [rax],rcx
    0x20e53ee: lea    rdi,[rip+0xd2d4c2]        # 2e128b7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe07>
    0x20e53f5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e53fa: mov    DWORD PTR [rsp+0x4],eax
    0x20e53fe: lea    rsi,[rsp+0x4]
    0x20e5403: mov    rdi,rbp
    0x20e5406: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e540b: mov    rcx,QWORD PTR [rip+0x1a37f76]        # 3b1d388 <GameCore::AI::AI_PlayerBuildingFavor-0xe21f0>
    0x20e5412: mov    QWORD PTR [rax],rcx
    0x20e5415: lea    rdi,[rip+0xd2d4bf]        # 2e128db <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe2b>
    0x20e541c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5421: mov    DWORD PTR [rsp+0x4],eax
    0x20e5425: lea    rsi,[rsp+0x4]
    0x20e542a: mov    rdi,rbp
    0x20e542d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5432: mov    rcx,QWORD PTR [rip+0x1a23d0f]        # 3b09148 <GameCore::AI::AI_DistrictCreationBonus-0xf6428>
    0x20e5439: mov    QWORD PTR [rax],rcx
    0x20e543c: lea    rdi,[rip+0xd2d4c3]        # 2e12906 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe56>
    0x20e5443: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5448: mov    DWORD PTR [rsp+0x4],eax
    0x20e544c: lea    rsi,[rsp+0x4]
    0x20e5451: mov    rdi,rbp
    0x20e5454: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5459: mov    rcx,QWORD PTR [rip+0x1a21608]        # 3b06a68 <GameCore::AI::AI_DiplomaticPoints-0xf8b28>
    0x20e5460: mov    QWORD PTR [rax],rcx
    0x20e5463: lea    rdi,[rip+0xd2d4cb]        # 2e12935 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe85>
    0x20e546a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e546f: mov    DWORD PTR [rsp+0x4],eax
    0x20e5473: lea    rsi,[rsp+0x4]
    0x20e5478: mov    rdi,rbp
    0x20e547b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5480: mov    rcx,QWORD PTR [rip+0x1a22989]        # 3b07e10 <GameCore::AI::AI_PlayerFavor-0xf7770>
    0x20e5487: mov    QWORD PTR [rax],rcx
    0x20e548a: lea    rdi,[rip+0xd2d4bc]        # 2e1294d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe9d>
    0x20e5491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5496: mov    DWORD PTR [rsp+0x4],eax
    0x20e549a: lea    rsi,[rsp+0x4]
    0x20e549f: mov    rdi,rbp
    0x20e54a2: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e54a7: mov    rcx,QWORD PTR [rip+0x1a33342]        # 3b187f0 <GameCore::AI::AI_FavorPerTurn-0xe6d98>
    0x20e54ae: mov    QWORD PTR [rax],rcx
    0x20e54b1: lea    rdi,[rip+0xd2d4bf]        # 2e12977 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xec7>
    0x20e54b8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e54bd: mov    DWORD PTR [rsp+0x4],eax
    0x20e54c1: lea    rsi,[rsp+0x4]
    0x20e54c6: mov    rdi,rbp
    0x20e54c9: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e54ce: mov    rcx,QWORD PTR [rip+0x1a35623]        # 3b1aaf8 <GameCore::AI::AI_FaithDispersal-0xe4b40>
    0x20e54d5: mov    QWORD PTR [rax],rcx
    0x20e54d8: lea    rdi,[rip+0xd2d4c2]        # 2e129a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xef1>
    0x20e54df: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e54e4: mov    DWORD PTR [rsp+0x4],eax
    0x20e54e8: lea    rsi,[rsp+0x4]
    0x20e54ed: mov    rdi,rbp
    0x20e54f0: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e54f5: mov    rcx,QWORD PTR [rip+0x1a2d42c]        # 3b12928 <GameCore::AI::AI_GovtSlot-0xecd20>
    0x20e54fc: mov    QWORD PTR [rax],rcx
    0x20e54ff: lea    rdi,[rip+0xd2d4c5]        # 2e129cb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf1b>
    0x20e5506: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e550b: mov    DWORD PTR [rsp+0x4],eax
    0x20e550f: lea    rsi,[rsp+0x4]
    0x20e5514: mov    rdi,rbp
    0x20e5517: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e551c: mov    rcx,QWORD PTR [rip+0x1a3394d]        # 3b18e70 <GameCore::AI::AI_GovernorPoints-0xe67e0>
    0x20e5523: mov    QWORD PTR [rax],rcx
    0x20e5526: lea    rdi,[rip+0xd2d4c3]        # 2e129f0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf40>
    0x20e552d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5532: mov    DWORD PTR [rsp+0x4],eax
    0x20e5536: lea    rsi,[rsp+0x4]
    0x20e553b: mov    rdi,rbp
    0x20e553e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5543: mov    rcx,QWORD PTR [rip+0x1a363fe]        # 3b1b948 <GameCore::AI::AI_GrievanceGeneration-0xe3d10>
    0x20e554a: mov    QWORD PTR [rax],rcx
    0x20e554d: lea    rdi,[rip+0xd2d4c6]        # 2e12a1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf6a>
    0x20e5554: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5559: mov    DWORD PTR [rsp+0x4],eax
    0x20e555d: lea    rsi,[rsp+0x4]
    0x20e5562: mov    rdi,rbp
    0x20e5565: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e556a: mov    rcx,QWORD PTR [rip+0x1a25457]        # 3b0a9c8 <GameCore::AI::AI_Happiness-0xf4cc0>
    0x20e5571: mov    QWORD PTR [rax],rcx
    0x20e5574: lea    rdi,[rip+0xd2d4be]        # 2e12a39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf89>
    0x20e557b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5580: mov    DWORD PTR [rsp+0x4],eax
    0x20e5584: lea    rsi,[rsp+0x4]
    0x20e5589: mov    rdi,rbp
    0x20e558c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5591: mov    rcx,QWORD PTR [rip+0x1a3c740]        # 3b21cd8 <GameCore::AI::AI_HealingFromDispersal-0xdd9b8>
    0x20e5598: mov    QWORD PTR [rax],rcx
    0x20e559b: lea    rdi,[rip+0xd2d4c3]        # 2e12a65 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfb5>
    0x20e55a2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e55a7: mov    DWORD PTR [rsp+0x4],eax
    0x20e55ab: lea    rsi,[rsp+0x4]
    0x20e55b0: mov    rdi,rbp
    0x20e55b3: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e55b8: mov    rcx,QWORD PTR [rip+0x1a393a9]        # 3b1e968 <GameCore::AI::AI_NoCapResource-0xe0d30>
    0x20e55bf: mov    QWORD PTR [rax],rcx
    0x20e55c2: lea    rdi,[rip+0xd2d4c1]        # 2e12a8a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfda>
    0x20e55c9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e55ce: mov    DWORD PTR [rsp+0x4],eax
    0x20e55d2: lea    rsi,[rsp+0x4]
    0x20e55d7: mov    rdi,rbp
    0x20e55da: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e55df: mov    rcx,QWORD PTR [rip+0x1a2dcda]        # 3b132c0 <GameCore::AI::AI_OpenBordersFromInfluence-0xec428>
    0x20e55e6: mov    QWORD PTR [rax],rcx
    0x20e55e9: lea    rdi,[rip+0xd2d4cb]        # 2e12abb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x100b>
    0x20e55f0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e55f5: mov    DWORD PTR [rsp+0x4],eax
    0x20e55f9: lea    rsi,[rsp+0x4]
    0x20e55fe: mov    rdi,rbp
    0x20e5601: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5606: mov    rcx,QWORD PTR [rip+0x1a3772b]        # 3b1cd38 <GameCore::AI::AI_PlayerProperty-0xe29d0>
    0x20e560d: mov    QWORD PTR [rax],rcx
    0x20e5610: lea    rdi,[rip+0xd2d4c2]        # 2e12ad9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1029>
    0x20e5617: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e561c: mov    DWORD PTR [rsp+0x4],eax
    0x20e5620: lea    rsi,[rsp+0x4]
    0x20e5625: mov    rdi,rbp
    0x20e5628: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e562d: mov    rcx,QWORD PTR [rip+0x1a2f3ec]        # 3b14a20 <GameCore::AI::AI_PlayerResourceAccumulation-0xeada8>
    0x20e5634: mov    QWORD PTR [rax],rcx
    0x20e5637: lea    rdi,[rip+0xd2d4cf]        # 2e12b0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x105d>
    0x20e563e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5643: mov    DWORD PTR [rsp+0x4],eax
    0x20e5647: lea    rsi,[rsp+0x4]
    0x20e564c: mov    rdi,rbp
    0x20e564f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5654: mov    rcx,QWORD PTR [rip+0x1a21c85]        # 3b072e0 <GameCore::AI::AI_PlayerScienceVp-0xf84f0>
    0x20e565b: mov    QWORD PTR [rax],rcx
    0x20e565e: lea    rdi,[rip+0xd2d4dd]        # 2e12b42 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1092>
    0x20e5665: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e566a: mov    DWORD PTR [rsp+0x4],eax
    0x20e566e: lea    rsi,[rsp+0x4]
    0x20e5673: mov    rdi,rbp
    0x20e5676: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e567b: mov    rcx,QWORD PTR [rip+0x1a34df6]        # 3b1a478 <GameCore::AI::AI_PlayerSpyBonus-0xe5380>
    0x20e5682: mov    QWORD PTR [rax],rcx
    0x20e5685: lea    rdi,[rip+0xd2d4d5]        # 2e12b61 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10b1>
    0x20e568c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5691: mov    DWORD PTR [rsp+0x4],eax
    0x20e5695: lea    rsi,[rsp+0x4]
    0x20e569a: mov    rdi,rbp
    0x20e569d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e56a2: mov    rcx,QWORD PTR [rip+0x1a2a4bf]        # 3b0fb68 <GameCore::AI::AI_StealTechBoosts-0xefb78>
    0x20e56a9: mov    QWORD PTR [rax],rcx
    0x20e56ac: lea    rdi,[rip+0xd2d4d5]        # 2e12b88 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10d8>
    0x20e56b3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e56b8: mov    DWORD PTR [rsp+0x4],eax
    0x20e56bc: lea    rsi,[rsp+0x4]
    0x20e56c1: mov    rdi,rbp
    0x20e56c4: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e56c9: mov    rcx,QWORD PTR [rip+0x1a2d660]        # 3b12d30 <GameCore::AI::AI_UnitCombatStrength-0xeccf0>
    0x20e56d0: mov    QWORD PTR [rax],rcx
    0x20e56d3: lea    rdi,[rip+0xd2d4d5]        # 2e12baf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10ff>
    0x20e56da: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e56df: mov    DWORD PTR [rsp+0x4],eax
    0x20e56e3: lea    rsi,[rsp+0x4]
    0x20e56e8: mov    rdi,rbp
    0x20e56eb: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e56f0: mov    rcx,QWORD PTR [rip+0x1a20669]        # 3b05d60 <GameCore::AI::AI_AdjustCitySpyYield-0xf9ac0>
    0x20e56f7: mov    QWORD PTR [rax],rcx
    0x20e56fa: lea    rdi,[rip+0xd2d4e1]        # 2e12be2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1132>
    0x20e5701: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5706: mov    DWORD PTR [rsp+0x4],eax
    0x20e570a: lea    rsi,[rsp+0x4]
    0x20e570f: mov    rdi,rbp
    0x20e5712: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5717: mov    rcx,QWORD PTR [rip+0x1a32792]        # 3b17eb0 <GameCore::AI::AI_PlayerSuzerainFavorMultiplier-0xe7b78>
    0x20e571e: mov    QWORD PTR [rax],rcx
    0x20e5721: lea    rdi,[rip+0xd2d4e9]        # 2e12c11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1161>
    0x20e5728: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e572d: mov    DWORD PTR [rsp+0x4],eax
    0x20e5731: lea    rsi,[rsp+0x4]
    0x20e5736: mov    rdi,rbp
    0x20e5739: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e573e: mov    rcx,QWORD PTR [rip+0x1a381bb]        # 3b1d900 <GameCore::AI::AI_PlayerTokenForTradeRoute-0xe2130>
    0x20e5745: mov    QWORD PTR [rax],rcx
    0x20e5748: lea    rdi,[rip+0xd2d4f4]        # 2e12c43 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1193>
    0x20e574f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5754: mov    DWORD PTR [rsp+0x4],eax
    0x20e5758: lea    rsi,[rsp+0x4]
    0x20e575d: mov    rdi,rbp
    0x20e5760: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5765: mov    rcx,QWORD PTR [rip+0x1a25e1c]        # 3b0b588 <GameCore::AI::AI_TradeRouteTourism-0xf42a0>
    0x20e576c: mov    QWORD PTR [rax],rcx
    0x20e576f: lea    rdi,[rip+0xd2d4ff]        # 2e12c75 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c5>
    0x20e5776: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e577b: mov    DWORD PTR [rsp+0x4],eax
    0x20e577f: lea    rsi,[rsp+0x4]
    0x20e5784: mov    rdi,rbp
    0x20e5787: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e578c: mov    rcx,QWORD PTR [rip+0x1a2a8ed]        # 3b10080 <GameCore::AI::AI_PlayerTradeRouteDestinationYieldForAllyRoute-0xef790>
    0x20e5793: mov    QWORD PTR [rax],rcx
    0x20e5796: lea    rdi,[rip+0xd2d51a]        # 2e12cb7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1207>
    0x20e579d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e57a2: mov    DWORD PTR [rsp+0x4],eax
    0x20e57a6: lea    rsi,[rsp+0x4]
    0x20e57ab: mov    rdi,rbp
    0x20e57ae: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e57b3: mov    rcx,QWORD PTR [rip+0x1a369be]        # 3b1c178 <GameCore::AI::AI_PlayerTradeRouteOriginYieldForAllyRoute-0xe36a0>
    0x20e57ba: mov    QWORD PTR [rax],rcx
    0x20e57bd: lea    rdi,[rip+0xd2d530]        # 2e12cf4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1244>
    0x20e57c4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e57c9: mov    DWORD PTR [rsp+0x4],eax
    0x20e57cd: lea    rsi,[rsp+0x4]
    0x20e57d2: mov    rdi,rbp
    0x20e57d5: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e57da: mov    rcx,QWORD PTR [rip+0x1a33707]        # 3b18ee8 <GameCore::AI::AI_PlayerTourism-0xe6b30>
    0x20e57e1: mov    QWORD PTR [rax],rcx
    0x20e57e4: lea    rdi,[rip+0xd2d526]        # 2e12d11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1261>
    0x20e57eb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e57f0: mov    DWORD PTR [rsp+0x4],eax
    0x20e57f4: lea    rsi,[rsp+0x4]
    0x20e57f9: mov    rdi,rbp
    0x20e57fc: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5801: mov    rcx,QWORD PTR [rip+0x1a2cd98]        # 3b125a0 <GameCore::AI::AI_PlayerYieldChange-0xed1d0>
    0x20e5808: mov    QWORD PTR [rax],rcx
    0x20e580b: lea    rdi,[rip+0xd2d521]        # 2e12d33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1283>
    0x20e5812: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5817: mov    DWORD PTR [rsp+0x4],eax
    0x20e581b: lea    rsi,[rsp+0x4]
    0x20e5820: mov    rdi,rbp
    0x20e5823: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5828: mov    rcx,QWORD PTR [rip+0x1a22a41]        # 3b08270 <GameCore::AI::AI_PlayerYieldChangePerGreatPerson-0xf7510>
    0x20e582f: mov    QWORD PTR [rax],rcx
    0x20e5832: lea    rdi,[rip+0xd2d53f]        # 2e12d78 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12c8>
    0x20e5839: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e583e: mov    DWORD PTR [rsp+0x4],eax
    0x20e5842: lea    rsi,[rsp+0x4]
    0x20e5847: mov    rdi,rbp
    0x20e584a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e584f: mov    rcx,QWORD PTR [rip+0x1a29542]        # 3b0ed98 <GameCore::AI::AI_PlayerYieldChangePerTributary-0xf09f0>
    0x20e5856: mov    QWORD PTR [rax],rcx
    0x20e5859: lea    rdi,[rip+0xd2d548]        # 2e12da8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12f8>
    0x20e5860: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5865: mov    DWORD PTR [rsp+0x4],eax
    0x20e5869: lea    rsi,[rsp+0x4]
    0x20e586e: mov    rdi,rbp
    0x20e5871: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5876: mov    rcx,QWORD PTR [rip+0x1a35d23]        # 3b1b5a0 <GameCore::AI::AI_PlayerYieldChangePerInfluenceToken-0xe41d8>
    0x20e587d: mov    QWORD PTR [rax],rcx
    0x20e5880: lea    rdi,[rip+0xd2d55c]        # 2e12de3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1333>
    0x20e5887: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e588c: mov    DWORD PTR [rsp+0x4],eax
    0x20e5890: lea    rsi,[rsp+0x4]
    0x20e5895: mov    rdi,rbp
    0x20e5898: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e589d: mov    rcx,QWORD PTR [rip+0x1a2a5c4]        # 3b0fe68 <GameCore::AI::AI_PlayerYieldModifierPerTributary-0xef928>
    0x20e58a4: mov    QWORD PTR [rax],rcx
    0x20e58a7: lea    rdi,[rip+0xd2d567]        # 2e12e15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1365>
    0x20e58ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e58b3: mov    DWORD PTR [rsp+0x4],eax
    0x20e58b7: lea    rsi,[rsp+0x4]
    0x20e58bc: mov    rdi,rbp
    0x20e58bf: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e58c4: mov    rcx,QWORD PTR [rip+0x1a3baed]        # 3b213b8 <GameCore::AI::AI_PurchasePlot-0xde408>
    0x20e58cb: mov    QWORD PTR [rax],rcx
    0x20e58ce: lea    rdi,[rip+0xd2d561]        # 2e12e36 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1386>
    0x20e58d5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e58da: mov    DWORD PTR [rsp+0x4],eax
    0x20e58de: lea    rsi,[rsp+0x4]
    0x20e58e3: mov    rdi,rbp
    0x20e58e6: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e58eb: mov    rcx,QWORD PTR [rip+0x1a2e096]        # 3b13988 <GameCore::AI::AI_AdjustPlotYield-0xebe10>
    0x20e58f2: mov    QWORD PTR [rax],rcx
    0x20e58f5: lea    rdi,[rip+0xd2d553]        # 2e12e4f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x139f>
    0x20e58fc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5901: mov    DWORD PTR [rsp+0x4],eax
    0x20e5905: lea    rsi,[rsp+0x4]
    0x20e590a: mov    rdi,rbp
    0x20e590d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5912: mov    rcx,QWORD PTR [rip+0x1a2beaf]        # 3b117c8 <GameCore::AI::AI_AdjustProjectProduction-0xedfd8>
    0x20e5919: mov    QWORD PTR [rax],rcx
    0x20e591c: lea    rdi,[rip+0xd2d54d]        # 2e12e70 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13c0>
    0x20e5923: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5928: mov    DWORD PTR [rsp+0x4],eax
    0x20e592c: lea    rsi,[rsp+0x4]
    0x20e5931: mov    rdi,rbp
    0x20e5934: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5939: mov    rcx,QWORD PTR [rip+0x1a39240]        # 3b1eb80 <GameCore::AI::AI_AdjustResourcePowerGovernor-0xe0c28>
    0x20e5940: mov    QWORD PTR [rax],rcx
    0x20e5943: lea    rdi,[rip+0xd2d555]        # 2e12e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13ef>
    0x20e594a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e594f: mov    DWORD PTR [rsp+0x4],eax
    0x20e5953: lea    rsi,[rsp+0x4]
    0x20e5958: mov    rdi,rbp
    0x20e595b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5960: mov    rcx,QWORD PTR [rip+0x1a20d29]        # 3b06690 <GameCore::AI::AI_PillageDistrict-0xf9068>
    0x20e5967: mov    QWORD PTR [rax],rcx
    0x20e596a: lea    rdi,[rip+0xd2d55b]        # 2e12ecc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x141c>
    0x20e5971: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5976: mov    DWORD PTR [rsp+0x4],eax
    0x20e597a: lea    rsi,[rsp+0x4]
    0x20e597f: mov    rdi,rbp
    0x20e5982: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5987: mov    rcx,QWORD PTR [rip+0x1a34fc2]        # 3b1a950 <GameCore::AI::AI_UnitNoForeignSpread-0xe4db0>
    0x20e598e: mov    QWORD PTR [rax],rcx
    0x20e5991: lea    rdi,[rip+0xd2d559]        # 2e12ef1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1441>
    0x20e5998: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e599d: mov    DWORD PTR [rsp+0x4],eax
    0x20e59a1: lea    rsi,[rsp+0x4]
    0x20e59a6: mov    rdi,rbp
    0x20e59a9: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e59ae: mov    rcx,QWORD PTR [rip+0x1a38433]        # 3b1dde8 <GameCore::AI::AI_PolicyAmenity-0xe19c8>
    0x20e59b5: mov    QWORD PTR [rax],rcx
    0x20e59b8: lea    rdi,[rip+0xd2d54f]        # 2e12f0e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145e>
    0x20e59bf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e59c4: mov    DWORD PTR [rsp+0x4],eax
    0x20e59c8: lea    rsi,[rsp+0x4]
    0x20e59cd: mov    rdi,rbp
    0x20e59d0: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e59d5: mov    rcx,QWORD PTR [rip+0x1a392b4]        # 3b1ec90 <GameCore::AI::AI_PolicyHousing-0xe0b28>
    0x20e59dc: mov    QWORD PTR [rax],rcx
    0x20e59df: lea    rdi,[rip+0xd2d545]        # 2e12f2b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x147b>
    0x20e59e6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e59eb: mov    DWORD PTR [rsp+0x4],eax
    0x20e59ef: lea    rsi,[rsp+0x4]
    0x20e59f4: mov    rdi,rbp
    0x20e59f7: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e59fc: mov    rcx,QWORD PTR [rip+0x1a2b21d]        # 3b10c20 <GameCore::AI::AI_DistrictsOnRivers-0xeebb8>
    0x20e5a03: mov    QWORD PTR [rax],rcx
    0x20e5a06: lea    rdi,[rip+0xd2d546]        # 2e12f53 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14a3>
    0x20e5a0d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5a12: mov    DWORD PTR [rsp+0x4],eax
    0x20e5a16: lea    rsi,[rsp+0x4]
    0x20e5a1b: mov    rdi,rbp
    0x20e5a1e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5a23: mov    rcx,QWORD PTR [rip+0x1a25c1e]        # 3b0b648 <GameCore::AI::AI_WondersOnRivers-0xf4198>
    0x20e5a2a: mov    QWORD PTR [rax],rcx
    0x20e5a2d: lea    rdi,[rip+0xd2d545]        # 2e12f79 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14c9>
    0x20e5a34: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5a39: mov    DWORD PTR [rsp+0x4],eax
    0x20e5a3d: lea    rsi,[rsp+0x4]
    0x20e5a42: mov    rdi,rbp
    0x20e5a45: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5a4a: mov    rcx,QWORD PTR [rip+0x1a3c32f]        # 3b21d80 <GameCore::AI::AI_SpaceRaceProduction-0xdda70>
    0x20e5a51: mov    QWORD PTR [rax],rcx
    0x20e5a54: lea    rdi,[rip+0xd2d54b]        # 2e12fa6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14f6>
    0x20e5a5b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5a60: mov    DWORD PTR [rsp+0x4],eax
    0x20e5a64: lea    rsi,[rsp+0x4]
    0x20e5a69: mov    rdi,rbp
    0x20e5a6c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5a71: mov    rcx,QWORD PTR [rip+0x1a23ed0]        # 3b09948 <GameCore::AI::AI_TradeRouteCapacity-0xf5eb8>
    0x20e5a78: mov    QWORD PTR [rax],rcx
    0x20e5a7b: lea    rdi,[rip+0xd2d547]        # 2e12fc9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1519>
    0x20e5a82: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5a87: mov    DWORD PTR [rsp+0x4],eax
    0x20e5a8b: lea    rsi,[rsp+0x4]
    0x20e5a90: mov    rdi,rbp
    0x20e5a93: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5a98: mov    rcx,QWORD PTR [rip+0x1a39ef9]        # 3b1f998 <GameCore::AI::AI_TradeRouteImmunity-0xdfe70>
    0x20e5a9f: mov    QWORD PTR [rax],rcx
    0x20e5aa2: lea    rdi,[rip+0xd2d550]        # 2e12ff9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1549>
    0x20e5aa9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5aae: mov    DWORD PTR [rsp+0x4],eax
    0x20e5ab2: lea    rsi,[rsp+0x4]
    0x20e5ab7: mov    rdi,rbp
    0x20e5aba: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5abf: mov    rbx,QWORD PTR [rip+0x1a3befa]        # 3b219c0 <GameCore::AI::AI_TradeRouteYield-0xdde70>
    0x20e5ac6: mov    QWORD PTR [rax],rbx
    0x20e5ac9: lea    rdi,[rip+0xd2d549]        # 2e13019 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1569>
    0x20e5ad0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5ad5: mov    DWORD PTR [rsp+0x4],eax
    0x20e5ad9: lea    rsi,[rsp+0x4]
    0x20e5ade: mov    rdi,rbp
    0x20e5ae1: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5ae6: mov    QWORD PTR [rax],rbx
    0x20e5ae9: lea    rdi,[rip+0xd2d550]        # 2e13040 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1590>
    0x20e5af0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5af5: mov    DWORD PTR [rsp+0x4],eax
    0x20e5af9: lea    rsi,[rsp+0x4]
    0x20e5afe: mov    rdi,rbp
    0x20e5b01: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5b06: mov    rcx,QWORD PTR [rip+0x1a3a653]        # 3b20160 <GameCore::AI::AI_TradeRouteYieldForDomestic-0xdf5c8>
    0x20e5b0d: mov    QWORD PTR [rax],rcx
    0x20e5b10: lea    rdi,[rip+0xd2d556]        # 2e1306d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15bd>
    0x20e5b17: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5b1c: mov    DWORD PTR [rsp+0x4],eax
    0x20e5b20: lea    rsi,[rsp+0x4]
    0x20e5b25: mov    rdi,rbp
    0x20e5b28: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5b2d: mov    rcx,QWORD PTR [rip+0x1a3b7a4]        # 3b212d8 <GameCore::AI::AI_TradeRouteYieldForInternational-0xde458>
    0x20e5b34: mov    QWORD PTR [rax],rcx
    0x20e5b37: lea    rdi,[rip+0xd2d561]        # 2e1309f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15ef>
    0x20e5b3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5b43: mov    DWORD PTR [rsp+0x4],eax
    0x20e5b47: lea    rsi,[rsp+0x4]
    0x20e5b4c: mov    rdi,rbp
    0x20e5b4f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5b54: mov    rcx,QWORD PTR [rip+0x1a2e705]        # 3b14260 <GameCore::AI::AI_TradeRouteYieldForOthers-0xeb5d8>
    0x20e5b5b: mov    QWORD PTR [rax],rcx
    0x20e5b5e: lea    rdi,[rip+0xd2d564]        # 2e130c9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1619>
    0x20e5b65: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5b6a: mov    DWORD PTR [rsp+0x4],eax
    0x20e5b6e: lea    rsi,[rsp+0x4]
    0x20e5b73: mov    rdi,rbp
    0x20e5b76: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5b7b: mov    rcx,QWORD PTR [rip+0x1a28406]        # 3b0df88 <GameCore::AI::AI_CombatAdjustment-0xf1440>
    0x20e5b82: mov    QWORD PTR [rax],rcx
    0x20e5b85: lea    rdi,[rip+0xd2d561]        # 2e130ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x163d>
    0x20e5b8c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5b91: mov    DWORD PTR [rsp+0x4],eax
    0x20e5b95: lea    rsi,[rsp+0x4]
    0x20e5b9a: mov    rdi,rbp
    0x20e5b9d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5ba2: mov    rcx,QWORD PTR [rip+0x1a27e3f]        # 3b0d9e8 <GameCore::AI::AI_UnitXp-0xf1f00>
    0x20e5ba9: mov    QWORD PTR [rax],rcx
    0x20e5bac: lea    rdi,[rip+0xd2d561]        # 2e13114 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1664>
    0x20e5bb3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5bb8: mov    DWORD PTR [rsp+0x4],eax
    0x20e5bbc: lea    rsi,[rsp+0x4]
    0x20e5bc1: mov    rdi,rbp
    0x20e5bc4: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5bc9: mov    rcx,QWORD PTR [rip+0x1a2a5c0]        # 3b10190 <GameCore::AI::AI_UnitCharges-0xef6d0>
    0x20e5bd0: mov    QWORD PTR [rax],rcx
    0x20e5bd3: lea    rdi,[rip+0xd2d55b]        # 2e13135 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1685>
    0x20e5bda: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5bdf: mov    DWORD PTR [rsp+0x4],eax
    0x20e5be3: lea    rsi,[rsp+0x4]
    0x20e5be8: mov    rdi,rbp
    0x20e5beb: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5bf0: mov    rcx,QWORD PTR [rip+0x1a31e31]        # 3b17a28 <GameCore::AI::AI_UnitBypassWall-0xe7e28>
    0x20e5bf7: mov    QWORD PTR [rax],rcx
    0x20e5bfa: lea    rdi,[rip+0xd2d554]        # 2e13155 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16a5>
    0x20e5c01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5c06: mov    DWORD PTR [rsp+0x4],eax
    0x20e5c0a: lea    rsi,[rsp+0x4]
    0x20e5c0f: mov    rdi,rbp
    0x20e5c12: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5c17: mov    rcx,QWORD PTR [rip+0x1a235f2]        # 3b09210 <GameCore::AI::AI_UnitCannotAttack-0xf6648>
    0x20e5c1e: mov    QWORD PTR [rax],rcx
    0x20e5c21: lea    rdi,[rip+0xd2d54e]        # 2e13176 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16c6>
    0x20e5c28: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5c2d: mov    DWORD PTR [rsp+0x4],eax
    0x20e5c31: lea    rsi,[rsp+0x4]
    0x20e5c36: mov    rdi,rbp
    0x20e5c39: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5c3e: mov    rcx,QWORD PTR [rip+0x1a309d3]        # 3b16618 <GameCore::AI::AI_UnitExtraMoves-0xe9250>
    0x20e5c45: mov    QWORD PTR [rax],rcx
    0x20e5c48: lea    rdi,[rip+0xd2d557]        # 2e131a6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16f6>
    0x20e5c4f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5c54: mov    DWORD PTR [rsp+0x4],eax
    0x20e5c58: lea    rsi,[rsp+0x4]
    0x20e5c5d: mov    rdi,rbp
    0x20e5c60: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5c65: mov    rcx,QWORD PTR [rip+0x1a39e6c]        # 3b1fad8 <GameCore::AI::AI_UnitLoyaltyDamage-0xdfd98>
    0x20e5c6c: mov    QWORD PTR [rax],rcx
    0x20e5c6f: lea    rdi,[rip+0xd2d559]        # 2e131cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x171f>
    0x20e5c76: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5c7b: mov    DWORD PTR [rsp+0x4],eax
    0x20e5c7f: lea    rsi,[rsp+0x4]
    0x20e5c84: mov    rdi,rbp
    0x20e5c87: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5c8c: mov    rcx,QWORD PTR [rip+0x1a2869d]        # 3b0e330 <GameCore::AI::AI_UnitWallAttack-0xf1510>
    0x20e5c93: mov    QWORD PTR [rax],rcx
    0x20e5c96: lea    rdi,[rip+0xd2d558]        # 2e131f5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1745>
    0x20e5c9d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5ca2: mov    DWORD PTR [rsp+0x4],eax
    0x20e5ca6: lea    rsi,[rsp+0x4]
    0x20e5cab: mov    rdi,rbp
    0x20e5cae: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5cb3: mov    rcx,QWORD PTR [rip+0x1a2c56e]        # 3b12228 <GameCore::AI::AI_UnitAttackWallWholeGamePromotionClass-0xed620>
    0x20e5cba: mov    QWORD PTR [rax],rcx
    0x20e5cbd: lea    rdi,[rip+0xd2d572]        # 2e13236 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1786>
    0x20e5cc4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5cc9: mov    DWORD PTR [rsp+0x4],eax
    0x20e5ccd: lea    rsi,[rsp+0x4]
    0x20e5cd2: mov    rdi,rbp
    0x20e5cd5: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5cda: mov    rcx,QWORD PTR [rip+0x1a30237]        # 3b15f18 <GameCore::AI::AI_UnitFriendlyTerritoryMovement-0xe9960>
    0x20e5ce1: mov    QWORD PTR [rax],rcx
    0x20e5ce4: lea    rdi,[rip+0xd2d580]        # 2e1326b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17bb>
    0x20e5ceb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5cf0: mov    DWORD PTR [rsp+0x4],eax
    0x20e5cf4: lea    rsi,[rsp+0x4]
    0x20e5cf9: mov    rdi,rbp
    0x20e5cfc: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5d01: mov    rcx,QWORD PTR [rip+0x1a2cc80]        # 3b12988 <GameCore::AI::AI_UnitGrantExperience-0xecef8>
    0x20e5d08: mov    QWORD PTR [rax],rcx
    0x20e5d0b: lea    rdi,[rip+0xd2d57d]        # 2e1328f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17df>
    0x20e5d12: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5d17: mov    DWORD PTR [rsp+0x4],eax
    0x20e5d1b: lea    rsi,[rsp+0x4]
    0x20e5d20: mov    rdi,rbp
    0x20e5d23: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5d28: mov    rcx,QWORD PTR [rip+0x1a2ace1]        # 3b10a10 <GameCore::AI::AI_UnitIgnoreTerrain-0xeeec8>
    0x20e5d2f: mov    QWORD PTR [rax],rcx
    0x20e5d32: lea    rdi,[rip+0xd2d57d]        # 2e132b6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1806>
    0x20e5d39: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5d3e: mov    DWORD PTR [rsp+0x4],eax
    0x20e5d42: lea    rsi,[rsp+0x4]
    0x20e5d47: mov    rdi,rbp
    0x20e5d4a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5d4f: mov    rcx,QWORD PTR [rip+0x1a3183a]        # 3b17590 <GameCore::AI::AI_UnitMovement-0xe8340>
    0x20e5d56: mov    QWORD PTR [rax],rcx
    0x20e5d59: lea    rdi,[rip+0xd2d572]        # 2e132d2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1822>
    0x20e5d60: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5d65: mov    DWORD PTR [rsp+0x4],eax
    0x20e5d69: lea    rsi,[rsp+0x4]
    0x20e5d6e: mov    rdi,rbp
    0x20e5d71: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5d76: mov    rcx,QWORD PTR [rip+0x1a3aebb]        # 3b20c38 <GameCore::AI::AI_UnitUpgradeDiscount-0xdeca8>
    0x20e5d7d: mov    QWORD PTR [rax],rcx
    0x20e5d80: lea    rdi,[rip+0xd2d57e]        # 2e13305 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1855>
    0x20e5d87: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5d8c: mov    DWORD PTR [rsp+0x4],eax
    0x20e5d90: lea    rsi,[rsp+0x4]
    0x20e5d95: mov    rdi,rbp
    0x20e5d98: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5d9d: mov    rcx,QWORD PTR [rip+0x1a2ae14]        # 3b10bb8 <GameCore::AI::AI_PlayerPillageImprovement-0xeeb38>
    0x20e5da4: mov    QWORD PTR [rax],rcx
    0x20e5da7: lea    rdi,[rip+0xd2d587]        # 2e13335 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1885>
    0x20e5dae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5db3: mov    DWORD PTR [rsp+0x4],eax
    0x20e5db7: lea    rsi,[rsp+0x4]
    0x20e5dbc: mov    rdi,rbp
    0x20e5dbf: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5dc4: mov    rcx,QWORD PTR [rip+0x1a36c85]        # 3b1ca50 <GameCore::AI::AI_UnitSeeThrough-0xe2d98>
    0x20e5dcb: mov    QWORD PTR [rax],rcx
    0x20e5dce: lea    rdi,[rip+0xd2d588]        # 2e1335d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18ad>
    0x20e5dd5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5dda: mov    DWORD PTR [rsp+0x4],eax
    0x20e5dde: lea    rsi,[rsp+0x4]
    0x20e5de3: mov    rdi,rbp
    0x20e5de6: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5deb: mov    rcx,QWORD PTR [rip+0x1a2bb76]        # 3b11968 <GameCore::AI::AI_UnitSpyOperationTime-0xedf58>
    0x20e5df2: mov    QWORD PTR [rax],rcx
    0x20e5df5: lea    rdi,[rip+0xd2d587]        # 2e13383 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18d3>
    0x20e5dfc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5e01: mov    DWORD PTR [rsp+0x4],eax
    0x20e5e05: lea    rsi,[rsp+0x4]
    0x20e5e0a: mov    rdi,rbp
    0x20e5e0d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5e12: mov    rcx,QWORD PTR [rip+0x1a2d33f]        # 3b13158 <GameCore::AI::AI_UnitStrengthReductionForDamage-0xec770>
    0x20e5e19: mov    QWORD PTR [rax],rcx
    0x20e5e1c: lea    rdi,[rip+0xd2d59a]        # 2e133bd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x190d>
    0x20e5e23: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5e28: mov    DWORD PTR [rsp+0x4],eax
    0x20e5e2c: lea    rsi,[rsp+0x4]
    0x20e5e31: mov    rdi,rbp
    0x20e5e34: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5e39: mov    rcx,QWORD PTR [rip+0x1a331e0]        # 3b19020 <GameCore::AI::AI_UnitTagEraProduction-0xe6470>
    0x20e5e40: mov    QWORD PTR [rax],rcx
    0x20e5e43: lea    rdi,[rip+0xd2d599]        # 2e133e3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1933>
    0x20e5e4a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5e4f: mov    DWORD PTR [rsp+0x4],eax
    0x20e5e53: lea    rsi,[rsp+0x4]
    0x20e5e58: mov    rdi,rbp
    0x20e5e5b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5e60: mov    rcx,QWORD PTR [rip+0x1a28829]        # 3b0e690 <GameCore::AI::AI_UnitIgnoreZoc-0xf1010>
    0x20e5e67: mov    QWORD PTR [rax],rcx
    0x20e5e6a: lea    rdi,[rip+0xd2d590]        # 2e13401 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1951>
    0x20e5e71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5e76: mov    DWORD PTR [rsp+0x4],eax
    0x20e5e7a: lea    rsi,[rsp+0x4]
    0x20e5e7f: mov    rdi,rbp
    0x20e5e82: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5e87: mov    rcx,QWORD PTR [rip+0x1a37fb2]        # 3b1de40 <GameCore::AI::AI_UnitMaintenanceDiscount-0xe1a48>
    0x20e5e8e: mov    QWORD PTR [rax],rcx
    0x20e5e91: lea    rdi,[rip+0xd2d591]        # 2e13429 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1979>
    0x20e5e98: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5e9d: mov    DWORD PTR [rsp+0x4],eax
    0x20e5ea1: lea    rsi,[rsp+0x4]
    0x20e5ea6: mov    rdi,rbp
    0x20e5ea9: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5eae: mov    rcx,QWORD PTR [rip+0x1a2b963]        # 3b11818 <GameCore::AI::AI_UnitMoveAndAttack-0xedec0>
    0x20e5eb5: mov    QWORD PTR [rax],rcx
    0x20e5eb8: lea    rdi,[rip+0xd2d58d]        # 2e1344c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x199c>
    0x20e5ebf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5ec4: mov    DWORD PTR [rsp+0x4],eax
    0x20e5ec8: lea    rsi,[rsp+0x4]
    0x20e5ecd: mov    rdi,rbp
    0x20e5ed0: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5ed5: mov    rcx,QWORD PTR [rip+0x1a393c4]        # 3b1f2a0 <GameCore::AI::AI_UnitParadrop-0xe0408>
    0x20e5edc: mov    QWORD PTR [rax],rcx
    0x20e5edf: lea    rdi,[rip+0xd2d58a]        # 2e13470 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19c0>
    0x20e5ee6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5eeb: mov    DWORD PTR [rsp+0x4],eax
    0x20e5eef: lea    rsi,[rsp+0x4]
    0x20e5ef4: mov    rdi,rbp
    0x20e5ef7: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5efc: mov    rcx,QWORD PTR [rip+0x1a264cd]        # 3b0c3d0 <GameCore::AI::AI_UnitProduction-0xf34c0>
    0x20e5f03: mov    QWORD PTR [rax],rcx
    0x20e5f06: lea    rdi,[rip+0xd2d581]        # 2e1348e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19de>
    0x20e5f0d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5f12: mov    DWORD PTR [rsp+0x4],eax
    0x20e5f16: lea    rsi,[rsp+0x4]
    0x20e5f1b: mov    rdi,rbp
    0x20e5f1e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5f23: mov    rcx,QWORD PTR [rip+0x1a3348e]        # 3b193b8 <GameCore::AI::AI_UnitPurchaseCost-0xe64e0>
    0x20e5f2a: mov    QWORD PTR [rax],rcx
    0x20e5f2d: lea    rdi,[rip+0xd2d580]        # 2e134b4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a04>
    0x20e5f34: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5f39: mov    DWORD PTR [rsp+0x4],eax
    0x20e5f3d: lea    rsi,[rsp+0x4]
    0x20e5f42: mov    rdi,rbp
    0x20e5f45: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5f4a: mov    rcx,QWORD PTR [rip+0x1a2a9cf]        # 3b10920 <GameCore::AI::AI_UnitProperty-0xeef80>
    0x20e5f51: mov    QWORD PTR [rax],rcx
    0x20e5f54: lea    rdi,[rip+0xd2d575]        # 2e134d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a20>
    0x20e5f5b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5f60: mov    DWORD PTR [rsp+0x4],eax
    0x20e5f64: lea    rsi,[rsp+0x4]
    0x20e5f69: mov    rdi,rbp
    0x20e5f6c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5f71: mov    rcx,QWORD PTR [rip+0x1a37620]        # 3b1d598 <GameCore::AI::AI_UnitRockBandTourismBomValuePeace-0xe2310>
    0x20e5f78: mov    QWORD PTR [rax],rcx
    0x20e5f7b: lea    rdi,[rip+0xd2d584]        # 2e13506 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a56>
    0x20e5f82: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5f87: mov    DWORD PTR [rsp+0x4],eax
    0x20e5f8b: lea    rsi,[rsp+0x4]
    0x20e5f90: mov    rdi,rbp
    0x20e5f93: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5f98: mov    rcx,QWORD PTR [rip+0x1a20eb1]        # 3b06e50 <GameCore::AI::AI_UnitSeaMoves-0xf8a60>
    0x20e5f9f: mov    QWORD PTR [rax],rcx
    0x20e5fa2: lea    rdi,[rip+0xd2d57d]        # 2e13526 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a76>
    0x20e5fa9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5fae: mov    DWORD PTR [rsp+0x4],eax
    0x20e5fb2: lea    rsi,[rsp+0x4]
    0x20e5fb7: mov    rdi,rbp
    0x20e5fba: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5fbf: mov    rcx,QWORD PTR [rip+0x1a37f62]        # 3b1df28 <GameCore::AI::AI_UnitSight-0xe1990>
    0x20e5fc6: mov    QWORD PTR [rax],rcx
    0x20e5fc9: lea    rdi,[rip+0xd2d56f]        # 2e1353f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a8f>
    0x20e5fd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5fd5: mov    DWORD PTR [rsp+0x4],eax
    0x20e5fd9: lea    rsi,[rsp+0x4]
    0x20e5fde: mov    rdi,rbp
    0x20e5fe1: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e5fe6: mov    rcx,QWORD PTR [rip+0x1a2aa7b]        # 3b10a68 <GameCore::AI::AI_WmdCount-0xeee88>
    0x20e5fed: mov    QWORD PTR [rax],rcx
    0x20e5ff0: lea    rdi,[rip+0xd2d567]        # 2e1355e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1aae>
    0x20e5ff7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e5ffc: mov    DWORD PTR [rsp+0x4],eax
    0x20e6000: lea    rsi,[rsp+0x4]
    0x20e6005: mov    rdi,rbp
    0x20e6008: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e600d: mov    rcx,QWORD PTR [rip+0x1a37d0c]        # 3b1dd20 <GameCore::AI::AI_DistrictFeatures-0xe1880>
    0x20e6014: mov    QWORD PTR [rax],rcx
    0x20e6017: lea    rdi,[rip+0xd2d567]        # 2e13585 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ad5>
    0x20e601e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6023: mov    DWORD PTR [rsp+0x4],eax
    0x20e6027: lea    rsi,[rsp+0x4]
    0x20e602c: mov    rdi,rbp
    0x20e602f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6034: mov    rcx,QWORD PTR [rip+0x1a2a66d]        # 3b106a8 <GameCore::AI::AI_WonderFeatures-0xef250>
    0x20e603b: mov    QWORD PTR [rax],rcx
    0x20e603e: lea    rdi,[rip+0xd2d565]        # 2e135aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1afa>
    0x20e6045: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e604a: mov    DWORD PTR [rsp+0x4],eax
    0x20e604e: lea    rsi,[rsp+0x4]
    0x20e6053: mov    rdi,rbp
    0x20e6056: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e605b: mov    rcx,QWORD PTR [rip+0x1a3ae06]        # 3b20e68 <GameCore::AI::AI_WarWeariness-0xde8d0>
    0x20e6062: mov    QWORD PTR [rax],rcx
    0x20e6065: lea    rdi,[rip+0xd2d55a]        # 2e135c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b16>
    0x20e606c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6071: mov    DWORD PTR [rsp+0x4],eax
    0x20e6075: lea    rsi,[rsp+0x4]
    0x20e607a: mov    rdi,rbp
    0x20e607d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6082: mov    rcx,QWORD PTR [rip+0x1a3bcaf]        # 3b21d38 <GameCore::AI::AI_AllianceEnvoys-0xdda08>
    0x20e6089: mov    QWORD PTR [rax],rcx
    0x20e608c: lea    rdi,[rip+0xd2d566]        # 2e135f9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b49>
    0x20e6093: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6098: mov    DWORD PTR [rsp+0x4],eax
    0x20e609c: lea    rsi,[rsp+0x4]
    0x20e60a1: mov    rdi,rbp
    0x20e60a4: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e60a9: mov    rcx,QWORD PTR [rip+0x1a2ca78]        # 3b12b28 <GameCore::AI::AI_AlliancePlayerStrength-0xecc20>
    0x20e60b0: mov    QWORD PTR [rax],rcx
    0x20e60b3: lea    rdi,[rip+0xd2d56f]        # 2e13629 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b79>
    0x20e60ba: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e60bf: mov    DWORD PTR [rsp+0x4],eax
    0x20e60c3: lea    rsi,[rsp+0x4]
    0x20e60c8: mov    rdi,rbp
    0x20e60cb: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e60d0: mov    rcx,QWORD PTR [rip+0x1a209b9]        # 3b06a90 <GameCore::AI::AI_AllianceResearch-0xf8cc0>
    0x20e60d7: mov    QWORD PTR [rax],rcx
    0x20e60da: lea    rdi,[rip+0xd2d56b]        # 2e1364c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b9c>
    0x20e60e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e60e6: mov    DWORD PTR [rsp+0x4],eax
    0x20e60ea: lea    rsi,[rsp+0x4]
    0x20e60ef: mov    rdi,rbp
    0x20e60f2: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e60f7: mov    rcx,QWORD PTR [rip+0x1a378ca]        # 3b1d9c8 <GameCore::AI::AI_AllianceScience-0xe1d90>
    0x20e60fe: mov    QWORD PTR [rax],rcx
    0x20e6101: lea    rdi,[rip+0xd2d564]        # 2e1366c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bbc>
    0x20e6108: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e610d: mov    DWORD PTR [rsp+0x4],eax
    0x20e6111: lea    rsi,[rsp+0x4]
    0x20e6116: mov    rdi,rbp
    0x20e6119: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e611e: mov    rcx,QWORD PTR [rip+0x1a37663]        # 3b1d788 <GameCore::AI::AI_AllianceTourism-0xe1fd8>
    0x20e6125: mov    QWORD PTR [rax],rcx
    0x20e6128: lea    rdi,[rip+0xd2d55d]        # 2e1368c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bdc>
    0x20e612f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6134: mov    DWORD PTR [rsp+0x4],eax
    0x20e6138: lea    rsi,[rsp+0x4]
    0x20e613d: mov    rdi,rbp
    0x20e6140: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6145: mov    rcx,QWORD PTR [rip+0x1a25844]        # 3b0b990 <GameCore::AI::AI_AllianceYieldFromReligion-0xf3dd8>
    0x20e614c: mov    QWORD PTR [rax],rcx
    0x20e614f: lea    rdi,[rip+0xd2d566]        # 2e136bc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c0c>
    0x20e6156: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e615b: mov    DWORD PTR [rsp+0x4],eax
    0x20e615f: lea    rsi,[rsp+0x4]
    0x20e6164: mov    rdi,rbp
    0x20e6167: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e616c: mov    rcx,QWORD PTR [rip+0x1a3b9ed]        # 3b21b60 <GameCore::AI::AI_GrantCityProperty-0xddda0>
    0x20e6173: mov    QWORD PTR [rax],rcx
    0x20e6176: lea    rdi,[rip+0xd2d55b]        # 2e136d8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c28>
    0x20e617d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6182: mov    DWORD PTR [rsp+0x4],eax
    0x20e6186: lea    rsi,[rsp+0x4]
    0x20e618b: mov    rdi,rbp
    0x20e618e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6193: mov    rcx,QWORD PTR [rip+0x1a2e5e6]        # 3b14780 <GameCore::AI::AI_GrantDistrictProperty-0xeb188>
    0x20e619a: mov    QWORD PTR [rax],rcx
    0x20e619d: lea    rdi,[rip+0xd2d554]        # 2e136f8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c48>
    0x20e61a4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e61a9: mov    DWORD PTR [rsp+0x4],eax
    0x20e61ad: lea    rsi,[rsp+0x4]
    0x20e61b2: mov    rdi,rbp
    0x20e61b5: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e61ba: mov    rcx,QWORD PTR [rip+0x1a31757]        # 3b17918 <GameCore::AI::AI_GrantGameProperty-0xe7ff8>
    0x20e61c1: mov    QWORD PTR [rax],rcx
    0x20e61c4: lea    rdi,[rip+0xd2d549]        # 2e13714 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c64>
    0x20e61cb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e61d0: mov    DWORD PTR [rsp+0x4],eax
    0x20e61d4: lea    rsi,[rsp+0x4]
    0x20e61d9: mov    rdi,rbp
    0x20e61dc: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e61e1: mov    rcx,QWORD PTR [rip+0x1a35900]        # 3b1bae8 <GameCore::AI::AI_GrantPlayerProperty-0xe3e30>
    0x20e61e8: mov    QWORD PTR [rax],rcx
    0x20e61eb: lea    rdi,[rip+0xd2d540]        # 2e13732 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c82>
    0x20e61f2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e61f7: mov    DWORD PTR [rsp+0x4],eax
    0x20e61fb: lea    rsi,[rsp+0x4]
    0x20e6200: mov    rdi,rbp
    0x20e6203: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6208: mov    rcx,QWORD PTR [rip+0x1a2a6b1]        # 3b108c0 <GameCore::AI::AI_GrantUnitProperty-0xef060>
    0x20e620f: mov    QWORD PTR [rax],rcx
    0x20e6212: lea    rdi,[rip+0xd2d535]        # 2e1374e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c9e>
    0x20e6219: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e621e: mov    DWORD PTR [rsp+0x4],eax
    0x20e6222: lea    rsi,[rsp+0x4]
    0x20e6227: mov    rdi,rbp
    0x20e622a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e622f: mov    rcx,QWORD PTR [rip+0x1a2aac2]        # 3b10cf8 <GameCore::AI::AI_GrantHero-0xeec30>
    0x20e6236: mov    QWORD PTR [rax],rcx
    0x20e6239: lea    rdi,[rip+0xd2d525]        # 2e13765 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cb5>
    0x20e6240: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6245: mov    DWORD PTR [rsp+0x4],eax
    0x20e6249: lea    rsi,[rsp+0x4]
    0x20e624e: mov    rdi,rbp
    0x20e6251: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6256: mov    rcx,QWORD PTR [rip+0x1a29063]        # 3b0f2c0 <GameCore::AI::AI_RecommissionReactor-0xf0670>
    0x20e625d: mov    QWORD PTR [rax],rcx
    0x20e6260: lea    rdi,[rip+0xd2d51f]        # 2e13786 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cd6>
    0x20e6267: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e626c: mov    DWORD PTR [rsp+0x4],eax
    0x20e6270: lea    rsi,[rsp+0x4]
    0x20e6275: mov    rdi,rbp
    0x20e6278: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e627d: mov    rcx,QWORD PTR [rip+0x1a30e8c]        # 3b17110 <GameCore::AI::AI_DisableGrievanceDecay-0xe8828>
    0x20e6284: mov    QWORD PTR [rax],rcx
    0x20e6287: lea    rdi,[rip+0xd2d51e]        # 2e137ac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfc>
    0x20e628e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6293: mov    DWORD PTR [rsp+0x4],eax
    0x20e6297: lea    rsi,[rsp+0x4]
    0x20e629c: mov    rdi,rbp
    0x20e629f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e62a4: mov    rcx,QWORD PTR [rip+0x1a2c465]        # 3b12710 <GameCore::AI::AI_EnableUnitFaithPurchase-0xed240>
    0x20e62ab: mov    QWORD PTR [rax],rcx
    0x20e62ae: lea    rdi,[rip+0xd2d519]        # 2e137ce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d1e>
    0x20e62b5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e62ba: mov    DWORD PTR [rsp+0x4],eax
    0x20e62be: lea    rsi,[rsp+0x4]
    0x20e62c3: mov    rdi,rbp
    0x20e62c6: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e62cb: mov    rcx,QWORD PTR [rip+0x1a37816]        # 3b1dae8 <GameCore::AI::AI_ExploreMap-0xe1e70>
    0x20e62d2: mov    QWORD PTR [rax],rcx
    0x20e62d5: lea    rdi,[rip+0xd2d50c]        # 2e137e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d38>
    0x20e62dc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e62e1: mov    DWORD PTR [rsp+0x4],eax
    0x20e62e5: lea    rsi,[rsp+0x4]
    0x20e62ea: mov    rdi,rbp
    0x20e62ed: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e62f2: mov    rcx,QWORD PTR [rip+0x1a28947]        # 3b0ec40 <GameCore::AI::AI_FeatureAdjacency-0xf0d20>
    0x20e62f9: mov    QWORD PTR [rax],rcx
    0x20e62fc: lea    rdi,[rip+0xd2d4fe]        # 2e13801 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d51>
    0x20e6303: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6308: mov    DWORD PTR [rsp+0x4],eax
    0x20e630c: lea    rsi,[rsp+0x4]
    0x20e6311: mov    rdi,rbp
    0x20e6314: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6319: mov    rcx,QWORD PTR [rip+0x1a36a88]        # 3b1cda8 <GameCore::AI::AI_GovCopyLuxuries-0xe2bc0>
    0x20e6320: mov    QWORD PTR [rax],rcx
    0x20e6323: lea    rdi,[rip+0xd2d50c]        # 2e13836 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d86>
    0x20e632a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e632f: mov    DWORD PTR [rsp+0x4],eax
    0x20e6333: lea    rsi,[rsp+0x4]
    0x20e6338: mov    rdi,rbp
    0x20e633b: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6340: mov    rcx,QWORD PTR [rip+0x1a26a79]        # 3b0cdc0 <GameCore::AI::AI_GovCopyStrategics-0xf2bb0>
    0x20e6347: mov    QWORD PTR [rax],rcx
    0x20e634a: lea    rdi,[rip+0xd2d51c]        # 2e1386d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1dbd>
    0x20e6351: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6356: mov    DWORD PTR [rsp+0x4],eax
    0x20e635a: lea    rsi,[rsp+0x4]
    0x20e635f: mov    rdi,rbp
    0x20e6362: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6367: mov    rcx,QWORD PTR [rip+0x1a2fc5a]        # 3b15fc8 <GameCore::AI::AI_GovGrantEnvoys-0xe99b0>
    0x20e636e: mov    QWORD PTR [rax],rcx
    0x20e6371: lea    rdi,[rip+0xd2d520]        # 2e13898 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1de8>
    0x20e6378: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e637d: mov    DWORD PTR [rsp+0x4],eax
    0x20e6381: lea    rsi,[rsp+0x4]
    0x20e6386: mov    rdi,rbp
    0x20e6389: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e638e: mov    rcx,QWORD PTR [rip+0x1a232eb]        # 3b09680 <GameCore::AI::AI_GovIncreaseEnvoys-0xf6300>
    0x20e6395: mov    QWORD PTR [rax],rcx
    0x20e6398: lea    rdi,[rip+0xd2d52d]        # 2e138cc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e1c>
    0x20e639f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e63a4: mov    DWORD PTR [rsp+0x4],eax
    0x20e63a8: lea    rsi,[rsp+0x4]
    0x20e63ad: mov    rdi,rbp
    0x20e63b0: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e63b5: mov    rcx,QWORD PTR [rip+0x1a3a7ec]        # 3b20ba8 <GameCore::AI::AI_GrantAbility-0xdede0>
    0x20e63bc: mov    QWORD PTR [rax],rcx
    0x20e63bf: lea    rdi,[rip+0xd2d51b]        # 2e138e1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e31>
    0x20e63c6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e63cb: mov    DWORD PTR [rsp+0x4],eax
    0x20e63cf: lea    rsi,[rsp+0x4]
    0x20e63d4: mov    rdi,rbp
    0x20e63d7: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e63dc: mov    rcx,QWORD PTR [rip+0x1a2dcc5]        # 3b140a8 <GameCore::AI::AI_GrantAllTechBoost-0xeb8e8>
    0x20e63e3: mov    QWORD PTR [rax],rcx
    0x20e63e6: lea    rdi,[rip+0xd2d51d]        # 2e1390a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e5a>
    0x20e63ed: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e63f2: mov    DWORD PTR [rsp+0x4],eax
    0x20e63f6: lea    rsi,[rsp+0x4]
    0x20e63fb: mov    rdi,rbp
    0x20e63fe: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6403: mov    rcx,QWORD PTR [rip+0x1a287a6]        # 3b0ebb0 <GameCore::AI::AI_GrantBuilding-0xf0de8>
    0x20e640a: mov    QWORD PTR [rax],rcx
    0x20e640d: lea    rdi,[rip+0xd2d514]        # 2e13928 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e78>
    0x20e6414: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6419: mov    DWORD PTR [rsp+0x4],eax
    0x20e641d: lea    rsi,[rsp+0x4]
    0x20e6422: mov    rdi,rbp
    0x20e6425: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e642a: mov    rcx,QWORD PTR [rip+0x1a35657]        # 3b1ba88 <GameCore::AI::AI_GrantInfluenceWonder-0xe3f18>
    0x20e6431: mov    QWORD PTR [rax],rcx
    0x20e6434: lea    rdi,[rip+0xd2d51c]        # 2e13957 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea7>
    0x20e643b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6440: mov    DWORD PTR [rsp+0x4],eax
    0x20e6444: lea    rsi,[rsp+0x4]
    0x20e6449: mov    rdi,rbp
    0x20e644c: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6451: mov    rcx,QWORD PTR [rip+0x1a38468]        # 3b1e8c0 <GameCore::AI::AI_GrantCityYield-0xe10e8>
    0x20e6458: mov    QWORD PTR [rax],rcx
    0x20e645b: lea    rdi,[rip+0xd2d527]        # 2e13989 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ed9>
    0x20e6462: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6467: mov    DWORD PTR [rsp+0x4],eax
    0x20e646b: lea    rsi,[rsp+0x4]
    0x20e6470: mov    rdi,rbp
    0x20e6473: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6478: mov    rcx,QWORD PTR [rip+0x1a2a3e1]        # 3b10860 <GameCore::AI::AI_GrantCombatAdjacency-0xef150>
    0x20e647f: mov    QWORD PTR [rax],rcx
    0x20e6482: lea    rdi,[rip+0xd2d51e]        # 2e139a7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ef7>
    0x20e6489: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e648e: mov    DWORD PTR [rsp+0x4],eax
    0x20e6492: lea    rsi,[rsp+0x4]
    0x20e6497: mov    rdi,rbp
    0x20e649a: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e649f: mov    rcx,QWORD PTR [rip+0x1a37e5a]        # 3b1e300 <GameCore::AI::AI_GrantGreatPerson-0xe16c8>
    0x20e64a6: mov    QWORD PTR [rax],rcx
    0x20e64a9: lea    rdi,[rip+0xd2d51f]        # 2e139cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f1f>
    0x20e64b0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e64b5: mov    DWORD PTR [rsp+0x4],eax
    0x20e64b9: lea    rsi,[rsp+0x4]
    0x20e64be: mov    rdi,rbp
    0x20e64c1: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e64c6: mov    rcx,QWORD PTR [rip+0x1a2b25b]        # 3b11728 <GameCore::AI::AI_GrantFreeResourceExtraction-0xee2a8>
    0x20e64cd: mov    QWORD PTR [rax],rcx
    0x20e64d0: lea    rdi,[rip+0xd2d51d]        # 2e139f4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f44>
    0x20e64d7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e64dc: mov    DWORD PTR [rsp+0x4],eax
    0x20e64e0: lea    rsi,[rsp+0x4]
    0x20e64e5: mov    rdi,rbp
    0x20e64e8: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e64ed: mov    rcx,QWORD PTR [rip+0x1a3ae4c]        # 3b21340 <GameCore::AI::AI_GrantFreeResourceVisibility-0xde698>
    0x20e64f4: mov    QWORD PTR [rax],rcx
    0x20e64f7: lea    rdi,[rip+0xd2d51c]        # 2e13a1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f6a>
    0x20e64fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6503: mov    DWORD PTR [rsp+0x4],eax
    0x20e6507: lea    rsi,[rsp+0x4]
    0x20e650c: mov    rdi,rbp
    0x20e650f: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6514: mov    rcx,QWORD PTR [rip+0x1a33c85]        # 3b1a1a0 <GameCore::AI::AI_GrantInfluenceToken-0xe5840>
    0x20e651b: mov    QWORD PTR [rax],rcx
    0x20e651e: lea    rdi,[rip+0xd2d512]        # 2e13a37 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f87>
    0x20e6525: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e652a: mov    DWORD PTR [rsp+0x4],eax
    0x20e652e: lea    rsi,[rsp+0x4]
    0x20e6533: mov    rdi,rbp
    0x20e6536: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e653b: mov    rcx,QWORD PTR [rip+0x1a2503e]        # 3b0b580 <GameCore::AI::AI_GrantFaithFromHarvest-0xf4440>
    0x20e6542: mov    QWORD PTR [rax],rcx
    0x20e6545: lea    rdi,[rip+0xd2d512]        # 2e13a5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fae>
    0x20e654c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6551: mov    DWORD PTR [rsp+0x4],eax
    0x20e6555: lea    rsi,[rsp+0x4]
    0x20e655a: mov    rdi,rbp
    0x20e655d: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6562: mov    rcx,QWORD PTR [rip+0x1a2b7f7]        # 3b11d60 <GameCore::AI::AI_GrantFaithFromFeature-0xedc58>
    0x20e6569: mov    QWORD PTR [rax],rcx
    0x20e656c: lea    rdi,[rip+0xd2d519]        # 2e13a8c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fdc>
    0x20e6573: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6578: mov    DWORD PTR [rsp+0x4],eax
    0x20e657c: lea    rsi,[rsp+0x4]
    0x20e6581: mov    rdi,rbp
    0x20e6584: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6589: mov    rcx,QWORD PTR [rip+0x1a21830]        # 3b07dc0 <GameCore::AI::AI_GrantTechBoost-0xf7c30>
    0x20e6590: mov    QWORD PTR [rax],rcx
    0x20e6593: lea    rdi,[rip+0xd2d51e]        # 2e13ab8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2008>
    0x20e659a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e659f: mov    DWORD PTR [rsp+0x4],eax
    0x20e65a3: lea    rsi,[rsp+0x4]
    0x20e65a8: mov    rdi,rbp
    0x20e65ab: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e65b0: mov    rcx,QWORD PTR [rip+0x1a2e951]        # 3b14f08 <GameCore::AI::AI_GrantCivicBoost-0xeaae0>
    0x20e65b7: mov    QWORD PTR [rax],rcx
    0x20e65ba: lea    rdi,[rip+0xd2d51e]        # 2e13adf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x202f>
    0x20e65c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e65c6: mov    DWORD PTR [rsp+0x4],eax
    0x20e65ca: lea    rsi,[rsp+0x4]
    0x20e65cf: mov    rdi,rbp
    0x20e65d2: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e65d7: mov    rcx,QWORD PTR [rip+0x1a368d2]        # 3b1ceb0 <GameCore::AI::AI_GrantSpy-0xe2b48>
    0x20e65de: mov    QWORD PTR [rax],rcx
    0x20e65e1: lea    rdi,[rip+0xd2d508]        # 2e13af0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2040>
    0x20e65e8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e65ed: mov    DWORD PTR [rsp+0x4],eax
    0x20e65f1: lea    rsi,[rsp+0x4]
    0x20e65f6: mov    rdi,rbp
    0x20e65f9: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e65fe: mov    rcx,QWORD PTR [rip+0x1a30a5b]        # 3b17060 <GameCore::AI::AI_GrantUnit-0xe89a0>
    0x20e6605: mov    QWORD PTR [rax],rcx
    0x20e6608: lea    rdi,[rip+0xd2d4fb]        # 2e13b0a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x205a>
    0x20e660f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6614: mov    DWORD PTR [rsp+0x4],eax
    0x20e6618: lea    rsi,[rsp+0x4]
    0x20e661d: mov    rdi,rbp
    0x20e6620: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6625: mov    rcx,QWORD PTR [rip+0x1a363f4]        # 3b1ca20 <GameCore::AI::AI_GrantYield-0xe2fe8>
    0x20e662c: mov    QWORD PTR [rax],rcx
    0x20e662f: lea    rdi,[rip+0xd2d4e7]        # 2e13b1d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x206d>
    0x20e6636: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e663b: mov    DWORD PTR [rsp+0x4],eax
    0x20e663f: lea    rsi,[rsp+0x4]
    0x20e6644: mov    rdi,rbp
    0x20e6647: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e664c: mov    rcx,QWORD PTR [rip+0x1a27f2d]        # 3b0e580 <GameCore::AI::AI_GrantYieldFromYieldRate-0xf1490>
    0x20e6653: mov    QWORD PTR [rax],rcx
    0x20e6656: lea    rdi,[rip+0xd2d4ef]        # 2e13b4c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x209c>
    0x20e665d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6662: mov    DWORD PTR [rsp+0x4],eax
    0x20e6666: lea    rsi,[rsp+0x4]
    0x20e666b: mov    rdi,rbp
    0x20e666e: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6673: mov    rcx,QWORD PTR [rip+0x1a3700e]        # 3b1d688 <GameCore::AI::AI_MountainTunnel-0xe23b0>
    0x20e667a: mov    QWORD PTR [rax],rcx
    0x20e667d: lea    rdi,[rip+0xd2d4df]        # 2e13b63 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20b3>
    0x20e6684: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6689: mov    DWORD PTR [rsp+0x4],eax
    0x20e668d: lea    rsi,[rsp+0x4]
    0x20e6692: mov    rdi,rbp
    0x20e6695: call   1fa0500 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e669a: mov    rcx,QWORD PTR [rip+0x1a23e6f]        # 3b0a510 <GameCore::AI::AI_TerrainAdjacency-0xf5530>
    0x20e66a1: mov    QWORD PTR [rax],rcx
    0x20e66a4: lea    rdi,[rip+0xd2d4d1]        # 2e13b7c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20cc>
    0x20e66ab: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e66b0: mov    DWORD PTR [rsp+0x4],eax
    0x20e66b4: lea    rsi,[rsp+0x4]
    0x20e66b9: mov    rdi,r14
    0x20e66bc: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e66c1: mov    rcx,QWORD PTR [rip+0x1a27358]        # 3b0da20 <GameCore::AI::AI_AllCapitalCities-0xf18b0>
    0x20e66c8: mov    QWORD PTR [rax],rcx
    0x20e66cb: lea    rdi,[rip+0xd2d4c8]        # 2e13b9a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20ea>
    0x20e66d2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e66d7: mov    DWORD PTR [rsp+0x4],eax
    0x20e66db: lea    rsi,[rsp+0x4]
    0x20e66e0: mov    rdi,r14
    0x20e66e3: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e66e8: mov    rcx,QWORD PTR [rip+0x1a2c2c9]        # 3b129b8 <GameCore::AI::AI_AllCapitalDistricts-0xec920>
    0x20e66ef: mov    QWORD PTR [rax],rcx
    0x20e66f2: lea    rdi,[rip+0xd2d4c2]        # 2e13bbb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x210b>
    0x20e66f9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e66fe: mov    DWORD PTR [rsp+0x4],eax
    0x20e6702: lea    rsi,[rsp+0x4]
    0x20e6707: mov    rdi,r14
    0x20e670a: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e670f: mov    rcx,QWORD PTR [rip+0x1a33b82]        # 3b1a298 <GameCore::AI::AI_AllCities-0xe5048>
    0x20e6716: mov    QWORD PTR [rax],rcx
    0x20e6719: lea    rdi,[rip+0xd2d4b1]        # 2e13bd1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2121>
    0x20e6720: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6725: mov    DWORD PTR [rsp+0x4],eax
    0x20e6729: lea    rsi,[rsp+0x4]
    0x20e672e: mov    rdi,r14
    0x20e6731: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6736: mov    rcx,QWORD PTR [rip+0x1a31063]        # 3b177a0 <GameCore::AI::AI_AllPlayers-0xe7b50>
    0x20e673d: mov    QWORD PTR [rax],rcx
    0x20e6740: lea    rdi,[rip+0xd2d4a1]        # 2e13be8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2138>
    0x20e6747: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e674c: mov    DWORD PTR [rsp+0x4],eax
    0x20e6750: lea    rsi,[rsp+0x4]
    0x20e6755: mov    rdi,r14
    0x20e6758: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e675d: mov    rcx,QWORD PTR [rip+0x1a36f04]        # 3b1d668 <GameCore::AI::AI_AllUnits-0xe1c90>
    0x20e6764: mov    QWORD PTR [rax],rcx
    0x20e6767: lea    rdi,[rip+0xd2d48f]        # 2e13bfd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x214d>
    0x20e676e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6773: mov    DWORD PTR [rsp+0x4],eax
    0x20e6777: lea    rsi,[rsp+0x4]
    0x20e677c: mov    rdi,r14
    0x20e677f: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6784: mov    rcx,QWORD PTR [rip+0x1a2f2bd]        # 3b15a48 <GameCore::AI::AI_AllianceCities-0xe98b8>
    0x20e678b: mov    QWORD PTR [rax],rcx
    0x20e678e: lea    rdi,[rip+0xd2d483]        # 2e13c18 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2168>
    0x20e6795: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e679a: mov    DWORD PTR [rsp+0x4],eax
    0x20e679e: lea    rsi,[rsp+0x4]
    0x20e67a3: mov    rdi,r14
    0x20e67a6: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e67ab: mov    rcx,QWORD PTR [rip+0x1a37bbe]        # 3b1e370 <GameCore::AI::AI_AllianceCombats-0xe0f98>
    0x20e67b2: mov    QWORD PTR [rax],rcx
    0x20e67b5: lea    rdi,[rip+0xd2d478]        # 2e13c34 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2184>
    0x20e67bc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e67c1: mov    DWORD PTR [rsp+0x4],eax
    0x20e67c5: lea    rsi,[rsp+0x4]
    0x20e67ca: mov    rdi,r14
    0x20e67cd: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e67d2: mov    rcx,QWORD PTR [rip+0x1a23e27]        # 3b0a600 <GameCore::AI::AI_AlliancePlayers-0xf4d10>
    0x20e67d9: mov    QWORD PTR [rax],rcx
    0x20e67dc: lea    rdi,[rip+0xd2d46d]        # 2e13c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21a0>
    0x20e67e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e67e8: mov    DWORD PTR [rsp+0x4],eax
    0x20e67ec: lea    rsi,[rsp+0x4]
    0x20e67f1: mov    rdi,r14
    0x20e67f4: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e67f9: mov    rcx,QWORD PTR [rip+0x1a34640]        # 3b1ae40 <GameCore::AI::AI_AllianceTrainedUnits-0xe44d8>
    0x20e6800: mov    QWORD PTR [rax],rcx
    0x20e6803: lea    rdi,[rip+0xd2d468]        # 2e13c72 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21c2>
    0x20e680a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e680f: mov    DWORD PTR [rsp+0x4],eax
    0x20e6813: lea    rsi,[rsp+0x4]
    0x20e6818: mov    rdi,r14
    0x20e681b: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6820: mov    rcx,QWORD PTR [rip+0x1a2ccc9]        # 3b134f0 <GameCore::AI::AI_AllianceTradeRoutes-0xebe30>
    0x20e6827: mov    QWORD PTR [rax],rcx
    0x20e682a: lea    rdi,[rip+0xd2d461]        # 2e13c92 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e2>
    0x20e6831: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6836: mov    DWORD PTR [rsp+0x4],eax
    0x20e683a: lea    rsi,[rsp+0x4]
    0x20e683f: mov    rdi,r14
    0x20e6842: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6847: mov    rcx,QWORD PTR [rip+0x1a27dea]        # 3b0e638 <GameCore::AI::AI_AllianceUnits-0xf0cf0>
    0x20e684e: mov    QWORD PTR [rax],rcx
    0x20e6851: lea    rdi,[rip+0xd2d454]        # 2e13cac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21fc>
    0x20e6858: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e685d: mov    DWORD PTR [rsp+0x4],eax
    0x20e6861: lea    rsi,[rsp+0x4]
    0x20e6866: mov    rdi,r14
    0x20e6869: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e686e: mov    rcx,QWORD PTR [rip+0x1a344ab]        # 3b1ad20 <GameCore::AI::AI_CityDistricts-0xe4610>
    0x20e6875: mov    QWORD PTR [rax],rcx
    0x20e6878: lea    rdi,[rip+0xd2d447]        # 2e13cc6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2216>
    0x20e687f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6884: mov    DWORD PTR [rsp+0x4],eax
    0x20e6888: lea    rsi,[rsp+0x4]
    0x20e688d: mov    rdi,r14
    0x20e6890: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6895: mov    rcx,QWORD PTR [rip+0x1a203e4]        # 3b06c80 <GameCore::AI::AI_CityPlots-0xf86b8>
    0x20e689c: mov    QWORD PTR [rax],rcx
    0x20e689f: lea    rdi,[rip+0xd2d43c]        # 2e13ce2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2232>
    0x20e68a6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e68ab: mov    DWORD PTR [rsp+0x4],eax
    0x20e68af: lea    rsi,[rsp+0x4]
    0x20e68b4: mov    rdi,r14
    0x20e68b7: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e68bc: mov    rcx,QWORD PTR [rip+0x1a1f85d]        # 3b06120 <GameCore::AI::AI_CityTrainedUnits-0xf9220>
    0x20e68c3: mov    QWORD PTR [rax],rcx
    0x20e68c6: lea    rdi,[rip+0xd2d433]        # 2e13d00 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2250>
    0x20e68cd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e68d2: mov    DWORD PTR [rsp+0x4],eax
    0x20e68d6: lea    rsi,[rsp+0x4]
    0x20e68db: mov    rdi,r14
    0x20e68de: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e68e3: mov    rcx,QWORD PTR [rip+0x1a36086]        # 3b1c970 <GameCore::AI::AI_MajorMinorPlayers-0xe29d8>
    0x20e68ea: mov    QWORD PTR [rax],rcx
    0x20e68ed: lea    rdi,[rip+0xd2d42b]        # 2e13d1f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x226f>
    0x20e68f4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e68f9: mov    DWORD PTR [rsp+0x4],eax
    0x20e68fd: lea    rsi,[rsp+0x4]
    0x20e6902: mov    rdi,r14
    0x20e6905: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e690a: mov    rcx,QWORD PTR [rip+0x1a2050f]        # 3b06e20 <GameCore::AI::AI_MajorPlayers-0xf8530>
    0x20e6911: mov    QWORD PTR [rax],rcx
    0x20e6914: lea    rdi,[rip+0xd2d41d]        # 2e13d38 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2288>
    0x20e691b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6920: mov    DWORD PTR [rsp+0x4],eax
    0x20e6924: lea    rsi,[rsp+0x4]
    0x20e6929: mov    rdi,r14
    0x20e692c: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6931: mov    rcx,QWORD PTR [rip+0x1a21900]        # 3b08238 <GameCore::AI::AI_MinorPlayers-0xf7120>
    0x20e6938: mov    QWORD PTR [rax],rcx
    0x20e693b: lea    rdi,[rip+0xd2d40f]        # 2e13d51 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22a1>
    0x20e6942: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6947: mov    DWORD PTR [rsp+0x4],eax
    0x20e694b: lea    rsi,[rsp+0x4]
    0x20e6950: mov    rdi,r14
    0x20e6953: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6958: mov    rcx,QWORD PTR [rip+0x1a288d9]        # 3b0f238 <GameCore::AI::AI_Owner-0xf0128>
    0x20e695f: mov    QWORD PTR [rax],rcx
    0x20e6962: lea    rdi,[rip+0xd2d3f9]        # 2e13d62 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22b2>
    0x20e6969: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e696e: mov    DWORD PTR [rsp+0x4],eax
    0x20e6972: lea    rsi,[rsp+0x4]
    0x20e6977: mov    rdi,r14
    0x20e697a: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e697f: mov    rcx,QWORD PTR [rip+0x1a1f6f2]        # 3b06078 <GameCore::AI::AI_PlayerCapitalCity-0xf92f0>
    0x20e6986: mov    QWORD PTR [rax],rcx
    0x20e6989: lea    rdi,[rip+0xd2d3f1]        # 2e13d81 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22d1>
    0x20e6990: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6995: mov    DWORD PTR [rsp+0x4],eax
    0x20e6999: lea    rsi,[rsp+0x4]
    0x20e699e: mov    rdi,r14
    0x20e69a1: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e69a6: mov    rcx,QWORD PTR [rip+0x1a2ef3b]        # 3b158e8 <GameCore::AI::AI_PlayerCapitalDistricts-0xe9a88>
    0x20e69ad: mov    QWORD PTR [rax],rcx
    0x20e69b0: lea    rdi,[rip+0xd2d3ee]        # 2e13da5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22f5>
    0x20e69b7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e69bc: mov    DWORD PTR [rsp+0x4],eax
    0x20e69c0: lea    rsi,[rsp+0x4]
    0x20e69c5: mov    rdi,r14
    0x20e69c8: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e69cd: mov    rcx,QWORD PTR [rip+0x1a1f934]        # 3b06308 <GameCore::AI::AI_PlayerCities-0xf9070>
    0x20e69d4: mov    QWORD PTR [rax],rcx
    0x20e69d7: lea    rdi,[rip+0xd2d3e0]        # 2e13dbe <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x230e>
    0x20e69de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e69e3: mov    DWORD PTR [rsp+0x4],eax
    0x20e69e7: lea    rsi,[rsp+0x4]
    0x20e69ec: mov    rdi,r14
    0x20e69ef: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e69f4: mov    rcx,QWORD PTR [rip+0x1a35b75]        # 3b1c570 <GameCore::AI::AI_PlayerDistricts-0xe2e10>
    0x20e69fb: mov    QWORD PTR [rax],rcx
    0x20e69fe: lea    rdi,[rip+0xd2d3d5]        # 2e13dda <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x232a>
    0x20e6a05: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6a0a: mov    DWORD PTR [rsp+0x4],eax
    0x20e6a0e: lea    rsi,[rsp+0x4]
    0x20e6a13: mov    rdi,r14
    0x20e6a16: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6a1b: mov    rcx,QWORD PTR [rip+0x1a24f0e]        # 3b0b930 <GameCore::AI::AI_PlayerPlotYields-0xf3a58>
    0x20e6a22: mov    QWORD PTR [rax],rcx
    0x20e6a25: lea    rdi,[rip+0xd2d3cc]        # 2e13df8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2348>
    0x20e6a2c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6a31: mov    DWORD PTR [rsp+0x4],eax
    0x20e6a35: lea    rsi,[rsp+0x4]
    0x20e6a3a: mov    rdi,r14
    0x20e6a3d: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6a42: mov    rcx,QWORD PTR [rip+0x1a37d87]        # 3b1e7d0 <GameCore::AI::AI_PlayerUnits-0xe0bc0>
    0x20e6a49: mov    QWORD PTR [rax],rcx
    0x20e6a4c: lea    rdi,[rip+0xd2d3bd]        # 2e13e10 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2360>
    0x20e6a53: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6a58: mov    DWORD PTR [rsp+0x4],eax
    0x20e6a5c: lea    rsi,[rsp+0x4]
    0x20e6a61: mov    rdi,r14
    0x20e6a64: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6a69: mov    rcx,QWORD PTR [rip+0x1a2b7c0]        # 3b12230 <GameCore::AI::AI_SinglePlotYields-0xed168>
    0x20e6a70: mov    QWORD PTR [rax],rcx
    0x20e6a73: lea    rdi,[rip+0xd2d3b4]        # 2e13e2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x237e>
    0x20e6a7a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6a7f: mov    DWORD PTR [rsp+0x4],eax
    0x20e6a83: lea    rsi,[rsp+0x4]
    0x20e6a88: mov    rdi,r14
    0x20e6a8b: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6a90: mov    rcx,QWORD PTR [rip+0x1a21a01]        # 3b08498 <GameCore::AI::AI_UnitCombat-0xf6f08>
    0x20e6a97: mov    QWORD PTR [rax],rcx
    0x20e6a9a: lea    rdi,[rip+0xd2d3a4]        # 2e13e45 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2395>
    0x20e6aa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6aa6: mov    DWORD PTR [rsp+0x4],eax
    0x20e6aaa: lea    rsi,[rsp+0x4]
    0x20e6aaf: mov    rdi,r14
    0x20e6ab2: call   1e9c2f0 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6ab7: mov    rcx,QWORD PTR [rip+0x1a2f07a]        # 3b15b38 <GameCore::AI::AI_UnitNearestCity-0xe9870>
    0x20e6abe: mov    QWORD PTR [rax],rcx
    0x20e6ac1: lea    rdi,[rip+0xd2d39a]        # 2e13e62 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x23b2>
    0x20e6ac8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6acd: mov    DWORD PTR [rsp+0x4],eax
    0x20e6ad1: lea    rsi,[rsp+0x4]
    0x20e6ad6: mov    rdi,r15
    0x20e6ad9: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6ade: mov    rcx,QWORD PTR [rip+0x1a30d0b]        # 3b177f0 <GameCore::AI::AI_AlwaysMet-0xe8258>
    0x20e6ae5: mov    QWORD PTR [rax],rcx
    0x20e6ae8: lea    rdi,[rip+0xd2d38a]        # 2e13e79 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x23c9>
    0x20e6aef: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6af4: mov    DWORD PTR [rsp+0x4],eax
    0x20e6af8: lea    rsi,[rsp+0x4]
    0x20e6afd: mov    rdi,r15
    0x20e6b00: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6b05: mov    rcx,QWORD PTR [rip+0x1a2ffb4]        # 3b16ac0 <GameCore::AI::AI_NeverMet-0xe8fa0>
    0x20e6b0c: mov    QWORD PTR [rax],rcx
    0x20e6b0f: lea    rdi,[rip+0xd2d379]        # 2e13e8f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x23df>
    0x20e6b16: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6b1b: mov    DWORD PTR [rsp+0x4],eax
    0x20e6b1f: lea    rsi,[rsp+0x4]
    0x20e6b24: mov    rdi,r15
    0x20e6b27: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6b2c: mov    rcx,QWORD PTR [rip+0x1a2893d]        # 3b0f470 <GameCore::AI::AI_IsMet-0xf05e0>
    0x20e6b33: mov    QWORD PTR [rax],rcx
    0x20e6b36: lea    rdi,[rip+0xd2d362]        # 2e13e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x23ef>
    0x20e6b3d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6b42: mov    DWORD PTR [rsp+0x4],eax
    0x20e6b46: lea    rsi,[rsp+0x4]
    0x20e6b4b: mov    rdi,r15
    0x20e6b4e: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6b53: mov    rcx,QWORD PTR [rip+0x1a38f36]        # 3b1fa90 <GameCore::AI::AI_IsNotMet-0xdffc8>
    0x20e6b5a: mov    QWORD PTR [rax],rcx
    0x20e6b5d: lea    rdi,[rip+0xdb6822]        # 2e9d386 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7c56>
    0x20e6b64: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6b69: mov    DWORD PTR [rsp+0x4],eax
    0x20e6b6d: lea    rsi,[rsp+0x4]
    0x20e6b72: mov    rdi,r15
    0x20e6b75: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6b7a: mov    rcx,QWORD PTR [rip+0x1a2aebf]        # 3b11a40 <GameCore::AI::AI_SetMet-0xee028>
    0x20e6b81: mov    QWORD PTR [rax],rcx
    0x20e6b84: lea    rdi,[rip+0xd2d328]        # 2e13eb3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2403>
    0x20e6b8b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6b90: mov    DWORD PTR [rsp+0x4],eax
    0x20e6b94: lea    rsi,[rsp+0x4]
    0x20e6b99: mov    rdi,r15
    0x20e6b9c: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6ba1: mov    rcx,QWORD PTR [rip+0x1a2e6f0]        # 3b15298 <GameCore::AI::AI_CityHasPantheon-0xea810>
    0x20e6ba8: mov    QWORD PTR [rax],rcx
    0x20e6bab: lea    rdi,[rip+0xd2d323]        # 2e13ed5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2425>
    0x20e6bb2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6bb7: mov    DWORD PTR [rsp+0x4],eax
    0x20e6bbb: lea    rsi,[rsp+0x4]
    0x20e6bc0: mov    rdi,r15
    0x20e6bc3: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6bc8: mov    rcx,QWORD PTR [rip+0x1a36c09]        # 3b1d7d8 <GameCore::AI::AI_CityHasReligion-0xe22d8>
    0x20e6bcf: mov    QWORD PTR [rax],rcx
    0x20e6bd2: lea    rdi,[rip+0xd2d31e]        # 2e13ef7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2447>
    0x20e6bd9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6bde: mov    DWORD PTR [rsp+0x4],eax
    0x20e6be2: lea    rsi,[rsp+0x4]
    0x20e6be7: mov    rdi,r15
    0x20e6bea: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6bef: mov    rcx,QWORD PTR [rip+0x1a29382]        # 3b0ff78 <GameCore::AI::AI_CityHasBuilding-0xefaf8>
    0x20e6bf6: mov    QWORD PTR [rax],rcx
    0x20e6bf9: lea    rdi,[rip+0xd2d315]        # 2e13f15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2465>
    0x20e6c00: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6c05: mov    DWORD PTR [rsp+0x4],eax
    0x20e6c09: lea    rsi,[rsp+0x4]
    0x20e6c0e: mov    rdi,r15
    0x20e6c11: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6c16: mov    rcx,QWORD PTR [rip+0x1a317d3]        # 3b183f0 <GameCore::AI::AI_CityHasDistrict-0xe7688>
    0x20e6c1d: mov    QWORD PTR [rax],rcx
    0x20e6c20: lea    rdi,[rip+0xd2d30c]        # 2e13f33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2483>
    0x20e6c27: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6c2c: mov    DWORD PTR [rsp+0x4],eax
    0x20e6c30: lea    rsi,[rsp+0x4]
    0x20e6c35: mov    rdi,r15
    0x20e6c38: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6c3d: mov    rcx,QWORD PTR [rip+0x1a23244]        # 3b09e88 <GameCore::AI::AI_CityHasDistricts-0xf5bf8>
    0x20e6c44: mov    QWORD PTR [rax],rcx
    0x20e6c47: lea    rdi,[rip+0xd2d310]        # 2e13f5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24ae>
    0x20e6c4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6c53: mov    DWORD PTR [rsp+0x4],eax
    0x20e6c57: lea    rsi,[rsp+0x4]
    0x20e6c5c: mov    rdi,r15
    0x20e6c5f: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6c64: mov    rcx,QWORD PTR [rip+0x1a2354d]        # 3b0a1b8 <GameCore::AI::AI_CityHasGarrison-0xf58d0>
    0x20e6c6b: mov    QWORD PTR [rax],rcx
    0x20e6c6e: lea    rdi,[rip+0xd2d30c]        # 2e13f81 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24d1>
    0x20e6c75: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6c7a: mov    DWORD PTR [rsp+0x4],eax
    0x20e6c7e: lea    rsi,[rsp+0x4]
    0x20e6c83: mov    rdi,r15
    0x20e6c86: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6c8b: mov    rcx,QWORD PTR [rip+0x1a2ad4e]        # 3b119e0 <GameCore::AI::AI_CityHasGovernor-0xee0b0>
    0x20e6c92: mov    QWORD PTR [rax],rcx
    0x20e6c95: lea    rdi,[rip+0xd2d303]        # 2e13f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24ef>
    0x20e6c9c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6ca1: mov    DWORD PTR [rsp+0x4],eax
    0x20e6ca5: lea    rsi,[rsp+0x4]
    0x20e6caa: mov    rdi,r15
    0x20e6cad: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6cb2: mov    rcx,QWORD PTR [rip+0x1a3766f]        # 3b1e328 <GameCore::AI::AI_CityHasGoodDistrict-0xe1770>
    0x20e6cb9: mov    QWORD PTR [rax],rcx
    0x20e6cbc: lea    rdi,[rip+0xd2d309]        # 2e13fcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x251c>
    0x20e6cc3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6cc8: mov    DWORD PTR [rsp+0x4],eax
    0x20e6ccc: lea    rsi,[rsp+0x4]
    0x20e6cd1: mov    rdi,r15
    0x20e6cd4: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6cd9: mov    rcx,QWORD PTR [rip+0x1a2f2b8]        # 3b15f98 <GameCore::AI::AI_CityHasPopulation-0xe9b08>
    0x20e6ce0: mov    QWORD PTR [rax],rcx
    0x20e6ce3: lea    rdi,[rip+0xd2d304]        # 2e13fee <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x253e>
    0x20e6cea: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6cef: mov    DWORD PTR [rsp+0x4],eax
    0x20e6cf3: lea    rsi,[rsp+0x4]
    0x20e6cf8: mov    rdi,r15
    0x20e6cfb: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6d00: mov    rcx,QWORD PTR [rip+0x1a3a0c1]        # 3b20dc8 <GameCore::AI::AI_CityIsOwnerCapitalContinent-0xdecf0>
    0x20e6d07: mov    QWORD PTR [rax],rcx
    0x20e6d0a: lea    rdi,[rip+0xd2d309]        # 2e1401a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x256a>
    0x20e6d11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6d16: mov    DWORD PTR [rsp+0x4],eax
    0x20e6d1a: lea    rsi,[rsp+0x4]
    0x20e6d1f: mov    rdi,r15
    0x20e6d22: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6d27: mov    rcx,QWORD PTR [rip+0x1a32b8a]        # 3b198b8 <GameCore::AI::AI_CombatType-0xe6208>
    0x20e6d2e: mov    QWORD PTR [rax],rcx
    0x20e6d31: lea    rdi,[rip+0xd2d302]        # 2e1403a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x258a>
    0x20e6d38: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6d3d: mov    DWORD PTR [rsp+0x4],eax
    0x20e6d41: lea    rsi,[rsp+0x4]
    0x20e6d46: mov    rdi,r15
    0x20e6d49: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6d4e: mov    rcx,QWORD PTR [rip+0x1a31c5b]        # 3b189b0 <GameCore::AI::AI_DeclaredFriend-0xe7118>
    0x20e6d55: mov    QWORD PTR [rax],rcx
    0x20e6d58: lea    rdi,[rip+0xd2d2f7]        # 2e14056 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x25a6>
    0x20e6d5f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6d64: mov    DWORD PTR [rsp+0x4],eax
    0x20e6d68: lea    rsi,[rsp+0x4]
    0x20e6d6d: mov    rdi,r15
    0x20e6d70: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6d75: mov    rcx,QWORD PTR [rip+0x1a31c4c]        # 3b189c8 <GameCore::AI::AI_Delegation-0xe7110>
    0x20e6d7c: mov    QWORD PTR [rax],rcx
    0x20e6d7f: lea    rdi,[rip+0xd2d2e7]        # 2e1406d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x25bd>
    0x20e6d86: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6d8b: mov    DWORD PTR [rsp+0x4],eax
    0x20e6d8f: lea    rsi,[rsp+0x4]
    0x20e6d94: mov    rdi,r15
    0x20e6d97: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6d9c: mov    rcx,QWORD PTR [rip+0x1a328ed]        # 3b19690 <GameCore::AI::AI_DistrictMatches-0xe6450>
    0x20e6da3: mov    QWORD PTR [rax],rcx
    0x20e6da6: lea    rdi,[rip+0xd2d2e2]        # 2e1408f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x25df>
    0x20e6dad: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6db2: mov    DWORD PTR [rsp+0x4],eax
    0x20e6db6: lea    rsi,[rsp+0x4]
    0x20e6dbb: mov    rdi,r15
    0x20e6dbe: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6dc3: mov    rcx,QWORD PTR [rip+0x1a2c7c6]        # 3b13590 <GameCore::AI::AI_Denounced-0xec558>
    0x20e6dca: mov    QWORD PTR [rax],rcx
    0x20e6dcd: lea    rdi,[rip+0xd2d2d1]        # 2e140a5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x25f5>
    0x20e6dd4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6dd9: mov    DWORD PTR [rsp+0x4],eax
    0x20e6ddd: lea    rsi,[rsp+0x4]
    0x20e6de2: mov    rdi,r15
    0x20e6de5: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6dea: mov    rcx,QWORD PTR [rip+0x1a2baf7]        # 3b128e8 <GameCore::AI::AI_FriendlyMeeting-0xed1e8>
    0x20e6df1: mov    QWORD PTR [rax],rcx
    0x20e6df4: lea    rdi,[rip+0xd2d2cb]        # 2e140c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2616>
    0x20e6dfb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6e00: mov    DWORD PTR [rsp+0x4],eax
    0x20e6e04: lea    rsi,[rsp+0x4]
    0x20e6e09: mov    rdi,r15
    0x20e6e0c: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6e11: mov    rcx,QWORD PTR [rip+0x1a35eb0]        # 3b1ccc8 <GameCore::AI::AI_NearBorder-0xe2e28>
    0x20e6e18: mov    QWORD PTR [rax],rcx
    0x20e6e1b: lea    rdi,[rip+0xd2d2c4]        # 2e140e6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2636>
    0x20e6e22: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6e27: mov    DWORD PTR [rsp+0x4],eax
    0x20e6e2b: lea    rsi,[rsp+0x4]
    0x20e6e30: mov    rdi,r15
    0x20e6e33: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6e38: mov    rcx,QWORD PTR [rip+0x1a38a19]        # 3b1f858 <GameCore::AI::AI_OpponentIsBarbarian-0xe02a0>
    0x20e6e3f: mov    QWORD PTR [rax],rcx
    0x20e6e42: lea    rdi,[rip+0xd2d2bf]        # 2e14108 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2658>
    0x20e6e49: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6e4e: mov    DWORD PTR [rsp+0x4],eax
    0x20e6e52: lea    rsi,[rsp+0x4]
    0x20e6e57: mov    rdi,r15
    0x20e6e5a: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6e5f: mov    rcx,QWORD PTR [rip+0x1a2d35a]        # 3b141c0 <GameCore::AI::AI_OpponentIsDistrict-0xeb940>
    0x20e6e66: mov    QWORD PTR [rax],rcx
    0x20e6e69: lea    rdi,[rip+0xd2d2b9]        # 2e14129 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2679>
    0x20e6e70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6e75: mov    DWORD PTR [rsp+0x4],eax
    0x20e6e79: lea    rsi,[rsp+0x4]
    0x20e6e7e: mov    rdi,r15
    0x20e6e81: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6e86: mov    rcx,QWORD PTR [rip+0x1a343ab]        # 3b1b238 <GameCore::AI::AI_OpponentIsFortified-0xe48d0>
    0x20e6e8d: mov    QWORD PTR [rax],rcx
    0x20e6e90: lea    rdi,[rip+0xd2d2b4]        # 2e1414b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x269b>
    0x20e6e97: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6e9c: mov    DWORD PTR [rsp+0x4],eax
    0x20e6ea0: lea    rsi,[rsp+0x4]
    0x20e6ea5: mov    rdi,r15
    0x20e6ea8: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6ead: mov    rcx,QWORD PTR [rip+0x1a2918c]        # 3b10040 <GameCore::AI::AI_OpponentPromotionClass-0xefad0>
    0x20e6eb4: mov    QWORD PTR [rax],rcx
    0x20e6eb7: lea    rdi,[rip+0xd2d2bf]        # 2e1417d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x26cd>
    0x20e6ebe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6ec3: mov    DWORD PTR [rsp+0x4],eax
    0x20e6ec7: lea    rsi,[rsp+0x4]
    0x20e6ecc: mov    rdi,r15
    0x20e6ecf: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6ed4: mov    rcx,QWORD PTR [rip+0x1a3aa05]        # 3b218e0 <GameCore::AI::AI_OpponentUnit-0xde238>
    0x20e6edb: mov    QWORD PTR [rax],rcx
    0x20e6ede: lea    rdi,[rip+0xd2d2bf]        # 2e141a4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x26f4>
    0x20e6ee5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6eea: mov    DWORD PTR [rsp+0x4],eax
    0x20e6eee: lea    rsi,[rsp+0x4]
    0x20e6ef3: mov    rdi,r15
    0x20e6ef6: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6efb: mov    rcx,QWORD PTR [rip+0x1a2518e]        # 3b0c090 <GameCore::AI::AI_OpponentDomain-0xf3a90>
    0x20e6f02: mov    QWORD PTR [rax],rcx
    0x20e6f05: lea    rdi,[rip+0xd2d2c1]        # 2e141cd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x271d>
    0x20e6f0c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6f11: mov    DWORD PTR [rsp+0x4],eax
    0x20e6f15: lea    rsi,[rsp+0x4]
    0x20e6f1a: mov    rdi,r15
    0x20e6f1d: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6f22: mov    rcx,QWORD PTR [rip+0x1a24187]        # 3b0b0b0 <GameCore::AI::AI_PlayerAttacking-0xf4a78>
    0x20e6f29: mov    QWORD PTR [rax],rcx
    0x20e6f2c: lea    rdi,[rip+0xd2d2ba]        # 2e141ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x273d>
    0x20e6f33: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6f38: mov    DWORD PTR [rsp+0x4],eax
    0x20e6f3c: lea    rsi,[rsp+0x4]
    0x20e6f41: mov    rdi,r15
    0x20e6f44: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6f49: mov    rcx,QWORD PTR [rip+0x1a31948]        # 3b18898 <GameCore::AI::AI_PlayerAtPeace-0xe7298>
    0x20e6f50: mov    QWORD PTR [rax],rcx
    0x20e6f53: lea    rdi,[rip+0xd2d2b2]        # 2e1420c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x275c>
    0x20e6f5a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6f5f: mov    DWORD PTR [rsp+0x4],eax
    0x20e6f63: lea    rsi,[rsp+0x4]
    0x20e6f68: mov    rdi,r15
    0x20e6f6b: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6f70: mov    rcx,QWORD PTR [rip+0x1a28e69]        # 3b0fde0 <GameCore::AI::AI_PlayerIsBarbarian-0xefd58>
    0x20e6f77: mov    QWORD PTR [rax],rcx
    0x20e6f7a: lea    rdi,[rip+0xd2d2ab]        # 2e1422c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x277c>
    0x20e6f81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6f86: mov    DWORD PTR [rsp+0x4],eax
    0x20e6f8a: lea    rsi,[rsp+0x4]
    0x20e6f8f: mov    rdi,r15
    0x20e6f92: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6f97: mov    rcx,QWORD PTR [rip+0x1a22f22]        # 3b09ec0 <GameCore::AI::AI_PlayerIsMinorCiv-0xf5c80>
    0x20e6f9e: mov    QWORD PTR [rax],rcx
    0x20e6fa1: lea    rdi,[rip+0xd2d2a0]        # 2e14248 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2798>
    0x20e6fa8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6fad: mov    DWORD PTR [rsp+0x4],eax
    0x20e6fb1: lea    rsi,[rsp+0x4]
    0x20e6fb6: mov    rdi,r15
    0x20e6fb9: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6fbe: mov    rcx,QWORD PTR [rip+0x1a3a343]        # 3b21308 <GameCore::AI::AI_PlayerFoundedReligion-0xde840>
    0x20e6fc5: mov    QWORD PTR [rax],rcx
    0x20e6fc8: lea    rdi,[rip+0xd2d2a0]        # 2e1426f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x27bf>
    0x20e6fcf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6fd4: mov    DWORD PTR [rsp+0x4],eax
    0x20e6fd8: lea    rsi,[rsp+0x4]
    0x20e6fdd: mov    rdi,r15
    0x20e6fe0: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e6fe5: mov    rcx,QWORD PTR [rip+0x1a24e7c]        # 3b0be68 <GameCore::AI::AI_PlayerGaveInfluence-0xf3d48>
    0x20e6fec: mov    QWORD PTR [rax],rcx
    0x20e6fef: lea    rdi,[rip+0xd2d2a7]        # 2e1429d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x27ed>
    0x20e6ff6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e6ffb: mov    DWORD PTR [rsp+0x4],eax
    0x20e6fff: lea    rsi,[rsp+0x4]
    0x20e7004: mov    rdi,r15
    0x20e7007: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e700c: mov    rcx,QWORD PTR [rip+0x1a31b95]        # 3b18ba8 <GameCore::AI::AI_PlayerGaveMostInfluence-0xe7010>
    0x20e7013: mov    QWORD PTR [rax],rcx
    0x20e7016: lea    rdi,[rip+0xd2d2b3]        # 2e142d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2820>
    0x20e701d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7022: mov    DWORD PTR [rsp+0x4],eax
    0x20e7026: lea    rsi,[rsp+0x4]
    0x20e702b: mov    rdi,r15
    0x20e702e: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7033: mov    rcx,QWORD PTR [rip+0x1a2be56]        # 3b12e90 <GameCore::AI::AI_PlayerInGoldenAge-0xecd30>
    0x20e703a: mov    QWORD PTR [rax],rcx
    0x20e703d: lea    rdi,[rip+0xd2d2ae]        # 2e142f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2842>
    0x20e7044: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7049: mov    DWORD PTR [rsp+0x4],eax
    0x20e704d: lea    rsi,[rsp+0x4]
    0x20e7052: mov    rdi,r15
    0x20e7055: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e705a: mov    rcx,QWORD PTR [rip+0x1a2d50f]        # 3b14570 <GameCore::AI::AI_PlayerHasPantheon-0xeb658>
    0x20e7061: mov    QWORD PTR [rax],rcx
    0x20e7064: lea    rdi,[rip+0xd2d2a7]        # 2e14312 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2862>
    0x20e706b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7070: mov    DWORD PTR [rsp+0x4],eax
    0x20e7074: lea    rsi,[rsp+0x4]
    0x20e7079: mov    rdi,r15
    0x20e707c: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7081: mov    rcx,QWORD PTR [rip+0x1a35430]        # 3b1c4b8 <GameCore::AI::AI_AdjacentDistrict-0xe3698>
    0x20e7088: mov    QWORD PTR [rax],rcx
    0x20e708b: lea    rdi,[rip+0xd2d2b0]        # 2e14342 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2892>
    0x20e7092: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7097: mov    DWORD PTR [rsp+0x4],eax
    0x20e709b: lea    rsi,[rsp+0x4]
    0x20e70a0: mov    rdi,r15
    0x20e70a3: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e70a8: mov    rcx,QWORD PTR [rip+0x1a2d191]        # 3b14240 <GameCore::AI::AI_AdjacentToCoast-0xeb918>
    0x20e70af: mov    QWORD PTR [rax],rcx
    0x20e70b2: lea    rdi,[rip+0xd2d2ac]        # 2e14365 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x28b5>
    0x20e70b9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e70be: mov    DWORD PTR [rsp+0x4],eax
    0x20e70c2: lea    rsi,[rsp+0x4]
    0x20e70c7: mov    rdi,r15
    0x20e70ca: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e70cf: mov    rcx,QWORD PTR [rip+0x1a24e9a]        # 3b0bf70 <GameCore::AI::AI_AdjacentToLake-0xf3bf0>
    0x20e70d6: mov    QWORD PTR [rax],rcx
    0x20e70d9: lea    rdi,[rip+0xd2d2a7]        # 2e14387 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x28d7>
    0x20e70e0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e70e5: mov    DWORD PTR [rsp+0x4],eax
    0x20e70e9: lea    rsi,[rsp+0x4]
    0x20e70ee: mov    rdi,r15
    0x20e70f1: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e70f6: mov    rcx,QWORD PTR [rip+0x1a38d0b]        # 3b1fe08 <GameCore::AI::AI_AdjacentFeature-0xdfd60>
    0x20e70fd: mov    QWORD PTR [rax],rcx
    0x20e7100: lea    rdi,[rip+0xd2d2af]        # 2e143b6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2906>
    0x20e7107: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e710c: mov    DWORD PTR [rsp+0x4],eax
    0x20e7110: lea    rsi,[rsp+0x4]
    0x20e7115: mov    rdi,r15
    0x20e7118: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e711d: mov    rcx,QWORD PTR [rip+0x1a2c80c]        # 3b13930 <GameCore::AI::AI_AdjacentImprovement-0xec240>
    0x20e7124: mov    QWORD PTR [rax],rcx
    0x20e7127: lea    rdi,[rip+0xd2d2bb]        # 2e143e9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2939>
    0x20e712e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7133: mov    DWORD PTR [rsp+0x4],eax
    0x20e7137: lea    rsi,[rsp+0x4]
    0x20e713c: mov    rdi,r15
    0x20e713f: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7144: mov    rcx,QWORD PTR [rip+0x1a31145]        # 3b18290 <GameCore::AI::AI_AdjacentResource-0xe78f8>
    0x20e714b: mov    QWORD PTR [rax],rcx
    0x20e714e: lea    rdi,[rip+0xd2d2ca]        # 2e1441f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x296f>
    0x20e7155: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e715a: mov    DWORD PTR [rsp+0x4],eax
    0x20e715e: lea    rsi,[rsp+0x4]
    0x20e7163: mov    rdi,r15
    0x20e7166: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e716b: mov    rcx,QWORD PTR [rip+0x1a22686]        # 3b097f8 <GameCore::AI::AI_AdjacentOwner-0xf6380>
    0x20e7172: mov    QWORD PTR [rax],rcx
    0x20e7175: lea    rdi,[rip+0xd2d2c6]        # 2e14442 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2992>
    0x20e717c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7181: mov    DWORD PTR [rsp+0x4],eax
    0x20e7185: lea    rsi,[rsp+0x4]
    0x20e718a: mov    rdi,r15
    0x20e718d: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7192: mov    rcx,QWORD PTR [rip+0x1a36737]        # 3b1d8d0 <GameCore::AI::AI_AdjacentWonder-0xe22b0>
    0x20e7199: mov    QWORD PTR [rax],rcx
    0x20e719c: lea    rdi,[rip+0xd2d2c3]        # 2e14466 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x29b6>
    0x20e71a3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e71a8: mov    DWORD PTR [rsp+0x4],eax
    0x20e71ac: lea    rsi,[rsp+0x4]
    0x20e71b1: mov    rdi,r15
    0x20e71b4: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e71b9: mov    rcx,QWORD PTR [rip+0x1a2f8c0]        # 3b16a80 <GameCore::AI::AI_AdjacentRiver-0xe9110>
    0x20e71c0: mov    QWORD PTR [rax],rcx
    0x20e71c3: lea    rdi,[rip+0xd2d2bf]        # 2e14489 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x29d9>
    0x20e71ca: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e71cf: mov    DWORD PTR [rsp+0x4],eax
    0x20e71d3: lea    rsi,[rsp+0x4]
    0x20e71d8: mov    rdi,r15
    0x20e71db: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e71e0: mov    rcx,QWORD PTR [rip+0x1a236c9]        # 3b0a8b0 <GameCore::AI::AI_PlotDistrictTag-0xf52e8>
    0x20e71e7: mov    QWORD PTR [rax],rcx
    0x20e71ea: lea    rdi,[rip+0xd2d2be]        # 2e144af <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x29ff>
    0x20e71f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e71f6: mov    DWORD PTR [rsp+0x4],eax
    0x20e71fa: lea    rsi,[rsp+0x4]
    0x20e71ff: mov    rdi,r15
    0x20e7202: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7207: mov    rcx,QWORD PTR [rip+0x1a2ca4a]        # 3b13c58 <GameCore::AI::AI_PlotDistrictType-0xebf48>
    0x20e720e: mov    QWORD PTR [rax],rcx
    0x20e7211: lea    rdi,[rip+0xd2d2be]        # 2e144d6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2a26>
    0x20e7218: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e721d: mov    DWORD PTR [rsp+0x4],eax
    0x20e7221: lea    rsi,[rsp+0x4]
    0x20e7226: mov    rdi,r15
    0x20e7229: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e722e: mov    rcx,QWORD PTR [rip+0x1a210e3]        # 3b08318 <GameCore::AI::AI_PlotFeature-0xf7890>
    0x20e7235: mov    QWORD PTR [rax],rcx
    0x20e7238: lea    rdi,[rip+0xd2d2bd]        # 2e144fc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2a4c>
    0x20e723f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7244: mov    DWORD PTR [rsp+0x4],eax
    0x20e7248: lea    rsi,[rsp+0x4]
    0x20e724d: mov    rdi,r15
    0x20e7250: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7255: mov    rcx,QWORD PTR [rip+0x1a30e1c]        # 3b18078 <GameCore::AI::AI_PlotDistrictExists-0xe7b58>
    0x20e725c: mov    QWORD PTR [rax],rcx
    0x20e725f: lea    rdi,[rip+0xd2d2b8]        # 2e1451e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2a6e>
    0x20e7266: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e726b: mov    DWORD PTR [rsp+0x4],eax
    0x20e726f: lea    rsi,[rsp+0x4]
    0x20e7274: mov    rdi,r15
    0x20e7277: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e727c: mov    rcx,QWORD PTR [rip+0x1a2d545]        # 3b147c8 <GameCore::AI::AI_PlotImprovementExists-0xeb410>
    0x20e7283: mov    QWORD PTR [rax],rcx
    0x20e7286: lea    rdi,[rip+0xd2d2b6]        # 2e14543 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2a93>
    0x20e728d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7292: mov    DWORD PTR [rsp+0x4],eax
    0x20e7296: lea    rsi,[rsp+0x4]
    0x20e729b: mov    rdi,r15
    0x20e729e: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e72a3: mov    rcx,QWORD PTR [rip+0x1a2284e]        # 3b09af8 <GameCore::AI::AI_PlotImprovementTag-0xf60e8>
    0x20e72aa: mov    QWORD PTR [rax],rcx
    0x20e72ad: lea    rdi,[rip+0xd2d2b8]        # 2e1456c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2abc>
    0x20e72b4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e72b9: mov    DWORD PTR [rsp+0x4],eax
    0x20e72bd: lea    rsi,[rsp+0x4]
    0x20e72c2: mov    rdi,r15
    0x20e72c5: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e72ca: mov    rcx,QWORD PTR [rip+0x1a33547]        # 3b1a818 <GameCore::AI::AI_PlotImprovementType-0xe53d0>
    0x20e72d1: mov    QWORD PTR [rax],rcx
    0x20e72d4: lea    rdi,[rip+0xd2d2bb]        # 2e14596 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2ae6>
    0x20e72db: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e72e0: mov    DWORD PTR [rsp+0x4],eax
    0x20e72e4: lea    rsi,[rsp+0x4]
    0x20e72e9: mov    rdi,r15
    0x20e72ec: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e72f1: mov    rcx,QWORD PTR [rip+0x1a2b3d0]        # 3b126c8 <GameCore::AI::AI_PlotAppealBetween-0xed528>
    0x20e72f8: mov    QWORD PTR [rax],rcx
    0x20e72fb: lea    rdi,[rip+0xd2d2b7]        # 2e145b9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2b09>
    0x20e7302: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7307: mov    DWORD PTR [rsp+0x4],eax
    0x20e730b: lea    rsi,[rsp+0x4]
    0x20e7310: mov    rdi,r15
    0x20e7313: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7318: mov    rcx,QWORD PTR [rip+0x1a27a21]        # 3b0ed40 <GameCore::AI::AI_PlotIsCoast-0xf0eb8>
    0x20e731f: mov    QWORD PTR [rax],rcx
    0x20e7322: lea    rdi,[rip+0xd2d2aa]        # 2e145d3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2b23>
    0x20e7329: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e732e: mov    DWORD PTR [rsp+0x4],eax
    0x20e7332: lea    rsi,[rsp+0x4]
    0x20e7337: mov    rdi,r15
    0x20e733a: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e733f: mov    rcx,QWORD PTR [rip+0x1a2b20a]        # 3b12550 <GameCore::AI::AI_PlotIsHills-0xed6b0>
    0x20e7346: mov    QWORD PTR [rax],rcx
    0x20e7349: lea    rdi,[rip+0xd2d29d]        # 2e145ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2b3d>
    0x20e7350: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7355: mov    DWORD PTR [rsp+0x4],eax
    0x20e7359: lea    rsi,[rsp+0x4]
    0x20e735e: mov    rdi,r15
    0x20e7361: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7366: mov    rcx,QWORD PTR [rip+0x1a2c42b]        # 3b13798 <GameCore::AI::AI_PlotResourceClass-0xec470>
    0x20e736d: mov    QWORD PTR [rax],rcx
    0x20e7370: lea    rdi,[rip+0xd2d2a3]        # 2e1461a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2b6a>
    0x20e7377: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e737c: mov    DWORD PTR [rsp+0x4],eax
    0x20e7380: lea    rsi,[rsp+0x4]
    0x20e7385: mov    rdi,r15
    0x20e7388: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e738d: mov    rcx,QWORD PTR [rip+0x1a2a50c]        # 3b118a0 <GameCore::AI::AI_PlotImprovedResourceClass-0xee370>
    0x20e7394: mov    QWORD PTR [rax],rcx
    0x20e7397: lea    rdi,[rip+0xd2d2b2]        # 2e14650 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2ba0>
    0x20e739e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e73a3: mov    DWORD PTR [rsp+0x4],eax
    0x20e73a7: lea    rsi,[rsp+0x4]
    0x20e73ac: mov    rdi,r15
    0x20e73af: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e73b4: mov    rcx,QWORD PTR [rip+0x1a3ab85]        # 3b21f40 <GameCore::AI::AI_PlotResourceTag-0xddcd8>
    0x20e73bb: mov    QWORD PTR [rax],rcx
    0x20e73be: lea    rdi,[rip+0xd2d2b1]        # 2e14676 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2bc6>
    0x20e73c5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e73ca: mov    DWORD PTR [rsp+0x4],eax
    0x20e73ce: lea    rsi,[rsp+0x4]
    0x20e73d3: mov    rdi,r15
    0x20e73d6: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e73db: mov    rcx,QWORD PTR [rip+0x1a29ed6]        # 3b112b8 <GameCore::AI::AI_PlotResourceType-0xee968>
    0x20e73e2: mov    QWORD PTR [rax],rcx
    0x20e73e5: lea    rdi,[rip+0xd2d2b1]        # 2e1469d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2bed>
    0x20e73ec: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e73f1: mov    DWORD PTR [rsp+0x4],eax
    0x20e73f5: lea    rsi,[rsp+0x4]
    0x20e73fa: mov    rdi,r15
    0x20e73fd: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7402: mov    rcx,QWORD PTR [rip+0x1a26327]        # 3b0d730 <GameCore::AI::AI_PlotResourceVisible-0xf24f8>
    0x20e7409: mov    QWORD PTR [rax],rcx
    0x20e740c: lea    rdi,[rip+0xd2d2ac]        # 2e146bf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c0f>
    0x20e7413: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7418: mov    DWORD PTR [rsp+0x4],eax
    0x20e741c: lea    rsi,[rsp+0x4]
    0x20e7421: mov    rdi,r15
    0x20e7424: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7429: mov    rcx,QWORD PTR [rip+0x1a23be0]        # 3b0b010 <GameCore::AI::AI_PlotTerrainMatch-0xf4c20>
    0x20e7430: mov    QWORD PTR [rax],rcx
    0x20e7433: lea    rdi,[rip+0xd2d2ab]        # 2e146e5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c35>
    0x20e743a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e743f: mov    DWORD PTR [rsp+0x4],eax
    0x20e7443: lea    rsi,[rsp+0x4]
    0x20e7448: mov    rdi,r15
    0x20e744b: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7450: mov    rcx,QWORD PTR [rip+0x1a33b01]        # 3b1af58 <GameCore::AI::AI_AllianceTradeRoute-0xe4ce0>
    0x20e7457: mov    QWORD PTR [rax],rcx
    0x20e745a: lea    rdi,[rip+0xd2d2b6]        # 2e14717 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c67>
    0x20e7461: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7466: mov    DWORD PTR [rsp+0x4],eax
    0x20e746a: lea    rsi,[rsp+0x4]
    0x20e746f: mov    rdi,r15
    0x20e7472: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e7477: mov    rcx,QWORD PTR [rip+0x1a216fa]        # 3b08b78 <GameCore::AI::AI_UnitPromotionClass-0xf70c8>
    0x20e747e: mov    QWORD PTR [rax],rcx
    0x20e7481: lea    rdi,[rip+0xd2d2b8]        # 2e14740 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c90>
    0x20e7488: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e748d: mov    DWORD PTR [rsp+0x4],eax
    0x20e7491: lea    rsi,[rsp+0x4]
    0x20e7496: mov    rdi,r15
    0x20e7499: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e749e: mov    rcx,QWORD PTR [rip+0x1a32d5b]        # 3b1a200 <GameCore::AI::AI_UnitTag-0xe5a48>
    0x20e74a5: mov    QWORD PTR [rax],rcx
    0x20e74a8: lea    rdi,[rip+0xd2d2ae]        # 2e1475d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2cad>
    0x20e74af: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e74b4: mov    DWORD PTR [rsp+0x4],eax
    0x20e74b8: lea    rsi,[rsp+0x4]
    0x20e74bd: mov    rdi,r15
    0x20e74c0: call   1ea6360 <std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >::operator[](unsigned int&&)@plt>
    0x20e74c5: mov    rcx,QWORD PTR [rip+0x1a3844c]        # 3b1f918 <GameCore::AI::AI_UnitType-0xe0338>
    0x20e74cc: mov    QWORD PTR [rax],rcx
    0x20e74cf: add    rsp,0x8
    0x20e74d3: pop    rbx
    0x20e74d4: pop    r12
    0x20e74d6: pop    r13
    0x20e74d8: pop    r14
    0x20e74da: pop    r15
    0x20e74dc: pop    rbp
    0x20e74dd: ret
    0x20e74de: mov    r13,rax
    0x20e74e1: jmp    20e7bfa
    0x20e74e6: mov    r13,rax
    0x20e74e9: jmp    20e7c02
    0x20e74ee: mov    r13,rax
    0x20e74f1: jmp    20e7c0a
    0x20e74f6: mov    r13,rax
    0x20e74f9: jmp    20e7bf2
    0x20e74fe: mov    r13,rax
    0x20e7501: jmp    20e7bf2
    0x20e7506: mov    r13,rax
    0x20e7509: jmp    20e7bf2
    0x20e750e: mov    r13,rax
    0x20e7511: jmp    20e7bf2
    0x20e7516: mov    r13,rax
    0x20e7519: jmp    20e7bf2
    0x20e751e: mov    r13,rax
    0x20e7521: jmp    20e7bf2
    0x20e7526: mov    r13,rax
    0x20e7529: jmp    20e7bf2
    0x20e752e: mov    r13,rax
    0x20e7531: jmp    20e7bf2
    0x20e7536: mov    r13,rax
    0x20e7539: jmp    20e7bf2
    0x20e753e: mov    r13,rax
    0x20e7541: jmp    20e7bf2
    0x20e7546: mov    r13,rax
    0x20e7549: jmp    20e7bf2
    0x20e754e: mov    r13,rax
    0x20e7551: jmp    20e7bf2
    0x20e7556: mov    r13,rax
    0x20e7559: jmp    20e7bf2
    0x20e755e: mov    r13,rax
    0x20e7561: jmp    20e7bf2
    0x20e7566: mov    r13,rax
    0x20e7569: jmp    20e7bf2
    0x20e756e: mov    r13,rax
    0x20e7571: jmp    20e7bf2
    0x20e7576: mov    r13,rax
    0x20e7579: jmp    20e7bf2
    0x20e757e: mov    r13,rax
    0x20e7581: jmp    20e7bf2
    0x20e7586: mov    r13,rax
    0x20e7589: jmp    20e7bf2
    0x20e758e: mov    r13,rax
    0x20e7591: jmp    20e7bf2
    0x20e7596: mov    r13,rax
    0x20e7599: jmp    20e7bf2
    0x20e759e: mov    r13,rax
    0x20e75a1: jmp    20e7bf2
    0x20e75a6: mov    r13,rax
    0x20e75a9: jmp    20e7bf2
    0x20e75ae: mov    r13,rax
    0x20e75b1: jmp    20e7bf2
    0x20e75b6: mov    r13,rax
    0x20e75b9: jmp    20e7bf2
    0x20e75be: mov    r13,rax
    0x20e75c1: jmp    20e7bf2
    0x20e75c6: mov    r13,rax
    0x20e75c9: jmp    20e7bf2
    0x20e75ce: mov    r13,rax
    0x20e75d1: jmp    20e7bf2
    0x20e75d6: mov    r13,rax
    0x20e75d9: jmp    20e7bf2
    0x20e75de: mov    r13,rax
    0x20e75e1: jmp    20e7bf2
    0x20e75e6: mov    r13,rax
    0x20e75e9: jmp    20e7bf2
    0x20e75ee: mov    r13,rax
    0x20e75f1: jmp    20e7bf2
    0x20e75f6: mov    r13,rax
    0x20e75f9: jmp    20e7bf2
    0x20e75fe: mov    r13,rax
    0x20e7601: jmp    20e7bf2
    0x20e7606: mov    r13,rax
    0x20e7609: jmp    20e7bf2
    0x20e760e: mov    r13,rax
    0x20e7611: jmp    20e7bf2
    0x20e7616: mov    r13,rax
    0x20e7619: jmp    20e7bf2
    0x20e761e: mov    r13,rax
    0x20e7621: jmp    20e7bf2
    0x20e7626: mov    r13,rax
    0x20e7629: jmp    20e7bf2
    0x20e762e: mov    r13,rax
    0x20e7631: jmp    20e7bf2
    0x20e7636: mov    r13,rax
    0x20e7639: jmp    20e7bf2
    0x20e763e: mov    r13,rax
    0x20e7641: jmp    20e7bf2
    0x20e7646: mov    r13,rax
    0x20e7649: jmp    20e7bf2
    0x20e764e: mov    r13,rax
    0x20e7651: jmp    20e7bf2
    0x20e7656: mov    r13,rax
    0x20e7659: jmp    20e7bf2
    0x20e765e: mov    r13,rax
    0x20e7661: jmp    20e7bf2
    0x20e7666: mov    r13,rax
    0x20e7669: jmp    20e7bf2
    0x20e766e: mov    r13,rax
    0x20e7671: jmp    20e7bf2
    0x20e7676: mov    r13,rax
    0x20e7679: jmp    20e7bf2
    0x20e767e: mov    r13,rax
    0x20e7681: jmp    20e7bf2
    0x20e7686: mov    r13,rax
    0x20e7689: jmp    20e7bf2
    0x20e768e: mov    r13,rax
    0x20e7691: jmp    20e7bf2
    0x20e7696: mov    r13,rax
    0x20e7699: jmp    20e7bf2
    0x20e769e: mov    r13,rax
    0x20e76a1: jmp    20e7bf2
    0x20e76a6: mov    r13,rax
    0x20e76a9: jmp    20e7bf2
    0x20e76ae: mov    r13,rax
    0x20e76b1: jmp    20e7bf2
    0x20e76b6: mov    r13,rax
    0x20e76b9: jmp    20e7bf2
    0x20e76be: mov    r13,rax
    0x20e76c1: jmp    20e7bf2
    0x20e76c6: mov    r13,rax
    0x20e76c9: jmp    20e7bf2
    0x20e76ce: mov    r13,rax
    0x20e76d1: jmp    20e7bf2
    0x20e76d6: mov    r13,rax
    0x20e76d9: jmp    20e7bf2
    0x20e76de: mov    r13,rax
    0x20e76e1: jmp    20e7bf2
    0x20e76e6: mov    r13,rax
    0x20e76e9: jmp    20e7bf2
    0x20e76ee: mov    r13,rax
    0x20e76f1: jmp    20e7bf2
    0x20e76f6: mov    r13,rax
    0x20e76f9: jmp    20e7bf2
    0x20e76fe: mov    r13,rax
    0x20e7701: jmp    20e7bf2
    0x20e7706: mov    r13,rax
    0x20e7709: jmp    20e7bf2
    0x20e770e: mov    r13,rax
    0x20e7711: jmp    20e7bf2
    0x20e7716: mov    r13,rax
    0x20e7719: jmp    20e7bf2
    0x20e771e: mov    r13,rax
    0x20e7721: jmp    20e7bf2
    0x20e7726: mov    r13,rax
    0x20e7729: jmp    20e7bf2
    0x20e772e: mov    r13,rax
    0x20e7731: jmp    20e7bf2
    0x20e7736: mov    r13,rax
    0x20e7739: jmp    20e7bf2
    0x20e773e: mov    r13,rax
    0x20e7741: jmp    20e7bf2
    0x20e7746: mov    r13,rax
    0x20e7749: jmp    20e7bf2
    0x20e774e: mov    r13,rax
    0x20e7751: jmp    20e7bf2
    0x20e7756: mov    r13,rax
    0x20e7759: jmp    20e7bf2
    0x20e775e: mov    r13,rax
    0x20e7761: jmp    20e7bf2
    0x20e7766: mov    r13,rax
    0x20e7769: jmp    20e7bf2
    0x20e776e: mov    r13,rax
    0x20e7771: jmp    20e7bf2
    0x20e7776: mov    r13,rax
    0x20e7779: jmp    20e7bf2
    0x20e777e: mov    r13,rax
    0x20e7781: jmp    20e7bf2
    0x20e7786: mov    r13,rax
    0x20e7789: jmp    20e7bf2
    0x20e778e: mov    r13,rax
    0x20e7791: jmp    20e7bf2
    0x20e7796: mov    r13,rax
    0x20e7799: jmp    20e7bf2
    0x20e779e: mov    r13,rax
    0x20e77a1: jmp    20e7bf2
    0x20e77a6: mov    r13,rax
    0x20e77a9: jmp    20e7bf2
    0x20e77ae: mov    r13,rax
    0x20e77b1: jmp    20e7bf2
    0x20e77b6: mov    r13,rax
    0x20e77b9: jmp    20e7bf2
    0x20e77be: mov    r13,rax
    0x20e77c1: jmp    20e7bf2
    0x20e77c6: mov    r13,rax
    0x20e77c9: jmp    20e7bf2
    0x20e77ce: mov    r13,rax
    0x20e77d1: jmp    20e7bf2
    0x20e77d6: mov    r13,rax
    0x20e77d9: jmp    20e7bf2
    0x20e77de: mov    r13,rax
    0x20e77e1: jmp    20e7bf2
    0x20e77e6: mov    r13,rax
    0x20e77e9: jmp    20e7bf2
    0x20e77ee: mov    r13,rax
    0x20e77f1: jmp    20e7bf2
    0x20e77f6: mov    r13,rax
    0x20e77f9: jmp    20e7bf2
    0x20e77fe: mov    r13,rax
    0x20e7801: jmp    20e7bf2
    0x20e7806: mov    r13,rax
    0x20e7809: jmp    20e7bf2
    0x20e780e: mov    r13,rax
    0x20e7811: jmp    20e7bf2
    0x20e7816: mov    r13,rax
    0x20e7819: jmp    20e7bf2
    0x20e781e: mov    r13,rax
    0x20e7821: jmp    20e7bf2
    0x20e7826: mov    r13,rax
    0x20e7829: jmp    20e7bf2
    0x20e782e: mov    r13,rax
    0x20e7831: jmp    20e7bf2
    0x20e7836: mov    r13,rax
    0x20e7839: jmp    20e7bf2
    0x20e783e: mov    r13,rax
    0x20e7841: jmp    20e7bf2
    0x20e7846: mov    r13,rax
    0x20e7849: jmp    20e7bf2
    0x20e784e: mov    r13,rax
    0x20e7851: jmp    20e7bf2
    0x20e7856: mov    r13,rax
    0x20e7859: jmp    20e7bf2
    0x20e785e: mov    r13,rax
    0x20e7861: jmp    20e7bf2
    0x20e7866: mov    r13,rax
    0x20e7869: jmp    20e7bf2
    0x20e786e: mov    r13,rax
    0x20e7871: jmp    20e7bf2
    0x20e7876: mov    r13,rax
    0x20e7879: jmp    20e7bf2
    0x20e787e: mov    r13,rax
    0x20e7881: jmp    20e7bf2
    0x20e7886: mov    r13,rax
    0x20e7889: jmp    20e7bf2
    0x20e788e: mov    r13,rax
    0x20e7891: jmp    20e7bf2
    0x20e7896: mov    r13,rax
    0x20e7899: jmp    20e7bf2
    0x20e789e: mov    r13,rax
    0x20e78a1: jmp    20e7bf2
    0x20e78a6: mov    r13,rax
    0x20e78a9: jmp    20e7bf2
    0x20e78ae: mov    r13,rax
    0x20e78b1: jmp    20e7bf2
    0x20e78b6: mov    r13,rax
    0x20e78b9: jmp    20e7bf2
    0x20e78be: mov    r13,rax
    0x20e78c1: jmp    20e7bf2
    0x20e78c6: mov    r13,rax
    0x20e78c9: jmp    20e7bf2
    0x20e78ce: mov    r13,rax
    0x20e78d1: jmp    20e7bf2
    0x20e78d6: mov    r13,rax
    0x20e78d9: jmp    20e7bf2
    0x20e78de: mov    r13,rax
    0x20e78e1: jmp    20e7bf2
    0x20e78e6: mov    r13,rax
    0x20e78e9: jmp    20e7bf2
    0x20e78ee: mov    r13,rax
    0x20e78f1: jmp    20e7bf2
    0x20e78f6: mov    r13,rax
    0x20e78f9: jmp    20e7bf2
    0x20e78fe: mov    r13,rax
    0x20e7901: jmp    20e7bf2
    0x20e7906: mov    r13,rax
    0x20e7909: jmp    20e7bf2
    0x20e790e: mov    r13,rax
    0x20e7911: jmp    20e7bf2
    0x20e7916: mov    r13,rax
    0x20e7919: jmp    20e7bf2
    0x20e791e: mov    r13,rax
    0x20e7921: jmp    20e7bf2
    0x20e7926: mov    r13,rax
    0x20e7929: jmp    20e7bf2
    0x20e792e: mov    r13,rax
    0x20e7931: jmp    20e7bf2
    0x20e7936: mov    r13,rax
    0x20e7939: jmp    20e7bf2
    0x20e793e: mov    r13,rax
    0x20e7941: jmp    20e7bf2
    0x20e7946: mov    r13,rax
    0x20e7949: jmp    20e7bf2
    0x20e794e: mov    r13,rax
    0x20e7951: jmp    20e7bf2
    0x20e7956: mov    r13,rax
    0x20e7959: jmp    20e7bf2
    0x20e795e: mov    r13,rax
    0x20e7961: jmp    20e7bf2
    0x20e7966: mov    r13,rax
    0x20e7969: jmp    20e7bf2
    0x20e796e: mov    r13,rax
    0x20e7971: jmp    20e7bf2
    0x20e7976: mov    r13,rax
    0x20e7979: jmp    20e7bf2
    0x20e797e: mov    r13,rax
    0x20e7981: jmp    20e7bf2
    0x20e7986: mov    r13,rax
    0x20e7989: jmp    20e7bf2
    0x20e798e: mov    r13,rax
    0x20e7991: jmp    20e7bf2
    0x20e7996: mov    r13,rax
    0x20e7999: jmp    20e7bf2
    0x20e799e: mov    r13,rax
    0x20e79a1: jmp    20e7bf2
    0x20e79a6: mov    r13,rax
    0x20e79a9: jmp    20e7bf2
    0x20e79ae: mov    r13,rax
    0x20e79b1: jmp    20e7bf2
    0x20e79b6: mov    r13,rax
    0x20e79b9: jmp    20e7bf2
    0x20e79be: mov    r13,rax
    0x20e79c1: jmp    20e7bf2
    0x20e79c6: jmp    20e7bef
    0x20e79cb: jmp    20e7bef
    0x20e79d0: jmp    20e7bef
    0x20e79d5: jmp    20e7bef
    0x20e79da: jmp    20e7bef
    0x20e79df: jmp    20e7bef
    0x20e79e4: jmp    20e7bef
    0x20e79e9: jmp    20e7bef
    0x20e79ee: jmp    20e7bef
    0x20e79f3: jmp    20e7bef
    0x20e79f8: jmp    20e7bef
    0x20e79fd: jmp    20e7bef
    0x20e7a02: jmp    20e7bef
    0x20e7a07: jmp    20e7bef
    0x20e7a0c: jmp    20e7bef
    0x20e7a11: jmp    20e7bef
    0x20e7a16: jmp    20e7bef
    0x20e7a1b: jmp    20e7bef
    0x20e7a20: jmp    20e7bef
    0x20e7a25: jmp    20e7bef
    0x20e7a2a: jmp    20e7bef
    0x20e7a2f: jmp    20e7bef
    0x20e7a34: jmp    20e7bef
    0x20e7a39: jmp    20e7bef
    0x20e7a3e: jmp    20e7bef
    0x20e7a43: jmp    20e7bef
    0x20e7a48: jmp    20e7bef
    0x20e7a4d: jmp    20e7bef
    0x20e7a52: jmp    20e7bef
    0x20e7a57: jmp    20e7bef
    0x20e7a5c: jmp    20e7bef
    0x20e7a61: jmp    20e7bef
    0x20e7a66: jmp    20e7bef
    0x20e7a6b: jmp    20e7bef
    0x20e7a70: jmp    20e7bef
    0x20e7a75: jmp    20e7bef
    0x20e7a7a: jmp    20e7bef
    0x20e7a7f: jmp    20e7bef
    0x20e7a84: jmp    20e7bef
    0x20e7a89: jmp    20e7bef
    0x20e7a8e: jmp    20e7bef
    0x20e7a93: jmp    20e7bef
    0x20e7a98: jmp    20e7bef
    0x20e7a9d: jmp    20e7bef
    0x20e7aa2: jmp    20e7bef
    0x20e7aa7: jmp    20e7bef
    0x20e7aac: jmp    20e7bef
    0x20e7ab1: jmp    20e7bef
    0x20e7ab6: jmp    20e7bef
    0x20e7abb: jmp    20e7bef
    0x20e7ac0: jmp    20e7bef
    0x20e7ac5: jmp    20e7bef
    0x20e7aca: jmp    20e7bef
    0x20e7acf: jmp    20e7bef
    0x20e7ad4: jmp    20e7bef
    0x20e7ad9: jmp    20e7bef
    0x20e7ade: jmp    20e7bef
    0x20e7ae3: jmp    20e7bef
    0x20e7ae8: jmp    20e7bef
    0x20e7aed: jmp    20e7bef
    0x20e7af2: jmp    20e7bef
    0x20e7af7: jmp    20e7bef
    0x20e7afc: jmp    20e7bef
    0x20e7b01: jmp    20e7bef
    0x20e7b06: jmp    20e7bef
    0x20e7b0b: jmp    20e7bef
    0x20e7b10: jmp    20e7bef
    0x20e7b15: jmp    20e7bef
    0x20e7b1a: jmp    20e7bef
    0x20e7b1f: jmp    20e7bef
    0x20e7b24: jmp    20e7bef
    0x20e7b29: jmp    20e7bef
    0x20e7b2e: jmp    20e7bef
    0x20e7b33: jmp    20e7bef
    0x20e7b38: jmp    20e7bef
    0x20e7b3d: jmp    20e7bef
    0x20e7b42: jmp    20e7bef
    0x20e7b47: jmp    20e7bef
    0x20e7b4c: jmp    20e7bef
    0x20e7b51: jmp    20e7bef
    0x20e7b56: jmp    20e7bef
    0x20e7b5b: jmp    20e7bef
    0x20e7b60: jmp    20e7bef
    0x20e7b65: jmp    20e7bef
    0x20e7b6a: jmp    20e7bef
    0x20e7b6f: jmp    20e7bef
    0x20e7b71: jmp    20e7bef
    0x20e7b73: jmp    20e7bef
    0x20e7b75: jmp    20e7bef
    0x20e7b77: jmp    20e7bef
    0x20e7b79: jmp    20e7bef
    0x20e7b7b: jmp    20e7bef
    0x20e7b7d: jmp    20e7bef
    0x20e7b7f: jmp    20e7bef
    0x20e7b81: jmp    20e7bef
    0x20e7b83: jmp    20e7bef
    0x20e7b85: jmp    20e7bef
    0x20e7b87: jmp    20e7bef
    0x20e7b89: jmp    20e7bef
    0x20e7b8b: jmp    20e7bef
    0x20e7b8d: jmp    20e7bef
    0x20e7b8f: jmp    20e7bef
    0x20e7b91: jmp    20e7bef
    0x20e7b93: jmp    20e7bef
    0x20e7b95: jmp    20e7bef
    0x20e7b97: jmp    20e7bef
    0x20e7b99: jmp    20e7bef
    0x20e7b9b: jmp    20e7bef
    0x20e7b9d: jmp    20e7bef
    0x20e7b9f: jmp    20e7bef
    0x20e7ba1: jmp    20e7bef
    0x20e7ba3: jmp    20e7bef
    0x20e7ba5: jmp    20e7bef
    0x20e7ba7: jmp    20e7bef
    0x20e7ba9: jmp    20e7bef
    0x20e7bab: jmp    20e7bef
    0x20e7bad: jmp    20e7bef
    0x20e7baf: jmp    20e7bef
    0x20e7bb1: jmp    20e7bef
    0x20e7bb3: jmp    20e7bef
    0x20e7bb5: jmp    20e7bef
    0x20e7bb7: jmp    20e7bef
    0x20e7bb9: jmp    20e7bef
    0x20e7bbb: jmp    20e7bef
    0x20e7bbd: jmp    20e7bef
    0x20e7bbf: jmp    20e7bef
    0x20e7bc1: jmp    20e7bef
    0x20e7bc3: jmp    20e7bef
    0x20e7bc5: jmp    20e7bef
    0x20e7bc7: jmp    20e7bef
    0x20e7bc9: jmp    20e7bef
    0x20e7bcb: jmp    20e7bef
    0x20e7bcd: jmp    20e7bef
    0x20e7bcf: jmp    20e7bef
    0x20e7bd1: jmp    20e7bef
    0x20e7bd3: jmp    20e7bef
    0x20e7bd5: jmp    20e7bef
    0x20e7bd7: jmp    20e7bef
    0x20e7bd9: jmp    20e7bef
    0x20e7bdb: jmp    20e7bef
    0x20e7bdd: jmp    20e7bef
    0x20e7bdf: jmp    20e7bef
    0x20e7be1: jmp    20e7bef
    0x20e7be3: jmp    20e7bef
    0x20e7be5: jmp    20e7bef
    0x20e7be7: jmp    20e7bef
    0x20e7be9: jmp    20e7bef
    0x20e7beb: jmp    20e7bef
    0x20e7bed: jmp    20e7bef
    0x20e7bef: mov    r13,rax
    0x20e7bf2: mov    rdi,r12
    0x20e7bf5: call   1ead300 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> >, false> >::~_Hash()@plt>
    0x20e7bfa: mov    rdi,r15
    0x20e7bfd: call   1efb5b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> >, false> >::~_Hash()@plt>
    0x20e7c02: mov    rdi,r14
    0x20e7c05: call   1e22b00 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> >, false> >::~_Hash()@plt>
    0x20e7c0a: mov    rdi,rbp
    0x20e7c0d: call   1e4bf30 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> >, false> >::~_Hash()@plt>
    0x20e7c12: mov    rdi,r13
    0x20e7c15: call   1f76d40 <_Unwind_Resume@plt>
    */
    // Constructor literals in registration order. A present null entry is a
    // native handler still pending reconstruction. An absent key has no XP2
    // handler and must not stop analysis of the remaining modifiers.
    static CityDistrictProductionEffect cityDistrictProductionEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION"), &cityDistrictProductionEffect);
    static AttachModifierEffect attach;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ATTACH_MODIFIER"), &attach);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE"), &attach);
    static AddReligiousBuildingEffect addReligiousBuilding;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_BUILDING"), &addReligiousBuilding);
    static AddReligiousBuildingMultEffect addReligiousBuildingMult;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER"), &addReligiousBuildingMult);
    static AddReligiousUnitEffect addReligiousUnit;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_UNIT"), &addReligiousUnit);
    static AdjustBuildingHousingEffect buildingHousing;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_BUILDING_HOUSING"), &buildingHousing);
    static AdjustBuildingProductionEffect buildingProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_BUILDING_PRODUCTION"), &buildingProduction);
    static AdjustBuildingYieldEffect buildingYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_CHANGE"), &buildingYield);
    static AdjustBuildingYieldModifier adjustBuildingYieldModifier;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIER"), &adjustBuildingYieldModifier);
    static AdjustBuildingYieldForDistrictEffect buildingYieldForDistrict;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT"), &buildingYieldForDistrict);
    static AdjustCityAirDefenseEffect cityAirDefense;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS"), &cityAirDefense);
    static AdjustCityUnitProductionEffect cityUnitProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION"), &cityUnitProduction);
    static AdjustCityUnitDomainProductionEffect unitDomainProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION"), &unitDomainProduction);
    static AdjustCityAmenetiesEffect cityAmeneties;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION"), &cityAmeneties);
    static AdjustCityAmenetiesGovEffect cityAmenetiesGov;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS"), &cityAmenetiesGov);
    static AdjustCityAttacksEffect cityAttacks;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_ATTACKS_PER_TURN"), &cityAttacks);
    static AdjustCityCombatBonusEffect cityCombatBonus;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_COMBAT_BONUS"), &cityCombatBonus);
    static AdjustCityCorpsArmyProductionEffect corpsProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION"), &corpsProduction);
    static AdjustCityBorderEffect cityBorder;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION"), &cityBorder);
    static AdjustCityEntertainmentEffect cityEntertainment;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_ENTERTAINMENT"), &cityEntertainment);
    static AdjustCityExtraAccumulationEffect cityAccumulation;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION"), &cityAccumulation);
    static AdjustCityExtraAmenityForLuxuryDiversityEffect cityExtraAmenityForLuxuryDiversity;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY"), &cityExtraAmenityForLuxuryDiversity);
    static AdjustCityFreePowerEffect freePower;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_FREE_POWER"), &freePower);
    static AdjustCityGreatPersonEffect cityGreatPerson;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER"), &cityGreatPerson);
    static AdjustCityPopulationGoldEffect cityPopulationGold;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS"), &cityPopulationGold);
    static AdjustCityGrowthEffect cityGrowth;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_GROWTH"), &cityGrowth);
    static AdjustCityIgnoreStrategicsEffect cityIgnoreStrategics;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS"), &cityIgnoreStrategics);
    static AdjustCityInnerDefenseEffect innerDefense;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_INNER_DEFENSE"), &innerDefense);
    static AdjustCityOuterDefenseEffect cityOuterDefenseEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_OUTER_DEFENSE"), &cityOuterDefenseEffect);
    static AdjustCityPopulationEffect cityPopulation;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_POPULATION"), &cityPopulation);
    static AdjustCityProductionBuilding productionBuilding;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_BUILDING"), &productionBuilding);
    static AdjustCityProductionDistrict productionDistrict;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT"), &productionDistrict);
    static AdjustCityProductionUnit productionUnit;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_UNIT"), &productionUnit);
    static AdjustCityPropertyEffect cityProperty;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_PROPERTY"), &cityProperty);
    static AdjustCivicBoostEffect adjustCivicBoostEffect;
    static AdjustEraScoreCivicBoostEffect adjustEraScoreCivicBoostEffect;
    static AdjustEraScoreTechBoostEffect adjustEraScoreTechBoostEffect;
    static AdjustGovernmentSlotsAllPlayersEffect adjustGovernmentSlotsAllPlayersEffect;
    static AdjustGovernmentSlotsEffect adjustGovernmentSlotsEffect;
    static AdjustNumberStolenTechsEffect adjustNumberStolenTechsEffect;
    static AdjustProjectProductionEffect adjustProjectProductionEffect;
    static AdjustScienceVictoryPointsEffect adjustScienceVictoryPointsEffect;
    static AdjustSpaceRaceProductionEffect adjustSpaceRaceProductionEffect;
    static AdjustTechBoostEffect adjustTechBoostEffect;
    static GrantAllTechBoostByEra grantAllTechBoostByEra;
    static GrantRandomCivicBoostEffect grantRandomCivicBoostEffect;
    static GrantRandomTechBoostEffect grantRandomTechBoostEffect;
    static AdjustCityRangeStrikeEffect cityRangeStrikeEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_RANGED_STRIKE"), &cityRangeStrikeEffect);
    static AdjustCityReligiousPressureEffect cityReligiousPressure;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_RELIGION_PRESSURE"), &cityReligiousPressure);
    static AdjustCitySiegeProtectionEffect citySiegeProtection;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_SIEGE_PROTECTION"), &citySiegeProtection);
    static AdjustCitySpyDefenseEffect citySpyDefense;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_SPY_BONUS"), &citySpyDefense);
    static AdjustCityTourismEffect cityTourism;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM"), &cityTourism);
    static AdjustCityTourismImprovementsEffect cityTourismImprovements;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM"), &cityTourismImprovements);
    static AdjustCityTourismInEraEffect cityTourismInEra;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS"), &cityTourismInEra);
    static AdjustCityTourismPerFeatureEffect cityTourismPerFeature;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE"), &cityTourismPerFeature);
    static AdjustCityTradeYieldPerDestLuxuryInternational luxuryRoute;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_LUXURY_RESOURCE_FOR_INTERNATIONAL"), &luxuryRoute);
    static AdjustCityTradeYieldPerDestStrategicInternational strategicRoute;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_INTERNATIONAL"), &strategicRoute);
    static AdjustCityYieldEffect cityYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_CHANGE"), &cityYield);
    static AdjustCityYieldModifierEffect cityYieldModifier;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_MODIFIER"), &cityYieldModifier);
    static AdjustCityDistrictYieldEffect cityDistrictYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT"), &cityDistrictYield);
    static AdjustCityPopulationYieldEffect cityPopulationYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_POPULATION"), &cityPopulationYield);
    static AdjustCityYieldPerTerrainClassEffect adjustCityYieldPerTerrainClass;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT"), &adjustCityYieldPerTerrainClass);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_CIVIC_BOOST"), &adjustCivicBoostEffect);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TECHNOLOGY_BOOST"), &adjustTechBoostEffect);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DIPLOMATIC_SCORE"), nullptr);
    static AdjustDistrictAmenityEffect districtAmenity;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_AMENITY"), &districtAmenity);
    static AdjustDistrictGreatPersonEffect districtGreatPerson;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS"), &districtGreatPerson);
    static AdjustDistrictHousingEffect districtHousing;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_HOUSING"), &districtHousing);
    static AdjustDistrictProductionEffect districtProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_PRODUCTION"), &districtProduction);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_PROPERTY"), nullptr);
    static AdjustDistrictYieldAppealEffect adjustDistrictYieldAppealEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL"), &adjustDistrictYieldAppealEffect);
    static AdjustDistrictBaseYieldEffect districtBaseYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE"), &districtBaseYield);
    static AdjustDistrictYieldChangeEffect districtYieldChange;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_CHANGE"), &districtYieldChange);
    static AdjustDistrictYieldModifierEffect districtYieldModifier;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER"), &districtYieldModifier);
    static AdjustDuplicateFirstInfluenceTokenEffect duplicateFirstToken;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN"), &duplicateFirstToken);
    static AdjustDuplicateInfluenceTokenRivalEffect duplicateRivalToken;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT"), &duplicateRivalToken);
    static AdjustGreatPersonPatronageEffect adjustGreatPersonPatronage;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT"), &adjustGreatPersonPatronage);
    static AdjustPlayerBuffUnitProductionYieldEffect adjustPlayerBuffUnitProductionYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD"), &adjustPlayerBuffUnitProductionYield);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST"), &adjustEraScoreCivicBoostEffect);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST"), &adjustEraScoreTechBoostEffect);
    static AdjustPlayerResourceStockpileCapEffect resourceStockpile;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP"), &resourceStockpile);
    static AdjustPlayerValidBuildingEffect adjustPlayerValidBuildingEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_VALID_BUILDING"), &adjustPlayerValidBuildingEffect);
    static AdjustExtraUnitEffect adjustExtraUnit;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_EXTRA_UNIT_COPY"), &adjustExtraUnit);
    static AdjustGreatPersonBonusEffect flatBonus;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_FLAT_BONUS"), &flatBonus);
    static AdjustFullAccessStrategicEffect adjustFullAccessStrategic;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC"), &adjustFullAccessStrategic);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_GAME_PROPERTY"), nullptr);
    static AdjustGreatPersonPtsEffect adjustGreatPersonPts;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_POINTS"), &adjustGreatPersonPts);
    static AdjustGreatPersonPtsPercentEffect adjustGreatPersonPtsPercent;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT"), &adjustGreatPersonPtsPercent);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_GOVERNMENT_SLOTS"), &adjustGovernmentSlotsAllPlayersEffect);
    static AdjustImprovementAmenityEffect amenity;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_AMENITY"), &amenity);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_PROPERTY"), nullptr);
    static AdjustImprovementHousingEffect improvementHousing;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_HOUSING"), &improvementHousing);
    static AdjustInfluencePointsPerTurnEffect influencePoints;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN"), &influencePoints);
    static AdjustNoGreatPersonPtsEffect adjustNoGreatPersonPts;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_NO_GREAT_PERSON_POINTS"), &adjustNoGreatPersonPts);
    static AdjustPlayerReligiousTourismEffect adjustPlayerReligiousTourism;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM"), &adjustPlayerReligiousTourism);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_TO_FAVOR"), nullptr);
    static AdjustPlayerTradeRouteFavorEffect routeFavor;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR"), &routeFavor);
    static AdjustBanCityProductionEffect adjustBanCityProductionEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION"), &adjustBanCityProductionEffect);
    static AdjustBanResourceEffect adjustBanResource;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BAN_RESOURCE"), &adjustBanResource);
    static AdjustBlockUnitEntryEffect adjustBlockUnitEntry;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BLOCK_UNIT_ENTRY"), &adjustBlockUnitEntry);
    static AdjustDiplomaticBuildingFavorPerTurnEffect adjustDiplomaticBuildingFavorPerTurn;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BUILDING_FAVOR"), &adjustDiplomaticBuildingFavorPerTurn);
    static AdjustDistrictCreationEffect adjustDistrictCreationEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD"), &adjustDistrictCreationEffect);
    static AdjustDiplomaticPointsEffect diplomaticPoints;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS"), &diplomaticPoints);
    static AdjustDiplomaticFavorEffect favorGrant;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADD_PLAYER_FAVOR"), &favorGrant);
    static AdjustDiplomaticFavorPerTurnEffect favorPerTurn;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN"), &favorPerTurn);
    static AdjustFaithDispersalEffect adjustFaithDispersal;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL"), &adjustFaithDispersal);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE"), &adjustGovernmentSlotsEffect);
    static AdjustGovernorPointsEffect governorPoints;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GOVERNOR_POINTS"), &governorPoints);
    static AdjustGrievanceGenerationEffect adjustGrievanceGeneration;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GRIEVANCE_GENERATION"), &adjustGrievanceGeneration);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_HAPPINESS"), nullptr);
    static AdjustHealingFromDispersalEffect adjustHealingFromDispersal;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"), &adjustHealingFromDispersal);
    static AdjustNoCapResourceEffect adjustNoCapResource;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_NO_CAP_RESOURCE"), &adjustNoCapResource);
    static AdjustOpenBordersInfluenceEffect adjustOpenBordersInfluence;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE"), &adjustOpenBordersInfluence);
    static AdjustPlayerPropertyEffect adjustPlayerProperty;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_PROPERTY"), &adjustPlayerProperty);
    static AdjustResourceAccumulationEffect resourceAccumulation;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER"), &resourceAccumulation);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN"), &adjustScienceVictoryPointsEffect);
    static AdjustSpyBonusEffect adjustSpyBonus;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SPY_BONUS"), &adjustSpyBonus);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS"), &adjustNumberStolenTechsEffect);
    static PlayerUnitStrengthEffect unitCombatStrength;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER"), &unitCombatStrength);
    static AdjustCitySpyYieldEffect citySpyYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT"), &citySpyYield);
    static PlayerSuzerainFavorMultiplierEffect playerSuzerainFavorMultiplier;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER"), &playerSuzerainFavorMultiplier);
    static PlayerTokenForTradeRouteEffect routeToken;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED"), &routeToken);
    static AdjustTradeRouteTourismEffect routeTourism;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER"), &routeTourism);
    static AdjustTradeRouteDestinationAllyEffect allyDestination;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE"), &allyDestination);
    static AdjustTradeRouteOriginAllyEffect allyOrigin;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE"), &allyOrigin);
    static PlayerTourismEffect playerTourism;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TOURISM"), &playerTourism);
    static AdjustPlayerYieldEffect adjustPlayerYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE"), &adjustPlayerYield);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_GREAT_PERSON_CLASS_ON_RESOURCE"), nullptr);
    static AdjustPlayerYieldPerTributaryEffect tributaryYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY"), &tributaryYield);
    static AdjustPlayerYieldPerToken tokenYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN"), &tokenYield);
    static AdjustPlayerYieldPerTributaryModEffect tributaryMultiplier;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY"), &tributaryMultiplier);
    static AdjustPurchasePlotEffect adjustPurchasePlotEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLOT_PURCHASE_COST"), &adjustPurchasePlotEffect);
    static AdjustPlotYieldEffect plotYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLOT_YIELD"), &plotYield);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PROJECT_PRODUCTION"), &adjustProjectProductionEffect);
    static AdjustResourcePowerGovernorEffect adjustResourcePowerGovernor;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_RESOURCE_POWER_PROVIDED_GOVERNOR"), &adjustResourcePowerGovernor);
    static AdjustPlayerDistrictPilliageModEffect playerDistrictPilliageModEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"), &playerDistrictPilliageModEffect);
    static AdjustUnitNoForeignSpreadEffect adjustUnitNoForeignSpread;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD"), &adjustUnitNoForeignSpread);
    static AdjustPolicyAmenityEffect policyAmenity;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_POLICY_AMENITY"), &policyAmenity);
    static AdjustPolicyHousingEffect policyHousing;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_POLICY_HOUSING"), &policyHousing);
    static AdjustRiverDistrictEffect adjustRiverDistrictEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_RIVER_DISTRICT_PRODUCTION"), &adjustRiverDistrictEffect);
    static AdjustRiverWonderEffect adjustRiverWonderEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_RIVER_WONDER_PRODUCTION"), &adjustRiverWonderEffect);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION"), &adjustSpaceRaceProductionEffect);
    static AdjustTradeRouteCapacityEffect tradeCapacity;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_CAPACITY"), &tradeCapacity);
    static AdjustTradeRouteImmunityEffect routeImmunity;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY"), &routeImmunity);
    static AdjustTradeRouteYieldEffect tradeYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD"), &tradeYield);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE"), &tradeYield);
    static AdjustPlayerTradeRouteDomesticEffect domesticYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC"), &domesticYield);
    static AdjustPlayerTradeRouteForeignEffect foreignYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL"), &foreignYield);
    static AdjustTradeRouteYieldOtherEffect tradeYieldOther;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS"), &tradeYieldOther);
    static AdjustBarbarianCombatEffect barbarianCombatEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT"), &barbarianCombatEffect);
    static AdjustUnitXpEffect adjustUnitXp;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER"), &adjustUnitXp);
    static AdjustUnitChargesEffect adjustUnitCharges;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_BUILD_CHARGES"), &adjustUnitCharges);
    static AdjustUnitBypassWallEffect bypassWall;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_BYPASS_WALLS"), &bypassWall);
    static AdjustUnitCannotAttackEffect cannotAttack;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_CANNOT_ATTACK"), &cannotAttack);
    static AdjustUnitExtraMovesEffect unitExtraMoves;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT"), &unitExtraMoves);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"), nullptr);
    static AdjustUnitAttackWallEffect attackWall;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK"), &attackWall);
    static AdjustUnitAttackWallWholeGamePromotionClassEffect attackWallWholeGamePromotionClass;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_PROMOTION_CLASS"), &attackWallWholeGamePromotionClass);
    static AdjustUnitExtraMovesEffect friendlyTerritoryMovement;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT"),
                              &friendlyTerritoryMovement);
    static AdjustUnitGrantExperienceEffect grantExperience;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE"), &grantExperience);
    static AdjustUnitTerrainEffect ignoreTerrain;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST"), &ignoreTerrain);
    static AdjustUnitMovement unitMovement;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_MOVEMENT"), &unitMovement);
    static AdjustUnitUpgradeDiscountEffect adjustUnitUpgradeDiscount;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT"), &adjustUnitUpgradeDiscount);
    static AdjustPillageImprovementModEffect pillageImprovementModEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER"), &pillageImprovementModEffect);
    static AdjustSeeThroughEffect unitSeeThrough;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES"), &unitSeeThrough);
    static AdjustUnitSpyOperationTimeEffect spyOperationTime;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME"), &spyOperationTime);
    static AdjustUnitStrengthReductionEffect strengthReduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER"), &strengthReduction);
    static AdjustCityEraTagUnitProductionEffect eraTagProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION"), &eraTagProduction);
    static AdjustIgnoreZocEffect ignoreZoc;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_IGNORE_ZOC"), &ignoreZoc);
    static AdjustUnitMaintenanceDiscount unitMaintenanceDiscount;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT"), &unitMaintenanceDiscount);
    static AdjustMoveAndAttackEffect unitMoveAndAttack;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK"), &unitMoveAndAttack);
    static AdjustParadropEffect paradrop;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_PARADROP_ABILITY"), &paradrop);
    static AdjustUnitProductionEffect unitProduction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_PRODUCTION"), &unitProduction);
    static AdjustUnitPurchaseCostEffect unitPurchaseCost;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST"), &unitPurchaseCost);
    static AdjustUnitPropertyEffect adjustUnitProperty;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_PROPERTY"), &adjustUnitProperty);
    static AdjustUnitRockBandTourismBomValuePeaceEffect adjustUnitRockBandTourismBomValuePeace;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_ROCK_BAND_TOURISM_BOMB_VALUE_PEACE"), &adjustUnitRockBandTourismBomValuePeace);
    static AdjustUnitSeaMovesEffect adjustUnitSeaMoves;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_SEA_MOVEMENT"), &adjustUnitSeaMoves);
    static AdjustUnitSightEffect unitSight;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_UNIT_SIGHT"), &unitSight);
    static AdjustWmdCountEffect adjustWmdCount;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_PLAYER_WMD_COUNT"), &adjustWmdCount);
    static AdjustDistrictFeaturesEffect adjustDistrictFeaturesEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_VALID_FEATURES_DISTRICTS"), &adjustDistrictFeaturesEffect);
    static AdjustWonderFeaturesEffect adjustWonderFeaturesEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_VALID_FEATURES_WONDERS"), &adjustWonderFeaturesEffect);
    static AdjustPlayerWarWearinessModEffect playerWarWearinessModEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_WAR_WEARINESS"), &playerWarWearinessModEffect);
    static AdjustAllianceEnvoysEffect adjustAllianceEnvoys;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES"), &adjustAllianceEnvoys);
    static AdjustAlliancePlayerStrengthEffect adjustAlliancePlayerStrength;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER"), &adjustAlliancePlayerStrength);
    static AdjustAllianceResearchAgreementEffect adjustAllianceResearchAgreement;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ALLIANCE_RESEARCH_AGREEMENT"), &adjustAllianceResearchAgreement);
    static AdjustAllianceScienceEffect adjustAllianceScience;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ALLIANCE_SCIENCE_SHARING"), &adjustAllianceScience);
    static AdjustAllianceTourismEffect adjustAllianceTourism;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ALLIANCE_TOURISM_SHARING"), &adjustAllianceTourism);
    static AdjustAllianceYieldFromReligionEffect adjustAllianceYieldFromReligion;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION"), &adjustAllianceYieldFromReligion);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ASSIGN_CITY_PROPERTY"), nullptr);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ASSIGN_DISTRICT_PROPERTY"), nullptr);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ASSIGN_GAME_PROPERTY"), nullptr);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ASSIGN_PLAYER_PROPERTY"), nullptr);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ASSIGN_UNIT_PROPERTY"), nullptr);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_CITY_GRANT_HERO"), nullptr);
    static RecommissionReactorEffect recommissionReactor;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_CITY_RECOMMISSION_REACTOR"), &recommissionReactor);
    static DisableGrievanceDecayEffect disableGrievanceDecay;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY"), &disableGrievanceDecay);
    static EnableUnitFaithPurchaseEffect enableUnitFaithPurchase;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_ENABLE_UNIT_FAITH_PURCHASE"), &enableUnitFaithPurchase);
    static ExploreMapEffect exploreMap;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_EXPLORE_ENTIRE_MAP"), &exploreMap);
    static FeatureAdjacencyEffect featureAdjacencyEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_FEATURE_ADJACENCY"), &featureAdjacencyEffect);
    static GovernorCopyLuxuriesEffect governorCopyLuxuries;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_COPY_LUXURIES_FOR_IMPORT"), &governorCopyLuxuries);
    static GovernorCopyStrategicsEffect governorCopyStrategics;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT"), &governorCopyStrategics);
    static GovernorGrantEnvoysEffect governorGrantEnvoys;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED"), &governorGrantEnvoys);
    static GovernorIncreaseEnvoysEffect governorIncreaseEnvoys;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER"), &governorIncreaseEnvoys);
    static GrantAbilityEffect grantAbility;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_ABILITY"), &grantAbility);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA"), &grantAllTechBoostByEra);
    static GrantBuildingEffect grantBuildingEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_BUILDING_IN_CITY"), &grantBuildingEffect);
    static GrantInfluenceWonderEffect grantInfluenceWonderEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER"), &grantInfluenceWonderEffect);
    static GrantCityYieldEffect grantCityYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST"), &grantCityYield);
    static GrantCombatAdjacencyEffect combatAdjacency;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_COMBAT_ADJACENCY"), &combatAdjacency);
    static GrantGreatPersonEffect grantGreatPerson;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_GREAT_PERSON_CLASS_IN_CITY"), &grantGreatPerson);
    static GrantFreeResourceExtractionEffect grantFreeResourceExtraction;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_FREE_RESOURCE_EXTRACTED"), &grantFreeResourceExtraction);
    static GrantFreeResourceVisibilityEffect grantFreeResourceVisibility;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_FREE_RESOURCE_VISIBILITY"), &grantFreeResourceVisibility);
    static GrantInfluenceTokenEffect grantInfluenceToken;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_INFLUENCE_TOKEN"), &grantInfluenceToken);
    static GrantFaithFromHarvest grantFaithFromHarvest;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST"), &grantFaithFromHarvest);
    static GrantFaithFromFeature grantFaithFromFeature;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_PLAYER_FAITH_FROM_REMOVE_FEATURE"), &grantFaithFromFeature);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA"), &grantRandomTechBoostEffect);
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA"), &grantRandomCivicBoostEffect);
    static GrantSpyEffect grantSpy;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_SPY"), &grantSpy);
    static GrantUnitEffect grantUnit;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_UNIT_IN_CITY"), &grantUnit);
    static GrantYieldEffect grantYield;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_YIELD"), &grantYield);
    static GrantYieldFromYieldRateEffect grantYieldFromYieldRate;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_GRANT_YIELD_BASED_ON_CURRENT_YIELD_RATE"), &grantYieldFromYieldRate);
    static MountainTunnelEffect mountainTunnel;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_MOUNTAIN_PORTAL"), &mountainTunnel);
    static TerrainAdjacencyEffect terrainAdjacencyEffect;
    m_effectAnalyzers.emplace(Utilities::MakeHash("EFFECT_TERRAIN_ADJACENCY"), &terrainAdjacencyEffect);
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALL_CAPITAL_CITIES"), nullptr);
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALL_CAPITAL_DISTRICTS"), nullptr);
    static AllCitiesAnalyzer allCities;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALL_CITIES"), &allCities);
    static AllPlayersAnalyzer players;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALL_PLAYERS"), &players);
    static AllUnitsAnalyzer allUnits;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALL_UNITS"), &allUnits);
    static AllianceCitiesAnalyzer allianceCities;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALLIANCE_CITIES"), &allianceCities);
    static AllianceCombatsAnalyzer allianceCombats;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALLIANCE_COMBATS"), &allianceCombats);
    static AlliancePlayersAnalyzer alliancePlayers;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALLIANCE_PLAYERS"), &alliancePlayers);
    static AllianceTrainedUnitsAnalyzer allianceTrainedUnits;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALLIANCE_TRAINED_UNITS"), &allianceTrainedUnits);
    static AllianceTradeRoutesAnalyzer allianceTradeRoutes;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALLIANCE_TRADEROUTES"), &allianceTradeRoutes);
    static AllianceUnitsAnalyzer allianceUnits;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_ALLIANCE_UNITS"), &allianceUnits);
    static CityDistrictsAnalyzer cityDistricts;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_CITY_DISTRICTS"), &cityDistricts);
    static CityPlotYieldAnalyzer cityPlots;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_CITY_PLOT_YIELDS"), &cityPlots);
    static CityTrainedUnitsAnalyzer cityTrainedUnits;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_CITY_TRAINED_UNITS"), &cityTrainedUnits);
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_MAJOR_MINOR_PLAYERS"), nullptr);
    static MajorPlayersAnalyzer majorPlayers;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_MAJOR_PLAYERS"), &majorPlayers);
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_MINOR_PLAYERS"), nullptr);
    static OwnerAnalyzer owner;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_OWNER"), &owner);
    static PlayerCapitalCityAnalyzer capital;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_CITY"), &capital);
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_DISTRICTS"), nullptr);
    static PlayerCitiesAnalyzer cities;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_PLAYER_CITIES"), &cities);
    static PlayerDistrictsAnalyzer playerDistricts;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_PLAYER_DISTRICTS"), &playerDistricts);
    static PlayerPlotYieldsAnalyzer playerPlots;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_PLAYER_PLOT_YIELDS"), &playerPlots);
    static PlayerUnitsAnalyzer playerUnits;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_PLAYER_UNITS"), &playerUnits);
    static SinglePlotYieldsAnalyzer singlePlot;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_SINGLE_PLOT_YIELDS"), &singlePlot);
    static UnitCombatAnalyzer unitCombat;
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_UNIT_COMBAT"), &unitCombat);
    m_collectionAnalyzers.emplace(Utilities::MakeHash("COLLECTION_UNIT_NEAREST_CITY"), nullptr);
    static AlwaysMetRequirement alwaysMet;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_ALWAYS_MET"), &alwaysMet);
    static NeverMetRequirement neverMet;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_NEVER_MET"), &neverMet);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_MET"), nullptr);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_NOT_MET"), nullptr);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENTSET_IS_MET"), nullptr);
    static CityHasPantheonRequirement cityHasPantheon;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_FOLLOWS_PANTHEON"), &cityHasPantheon);
    static CityHasReligionRequirement cityHasReligion;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_FOLLOWS_RELIGION"), &cityHasReligion);
    static CityHasBuildingRequirement hasBuilding;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_BUILDING"), &hasBuilding);
    static CityHasDistrictRequirement hasDistrict;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_DISTRICT"), &hasDistrict);
    static CityHasDistrictsRequirement hasDistricts;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS"), &hasDistricts);
    static CityHasGarrisonRequirement hasGarrison;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_GARRISON_UNIT"), &hasGarrison);
    static CityHasGovernorRequirement cityGovernor;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_GOVERNOR"), &cityGovernor);
    static CityHasGoodDistrictRequirement hasGoodDistrict;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT"), &hasGoodDistrict);
    static CityHasPopulationRequirement population;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_HAS_X_POPULATION"), &population);
    static CityIsOwnerCapitalContinentRequirement cityIsOwnerCapitalContinent;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT"), &cityIsOwnerCapitalContinent);
    static CombatTypeMatchesRequirement combatType;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_COMBAT_TYPE_MATCHES"), &combatType);
    static DeclaredFriendRequirement declaredFriend;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_DECLARED_FRIEND"), &declaredFriend);
    static HasDelegationRequirement hasDelegation;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_DELEGATION"), &hasDelegation);
    static DistrictMatchesRequirement districtMatches;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_DISTRICT_TYPE_MATCHES"), &districtMatches);
    static HasDenouncedRequirement hasDenounced;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_DENOUNCED"), &hasDenounced);
    static HadFriendlyMeetingRequirement hadFriendlyMeeting;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_HAD_FRIENDLY_MEETING"), &hadFriendlyMeeting);
    static NearCultureBorderRequirement nearCultureBorderRequirement;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_NEAR_CULTURE_BORDER"), &nearCultureBorderRequirement);
    static OpponentIsBarbarianRequirement opponentIsBarbarian;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_BARBARIAN"), &opponentIsBarbarian);
    static OpponentIsDistrictRequirement opponentIsDistrict;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_DISTRICT"), &opponentIsDistrict);
    static OpponentIsFortifiedRequirement opponentIsFortified;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_FORTIFIED"), &opponentIsFortified);
    static OpponentPromotionClassRequirement opponentPromotionClass;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES"), &opponentPromotionClass);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES"), nullptr);
    static OpponentUnitDomainRequirement opponentDomain;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES"), &opponentDomain);
    static PlayerAttackingRequirement playerAttacking;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_IS_ATTACKING"), &playerAttacking);
    static PlayerAtPeaceRequirement peace;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_IS_AT_PEACE"), &peace);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_IS_BARBARIAN"), nullptr);
    static PlayerIsMinorCivRequirement playerIsMinorCiv;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_IS_MINOR"), &playerIsMinorCiv);
    static PlayerIsReligionFounderRequirement playerIsReligionFounder;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER"), &playerIsReligionFounder);
    static PlayerGaveInfluenceRequirement gave;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS"), &gave);
    static PlayerGaveMostInfluenceRequirement most;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GIVEN_MOST_INFLUENCE_TOKENS"), &most);
    static PlayerInGoldenAgeRequirement playerInGoldenAge;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GOLDEN_AGE"), &playerInGoldenAge);
    static PlayerHasPantheonRequirement playerHasPantheon;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_PANTHEON"), &playerHasPantheon);
    static PlotAdjacentToDistrictRequirement plotAdjacentToDistrict;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES"), &plotAdjacentToDistrict);
    static PlotAdjacentToCoastRequirement plotAdjacentToCoast;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_COAST"), &plotAdjacentToCoast);
    static PlotAdjacentToLakeRequirement plotAdjacentToLake;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_LAKE"), &plotAdjacentToLake);
    static PlotAdjacentToFeatureRequirement adjacentFeature;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES"), &adjacentFeature);
    static PlotAdjacentToImprovementRequirement plotAdjacentToImprovement;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES"), &plotAdjacentToImprovement);
    static PlotAdjacentToResourceRequirement plotAdjacentToResourceRequirement;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES"), &plotAdjacentToResourceRequirement);
    static PlotAdjacentToOwnerRequirement adjacentOwner;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_OWNER"), &adjacentOwner);
    static PlotAdjacentToWonderRequirement plotAdjacentToWonder;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_WONDER"), &plotAdjacentToWonder);
    static PlotAdjacentToRiverRequirement plotAdjacentToRiver;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_RIVER"), &plotAdjacentToRiver);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES"), nullptr);
    static PlotDistrictTypeRequirement plotDistrictType;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES"), &plotDistrictType);
    static PlotFeatureRequirement plotFeature;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES"), &plotFeature);
    static PlotHasDistrict plotDistrictExists;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_HAS_ANY_DISTRICT"), &plotDistrictExists);
    static PlotHasImprovement plotImprovementExists;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT"), &plotImprovementExists);
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES"), nullptr);
    static PlotImprovementTypeRequirement plotImprovementType;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES"), &plotImprovementType);
    static PlotAppealBetween plotAppealBetween;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_IS_APPEAL_BETWEEN"), &plotAppealBetween);
    static PlotIsCoastRequirement plotIsCoast;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_IS_COAST"), &plotIsCoast);
    static PlotIsHillsRequirement plotIsHills;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_IS_HILLS"), &plotIsHills);
    static PlotResourceClassRequirement plotResourceClassRequirement;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES"), &plotResourceClassRequirement);
    static PlotImprovedResourceClassRequirement plotImprovedResourceClassRequirement;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES"), &plotImprovedResourceClassRequirement);
    static PlotResourceTagRequirement plotResourceTagRequirement;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES"), &plotResourceTagRequirement);
    static PlotResourceTypeRequirement plotResourceType;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES"), &plotResourceType);
    static PlotResourceVisibleRequirement plotResourceVisible;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_VISIBLE"), &plotResourceVisible);
    static PlotTerrainMatchRequirement plotTerrainMatch;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES"), &plotTerrainMatch);
    static AllianceTradeRouteRequirement allianceRoute;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS"), &allianceRoute);
    static UnitPromotionClassMatchesRequirement unitPromotionClass;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES"), &unitPromotionClass);
    static UnitTagRequirement unitTag;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_UNIT_TAG_MATCHES"), &unitTag);
    static UnitTypeRequirement unitType;
    m_requirementAnalyzers.emplace(Utilities::MakeHash("REQUIREMENT_UNIT_TYPE_MATCHES"), &unitType);
}

// Linux XP2 RVA 0x20e7c20
GameEffectAnalyzer::~GameEffectAnalyzer() {
    m_effectAnalyzers.clear();
    m_collectionAnalyzers.clear();
}

// Missing XP2 handlers and registered handlers awaiting reconstruction
// both have null pointers. Only the latter make an analysis incomplete.
bool GameEffectAnalyzer::HasPendingRegistration(const GameEffects::SimpleModifierDefinition& mod) const {
    const auto* game = Context::Globals::GetGame();
    if (!game || !game->effects) return false;
    unsigned collection{}, effect{};
    if (!game->effects->GetModifierSystem().GetDynamicModifierDetails(mod.GetTypeId(), collection, effect)) {
        // A missing simulator product can hide a real AI pair. The loaded
        // DynamicModifiers row distinguishes that gap from an unknown type.
        for (const auto& row : game->effects->dynamicModifierTypes())
            if (row.type == mod.GetTypeId())
                return m_effectAnalyzers.contains(row.effect) && m_collectionAnalyzers.contains(row.collection);
        return false;
    }
    const auto pending = [](const auto& handlers, unsigned key) {
        const auto found = handlers.find(key);
        return found != handlers.end() && !found->second;
    };
    if (pending(m_effectAnalyzers, effect) || pending(m_collectionAnalyzers, collection)) return true;
    const auto& requirements = game->effects->GetRequirementSystem();
    const auto set = requirements.GetRequirementSetDefinition(mod.GetSubjectRequirementSetId());
    if (!set || m_requirementSetAnalyzers.contains(Utilities::MakeHash(set->GetId().c_str()))) return false;
    for (const auto& id : set->GetRequirements()) {
        const auto leaf = requirements.GetRequirementDefinition(id);
        if (leaf && pending(m_requirementAnalyzers, leaf->GetTypeId())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20e7d60
bool GameEffectAnalyzer::InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer) {
    /* XP2 assembly
    0x20e7d60: push   rbp
    0x20e7d61: push   r15
    0x20e7d63: push   r14
    0x20e7d65: push   r13
    0x20e7d67: push   r12
    0x20e7d69: push   rbx
    0x20e7d6a: sub    rsp,0x48
    0x20e7d6e: mov    r15,rdx
    0x20e7d71: mov    r14,rsi
    0x20e7d74: mov    r13,rdi
    0x20e7d77: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20e7d7c: mov    rdi,rax
    0x20e7d7f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20e7d84: mov    rbx,rax
    0x20e7d87: mov    DWORD PTR [rsp+0x14],0x0
    0x20e7d8f: mov    DWORD PTR [rsp+0x10],0x0
    0x20e7d97: test   rbx,rbx
    0x20e7d9a: je     20e7f2c
    0x20e7da0: mov    rdi,rbx
    0x20e7da3: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x20e7da8: mov    r12,rax
    0x20e7dab: mov    rdi,QWORD PTR [r14]
    0x20e7dae: mov    rax,QWORD PTR [rdi]
    0x20e7db1: call   QWORD PTR [rax+0x18]
    0x20e7db4: lea    rdx,[rsp+0x14]
    0x20e7db9: lea    rcx,[rsp+0x10]
    0x20e7dbe: mov    rdi,r12
    0x20e7dc1: mov    esi,eax
    0x20e7dc3: call   1ecc950 <GameEffects::ModifierSystem::GetDynamicModifierDetails(unsigned int, unsigned int&, unsigned int&) const@plt>
    0x20e7dc8: test   al,al
    0x20e7dca: je     20e7f2c
    0x20e7dd0: mov    rdi,rbx
    0x20e7dd3: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x20e7dd8: mov    r12,rax
    0x20e7ddb: lea    rsi,[rsp+0x10]
    0x20e7de0: mov    rdi,r13
    0x20e7de3: call   1f3d620 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> >, false> >::find(unsigned int const&)@plt>
    0x20e7de8: mov    rbx,rax
    0x20e7deb: mov    rdi,r13
    0x20e7dee: call   1e3ec60 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameEffectAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameEffectAnalysis*> >, false> >::end()@plt>
    0x20e7df3: cmp    rbx,rax
    0x20e7df6: je     20e7dfe
    0x20e7df8: mov    rax,QWORD PTR [rbx+0x18]
    0x20e7dfc: jmp    20e7e00
    0x20e7dfe: xor    eax,eax
    0x20e7e00: mov    QWORD PTR [r15],rax
    0x20e7e03: lea    rbp,[r13+0x48]
    0x20e7e07: lea    rsi,[rsp+0x14]
    0x20e7e0c: mov    rdi,rbp
    0x20e7e0f: call   1f71ce0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> >, false> >::find(unsigned int const&)@plt>
    0x20e7e14: mov    rbx,rax
    0x20e7e17: mov    rdi,rbp
    0x20e7e1a: call   1e5a880 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameCollectionAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameCollectionAnalysis*> >, false> >::end()@plt>
    0x20e7e1f: cmp    rbx,rax
    0x20e7e22: je     20e7e2a
    0x20e7e24: mov    rax,QWORD PTR [rbx+0x18]
    0x20e7e28: jmp    20e7e2c
    0x20e7e2a: xor    eax,eax
    0x20e7e2c: mov    QWORD PTR [r15+0x8],rax
    0x20e7e30: mov    rdi,QWORD PTR [r14]
    0x20e7e33: mov    rax,QWORD PTR [rdi]
    0x20e7e36: call   QWORD PTR [rax+0x68]
    0x20e7e39: lea    rdi,[rsp+0x18]
    0x20e7e3e: mov    rsi,r12
    0x20e7e41: mov    rdx,rax
    0x20e7e44: call   1e02fd0 <GameEffects::RequirementSystem::GetRequirementSetDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20e7e49: mov    rdi,QWORD PTR [rsp+0x18]
    0x20e7e4e: test   rdi,rdi
    0x20e7e51: je     20e7ece
    0x20e7e53: mov    rax,QWORD PTR [rdi]
    0x20e7e56: call   QWORD PTR [rax+0x10]
    0x20e7e59: mov    rdi,rax
    0x20e7e5c: add    rdi,0x1
    0x20e7e60: test   BYTE PTR [rax],0x1
    0x20e7e63: cmovne rdi,QWORD PTR [rax+0x10]
    0x20e7e68: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e7e6d: mov    DWORD PTR [rsp+0xc],eax
    0x20e7e71: mov    DWORD PTR [r15+0x10],eax
    0x20e7e75: lea    r12,[r13+0xd8]
    0x20e7e7c: lea    rsi,[rsp+0xc]
    0x20e7e81: mov    rdi,r12
    0x20e7e84: call   1ef22c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> >, false> >::find(unsigned int const&)@plt>
    0x20e7e89: mov    rbx,rax
    0x20e7e8c: mov    rdi,r12
    0x20e7e8f: call   1e357b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> >, false> >::end()@plt>
    0x20e7e94: cmp    rbx,rax
    0x20e7e97: jne    20e7ece
    0x20e7e99: add    r13,0x90
    0x20e7ea0: lea    rdi,[rsp+0x28]
    0x20e7ea5: lea    rsi,[rsp+0x18]
    0x20e7eaa: mov    rdx,r13
    0x20e7ead: call   1e17bb0 <GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)@plt>
    0x20e7eb2: lea    rsi,[rsp+0xc]
    0x20e7eb7: lea    rdx,[rsp+0x28]
    0x20e7ebc: mov    rdi,r12
    0x20e7ebf: call   1e156b0 <std::__1::pair<std::__1::__list_iterator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer>, void*>, bool> std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> >, false> >::emplace<unsigned int&, GameCore::AI::GameRequirementSetAnalyzer>(unsigned int&, GameCore::AI::GameRequirementSetAnalyzer&&)@plt>
    0x20e7ec4: lea    rdi,[rsp+0x28]
    0x20e7ec9: call   1e8c510 <GameCore::AI::GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer()@plt>
    0x20e7ece: mov    rdi,QWORD PTR [r14]
    0x20e7ed1: mov    rax,QWORD PTR [rdi]
    0x20e7ed4: call   QWORD PTR [rax+0x10]
    0x20e7ed7: lea    rdi,[r15+0x18]
    0x20e7edb: mov    rsi,rax
    0x20e7ede: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x20e7ee3: mov    rbx,QWORD PTR [r15]
    0x20e7ee6: test   rbx,rbx
    0x20e7ee9: je     20e7f22
    0x20e7eeb: mov    rax,QWORD PTR [r15+0x8]
    0x20e7eef: test   rax,rax
    0x20e7ef2: je     20e7f22
    0x20e7ef4: mov    rax,QWORD PTR [rbx]
    0x20e7ef7: mov    rbp,QWORD PTR [rax]
    0x20e7efa: mov    rdi,QWORD PTR [r14]
    0x20e7efd: mov    rax,QWORD PTR [rdi]
    0x20e7f00: call   QWORD PTR [rax+0x50]
    0x20e7f03: mov    rdi,rbx
    0x20e7f06: mov    rsi,rax
    0x20e7f09: call   rbp
    0x20e7f0b: mov    QWORD PTR [r15+0x30],rax
    0x20e7f0f: test   rax,rax
    0x20e7f12: je     20e7f22
    0x20e7f14: lea    rdi,[rsp+0x18]
    0x20e7f19: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x20e7f1e: mov    al,0x1
    0x20e7f20: jmp    20e7f2e
    0x20e7f22: lea    rdi,[rsp+0x18]
    0x20e7f27: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x20e7f2c: xor    eax,eax
    0x20e7f2e: add    rsp,0x48
    0x20e7f32: pop    rbx
    0x20e7f33: pop    r12
    0x20e7f35: pop    r13
    0x20e7f37: pop    r14
    0x20e7f39: pop    r15
    0x20e7f3b: pop    rbp
    0x20e7f3c: ret
    0x20e7f3d: mov    rbx,rax
    0x20e7f40: lea    rdi,[rsp+0x28]
    0x20e7f45: call   1e8c510 <GameCore::AI::GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer()@plt>
    0x20e7f4a: jmp    20e7f55
    0x20e7f4c: jmp    20e7f52
    0x20e7f4e: jmp    20e7f52
    0x20e7f50: jmp    20e7f52
    0x20e7f52: mov    rbx,rax
    0x20e7f55: lea    rdi,[rsp+0x18]
    0x20e7f5a: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x20e7f5f: mov    rdi,rbx
    0x20e7f62: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto* game = Context::Globals::GetGame();
    if (!game || !game->effects) return false;
    const auto& system = game->effects->GetModifierSystem();
    unsigned collection{}, effect{};
    if (!system.GetDynamicModifierDetails(mod->GetTypeId(), collection, effect)) return false;
    if (analyzer.EffectAnalyzerData) throw std::logic_error("AI modifier analyzer already owns data");
    const auto registered = m_effectAnalyzers.find(effect);
    const auto found = m_collectionAnalyzers.find(collection);
    if ((registered != m_effectAnalyzers.end() && !registered->second) ||
        (found != m_collectionAnalyzers.end() && !found->second))
        throw std::logic_error("unsupported AI modifier analysis for " + mod->GetId());
    analyzer.EffectAnalyzer = registered == m_effectAnalyzers.end() ? nullptr : registered->second;
    analyzer.CollectionAnalyzer = found == m_collectionAnalyzers.end() ? nullptr : found->second;
    const auto& requirements = game->effects->GetRequirementSystem();
    if (auto set = requirements.GetRequirementSetDefinition(mod->GetSubjectRequirementSetId())) {
        analyzer.SubjectRequirementHash = Utilities::MakeHash(set->GetId().c_str());
        if (!m_requirementSetAnalyzers.contains(analyzer.SubjectRequirementHash)) {
            for (const auto& id : set->GetRequirements()) {
                const auto leaf = requirements.GetRequirementDefinition(id);
                if (!leaf) continue;
                const auto handler = m_requirementAnalyzers.find(leaf->GetTypeId());
                if (handler != m_requirementAnalyzers.end() && !handler->second)
                    throw std::logic_error("unsupported AI requirement " + id);
            }
            GameEffects::RequirementSetDefinitionReference reference =
                std::const_pointer_cast<GameEffects::SimpleRequirementSetDefinition>(set);
            m_requirementSetAnalyzers.emplace(analyzer.SubjectRequirementHash,
                GameRequirementSetAnalyzer(reference, m_requirementAnalyzers));
        }
    }
    analyzer.ModifierId = mod->GetId();
    if (!analyzer.EffectAnalyzer || !analyzer.CollectionAnalyzer) return false;
    analyzer.EffectAnalyzerData = analyzer.EffectAnalyzer->InitializeData(mod->GetArguments());
    return analyzer.EffectAnalyzerData != nullptr;
}

const GameRequirementSetAnalyzer* GameEffectAnalyzer::FindSubjectRequirements(unsigned hash) {
    auto* game = Context::Globals::GetGame();
    if (!game || !game->global_ai) return nullptr;
    const auto& sets = game->GetGlobalAi().GetEffectAnalyzer().m_requirementSetAnalyzers;
    const auto found = sets.find(hash);
    return found == sets.end() ? nullptr : &found->second;
}

static bool IsOwnerImprovement(const ModifierAnalyzer& analyzer) {
    if (!dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer)) return false;
    if (dynamic_cast<const MountainTunnelEffect*>(analyzer.EffectAnalyzer))
        return !analyzer.EffectAnalyzerData;
    if (dynamic_cast<const AdjustCityYieldPerTerrainClassEffect*>(analyzer.EffectAnalyzer) ||
        dynamic_cast<const AdjustCityFreePowerEffect*>(analyzer.EffectAnalyzer) ||
        dynamic_cast<const AdjustImprovementHousingEffect*>(analyzer.EffectAnalyzer))
        return analyzer.EffectAnalyzerData != nullptr;
    return !analyzer.EffectAnalyzerData && dynamic_cast<const AdjustImprovementAmenityEffect*>(analyzer.EffectAnalyzer);
}

bool GameEffectAnalyzer::SupportsImprovementModifier(const ModifierAnalyzer& analyzer) {
    if (SupportsPlotYield(analyzer)) return true;
    return IsOwnerImprovement(analyzer) &&
           (!analyzer.SubjectRequirementHash || FindSubjectRequirements(analyzer.SubjectRequirementHash));
}

bool GameEffectAnalyzer::SupportsPlotYield(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const AdjustPlotYieldEffect*>(analyzer.EffectAnalyzer) &&
           (dynamic_cast<const PlayerPlotYieldsAnalyzer*>(analyzer.CollectionAnalyzer) ||
            dynamic_cast<const SinglePlotYieldsAnalyzer*>(analyzer.CollectionAnalyzer) ||
            (dynamic_cast<const CityPlotYieldAnalyzer*>(analyzer.CollectionAnalyzer) && Context::Globals::GetMap())) &&
           (!analyzer.SubjectRequirementHash || FindSubjectRequirements(analyzer.SubjectRequirementHash));
}

static bool IsOwnerDistrictEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer) &&
           (dynamic_cast<const AdjustCityUnitDomainProductionEffect*>(analyzer.EffectAnalyzer) ||
            dynamic_cast<const AdjustUnitPurchaseCostEffect*>(analyzer.EffectAnalyzer) ||
            dynamic_cast<const GrantInfluenceTokenEffect*>(analyzer.EffectAnalyzer));
}

static bool IsDistrictAmenityEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const AdjustCityAmenetiesEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityAmenetiesGovEffect*>(analyzer.EffectAnalyzer);
}

bool GameEffectAnalyzer::SupportsDistrictModifier(const ModifierAnalyzer& analyzer) {
    if (analyzer.SubjectRequirementHash && !FindSubjectRequirements(analyzer.SubjectRequirementHash)) return false;
    if (IsOwnerDistrictEffect(analyzer)) return true;
    if (dynamic_cast<const PlayerCitiesAnalyzer*>(analyzer.CollectionAnalyzer))
        return dynamic_cast<const AdjustDistrictProductionEffect*>(analyzer.EffectAnalyzer);
    if (!dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer) &&
        !dynamic_cast<const CityDistrictsAnalyzer*>(analyzer.CollectionAnalyzer)) return false;
    return IsDistrictAmenityEffect(analyzer) ||
           dynamic_cast<const AdjustDistrictAmenityEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustDistrictHousingEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustDistrictGreatPersonEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustDistrictBaseYieldEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustDistrictYieldChangeEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustDistrictYieldModifierEffect*>(analyzer.EffectAnalyzer);
}

static bool IsOwnerBuildingEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer) &&
           (dynamic_cast<const AdjustCityInnerDefenseEffect*>(analyzer.EffectAnalyzer) ||
            dynamic_cast<const AdjustDiplomaticFavorPerTurnEffect*>(analyzer.EffectAnalyzer));
}

static bool IsBuildingYield(const ModifierAnalyzer& analyzer) {
    const bool owner = dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer);
    if (owner && dynamic_cast<const AdjustCityFreePowerEffect*>(analyzer.EffectAnalyzer))
        return analyzer.EffectAnalyzerData != nullptr;
    if (owner && dynamic_cast<const AdjustTradeRouteCapacityEffect*>(analyzer.EffectAnalyzer)) return true;
    if (dynamic_cast<const CityTrainedUnitsAnalyzer*>(analyzer.CollectionAnalyzer))
        return dynamic_cast<const GrantAbilityEffect*>(analyzer.EffectAnalyzer);
    if (dynamic_cast<const CityDistrictsAnalyzer*>(analyzer.CollectionAnalyzer))
        return GameEffectAnalyzer::SupportsDistrictModifier(analyzer);
    if (!owner && !dynamic_cast<const PlayerCitiesAnalyzer*>(analyzer.CollectionAnalyzer)) return false;
    return dynamic_cast<const AdjustCityYieldEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityYieldModifierEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityDistrictYieldEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityPopulationYieldEffect*>(analyzer.EffectAnalyzer);
}

static bool IsCityGrowthEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const AdjustCityGrowthEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityPopulationEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityEntertainmentEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityExtraAmenityForLuxuryDiversityEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustBuildingHousingEffect*>(analyzer.EffectAnalyzer);
}

static bool IsCityIncomeEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const AdjustCityGreatPersonEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityPopulationGoldEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityPropertyEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityReligiousPressureEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityTourismImprovementsEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityTourismInEraEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityTourismPerFeatureEffect*>(analyzer.EffectAnalyzer);
}

static bool IsCitySecurityEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const AdjustCityAirDefenseEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityAttacksEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityBorderEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityCombatBonusEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCityIgnoreStrategicsEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCitySiegeProtectionEffect*>(analyzer.EffectAnalyzer) ||
           dynamic_cast<const AdjustCitySpyDefenseEffect*>(analyzer.EffectAnalyzer);
}

static bool IsStrategicBuildingEffect(const ModifierAnalyzer& analyzer) {
    return dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer) &&
           (dynamic_cast<const AdjustCityCorpsArmyProductionEffect*>(analyzer.EffectAnalyzer) ||
            dynamic_cast<const AdjustPlayerResourceStockpileCapEffect*>(analyzer.EffectAnalyzer));
}

bool GameEffectAnalyzer::SupportsBuildingModifier(const ModifierAnalyzer& analyzer) {
    // An initialized owner row can have no native effect analyzer, e.g. city identity.
    if (!analyzer.EffectAnalyzer)
        return dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer) && !analyzer.EffectAnalyzerData;
    if (SupportsPlotYield(analyzer)) return true;
    if (analyzer.EffectAnalyzerData && dynamic_cast<const PlayerCitiesAnalyzer*>(analyzer.CollectionAnalyzer) &&
        (dynamic_cast<const TerrainAdjacencyEffect*>(analyzer.EffectAnalyzer) ||
         dynamic_cast<const FeatureAdjacencyEffect*>(analyzer.EffectAnalyzer)))
        return !analyzer.SubjectRequirementHash || FindSubjectRequirements(analyzer.SubjectRequirementHash);
    if (IsOwnerBuildingEffect(analyzer))
        return !analyzer.SubjectRequirementHash || FindSubjectRequirements(analyzer.SubjectRequirementHash);
    const bool production = dynamic_cast<const AdjustCityProductionBuilding*>(analyzer.EffectAnalyzer) ||
                            dynamic_cast<const AdjustCityProductionDistrict*>(analyzer.EffectAnalyzer) ||
                            dynamic_cast<const AdjustCityProductionUnit*>(analyzer.EffectAnalyzer);
    const bool city = dynamic_cast<const OwnerAnalyzer*>(analyzer.CollectionAnalyzer) ||
                      dynamic_cast<const PlayerCapitalCityAnalyzer*>(analyzer.CollectionAnalyzer) ||
                      dynamic_cast<const PlayerCitiesAnalyzer*>(analyzer.CollectionAnalyzer);
    const bool district = dynamic_cast<const PlayerDistrictsAnalyzer*>(analyzer.CollectionAnalyzer);
    return (IsBuildingYield(analyzer) || IsStrategicBuildingEffect(analyzer) ||
            (production && (city || district)) ||
            (city && (IsCityGrowthEffect(analyzer) || IsCitySecurityEffect(analyzer) ||
                      IsCityIncomeEffect(analyzer) || IsDistrictAmenityEffect(analyzer)))) &&
           (!analyzer.SubjectRequirementHash || FindSubjectRequirements(analyzer.SubjectRequirementHash));
}

// Linux XP2 RVA 0x20e7f70
bool GameEffectAnalyzer::AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes) {
    /* XP2 assembly
    0x20e7f70: push   rbp
    0x20e7f71: push   r15
    0x20e7f73: push   r14
    0x20e7f75: push   r13
    0x20e7f77: push   r12
    0x20e7f79: push   rbx
    0x20e7f7a: sub    rsp,0x18
    0x20e7f7e: mov    r15,rdx
    0x20e7f81: mov    r14,rsi
    0x20e7f84: mov    rbx,rdi
    0x20e7f87: mov    eax,DWORD PTR [rbx+0xc8]
    0x20e7f8d: lea    ecx,[rax+0x1]
    0x20e7f90: mov    DWORD PTR [rbx+0xc8],ecx
    0x20e7f96: cmp    eax,0x2
    0x20e7f99: jg     20e80af
    0x20e7f9f: cmp    QWORD PTR [r14],0x0
    0x20e7fa3: je     20e80b3
    0x20e7fa9: cmp    QWORD PTR [r14+0x8],0x0
    0x20e7fae: je     20e80b3
    0x20e7fb4: mov    QWORD PTR [rbx+0xc0],0x0
    0x20e7fbf: mov    rdi,QWORD PTR [r14+0x8]
    0x20e7fc3: mov    rax,QWORD PTR [rdi]
    0x20e7fc6: mov    rsi,rbx
    0x20e7fc9: call   QWORD PTR [rax]
    0x20e7fcb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20e7fd0: mov    rdi,rax
    0x20e7fd3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20e7fd8: mov    rdi,rax
    0x20e7fdb: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x20e7fe0: mov    r12,rax
    0x20e7fe3: mov    rdi,QWORD PTR [r14+0x8]
    0x20e7fe7: mov    rax,QWORD PTR [rdi]
    0x20e7fea: mov    rsi,rbx
    0x20e7fed: call   QWORD PTR [rax+0x8]
    0x20e7ff0: test   al,al
    0x20e7ff2: je     20e808e
    0x20e7ff8: add    r12,0xd8
    0x20e7fff: lea    rax,[r14+0x10]
    0x20e8003: mov    QWORD PTR [rsp+0x10],rax
    0x20e8008: mov    r13d,0xffffffff
    0x20e800e: mov    DWORD PTR [rsp+0xc],0x0
    0x20e8016: cs nop WORD PTR [rax+rax*1+0x0]
    0x20e8020: add    r13d,0x1
    0x20e8024: cmp    r13d,0x32
    0x20e8028: ja     20e8087
    0x20e802a: mov    rdi,r12
    0x20e802d: mov    rsi,QWORD PTR [rsp+0x10]
    0x20e8032: call   1e44620 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> >, false> >::find(unsigned int const&) const@plt>
    0x20e8037: mov    rbp,rax
    0x20e803a: mov    rdi,r12
    0x20e803d: call   1e3dd00 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementSetAnalyzer> >, false> >::end() const@plt>
    0x20e8042: cmp    rbp,rax
    0x20e8045: je     20e805d
    0x20e8047: add    rbp,0x18
    0x20e804b: mov    rdi,rbp
    0x20e804e: mov    rsi,rbx
    0x20e8051: mov    rdx,r15
    0x20e8054: call   1e10ec0 <GameCore::AI::GameRequirementSetAnalyzer::MeetsRequirements(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20e8059: test   al,al
    0x20e805b: je     20e8076
    0x20e805d: mov    rdi,QWORD PTR [r14]
    0x20e8060: mov    rdx,QWORD PTR [r14+0x30]
    0x20e8064: mov    rax,QWORD PTR [rdi]
    0x20e8067: mov    rsi,rbx
    0x20e806a: mov    rcx,r15
    0x20e806d: call   QWORD PTR [rax+0x8]
    0x20e8070: mov    al,0x1
    0x20e8072: mov    DWORD PTR [rsp+0xc],eax
    0x20e8076: mov    rdi,QWORD PTR [r14+0x8]
    0x20e807a: mov    rax,QWORD PTR [rdi]
    0x20e807d: mov    rsi,rbx
    0x20e8080: call   QWORD PTR [rax+0x8]
    0x20e8083: test   al,al
    0x20e8085: jne    20e8020
    0x20e8087: test   BYTE PTR [rsp+0xc],0x1
    0x20e808c: jne    20e809e
    0x20e808e: mov    rdi,QWORD PTR [r14]
    0x20e8091: mov    rdx,QWORD PTR [r14+0x30]
    0x20e8095: mov    rax,QWORD PTR [rdi]
    0x20e8098: mov    rsi,rbx
    0x20e809b: call   QWORD PTR [rax+0x10]
    0x20e809e: mov    rdi,QWORD PTR [r14+0x8]
    0x20e80a2: mov    rax,QWORD PTR [rdi]
    0x20e80a5: mov    rsi,rbx
    0x20e80a8: call   QWORD PTR [rax+0x10]
    0x20e80ab: mov    al,0x1
    0x20e80ad: jmp    20e80b5
    0x20e80af: xor    eax,eax
    0x20e80b1: jmp    20e80bc
    0x20e80b3: xor    eax,eax
    0x20e80b5: add    DWORD PTR [rbx+0xc8],0xffffffff
    0x20e80bc: add    rsp,0x18
    0x20e80c0: pop    rbx
    0x20e80c1: pop    r12
    0x20e80c3: pop    r13
    0x20e80c5: pop    r14
    0x20e80c7: pop    r15
    0x20e80c9: pop    rbp
    0x20e80ca: ret
    */
    const int depth = analysis.AnalysisDepth;
    analysis.AnalysisDepth = static_cast<int>(static_cast<unsigned>(depth) + 1);
    if (depth > 2) return false;
    if (!analyzer.EffectAnalyzer || !analyzer.CollectionAnalyzer) {
        analysis.AnalysisDepth = depth;
        return false;
    }
    analysis.ExpectedBonusValue = 0;
    analysis.ExpectedTurnsToMeet = 0;
    const auto& collection = *analyzer.CollectionAnalyzer;
    collection.Reset(analysis);
    const auto* requirements = FindSubjectRequirements(analyzer.SubjectRequirementHash);
    bool available = true;
    bool visited = false;
    for (unsigned index = 0; collection.GetNext(analysis) && index <= 50; ++index) {
        if (requirements && !requirements->MeetsRequirements(analysis, changes)) continue;
        visited = true;
        const bool analyzed = analyzer.EffectAnalyzer->Analyze(analysis, analyzer.EffectAnalyzerData, changes);
        // XP2 counts a visit independently of Analyze's return. Preserve the
        // simulator's invalid-value path for missing city or player inputs.
        if (!analyzed && analyzer.EffectAnalyzerData &&
            ((analysis.DistrictInstance && IsDistrictAmenityEffect(analyzer)) ||
             (analysis.City && IsCityIncomeEffect(analyzer)) ||
             dynamic_cast<const GrantCombatAdjacencyEffect*>(analyzer.EffectAnalyzer) ||
             dynamic_cast<const PlayerTourismEffect*>(analyzer.EffectAnalyzer) ||
             dynamic_cast<const AdjustCityTourismEffect*>(analyzer.EffectAnalyzer)))
            available = false;
        if (!analyzed && analysis.Player && analysis.City) {
            const bool needsInputs = IsCityGrowthEffect(analyzer) || IsCitySecurityEffect(analyzer) || IsStrategicBuildingEffect(analyzer) ||
                                     IsOwnerBuildingEffect(analyzer) || IsOwnerDistrictEffect(analyzer);
            if (IsOwnerImprovement(analyzer) || (analyzer.EffectAnalyzerData && needsInputs)) available = false;
        }
    }
    if (!visited) analyzer.EffectAnalyzer->AnalyzeDefault(analysis, analyzer.EffectAnalyzerData);
    collection.ClearCollection(analysis);
    analysis.AnalysisDepth = int(unsigned(analysis.AnalysisDepth) - 1u);
    return available;
}

} // namespace GameCore::AI
