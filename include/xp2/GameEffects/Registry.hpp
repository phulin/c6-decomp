#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

template<> class Registry<xp2::Type<"GameEffects::IModifierCollectionFactory">> {
public:
    // XP2 declaration 0x241b4f0
    // DWARF: static GameEffects::Registry<GameEffects::IModifierCollectionFactory>::Types & GetTypes();
    static xp2::Type<"GameEffects::Registry<GameEffects::IModifierCollectionFactory>::Types"> & GetTypes();
    // XP2 declaration 0x243de00
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>">);
    // XP2 declaration 0x2456a40
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>">);
    // XP2 declaration 0x2457500
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>">);
    // XP2 declaration 0x24580b0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>">);
    // XP2 declaration 0x2458a50
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>">);
    // XP2 declaration 0x2459350
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>">);
    // XP2 declaration 0x2459df0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>">);
    // XP2 declaration 0x245a7b0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>">);
    // XP2 declaration 0x245b140
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>">);
    // XP2 declaration 0x245bc10
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>">);
    // XP2 declaration 0x245c4d0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>">);
    // XP2 declaration 0x245cda0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>">);
    // XP2 declaration 0x245d6b0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>">);
    // XP2 declaration 0x245ebd0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>">);
    // XP2 declaration 0x245f4d0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>">);
    // XP2 declaration 0x245fdd0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>">);
    // XP2 declaration 0x2460660
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>">);
    // XP2 declaration 0x2460ef0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>">);
    // XP2 declaration 0x2461780
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>">);
    // XP2 declaration 0x2462060
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>">);
    // XP2 declaration 0x2462930
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>">);
    // XP2 declaration 0x2463880
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>">);
    // XP2 declaration 0x2464140
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>">);
    // XP2 declaration 0x2464a10
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>">);
    // XP2 declaration 0x24652e0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>">);
    // XP2 declaration 0x2465bb0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>">);
    // XP2 declaration 0x2466550
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>">);
    // XP2 declaration 0x2466e50
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>">);
    // XP2 declaration 0x2467720
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>">);
    // XP2 declaration 0x25601e0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>">);
    // XP2 declaration 0x2560ab0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>">);
    // XP2 declaration 0x2561590
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>">);
    // XP2 declaration 0x2561e80
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>">);
    // XP2 declaration 0x25628f0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>">);
    // XP2 declaration 0x25631c0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>">);
    // XP2 declaration 0x2563a90
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>">);
    // XP2 declaration 0x25645f0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>">);
    // XP2 declaration 0x2564f90
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>">);
    // XP2 declaration 0x2565860
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>">);
    // XP2 declaration 0x2566130
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>">);
    // XP2 declaration 0x25669e0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>">);
    // XP2 declaration 0x25672d0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>">);
    // XP2 declaration 0x2567ba0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>">);
    // XP2 declaration 0x2568470
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>">);
    // XP2 declaration 0x2568d40
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>">);
    // XP2 declaration 0x2569610
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>">);
    // XP2 declaration 0x2569f60
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>">);
    // XP2 declaration 0x256a830
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>">);
    // XP2 declaration 0x256b100
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>">);
    // XP2 declaration 0x256baa0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>">);
    // XP2 declaration 0x256c480
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>">);
    // XP2 declaration 0x256cd50
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>">);
    // XP2 declaration 0x256d6b0
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>">);
    // XP2 declaration 0x256df80
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>">);
    // XP2 declaration 0x256ea40
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>">);
    // XP2 declaration 0x256f300
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>">);
    // XP2 declaration 0x256fc90
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>">);
    // XP2 declaration 0x2570560
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>">);
    // XP2 declaration 0x2570e30
    // DWARF: static void Register<GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>">);
};

template<> class Registry<xp2::Type<"GameEffects::IModifierEffectFactory">> {
public:
    // XP2 declaration 0x241b5f0
    // DWARF: static GameEffects::Registry<GameEffects::IModifierEffectFactory>::Types & GetTypes();
    static xp2::Type<"GameEffects::Registry<GameEffects::IModifierEffectFactory>::Types"> & GetTypes();
    // XP2 declaration 0x243f760
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>">);
    // XP2 declaration 0x2467ff0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>">);
    // XP2 declaration 0x2468570
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>">);
    // XP2 declaration 0x2468af0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>">);
    // XP2 declaration 0x2469050
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>">);
    // XP2 declaration 0x24695b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>">);
    // XP2 declaration 0x2469b10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>">);
    // XP2 declaration 0x246a060
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>">);
    // XP2 declaration 0x246a5c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>">);
    // XP2 declaration 0x246ab10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>">);
    // XP2 declaration 0x246b090
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>">);
    // XP2 declaration 0x246b5f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>">);
    // XP2 declaration 0x246bb50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>">);
    // XP2 declaration 0x246c0b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>">);
    // XP2 declaration 0x246c610
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>">);
    // XP2 declaration 0x246cb70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>">);
    // XP2 declaration 0x246d0d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>">);
    // XP2 declaration 0x246d630
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>">);
    // XP2 declaration 0x246db90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>">);
    // XP2 declaration 0x246e0f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>">);
    // XP2 declaration 0x246e720
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>">);
    // XP2 declaration 0x246ec80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>">);
    // XP2 declaration 0x246f1e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>">);
    // XP2 declaration 0x246f740
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>">);
    // XP2 declaration 0x246fca0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>">);
    // XP2 declaration 0x2470200
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>">);
    // XP2 declaration 0x2470780
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>">);
    // XP2 declaration 0x2470ce0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>">);
    // XP2 declaration 0x2471240
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>">);
    // XP2 declaration 0x24717a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>">);
    // XP2 declaration 0x2471d00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>">);
    // XP2 declaration 0x2472290
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>">);
    // XP2 declaration 0x24727f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>">);
    // XP2 declaration 0x2472d50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>">);
    // XP2 declaration 0x24732b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>">);
    // XP2 declaration 0x2473810
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>">);
    // XP2 declaration 0x2473da0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>">);
    // XP2 declaration 0x2474300
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>">);
    // XP2 declaration 0x2474860
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>">);
    // XP2 declaration 0x2474dc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>">);
    // XP2 declaration 0x2475320
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>">);
    // XP2 declaration 0x2475880
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>">);
    // XP2 declaration 0x2475de0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>">);
    // XP2 declaration 0x2476340
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>">);
    // XP2 declaration 0x24768a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>">);
    // XP2 declaration 0x2476e00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>">);
    // XP2 declaration 0x24774d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>">);
    // XP2 declaration 0x2477a30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>">);
    // XP2 declaration 0x2477f90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>">);
    // XP2 declaration 0x24784f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>">);
    // XP2 declaration 0x2478a50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>">);
    // XP2 declaration 0x2478fb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>">);
    // XP2 declaration 0x2479510
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>">);
    // XP2 declaration 0x2479a70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>">);
    // XP2 declaration 0x2479fd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>">);
    // XP2 declaration 0x247a530
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>">);
    // XP2 declaration 0x247aad0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>">);
    // XP2 declaration 0x247b030
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>">);
    // XP2 declaration 0x247b590
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>">);
    // XP2 declaration 0x247baf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>">);
    // XP2 declaration 0x247c090
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>">);
    // XP2 declaration 0x247c630
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>">);
    // XP2 declaration 0x247cbd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>">);
    // XP2 declaration 0x247d1d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>">);
    // XP2 declaration 0x247d730
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>">);
    // XP2 declaration 0x247dd30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>">);
    // XP2 declaration 0x247e290
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>">);
    // XP2 declaration 0x247e7f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>">);
    // XP2 declaration 0x247ed90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>">);
    // XP2 declaration 0x247f340
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>">);
    // XP2 declaration 0x247f8a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>">);
    // XP2 declaration 0x247fe00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>">);
    // XP2 declaration 0x2480360
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>">);
    // XP2 declaration 0x2480930
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>">);
    // XP2 declaration 0x2480eb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>">);
    // XP2 declaration 0x2481410
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>">);
    // XP2 declaration 0x2481970
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>">);
    // XP2 declaration 0x2481ed0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>">);
    // XP2 declaration 0x2482430
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>">);
    // XP2 declaration 0x2482990
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>">);
    // XP2 declaration 0x2482ef0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>">);
    // XP2 declaration 0x2483450
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>">);
    // XP2 declaration 0x24839b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>">);
    // XP2 declaration 0x2483f10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>">);
    // XP2 declaration 0x2484470
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>">);
    // XP2 declaration 0x24849d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>">);
    // XP2 declaration 0x2484f30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>">);
    // XP2 declaration 0x2485490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>">);
    // XP2 declaration 0x24859f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>">);
    // XP2 declaration 0x2485f50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>">);
    // XP2 declaration 0x24864b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>">);
    // XP2 declaration 0x2486a10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>">);
    // XP2 declaration 0x2486f70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>">);
    // XP2 declaration 0x24874d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>">);
    // XP2 declaration 0x2487a30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>">);
    // XP2 declaration 0x2487f90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>">);
    // XP2 declaration 0x24884f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>">);
    // XP2 declaration 0x2488a80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>">);
    // XP2 declaration 0x2488fe0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>">);
    // XP2 declaration 0x2489540
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>">);
    // XP2 declaration 0x2489aa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>">);
    // XP2 declaration 0x248a000
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>">);
    // XP2 declaration 0x248a560
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>">);
    // XP2 declaration 0x248aac0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>">);
    // XP2 declaration 0x248b020
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>">);
    // XP2 declaration 0x248b580
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>">);
    // XP2 declaration 0x248bae0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>">);
    // XP2 declaration 0x248c040
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>">);
    // XP2 declaration 0x248c5a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>">);
    // XP2 declaration 0x248cb00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>">);
    // XP2 declaration 0x248d080
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>">);
    // XP2 declaration 0x248d5e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>">);
    // XP2 declaration 0x248db40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>">);
    // XP2 declaration 0x248e0a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>">);
    // XP2 declaration 0x248e600
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>">);
    // XP2 declaration 0x248eb60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>">);
    // XP2 declaration 0x248f100
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>">);
    // XP2 declaration 0x248f660
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>">);
    // XP2 declaration 0x248fbc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>">);
    // XP2 declaration 0x2490120
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>">);
    // XP2 declaration 0x2490680
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>">);
    // XP2 declaration 0x2490be0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>">);
    // XP2 declaration 0x2491140
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>">);
    // XP2 declaration 0x24916e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>">);
    // XP2 declaration 0x2491c40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>">);
    // XP2 declaration 0x24921a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>">);
    // XP2 declaration 0x2492700
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>">);
    // XP2 declaration 0x2492c60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>">);
    // XP2 declaration 0x24931c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>">);
    // XP2 declaration 0x2493720
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>">);
    // XP2 declaration 0x2493c80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>">);
    // XP2 declaration 0x24941e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>">);
    // XP2 declaration 0x2494740
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>">);
    // XP2 declaration 0x2494ca0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>">);
    // XP2 declaration 0x2495200
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>">);
    // XP2 declaration 0x2495760
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>">);
    // XP2 declaration 0x2495cc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGoldInterestPercent>">);
    // XP2 declaration 0x2496260
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>">);
    // XP2 declaration 0x24967c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>">);
    // XP2 declaration 0x2496dc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>">);
    // XP2 declaration 0x2497320
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>">);
    // XP2 declaration 0x2497880
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>">);
    // XP2 declaration 0x2497de0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>">);
    // XP2 declaration 0x2498340
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>">);
    // XP2 declaration 0x24988a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>">);
    // XP2 declaration 0x2498e00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>">);
    // XP2 declaration 0x2499360
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>">);
    // XP2 declaration 0x24998c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>">);
    // XP2 declaration 0x2499e20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>">);
    // XP2 declaration 0x249a380
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>">);
    // XP2 declaration 0x249a8e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>">);
    // XP2 declaration 0x249afb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>">);
    // XP2 declaration 0x249b510
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>">);
    // XP2 declaration 0x249ba70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>">);
    // XP2 declaration 0x249bfd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSpyBonus>">);
    // XP2 declaration 0x249c530
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>">);
    // XP2 declaration 0x249ca90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStrengthModifier>">);
    // XP2 declaration 0x249d060
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>">);
    // XP2 declaration 0x249d5c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>">);
    // XP2 declaration 0x249db20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>">);
    // XP2 declaration 0x249e080
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourism>">);
    // XP2 declaration 0x249e5e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute>">);
    // XP2 declaration 0x249eb80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute>">);
    // XP2 declaration 0x249f120
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute>">);
    // XP2 declaration 0x249f6c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>">);
    // XP2 declaration 0x249fc60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>">);
    // XP2 declaration 0x24a01c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>">);
    // XP2 declaration 0x24a0760
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>">);
    // XP2 declaration 0x24a0cc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>">);
    // XP2 declaration 0x24a1260
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity>">);
    // XP2 declaration 0x24a17c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity>">);
    // XP2 declaration 0x24a1d20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>">);
    // XP2 declaration 0x24a2280
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>">);
    // XP2 declaration 0x24a27e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitWonderPercent>">);
    // XP2 declaration 0x24a2d40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>">);
    // XP2 declaration 0x24a32a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>">);
    // XP2 declaration 0x24a3a30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>">);
    // XP2 declaration 0x24a3f90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>">);
    // XP2 declaration 0x24a4650
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChange>">);
    // XP2 declaration 0x24a4bb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource>">);
    // XP2 declaration 0x24a5110
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>">);
    // XP2 declaration 0x24a5670
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken>">);
    // XP2 declaration 0x24a5bd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>">);
    // XP2 declaration 0x24a6130
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>">);
    // XP2 declaration 0x24a6690
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>">);
    // XP2 declaration 0x24a6bf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>">);
    // XP2 declaration 0x24a7460
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyAmenity>">);
    // XP2 declaration 0x24a79c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPolicyHousing>">);
    // XP2 declaration 0x24a7f20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>">);
    // XP2 declaration 0x24a8480
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>">);
    // XP2 declaration 0x24a89e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>">);
    // XP2 declaration 0x24a8f40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>">);
    // XP2 declaration 0x24a94a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>">);
    // XP2 declaration 0x24a9a00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>">);
    // XP2 declaration 0x24a9f60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>">);
    // XP2 declaration 0x24aa4c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>">);
    // XP2 declaration 0x24aaa20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>">);
    // XP2 declaration 0x24aaf80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>">);
    // XP2 declaration 0x24ab4e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>">);
    // XP2 declaration 0x24aba40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>">);
    // XP2 declaration 0x24abfa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>">);
    // XP2 declaration 0x24ac500
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>">);
    // XP2 declaration 0x24aca60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>">);
    // XP2 declaration 0x24acfc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>">);
    // XP2 declaration 0x24ad520
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>">);
    // XP2 declaration 0x24ada80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>">);
    // XP2 declaration 0x24adfe0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>">);
    // XP2 declaration 0x24ae580
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>">);
    // XP2 declaration 0x24aeb30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>">);
    // XP2 declaration 0x24af0e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>">);
    // XP2 declaration 0x24af680
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>">);
    // XP2 declaration 0x24afc20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>">);
    // XP2 declaration 0x24b0180
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>">);
    // XP2 declaration 0x24b06e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>">);
    // XP2 declaration 0x24b0c40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>">);
    // XP2 declaration 0x24b11a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>">);
    // XP2 declaration 0x24b1700
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>">);
    // XP2 declaration 0x24b1c60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>">);
    // XP2 declaration 0x24b21c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>">);
    // XP2 declaration 0x24b2720
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>">);
    // XP2 declaration 0x24b2c80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>">);
    // XP2 declaration 0x24b31e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>">);
    // XP2 declaration 0x24b3740
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>">);
    // XP2 declaration 0x24b3ca0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>">);
    // XP2 declaration 0x24b4200
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>">);
    // XP2 declaration 0x24b4770
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>">);
    // XP2 declaration 0x24b4cd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>">);
    // XP2 declaration 0x24b5260
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>">);
    // XP2 declaration 0x24b57c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>">);
    // XP2 declaration 0x24b5d10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>">);
    // XP2 declaration 0x24b6270
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>">);
    // XP2 declaration 0x24b67d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>">);
    // XP2 declaration 0x24b6d30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>">);
    // XP2 declaration 0x24b7290
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>">);
    // XP2 declaration 0x24b77f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>">);
    // XP2 declaration 0x24b7d50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>">);
    // XP2 declaration 0x24b82b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>">);
    // XP2 declaration 0x24b8810
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>">);
    // XP2 declaration 0x24b8d70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>">);
    // XP2 declaration 0x24b92d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>">);
    // XP2 declaration 0x24b9830
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>">);
    // XP2 declaration 0x24b9d90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>">);
    // XP2 declaration 0x24ba2f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>">);
    // XP2 declaration 0x24ba850
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>">);
    // XP2 declaration 0x24badb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>">);
    // XP2 declaration 0x24bb310
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>">);
    // XP2 declaration 0x24bb870
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>">);
    // XP2 declaration 0x24bbdd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>">);
    // XP2 declaration 0x24bc330
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>">);
    // XP2 declaration 0x24bc890
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>">);
    // XP2 declaration 0x24bcdf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>">);
    // XP2 declaration 0x24bd350
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>">);
    // XP2 declaration 0x24bd8b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>">);
    // XP2 declaration 0x24bde10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>">);
    // XP2 declaration 0x24be370
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>">);
    // XP2 declaration 0x24be8d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>">);
    // XP2 declaration 0x24bee30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>">);
    // XP2 declaration 0x24bf3a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>">);
    // XP2 declaration 0x24bf900
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>">);
    // XP2 declaration 0x24bfe60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>">);
    // XP2 declaration 0x24c03c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>">);
    // XP2 declaration 0x24c0920
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>">);
    // XP2 declaration 0x24c0e80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>">);
    // XP2 declaration 0x24c13e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>">);
    // XP2 declaration 0x24c1940
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>">);
    // XP2 declaration 0x24c1ea0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>">);
    // XP2 declaration 0x24c2400
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>">);
    // XP2 declaration 0x24c2960
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>">);
    // XP2 declaration 0x24c2ec0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>">);
    // XP2 declaration 0x24c3420
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>">);
    // XP2 declaration 0x24c3980
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>">);
    // XP2 declaration 0x24c3ee0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>">);
    // XP2 declaration 0x24c4440
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>">);
    // XP2 declaration 0x24c49a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>">);
    // XP2 declaration 0x24c4f00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>">);
    // XP2 declaration 0x24c5460
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>">);
    // XP2 declaration 0x24c5a50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>">);
    // XP2 declaration 0x24c5fb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>">);
    // XP2 declaration 0x24c6510
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>">);
    // XP2 declaration 0x24c6b10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>">);
    // XP2 declaration 0x24c7070
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>">);
    // XP2 declaration 0x24c75d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>">);
    // XP2 declaration 0x24c7b30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>">);
    // XP2 declaration 0x24c8090
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>">);
    // XP2 declaration 0x24c85f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>">);
    // XP2 declaration 0x24c8b50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>">);
    // XP2 declaration 0x24c90b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>">);
    // XP2 declaration 0x24c9610
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>">);
    // XP2 declaration 0x24c9b70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>">);
    // XP2 declaration 0x24ca0d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>">);
    // XP2 declaration 0x24ca660
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>">);
    // XP2 declaration 0x24cabc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>">);
    // XP2 declaration 0x24cb120
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>">);
    // XP2 declaration 0x24cb680
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>">);
    // XP2 declaration 0x24cbbe0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>">);
    // XP2 declaration 0x24cc140
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>">);
    // XP2 declaration 0x24cc6a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>">);
    // XP2 declaration 0x24ccc00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>">);
    // XP2 declaration 0x24cd160
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>">);
    // XP2 declaration 0x24cd6c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>">);
    // XP2 declaration 0x24cdc20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>">);
    // XP2 declaration 0x24ce180
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>">);
    // XP2 declaration 0x24ce6e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>">);
    // XP2 declaration 0x24cec40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>">);
    // XP2 declaration 0x24cf1c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>">);
    // XP2 declaration 0x24cf740
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>">);
    // XP2 declaration 0x24cfcc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>">);
    // XP2 declaration 0x24d0240
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>">);
    // XP2 declaration 0x24d07c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>">);
    // XP2 declaration 0x24d0fd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>">);
    // XP2 declaration 0x24d1550
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>">);
    // XP2 declaration 0x24d1ab0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>">);
    // XP2 declaration 0x24d2010
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>">);
    // XP2 declaration 0x24d2570
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>">);
    // XP2 declaration 0x24d2ea0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>">);
    // XP2 declaration 0x24d3400
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>">);
    // XP2 declaration 0x24d39d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>">);
    // XP2 declaration 0x24d3fa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>">);
    // XP2 declaration 0x24d4570
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>">);
    // XP2 declaration 0x24d4b50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>">);
    // XP2 declaration 0x24d5120
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>">);
    // XP2 declaration 0x24d56f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>">);
    // XP2 declaration 0x24d5cc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>">);
    // XP2 declaration 0x24d6290
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>">);
    // XP2 declaration 0x24d6860
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>">);
    // XP2 declaration 0x24d6e30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>">);
    // XP2 declaration 0x24d7400
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>">);
    // XP2 declaration 0x24d79d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>">);
    // XP2 declaration 0x24d7fa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>">);
    // XP2 declaration 0x24d8570
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>">);
    // XP2 declaration 0x24d8b30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>">);
    // XP2 declaration 0x24d9100
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>">);
    // XP2 declaration 0x24d96d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>">);
    // XP2 declaration 0x24d9ca0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>">);
    // XP2 declaration 0x24da260
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>">);
    // XP2 declaration 0x24da830
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>">);
    // XP2 declaration 0x24dae00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>">);
    // XP2 declaration 0x24db470
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>">);
    // XP2 declaration 0x24dba30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>">);
    // XP2 declaration 0x24dbff0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>">);
    // XP2 declaration 0x24dc5b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>">);
    // XP2 declaration 0x24dcb70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>">);
    // XP2 declaration 0x24dd130
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>">);
    // XP2 declaration 0x24dd700
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>">);
    // XP2 declaration 0x24ddcd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>">);
    // XP2 declaration 0x24de290
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>">);
    // XP2 declaration 0x24de850
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>">);
    // XP2 declaration 0x24dee10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>">);
    // XP2 declaration 0x24df3e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>">);
    // XP2 declaration 0x24df960
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>">);
    // XP2 declaration 0x24dff30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>">);
    // XP2 declaration 0x24e0490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>">);
    // XP2 declaration 0x24e09f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>">);
    // XP2 declaration 0x24e0f60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>">);
    // XP2 declaration 0x24e14a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>">);
    // XP2 declaration 0x24e1a00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>">);
    // XP2 declaration 0x24e1f60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>">);
    // XP2 declaration 0x24e24c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>">);
    // XP2 declaration 0x24e2a20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>">);
    // XP2 declaration 0x24e2f60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>">);
    // XP2 declaration 0x24e34a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>">);
    // XP2 declaration 0x24e3a00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>">);
    // XP2 declaration 0x24e3f60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>">);
    // XP2 declaration 0x24e44c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>">);
    // XP2 declaration 0x24e4a20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>">);
    // XP2 declaration 0x24e4f80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>">);
    // XP2 declaration 0x24e55d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>">);
    // XP2 declaration 0x24e5b30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>">);
    // XP2 declaration 0x24e6090
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>">);
    // XP2 declaration 0x24e65f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>">);
    // XP2 declaration 0x24e6b50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>">);
    // XP2 declaration 0x24e70b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>">);
    // XP2 declaration 0x24e7610
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>">);
    // XP2 declaration 0x24e7cb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>">);
    // XP2 declaration 0x24e8210
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>">);
    // XP2 declaration 0x24e8770
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>">);
    // XP2 declaration 0x24e8cb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>">);
    // XP2 declaration 0x24e9210
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>">);
    // XP2 declaration 0x24e9770
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>">);
    // XP2 declaration 0x24e9cd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>">);
    // XP2 declaration 0x24ea230
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>">);
    // XP2 declaration 0x24ea790
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>">);
    // XP2 declaration 0x24eacf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>">);
    // XP2 declaration 0x24eb270
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>">);
    // XP2 declaration 0x24eb7d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>">);
    // XP2 declaration 0x24ebd30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>">);
    // XP2 declaration 0x24ec270
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>">);
    // XP2 declaration 0x24ec7d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>">);
    // XP2 declaration 0x24ecf60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>">);
    // XP2 declaration 0x24ed4c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>">);
    // XP2 declaration 0x24eda20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>">);
    // XP2 declaration 0x24edf80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>">);
    // XP2 declaration 0x24ee4e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>">);
    // XP2 declaration 0x24eea40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>">);
    // XP2 declaration 0x24eefa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>">);
    // XP2 declaration 0x24ef530
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>">);
    // XP2 declaration 0x24efa90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>">);
    // XP2 declaration 0x24f0010
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>">);
    // XP2 declaration 0x24f0570
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>">);
    // XP2 declaration 0x24f0ad0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>">);
    // XP2 declaration 0x24f1030
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>">);
    // XP2 declaration 0x24f1590
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>">);
    // XP2 declaration 0x24f1af0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>">);
    // XP2 declaration 0x24f2050
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>">);
    // XP2 declaration 0x24f25b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>">);
    // XP2 declaration 0x24f2b60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>">);
    // XP2 declaration 0x24f30c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>">);
    // XP2 declaration 0x24f3620
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>">);
    // XP2 declaration 0x24f3b80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>">);
    // XP2 declaration 0x24f40e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>">);
    // XP2 declaration 0x24f46b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>">);
    // XP2 declaration 0x24f4c10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>">);
    // XP2 declaration 0x24f5170
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>">);
    // XP2 declaration 0x24f56d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>">);
    // XP2 declaration 0x24f5c30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>">);
    // XP2 declaration 0x24f6180
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>">);
    // XP2 declaration 0x24f66e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>">);
    // XP2 declaration 0x24f6c30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>">);
    // XP2 declaration 0x24f7190
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>">);
    // XP2 declaration 0x24f76f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>">);
    // XP2 declaration 0x24f7c50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>">);
    // XP2 declaration 0x24f81b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>">);
    // XP2 declaration 0x24f8710
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>">);
    // XP2 declaration 0x24f8c70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>">);
    // XP2 declaration 0x24f91c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>">);
    // XP2 declaration 0x24f9720
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>">);
    // XP2 declaration 0x24f9c70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>">);
    // XP2 declaration 0x24fa1d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>">);
    // XP2 declaration 0x24fa850
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>">);
    // XP2 declaration 0x24fadb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>">);
    // XP2 declaration 0x24fb370
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>">);
    // XP2 declaration 0x24fbab0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>">);
    // XP2 declaration 0x2571700
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>">);
    // XP2 declaration 0x2571c60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>">);
    // XP2 declaration 0x25721c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>">);
    // XP2 declaration 0x2572720
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>">);
    // XP2 declaration 0x2572c70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>">);
    // XP2 declaration 0x25731b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>">);
    // XP2 declaration 0x2573710
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>">);
    // XP2 declaration 0x2573c70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>">);
    // XP2 declaration 0x25741d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>">);
    // XP2 declaration 0x2574730
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>">);
    // XP2 declaration 0x2574c90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>">);
    // XP2 declaration 0x2575210
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>">);
    // XP2 declaration 0x2575770
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>">);
    // XP2 declaration 0x2575cd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>">);
    // XP2 declaration 0x2576230
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>">);
    // XP2 declaration 0x2576790
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>">);
    // XP2 declaration 0x2576cf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>">);
    // XP2 declaration 0x2577250
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>">);
    // XP2 declaration 0x25777b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>">);
    // XP2 declaration 0x2577d10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>">);
    // XP2 declaration 0x2578270
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>">);
    // XP2 declaration 0x25787d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>">);
    // XP2 declaration 0x2578d30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>">);
    // XP2 declaration 0x2579290
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>">);
    // XP2 declaration 0x25797f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>">);
    // XP2 declaration 0x2579d50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>">);
    // XP2 declaration 0x257a2b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>">);
    // XP2 declaration 0x257a850
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>">);
    // XP2 declaration 0x257adb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>">);
    // XP2 declaration 0x257b310
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>">);
    // XP2 declaration 0x257b870
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>">);
    // XP2 declaration 0x257bdd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>">);
    // XP2 declaration 0x257c330
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>">);
    // XP2 declaration 0x257c890
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>">);
    // XP2 declaration 0x257cdf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>">);
    // XP2 declaration 0x257d350
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>">);
    // XP2 declaration 0x257d8b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>">);
    // XP2 declaration 0x257de10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>">);
    // XP2 declaration 0x257e370
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>">);
    // XP2 declaration 0x257e8d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>">);
    // XP2 declaration 0x257ee30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>">);
    // XP2 declaration 0x257f3d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>">);
    // XP2 declaration 0x257f930
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>">);
    // XP2 declaration 0x257fe90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>">);
    // XP2 declaration 0x2580410
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>">);
    // XP2 declaration 0x2580970
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>">);
    // XP2 declaration 0x2580ed0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>">);
    // XP2 declaration 0x2581430
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>">);
    // XP2 declaration 0x2581990
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>">);
    // XP2 declaration 0x2581f40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>">);
    // XP2 declaration 0x2582510
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>">);
    // XP2 declaration 0x2582a70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>">);
    // XP2 declaration 0x2582fd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>">);
    // XP2 declaration 0x2583570
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>">);
    // XP2 declaration 0x2583ad0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>">);
    // XP2 declaration 0x2584030
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>">);
    // XP2 declaration 0x2584590
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>">);
    // XP2 declaration 0x2584af0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>">);
    // XP2 declaration 0x2585050
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>">);
    // XP2 declaration 0x25855b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>">);
    // XP2 declaration 0x2585b10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>">);
    // XP2 declaration 0x2586070
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>">);
    // XP2 declaration 0x25865d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>">);
    // XP2 declaration 0x2586b30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>">);
    // XP2 declaration 0x2587090
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>">);
    // XP2 declaration 0x25875f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>">);
    // XP2 declaration 0x2587b50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>">);
    // XP2 declaration 0x25880b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>">);
    // XP2 declaration 0x2588610
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>">);
    // XP2 declaration 0x2588b70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>">);
    // XP2 declaration 0x25890d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>">);
    // XP2 declaration 0x2589630
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>">);
    // XP2 declaration 0x2589b90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>">);
    // XP2 declaration 0x258a0f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>">);
    // XP2 declaration 0x258a650
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>">);
    // XP2 declaration 0x258abb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>">);
    // XP2 declaration 0x258b110
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>">);
    // XP2 declaration 0x258b670
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>">);
    // XP2 declaration 0x258bbd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>">);
    // XP2 declaration 0x258c130
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>">);
    // XP2 declaration 0x258c690
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>">);
    // XP2 declaration 0x258cbf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>">);
    // XP2 declaration 0x258d150
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>">);
    // XP2 declaration 0x258d6b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>">);
    // XP2 declaration 0x258dc10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGovernorPoints>">);
    // XP2 declaration 0x258e170
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>">);
    // XP2 declaration 0x258e710
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>">);
    // XP2 declaration 0x258ec70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>">);
    // XP2 declaration 0x258f1d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>">);
    // XP2 declaration 0x258f730
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>">);
    // XP2 declaration 0x258fc90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>">);
    // XP2 declaration 0x25901f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>">);
    // XP2 declaration 0x2590750
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitProjectPercent>">);
    // XP2 declaration 0x2590cb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>">);
    // XP2 declaration 0x2591250
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>">);
    // XP2 declaration 0x25917b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>">);
    // XP2 declaration 0x2591d10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>">);
    // XP2 declaration 0x2592270
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>">);
    // XP2 declaration 0x25927f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>">);
    // XP2 declaration 0x2592d90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>">);
    // XP2 declaration 0x2593340
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>">);
    // XP2 declaration 0x25938a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>">);
    // XP2 declaration 0x2593e20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>">);
    // XP2 declaration 0x2594380
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>">);
    // XP2 declaration 0x25948e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>">);
    // XP2 declaration 0x2594e40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>">);
    // XP2 declaration 0x25953a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>">);
    // XP2 declaration 0x2595900
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>">);
    // XP2 declaration 0x2595e60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>">);
    // XP2 declaration 0x25963c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>">);
    // XP2 declaration 0x2596950
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>">);
    // XP2 declaration 0x2596eb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>">);
    // XP2 declaration 0x2597410
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>">);
    // XP2 declaration 0x2597990
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>">);
    // XP2 declaration 0x2597ef0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>">);
    // XP2 declaration 0x2598450
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>">);
    // XP2 declaration 0x25989b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>">);
    // XP2 declaration 0x2598f10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>">);
    // XP2 declaration 0x2599470
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>">);
    // XP2 declaration 0x25999d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>">);
    // XP2 declaration 0x2599f30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>">);
    // XP2 declaration 0x259a490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>">);
    // XP2 declaration 0x259aa40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>">);
    // XP2 declaration 0x259aff0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>">);
    // XP2 declaration 0x259b580
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>">);
    // XP2 declaration 0x259bb50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>">);
    // XP2 declaration 0x259c120
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>">);
    // XP2 declaration 0x259c6f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>">);
    // XP2 declaration 0x259ccb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>">);
    // XP2 declaration 0x259d270
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>">);
    // XP2 declaration 0x259d830
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>">);
    // XP2 declaration 0x259ddf0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>">);
    // XP2 declaration 0x259e3c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>">);
    // XP2 declaration 0x259e980
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>">);
    // XP2 declaration 0x259ef50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>">);
    // XP2 declaration 0x259f490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>">);
    // XP2 declaration 0x259f9f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>">);
    // XP2 declaration 0x259ff50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>">);
    // XP2 declaration 0x25a04b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>">);
    // XP2 declaration 0x25a0a10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>">);
    // XP2 declaration 0x25a0fb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>">);
    // XP2 declaration 0x25a1510
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>">);
    // XP2 declaration 0x25a1a70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>">);
    // XP2 declaration 0x25a1fd0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>">);
    // XP2 declaration 0x25a2530
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>">);
    // XP2 declaration 0x25a2a90
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>">);
    // XP2 declaration 0x25a3050
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>">);
    // XP2 declaration 0x25a3620
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>">);
    // XP2 declaration 0x25a3b80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>">);
    // XP2 declaration 0x25e0ea0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>">);
    // XP2 declaration 0x25e1400
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>">);
    // XP2 declaration 0x25e1960
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>">);
    // XP2 declaration 0x25e1ea0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>">);
    // XP2 declaration 0x25e2400
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>">);
    // XP2 declaration 0x25e2960
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>">);
    // XP2 declaration 0x25e2ec0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>">);
    // XP2 declaration 0x25e3420
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>">);
    // XP2 declaration 0x25e3980
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>">);
    // XP2 declaration 0x25e3ee0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>">);
    // XP2 declaration 0x25e4440
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>">);
    // XP2 declaration 0x25e49a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>">);
    // XP2 declaration 0x25e4f30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>">);
    // XP2 declaration 0x25e5490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>">);
    // XP2 declaration 0x25e59f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>">);
    // XP2 declaration 0x25e5f50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>">);
    // XP2 declaration 0x25e64b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>">);
    // XP2 declaration 0x25e6a10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>">);
    // XP2 declaration 0x25e6f80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>">);
    // XP2 declaration 0x25e74e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>">);
    // XP2 declaration 0x25e7a40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>">);
    // XP2 declaration 0x25e7fa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>">);
    // XP2 declaration 0x25e8500
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>">);
    // XP2 declaration 0x25e8a60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>">);
    // XP2 declaration 0x25e8fc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>">);
    // XP2 declaration 0x25e9520
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>">);
    // XP2 declaration 0x25e9a80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>">);
    // XP2 declaration 0x25e9fe0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>">);
    // XP2 declaration 0x25ea540
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>">);
    // XP2 declaration 0x25eaaa0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>">);
    // XP2 declaration 0x25eb000
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>">);
    // XP2 declaration 0x25eb560
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>">);
    // XP2 declaration 0x25ebac0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>">);
    // XP2 declaration 0x25ec020
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>">);
    // XP2 declaration 0x25ec580
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>">);
    // XP2 declaration 0x25ecac0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>">);
    // XP2 declaration 0x25ed000
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>">);
    // XP2 declaration 0x25ed560
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>">);
    // XP2 declaration 0x25edac0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>">);
    // XP2 declaration 0x25ee020
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>">);
    // XP2 declaration 0x25ee580
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>">);
    // XP2 declaration 0x25eeae0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>">);
    // XP2 declaration 0x25ef040
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>">);
    // XP2 declaration 0x25ef5a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>">);
    // XP2 declaration 0x25efb00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>">);
    // XP2 declaration 0x25f0060
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>">);
    // XP2 declaration 0x25f05c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>">);
    // XP2 declaration 0x25f0b20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>">);
    // XP2 declaration 0x25f1080
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>">);
    // XP2 declaration 0x25f15e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>">);
    // XP2 declaration 0x25f1b40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>">);
    // XP2 declaration 0x25f20a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>">);
    // XP2 declaration 0x25f2600
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>">);
    // XP2 declaration 0x25f2b80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>">);
    // XP2 declaration 0x25f30e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>">);
    // XP2 declaration 0x25f3640
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>">);
    // XP2 declaration 0x25f3df0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>">);
    // XP2 declaration 0x25f4350
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>">);
    // XP2 declaration 0x25f48b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>">);
    // XP2 declaration 0x25f4e10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>">);
    // XP2 declaration 0x25f5370
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>">);
    // XP2 declaration 0x25f58d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>">);
    // XP2 declaration 0x25f5e30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>">);
    // XP2 declaration 0x25f6390
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>">);
    // XP2 declaration 0x25f6930
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>">);
    // XP2 declaration 0x25f6ed0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>">);
    // XP2 declaration 0x25f7430
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>">);
    // XP2 declaration 0x25f7990
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>">);
    // XP2 declaration 0x25f7ef0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>">);
    // XP2 declaration 0x25f8450
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>">);
    // XP2 declaration 0x25f89b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>">);
    // XP2 declaration 0x25f8f10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>">);
    // XP2 declaration 0x25f9470
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>">);
    // XP2 declaration 0x25f99d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>">);
    // XP2 declaration 0x25f9f30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>">);
    // XP2 declaration 0x25fa490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>">);
    // XP2 declaration 0x25fa9d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>">);
    // XP2 declaration 0x25faf30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>">);
    // XP2 declaration 0x25fb490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>">);
    // XP2 declaration 0x25fb9f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>">);
    // XP2 declaration 0x25fbf50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>">);
    // XP2 declaration 0x25fc4b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>">);
    // XP2 declaration 0x25fca10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>">);
    // XP2 declaration 0x25fcf70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>">);
    // XP2 declaration 0x25fd4d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>">);
    // XP2 declaration 0x25fda30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>">);
    // XP2 declaration 0x25fe050
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>">);
    // XP2 declaration 0x25fe5b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>">);
    // XP2 declaration 0x25feb10
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerExtraFavorPerTurn>">);
    // XP2 declaration 0x25ff070
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>">);
    // XP2 declaration 0x25ff5d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction>">);
    // XP2 declaration 0x25ffb30
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>">);
    // XP2 declaration 0x2600090
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>">);
    // XP2 declaration 0x26005f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>">);
    // XP2 declaration 0x2600b50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>">);
    // XP2 declaration 0x26010b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOverallTourismReduction>">);
    // XP2 declaration 0x2601610
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>">);
    // XP2 declaration 0x2601b70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPreventHarvestResource>">);
    // XP2 declaration 0x26020d0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>">);
    // XP2 declaration 0x2602660
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>">);
    // XP2 declaration 0x2602bc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>">);
    // XP2 declaration 0x2603120
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>">);
    // XP2 declaration 0x2603680
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>">);
    // XP2 declaration 0x2603c20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>">);
    // XP2 declaration 0x26041c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType>">);
    // XP2 declaration 0x2604740
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType>">);
    // XP2 declaration 0x2604ca0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier>">);
    // XP2 declaration 0x2605200
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>">);
    // XP2 declaration 0x2605740
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>">);
    // XP2 declaration 0x2605ca0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>">);
    // XP2 declaration 0x2606200
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>">);
    // XP2 declaration 0x2606760
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>">);
    // XP2 declaration 0x2606cc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier>">);
    // XP2 declaration 0x2607220
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>">);
    // XP2 declaration 0x2607780
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>">);
    // XP2 declaration 0x2607ce0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>">);
    // XP2 declaration 0x2608240
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>">);
    // XP2 declaration 0x26087a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>">);
    // XP2 declaration 0x2608d00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>">);
    // XP2 declaration 0x2609260
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>">);
    // XP2 declaration 0x26097c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>">);
    // XP2 declaration 0x2609d20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>">);
    // XP2 declaration 0x260a280
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>">);
    // XP2 declaration 0x260a7e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>">);
    // XP2 declaration 0x260ad40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>">);
    // XP2 declaration 0x260b2a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>">);
    // XP2 declaration 0x260b800
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>">);
    // XP2 declaration 0x260bd60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>">);
    // XP2 declaration 0x260c2c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>">);
    // XP2 declaration 0x260c820
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>">);
    // XP2 declaration 0x260cd80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>">);
    // XP2 declaration 0x260d2e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>">);
    // XP2 declaration 0x260d840
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>">);
    // XP2 declaration 0x260dda0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>">);
    // XP2 declaration 0x260e300
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>">);
    // XP2 declaration 0x260e860
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>">);
    // XP2 declaration 0x260edc0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>">);
    // XP2 declaration 0x260f320
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>">);
    // XP2 declaration 0x260f880
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>">);
    // XP2 declaration 0x260fde0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>">);
    // XP2 declaration 0x2610340
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>">);
    // XP2 declaration 0x26108a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>">);
    // XP2 declaration 0x2610e00
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>">);
    // XP2 declaration 0x2611360
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>">);
    // XP2 declaration 0x26118c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>">);
    // XP2 declaration 0x2611e20
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>">);
    // XP2 declaration 0x2612380
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>">);
    // XP2 declaration 0x26128e0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>">);
    // XP2 declaration 0x2612e40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>">);
    // XP2 declaration 0x26133a0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>">);
    // XP2 declaration 0x2613900
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>">);
    // XP2 declaration 0x2613e60
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>">);
    // XP2 declaration 0x26143c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>">);
    // XP2 declaration 0x2614920
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>">);
    // XP2 declaration 0x2614ea0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>">);
    // XP2 declaration 0x2615400
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>">);
    // XP2 declaration 0x2615960
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>">);
    // XP2 declaration 0x2615ec0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>">);
    // XP2 declaration 0x2616420
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>">);
    // XP2 declaration 0x2616970
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>">);
    // XP2 declaration 0x2616ef0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>">);
    // XP2 declaration 0x2617470
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>">);
    // XP2 declaration 0x26179f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>">);
    // XP2 declaration 0x2617f50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>">);
    // XP2 declaration 0x2618490
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>">);
    // XP2 declaration 0x2618a70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>">);
    // XP2 declaration 0x2619040
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>">);
    // XP2 declaration 0x2619610
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>">);
    // XP2 declaration 0x2619be0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>">);
    // XP2 declaration 0x261a1b0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>">);
    // XP2 declaration 0x261a780
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>">);
    // XP2 declaration 0x261ad50
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>">);
    // XP2 declaration 0x261b320
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>">);
    // XP2 declaration 0x261b8f0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>">);
    // XP2 declaration 0x261beb0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>">);
    // XP2 declaration 0x261c470
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>">);
    // XP2 declaration 0x261ca40
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>">);
    // XP2 declaration 0x261d000
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>">);
    // XP2 declaration 0x261d560
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>">);
    // XP2 declaration 0x261dac0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>">);
    // XP2 declaration 0x261e020
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>">);
    // XP2 declaration 0x261e560
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>">);
    // XP2 declaration 0x261eac0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>">);
    // XP2 declaration 0x261f020
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>">);
    // XP2 declaration 0x261f580
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>">);
    // XP2 declaration 0x261fc70
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>">);
    // XP2 declaration 0x26201c0
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>">);
    // XP2 declaration 0x2620720
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>">);
    // XP2 declaration 0x2620c80
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>">);
    // XP2 declaration 0x2621240
    // DWARF: static void Register<GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>">);
};

template<> class Registry<xp2::Type<"GameEffects::IRequirementFactory">> {
public:
    // XP2 declaration 0x241b650
    // DWARF: static GameEffects::Registry<GameEffects::IRequirementFactory>::Types & GetTypes();
    static xp2::Type<"GameEffects::Registry<GameEffects::IRequirementFactory>::Types"> & GetTypes();
    // XP2 declaration 0x244ff60
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AlwaysMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AlwaysMet>">);
    // XP2 declaration 0x2450900
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionAllMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionAllMet>">);
    // XP2 declaration 0x2451190
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionAnyMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionAnyMet>">);
    // XP2 declaration 0x24519a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountAtLeast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountAtLeast>">);
    // XP2 declaration 0x24521a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountEquals> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountEquals>">);
    // XP2 declaration 0x24529a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountGreaterThan> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountGreaterThan>">);
    // XP2 declaration 0x2453da0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Met> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Met>">);
    // XP2 declaration 0x2454590
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NeverMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NeverMet>">);
    // XP2 declaration 0x2454d80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NotMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NotMet>">);
    // XP2 declaration 0x24fc040
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>">);
    // XP2 declaration 0x24fc850
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>">);
    // XP2 declaration 0x24fd120
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>">);
    // XP2 declaration 0x24fdc00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsPantheon> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsPantheon>">);
    // XP2 declaration 0x24fe610
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsReligion>">);
    // XP2 declaration 0x24fee40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasAnyWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasAnyWonder>">);
    // XP2 declaration 0x24ff870
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuilding>">);
    // XP2 declaration 0x25000d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasCounterspy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasCounterspy>">);
    // XP2 declaration 0x2500900
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFeature> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFeature>">);
    // XP2 declaration 0x25015a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasNationalPark> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasNationalPark>">);
    // XP2 declaration 0x2501fb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasResourceTypeImproved> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasResourceTypeImproved>">);
    // XP2 declaration 0x2502a80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOriginalCapital> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOriginalCapital>">);
    // XP2 declaration 0x2503260
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOwnerCapitalContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOwnerCapitalContinent>">);
    // XP2 declaration 0x2503a70
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsProducingProject> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsProducingProject>">);
    // XP2 declaration 0x2504280
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLocationMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLocationMatches>">);
    // XP2 declaration 0x2504a70
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOriginalOwner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOriginalOwner>">);
    // XP2 declaration 0x2505250
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityTransferTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityTransferTypeMatches>">);
    // XP2 declaration 0x2505a40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CivilizationLevel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CivilizationLevel>">);
    // XP2 declaration 0x2506210
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatOtherPlayerIsHuman> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatOtherPlayerIsHuman>">);
    // XP2 declaration 0x25069f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsAttackingUnitHasTag> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsAttackingUnitHasTag>">);
    // XP2 declaration 0x25071d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsDefenderIsDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsDefenderIsDistrict>">);
    // XP2 declaration 0x25079b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatTypeMatches>">);
    // XP2 declaration 0x2508190
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CultureBombed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CultureBombed>">);
    // XP2 declaration 0x2508bb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DeclaredFriend> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DeclaredFriend>">);
    // XP2 declaration 0x25093e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DefensivePact> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DefensivePact>">);
    // XP2 declaration 0x2509c10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Delegation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Delegation>">);
    // XP2 declaration 0x250a440
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DemandReceived> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DemandReceived>">);
    // XP2 declaration 0x250ac50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Denounced> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Denounced>">);
    // XP2 declaration 0x250b480
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DenouncedFriend> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DenouncedFriend>">);
    // XP2 declaration 0x250bc90
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DistrictTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DistrictTypeMatches>">);
    // XP2 declaration 0x250c470
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EraIs> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EraIs>">);
    // XP2 declaration 0x250cc90
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EspionageIntrusionDetected> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EspionageIntrusionDetected>">);
    // XP2 declaration 0x250d4a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::FoundedNoReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::FoundedNoReligion>">);
    // XP2 declaration 0x250dcb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::FriendlyCityOccupied> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::FriendlyCityOccupied>">);
    // XP2 declaration 0x250e4c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeast>">);
    // XP2 declaration 0x250eee0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameIsMultiplayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameIsMultiplayer>">);
    // XP2 declaration 0x250f6c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnAtLeast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnAtLeast>">);
    // XP2 declaration 0x250fed0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnMaxReached> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnMaxReached>">);
    // XP2 declaration 0x25106e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameVictoryEnabled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameVictoryEnabled>">);
    // XP2 declaration 0x2510ec0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::HadFriendlyMeeting> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::HadFriendlyMeeting>">);
    // XP2 declaration 0x25116d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::MapHasFeature> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::MapHasFeature>">);
    // XP2 declaration 0x2511eb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpenBorders> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpenBorders>">);
    // XP2 declaration 0x2512710
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsDistrict>">);
    // XP2 declaration 0x2512ef0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFortified> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFortified>">);
    // XP2 declaration 0x25136d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsOtherReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsOtherReligion>">);
    // XP2 declaration 0x2513eb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsStronger> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsStronger>">);
    // XP2 declaration 0x2514690
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsWounded> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsWounded>">);
    // XP2 declaration 0x2514e70
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitDomainMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitDomainMatches>">);
    // XP2 declaration 0x2515650
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitPromotionClassMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitPromotionClassMatches>">);
    // XP2 declaration 0x2515e30
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitTagMatches>">);
    // XP2 declaration 0x2516610
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitTypeMatches>">);
    // XP2 declaration 0x2516df0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerBuiltWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerBuiltWonder>">);
    // XP2 declaration 0x2517600
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCityStateProtector> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCityStateProtector>">);
    // XP2 declaration 0x2517e20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCivilized> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCivilized>">);
    // XP2 declaration 0x2518630
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueredXCityStates> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueredXCityStates>">);
    // XP2 declaration 0x2518e60
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDealEnacted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDealEnacted>">);
    // XP2 declaration 0x2519670
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDefaultDefeat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDefaultDefeat>">);
    // XP2 declaration 0x2519eb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerEnvironment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerEnvironment>">);
    // XP2 declaration 0x251a6c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerEraAtLeast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerEraAtLeast>">);
    // XP2 declaration 0x251aed0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerExploitation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerExploitation>">);
    // XP2 declaration 0x251b6f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerExplorationLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerExplorationLead>">);
    // XP2 declaration 0x251bf00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFinishedResearch> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFinishedResearch>">);
    // XP2 declaration 0x251cb30
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedOurReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedOurReligion>">);
    // XP2 declaration 0x251d340
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedReligionWithBelief> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedReligionWithBelief>">);
    // XP2 declaration 0x251dd50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHandicapAtOrAbove> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHandicapAtOrAbove>">);
    // XP2 declaration 0x251e540
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>">);
    // XP2 declaration 0x251eda0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>">);
    // XP2 declaration 0x251f5c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivic> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivic>">);
    // XP2 declaration 0x25209d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>">);
    // XP2 declaration 0x2521460
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompStompVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompStompVictory>">);
    // XP2 declaration 0x2522630
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompletedProject> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompletedProject>">);
    // XP2 declaration 0x2523060
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDesiredLuxury> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDesiredLuxury>">);
    // XP2 declaration 0x2523930
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasFeature> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasFeature>">);
    // XP2 declaration 0x25241a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenHordeVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenHordeVictory>">);
    // XP2 declaration 0x25249b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestScore>">);
    // XP2 declaration 0x2525600
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasImprovement>">);
    // XP2 declaration 0x2525e90
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMet>">);
    // XP2 declaration 0x25266a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostPromotionClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostPromotionClass>">);
    // XP2 declaration 0x2527320
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostReligionFollowers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostReligionFollowers>">);
    // XP2 declaration 0x2527b50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostWMDCityHits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostWMDCityHits>">);
    // XP2 declaration 0x2528590
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasPantheon> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasPantheon>">);
    // XP2 declaration 0x2528dc0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceVisibility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceVisibility>">);
    // XP2 declaration 0x25297e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasSameGovernment> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasSameGovernment>">);
    // XP2 declaration 0x252a200
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasTechnology> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasTechnology>">);
    // XP2 declaration 0x252b620
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIncomeLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIncomeLead>">);
    // XP2 declaration 0x252be30
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAttacking> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAttacking>">);
    // XP2 declaration 0x252c610
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsBarbarian> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsBarbarian>">);
    // XP2 declaration 0x252cdf0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsCloseToVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsCloseToVictory>">);
    // XP2 declaration 0x252d600
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsHuman> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsHuman>">);
    // XP2 declaration 0x252de30
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMajor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMajor>">);
    // XP2 declaration 0x252e610
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMinor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMinor>">);
    // XP2 declaration 0x252edf0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNeighbor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNeighbor>">);
    // XP2 declaration 0x252f620
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNotWarmonger> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNotWarmonger>">);
    // XP2 declaration 0x252fe40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsReligionFounder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsReligionFounder>">);
    // XP2 declaration 0x2530620
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainOfX> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainOfX>">);
    // XP2 declaration 0x2531040
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsTeamMember> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsTeamMember>">);
    // XP2 declaration 0x2531820
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTagMatches>">);
    // XP2 declaration 0x2532010
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTypeMatches>">);
    // XP2 declaration 0x2532800
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMajorityReligionIsOwner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMajorityReligionIsOwner>">);
    // XP2 declaration 0x2533010
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMeetsScoreThreshold> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMeetsScoreThreshold>">);
    // XP2 declaration 0x2533830
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMetXTurnsAgo> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMetXTurnsAgo>">);
    // XP2 declaration 0x2534050
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMilitaryStrengthLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMilitaryStrengthLead>">);
    // XP2 declaration 0x2534870
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNukeLover> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNukeLover>">);
    // XP2 declaration 0x2535090
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOwnsObject> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOwnsObject>">);
    // XP2 declaration 0x2535870
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionNotReceived> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionNotReceived>">);
    // XP2 declaration 0x2536080
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionReceived> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerReligionReceived>">);
    // XP2 declaration 0x2536890
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerStandingArmyLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerStandingArmyLead>">);
    // XP2 declaration 0x2537300
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTurnStarted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTurnStarted>">);
    // XP2 declaration 0x2537b10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTypeMatches>">);
    // XP2 declaration 0x2538310
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWithShieldOrOnIt> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWithShieldOrOnIt>">);
    // XP2 declaration 0x2538b30
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerYieldLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerYieldLead>">);
    // XP2 declaration 0x2539350
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>">);
    // XP2 declaration 0x2539c40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>">);
    // XP2 declaration 0x253a470
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>">);
    // XP2 declaration 0x253b2d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>">);
    // XP2 declaration 0x253baf0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>">);
    // XP2 declaration 0x253c380
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>">);
    // XP2 declaration 0x253cdc0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToCoast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToCoast>">);
    // XP2 declaration 0x253d5b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToLake> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToLake>">);
    // XP2 declaration 0x253dda0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToMountain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToMountain>">);
    // XP2 declaration 0x253e590
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToNaturalWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToNaturalWonder>">);
    // XP2 declaration 0x253ed80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwner>">);
    // XP2 declaration 0x253f5a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToRiver> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToRiver>">);
    // XP2 declaration 0x253fd80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToWonder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToWonder>">);
    // XP2 declaration 0x25405f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>">);
    // XP2 declaration 0x2540e00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictIsDefended> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictIsDefended>">);
    // XP2 declaration 0x25415e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTagMatches>">);
    // XP2 declaration 0x2541e40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotFeatureTypeMatches>">);
    // XP2 declaration 0x2542680
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyImprovement> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyImprovement>">);
    // XP2 declaration 0x2542f00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasFallout> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasFallout>">);
    // XP2 declaration 0x2543940
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTagMatches>">);
    // XP2 declaration 0x25441a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTypeMatches>">);
    // XP2 declaration 0x2544a40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsAppealBetween> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsAppealBetween>">);
    // XP2 declaration 0x2545470
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsCoast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsCoast>">);
    // XP2 declaration 0x2545c50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsCoastalLand> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsCoastalLand>">);
    // XP2 declaration 0x2546430
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsFreshWater> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsFreshWater>">);
    // XP2 declaration 0x2546c10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsHills> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsHills>">);
    // XP2 declaration 0x25473f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsLake> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsLake>">);
    // XP2 declaration 0x2547bd0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsOwnerCapitalContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsOwnerCapitalContinent>">);
    // XP2 declaration 0x25483b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearCapital> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearCapital>">);
    // XP2 declaration 0x2548be0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotPropertyMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotPropertyMatches>">);
    // XP2 declaration 0x2549620
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceClassTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceClassTypeMatches>">);
    // XP2 declaration 0x2549e70
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTagMatches>">);
    // XP2 declaration 0x254a670
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTypeMatches>">);
    // XP2 declaration 0x254aeb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceVisible> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceVisible>">);
    // XP2 declaration 0x254b6c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainClassMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainClassMatches>">);
    // XP2 declaration 0x254bee0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotTerrainTypeMatches>">);
    // XP2 declaration 0x254c6d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitFlanked> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitFlanked>">);
    // XP2 declaration 0x254cee0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitTypeMatches>">);
    // XP2 declaration 0x254d700
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotWonderEra> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotWonderEra>">);
    // XP2 declaration 0x254df80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RandomValueLessThan> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RandomValueLessThan>">);
    // XP2 declaration 0x254e780
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RequirementSetIsMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RequirementSetIsMet>">);
    // XP2 declaration 0x254efb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::ResidentEmbassy> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::ResidentEmbassy>">);
    // XP2 declaration 0x254f7e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::SpecificLeaderEliminated> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::SpecificLeaderEliminated>">);
    // XP2 declaration 0x254fff0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamConqueredXCityStates> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamConqueredXCityStates>">);
    // XP2 declaration 0x2550870
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasAncientRivalsVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasAncientRivalsVictory>">);
    // XP2 declaration 0x2551230
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasHighestScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasHighestScore>">);
    // XP2 declaration 0x2551fe0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostPromotionClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostPromotionClass>">);
    // XP2 declaration 0x2552d00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostReligionFollowers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostReligionFollowers>">);
    // XP2 declaration 0x2553530
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostTerritory>">);
    // XP2 declaration 0x2553d40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostWMDCityHits> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostWMDCityHits>">);
    // XP2 declaration 0x2554570
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TouristsExceedStaycationers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TouristsExceedStaycationers>">);
    // XP2 declaration 0x2554d80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>">);
    // XP2 declaration 0x2555590
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDamageMinimum> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDamageMinimum>">);
    // XP2 declaration 0x2555d70
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>">);
    // XP2 declaration 0x2556570
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>">);
    // XP2 declaration 0x2556d50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>">);
    // XP2 declaration 0x2557530
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>">);
    // XP2 declaration 0x2557d50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>">);
    // XP2 declaration 0x2558530
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>">);
    // XP2 declaration 0x2558d10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>">);
    // XP2 declaration 0x25594f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>">);
    // XP2 declaration 0x2559f20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>">);
    // XP2 declaration 0x255a700
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>">);
    // XP2 declaration 0x255af10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>">);
    // XP2 declaration 0x255b720
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>">);
    // XP2 declaration 0x255bf60
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>">);
    // XP2 declaration 0x255c740
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>">);
    // XP2 declaration 0x255cf20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>">);
    // XP2 declaration 0x255d780
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>">);
    // XP2 declaration 0x255df90
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>">);
    // XP2 declaration 0x255e7a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>">);
    // XP2 declaration 0x255ef80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>">);
    // XP2 declaration 0x255f760
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>">);
    // XP2 declaration 0x25a40e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceAtWarWithCombatTarget> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceAtWarWithCombatTarget>">);
    // XP2 declaration 0x25a48c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>">);
    // XP2 declaration 0x25a50f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceSharesSecretSociety> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceSharesSecretSociety>">);
    // XP2 declaration 0x25a5b30
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityConverted> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityConverted>">);
    // XP2 declaration 0x25a6550
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasDistrict>">);
    // XP2 declaration 0x25a6dd0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFullLoyalty> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFullLoyalty>">);
    // XP2 declaration 0x25a75f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGarrisonUnit> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGarrisonUnit>">);
    // XP2 declaration 0x25a7e10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernor>">);
    // XP2 declaration 0x25a8880
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernorWithXTitles> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernorWithXTitles>">);
    // XP2 declaration 0x25a92e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasHighAdjacencyDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasHighAdjacencyDistrict>">);
    // XP2 declaration 0x25a9b10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasSpecificGovernorPromotion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasSpecificGovernorPromotion>">);
    // XP2 declaration 0x25aa330
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXFeatureType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXFeatureType>">);
    // XP2 declaration 0x25aab50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXPopulation> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXPopulation>">);
    // XP2 declaration 0x25ab360
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXSpecialtyDistricts> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXSpecialtyDistricts>">);
    // XP2 declaration 0x25abbe0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXTerrainType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXTerrainType>">);
    // XP2 declaration 0x25ac410
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLiberated> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLiberated>">);
    // XP2 declaration 0x25acc20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOccupied> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOccupied>">);
    // XP2 declaration 0x25ad4c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOwnerAllyIsAtWar> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOwnerAllyIsAtWar>">);
    // XP2 declaration 0x25adce0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityRazed> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityRazed>">);
    // XP2 declaration 0x25ae700
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsEmergencyMember> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsEmergencyMember>">);
    // XP2 declaration 0x25aeee0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsPlayer>">);
    // XP2 declaration 0x25af6c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsEmergencyMember> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsEmergencyMember>">);
    // XP2 declaration 0x25afea0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsPlayer>">);
    // XP2 declaration 0x25b0680
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceNotCombatTargetReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceNotCombatTargetReligion>">);
    // XP2 declaration 0x25b0e60
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsUnitDied> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsUnitDied>">);
    // XP2 declaration 0x25b1640
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatVersusTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatVersusTypeMatches>">);
    // XP2 declaration 0x25b1e20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeastExpansion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeastExpansion>">);
    // XP2 declaration 0x25b2630
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtMostExpansion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtMostExpansion>">);
    // XP2 declaration 0x25b2e40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraIs> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraIs>">);
    // XP2 declaration 0x25b3650
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>">);
    // XP2 declaration 0x25b3e20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GreatPersonTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GreatPersonTypeMatches>">);
    // XP2 declaration 0x25b4830
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NearCultureBorder> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NearCultureBorder>">);
    // XP2 declaration 0x25b5050
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAgeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAgeMatches>">);
    // XP2 declaration 0x25b5830
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAtLeast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAtLeast>">);
    // XP2 declaration 0x25b6010
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsBarbarian> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsBarbarian>">);
    // XP2 declaration 0x25b67f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFreeCity> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFreeCity>">);
    // XP2 declaration 0x25b6fd0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsMinorCiv> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsMinorCiv>">);
    // XP2 declaration 0x25b77b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentWasKilled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentWasKilled>">);
    // XP2 declaration 0x25b7fa0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>">);
    // XP2 declaration 0x25b89c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>">);
    // XP2 declaration 0x25b93e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarAndHaveMet> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarAndHaveMet>">);
    // XP2 declaration 0x25b9c40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>">);
    // XP2 declaration 0x25ba450
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithNeighbor> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithNeighbor>">);
    // XP2 declaration 0x25bac80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAttackedContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAttackedContinent>">);
    // XP2 declaration 0x25bb490
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>">);
    // XP2 declaration 0x25bbcb0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCoastalCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCoastalCities>">);
    // XP2 declaration 0x25bc530
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCompetingMinors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCompetingMinors>">);
    // XP2 declaration 0x25bcd40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueringAllyingMinors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueringAllyingMinors>">);
    // XP2 declaration 0x25bd5a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDeclaredWar> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDeclaredWar>">);
    // XP2 declaration 0x25bddd0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDistrictThreshold> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDistrictThreshold>">);
    // XP2 declaration 0x25be660
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDominationVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDominationVictory>">);
    // XP2 declaration 0x25beee0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedNoReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedNoReligion>">);
    // XP2 declaration 0x25bf6f0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotGreatPerson> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotGreatPerson>">);
    // XP2 declaration 0x25bff00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHappinessLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHappinessLead>">);
    // XP2 declaration 0x25c07a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>">);
    // XP2 declaration 0x25c1010
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumCities>">);
    // XP2 declaration 0x25c1880
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasBuilding> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasBuilding>">);
    // XP2 declaration 0x25c2090
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>">);
    // XP2 declaration 0x25c28a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDarkAge> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDarkAge>">);
    // XP2 declaration 0x25c32b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDistrict>">);
    // XP2 declaration 0x25c3ac0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>">);
    // XP2 declaration 0x25c42d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>">);
    // XP2 declaration 0x25c4ae0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenAge> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenAge>">);
    // XP2 declaration 0x25c5300
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPerson> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPerson>">);
    // XP2 declaration 0x25c5da0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>">);
    // XP2 declaration 0x25c65b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasManyAlliances> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasManyAlliances>">);
    // XP2 declaration 0x25c6dc0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceOwned> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceOwned>">);
    // XP2 declaration 0x25c75d0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeace> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeace>">);
    // XP2 declaration 0x25c7e40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>">);
    // XP2 declaration 0x25c86a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtWar> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtWar>">);
    // XP2 declaration 0x25c8ec0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsDifferentSecretSociety> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsDifferentSecretSociety>">);
    // XP2 declaration 0x25c9720
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyTarget> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyTarget>">);
    // XP2 declaration 0x25c9f00
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameReligion> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameReligion>">);
    // XP2 declaration 0x25ca710
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameSecretSociety> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameSecretSociety>">);
    // XP2 declaration 0x25caf40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameSex> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameSex>">);
    // XP2 declaration 0x25cb720
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSharingInfo> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSharingInfo>">);
    // XP2 declaration 0x25cbff0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerain>">);
    // XP2 declaration 0x25cc860
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainXType> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainXType>">);
    // XP2 declaration 0x25cd080
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMountainCities> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMountainCities>">);
    // XP2 declaration 0x25cd900
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotCompetingMinors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotCompetingMinors>">);
    // XP2 declaration 0x25ce120
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotInvolvedMinors> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotInvolvedMinors>">);
    // XP2 declaration 0x25ce980
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOnNonHomeContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOnNonHomeContinent>">);
    // XP2 declaration 0x25cf200
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPeacefulOnContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPeacefulOnContinent>">);
    // XP2 declaration 0x25cfa10
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPillageLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPillageLead>">);
    // XP2 declaration 0x25d0220
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPopulationLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPopulationLead>">);
    // XP2 declaration 0x25d0a40
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerSharesHomeContinent> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerSharesHomeContinent>">);
    // XP2 declaration 0x25d12b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTourismLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTourismLead>">);
    // XP2 declaration 0x25d1ac0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWallThreshold> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWallThreshold>">);
    // XP2 declaration 0x25d2370
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>">);
    // XP2 declaration 0x25d2ba0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>">);
    // XP2 declaration 0x25d33c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>">);
    // XP2 declaration 0x25d3bf0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>">);
    // XP2 declaration 0x25d4450
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAnyAdjacentResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAnyAdjacentResource>">);
    // XP2 declaration 0x25d4ed0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictIsFunctioning> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictIsFunctioning>">);
    // XP2 declaration 0x25d5760
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictTagMatches>">);
    // XP2 declaration 0x25d6010
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictTypeMatches>">);
    // XP2 declaration 0x25d68a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyDistrict>">);
    // XP2 declaration 0x25d7130
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyFeature> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyFeature>">);
    // XP2 declaration 0x25d7970
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyResource> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyResource>">);
    // XP2 declaration 0x25d81e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsImpassable> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsImpassable>">);
    // XP2 declaration 0x25d89c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsMountain> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsMountain>">);
    // XP2 declaration 0x25d91a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches>">);
    // XP2 declaration 0x25d99e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasAnyDistrict> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasAnyDistrict>">);
    // XP2 declaration 0x25da290
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner>">);
    // XP2 declaration 0x25dab20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitEmbarked> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitEmbarked>">);
    // XP2 declaration 0x25db330
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDominationVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDominationVictory>">);
    // XP2 declaration 0x25dbba0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>">);
    // XP2 declaration 0x25dc380
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>">);
    // XP2 declaration 0x25dcb60
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>">);
    // XP2 declaration 0x25dd340
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteDestinationIsCityState> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteDestinationIsCityState>">);
    // XP2 declaration 0x25ddb20
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>">);
    // XP2 declaration 0x25de330
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>">);
    // XP2 declaration 0x262bb80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuildingTier> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuildingTier>">);
    // XP2 declaration 0x262c3a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsPowered> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsPowered>">);
    // XP2 declaration 0x262cdc0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore>">);
    // XP2 declaration 0x262d5a0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore>">);
    // XP2 declaration 0x262dd80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameClimateLevelAtLeast> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameClimateLevelAtLeast>">);
    // XP2 declaration 0x262e590
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDiploVPLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDiploVPLead>">);
    // XP2 declaration 0x262eda0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFavorLead> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFavorLead>">);
    // XP2 declaration 0x262f5b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>">);
    // XP2 declaration 0x262fd90
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>">);
    // XP2 declaration 0x2630570
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>">);
    // XP2 declaration 0x2630d50
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceImproved> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceImproved>">);
    // XP2 declaration 0x2631570
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasScienceVP> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasScienceVP>">);
    // XP2 declaration 0x2631d80
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerInJointEmergency> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerInJointEmergency>">);
    // XP2 declaration 0x26325b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>">);
    // XP2 declaration 0x2632d90
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>">);
    // XP2 declaration 0x26337b0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDiplomaticVictory> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDiplomaticVictory>">);
    // XP2 declaration 0x2633fd0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>">);
    // XP2 declaration 0x26347e0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>">);
    // XP2 declaration 0x26423c0
    // DWARF: static void Register<GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches>">);
};

template<> class Registry<xp2::Type<"GameEffects::IRequirementSetFactory">> {
public:
    // XP2 declaration 0x241b6b0
    // DWARF: static GameEffects::Registry<GameEffects::IRequirementSetFactory>::Types & GetTypes();
    static xp2::Type<"GameEffects::Registry<GameEffects::IRequirementSetFactory>::Types"> & GetTypes();
    // XP2 declaration 0x244cd30
    // DWARF: static void Register<GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>">);
    // XP2 declaration 0x244d500
    // DWARF: static void Register<GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny> >();
    static void Register(xp2::Specialization<"GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>">);
};

} // namespace xp2::GameEffects
