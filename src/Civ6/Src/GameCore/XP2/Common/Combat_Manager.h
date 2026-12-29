#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat {

enum CHECK_OPTIONS { NO_OPTIONS = 0, MUST_BE_AT_WAR = 1, MUST_BE_POTENTIAL_ENEMY = 2, MUST_BE_ABLE_TO_MOVE = 4, CAN_BE_NON_COMBAT = 8, MUST_NOT_BE_AIR_UNIT = 16, BYPASS_COMBAT_UNIT = 32, USE_ATTACKER_VISIBLITY = 64, NO_SUPPORT_UNITS = 128, CAN_SEE_PLOT = 256, };

} // namespace GameCore::Combat

namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Combat {

class Manager {
public:
    static const uint COMBAT_LOGGING = 334878892;
    // XP2 declaration 0x28c9750
    static void Initialize(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x28c9780
    static void Uninitialize();
    // XP2 declaration 0x28c9790
    static bool AttackInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, bool * bAttackerTeleported);
    // XP2 declaration 0x28cc2b0
    static bool AttackInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, bool * bAttackerTeleported);
    // XP2 declaration 0x28cc2f0
    static bool AttackInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, bool * bAttackerTeleported);
    // XP2 declaration 0x28cc330
    static bool TestAttackInto(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cc530
    static bool TestAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28cc560
    static bool TestAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cc5a0
    static bool RangedAttackInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cca30
    static bool RangedAttackInto(GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28cca60
    static bool RangedAttackInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cc710
    static bool RangedAttackInto(GameCore::District::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cca90
    static bool RangedAttackInto(GameCore::District::Instance * pkDistrict, int iX, int iY);
    // XP2 declaration 0x28ccac0
    static bool RangedAttackInto(GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28ccaf0
    static bool PriorityTargetAttackInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28ccc20
    static bool TestPriorityTargetAttackInto(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28ccde0
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cd070
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28cd0a0
    static bool TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cd010
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cd0e0
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, int iX, int iY);
    // XP2 declaration 0x28cd110
    static bool TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28cdcb0
    static bool AirAttackInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28ce200
    static bool AirAttackInto(GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28ce230
    static bool AirAttackInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28ce400
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce960
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce990
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce4f0
    static bool WMDStrikeInto(GameCore::District::Instance * pkDistrict, const GameCore::PlotCoord & kSourceLocation, const GameCore::PlotCoord & kTargetLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce260
    static bool TestAirAttackInto(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28ce3a0
    static bool TestAirAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28ce3d0
    static bool TestAirAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28ccce0
    static GameCore::CombatTypes GetCombatType(const GameCore::Unit::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender);
    // XP2 declaration 0x28ccf20
    static GameCore::CombatTypes GetCombatType(const GameCore::Unit::Instance * pkAttacker, const GameCore::District::Instance * pkDefender);
    // XP2 declaration 0x28cf160
    static GameCore::CombatTypes GetCombatType(const GameCore::District::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender);
    // XP2 declaration 0x28cd390
    static GameCore::CombatTypes GetCombatTypeFromMembers(GameCore::Combat::Results & kCombatResults);
    // XP2 declaration 0x28cf1a0
    static void SetCombatTypeFromMembers(GameCore::Combat::Results * pkCombatResults);
    // XP2 declaration 0x28ca120
    static bool GenerateCombatResults(GameCore::CombatTypes eType, GameCore::Unit::Instance * pkAttacker, GameCore::Unit::Instance * pkDefender, GameCore::Combat::Results * pkCombatResults, uint uiOptions);
    // XP2 declaration 0x28c9dd0
    static bool GenerateCombatResults(GameCore::CombatTypes eType, GameCore::Unit::Instance * pkAttacker, GameCore::District::Instance * pkDefender, GameCore::Combat::Results * pkCombatResults, uint uiOptions);
    // XP2 declaration 0x28cc990
    static bool GenerateCombatResults(GameCore::CombatTypes eType, GameCore::District::Instance * pkAttacker, GameCore::Unit::Instance * pkDefender, GameCore::Combat::Results * pkCombatResults, uint uiOptions);
    // XP2 declaration 0x28cdef0
    static bool GenerateCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28c9e70
    static GameCore::Unit::Instance * GetBestDefender(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::Unit::Instance * pkAttackingUnit, uint uiOptions);
    // XP2 declaration 0x28cc7e0
    static GameCore::Unit::Instance * GetBestDefender(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes eDefendingPlayer, const GameCore::District::Instance * pkAttackingDistrict, uint uiOptions);
    // XP2 declaration 0x28cd470
    static GameCore::Unit::Instance * GetBestInterceptor(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::Unit::Instance * pkAttacker, uint uiOptions);
    // XP2 declaration 0x28cd8b0
    static GameCore::Unit::Instance * GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::Unit::Instance * pkAttacker, uint uiOptions);
    // XP2 declaration 0x28ce5f0
    static GameCore::Unit::Instance * GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::District::Instance * pkAttacker, uint uiOptions);
    // XP2 declaration 0x28c9d30
    static GameCore::Unit::Instance * GetBestReligiousDefender(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::Unit::Instance * pkAttacker, uint uiOptions);
    // XP2 declaration 0x28ceef0
    static GameCore::Unit::Instance * GetBestReligiousDefender(const GameCore::Map::ComponentIDFixedVector & kPlotUnits, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::Unit::Instance * pkAttacker, uint uiOptions);
    // XP2 declaration 0x28cedf0
    static bool HasReligiousDefender(const GameCore::Map::ComponentIDFixedVector & kPlotUnits, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, uint uiOptions);
    // XP2 declaration 0x28ceba0
    static uint GetDefenderCount(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes eDefendingPlayer, bool bIncludeReligious);
    // XP2 declaration 0x28cd150
    static void AddSupportMembers(GameCore::Combat::Results * pkCombatResults, uint uiOptions);
    // XP2 declaration 0x28cf040
    static bool IsEnemyCity(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x28cf0a0
    static bool IsEnemyDefensibleDistrict(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x28cc4c0
    static GameCore::District::Instance * GetEnemyDistrict(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x28c9da0
    static GameCore::District::Instance * GetEnemyDefensibleDistrict(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x28cf0e0
    static GameCore::District::Instance * GetDefensibleDistrict(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28ce9d0
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cea90
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkUnit, int iX, int iY);
    // XP2 declaration 0x28ceac0
    static bool IsEnemyAt(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x28ceb00
    static bool IsEnemyOrZOC(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28cedd0
    static bool IsEnemy(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
    // XP2 declaration 0x28d8380
    static GameCore::District::Instance * Capture(GameCore::District::Instance * pkDistrict, GameCore::PlayerTypes eCapturingPlayer, GameCore::Unit::Instance * pkCapturingUnit);
    // XP2 declaration 0x28ca1d0
    static GameCore::Combat::CaptureResultTypes TryCaptureUnit(GameCore::Unit::Instance * unit, GameCore::Unit::Instance * capturingUnit, GameCore::PlotCoord kTargetLocation, GameCore::UnitTypes eCaptureUnitType, bool bCombatCapture, GameCore::Player::CityID kOfflimitsCity);
    // XP2 declaration 0x28de530
    static void AwardPlunder(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28df180
    static GameCore::PlunderTypes GetPlunderType(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28df210
    static int GetPlunderAmount(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation, bool bAdjustForGameSpeedAndTechProgression);
    // XP2 declaration 0x28df340
    static int GetAdditionalPlunderAmounts(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation, bool bAdjustForGameSpeedAndTechProgression, GameCore::PlunderTypes ePlunderType);
    // XP2 declaration 0x28df520
    static void ExecutePostPillageEffects(GameCore::Unit::Instance * pkPillagingUnit, const GameCore::PlotCoord & kPillageLocation);
    // XP2 declaration 0x28cecc0
    static bool IsUnitVisible(GameCore::PlayerTypes eAttackingPlayer, const GameCore::Unit::Instance * pkUnit, uint uiOptions);
protected:
    // XP2 declaration 0x28cf1c0
    static bool GenerateMeleeCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cf220
    static bool GenerateRangedCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cf290
    static bool GenerateBombardCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cf2f0
    static bool GenerateAirCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cf3f0
    static bool GenerateReligiousCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cf370
    static bool GenerateICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cf960
    static bool GenerateMeleeUnitVsUnitCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d0110
    static bool GenerateMeleeUnitVsDistrictCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d08c0
    static bool GenerateRangedUnitVsUnitCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d0de0
    static bool GenerateRangedUnitVsDistrictCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d1340
    static bool GenerateRangedDistrictVsUnitCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d1750
    static bool GenerateBombardUnitVsUnitCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d1b80
    static bool GenerateBombardUnitVsDistrictCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d2a40
    static bool GenerateAirUnitVsUnitCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d3a60
    static bool GenerateAirUnitVsDistrictCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d20e0
    static bool GenerateAirUnitVsLocationCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4a40
    static bool GenerateUnitICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4d70
    static bool GenerateCityICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d5000
    static bool GenerateReligiousUnitVsUnitCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28cbbe0
    static void ResolveCombat(GameCore::Combat::Results & kResults);
    // XP2 declaration 0x28d5590
    static void ResolveRangedCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d89a0
    static void ResolveRangedUnitVsUnitCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d9280
    static void ResolveRangedUnitVsDistrictCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d96d0
    static void ResolveRangedDistrictVsUnitCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d5540
    static void ResolveMeleeCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d63e0
    static void ResolveMeleeUnitVsUnitCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d75d0
    static void ResolveMeleeUnitVsDistrictCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d55f0
    static void ResolveAirCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28da4f0
    static void ResolveAirUnitVsUnitCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28db470
    static void ResolveAirUnitVsDistrictCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d9cf0
    static void ResolveAirUnitVsLocationCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28d5660
    static void ResolveICBMCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28dd7e0
    static void ResolveUnitICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID);
    // XP2 declaration 0x28dd980
    static void ResolveDistrictICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID);
    // XP2 declaration 0x28d56a0
    static void ResolveReligiousCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28ddac0
    static void ResolveReligiousUnitVsUnitCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28dc990
    static bool DetonateWMD(GameCore::PlayerTypes eAttackingPlayer, GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28df930
    static void KillCaptureGarrisonUnits(GameCore::District::Instance * pkDistrict, GameCore::PlayerTypes eCapturingPlayer, GameCore::Unit::Instance * pkCapturingUnit, bool bIsCityCapture);
    // XP2 declaration 0x28dfc30
    static void KillCaptureGarrisonUnits(GameCore::District::Instance * pkDistrict, GameCore::PlayerTypes eCapturingPlayer, GameCore::Unit::Instance * pkCapturingUnit, uint uiLayerID, bool bIsCityCapture);
    // XP2 declaration 0x28dfaa0
    static void DestroyBuildingsOnCapture(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x28df980
    static void RemoveDefensiveBuildings(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x28ca910
    static void AwardPostCombatEffects(const GameCore::Combat::Results & kResults);
    // XP2 declaration 0x28d5eb0
    static void ApplyWarWeariness(const GameCore::Combat::Results & kResults);
    // XP2 declaration 0x28dff70
    static bool IsInAlliedLand(GameCore::PlotCoord kLocation, const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x28d8050
    static void AwardJointWarExperience(GameCore::PlayerTypes eCombatant, GameCore::PlayerTypes eOpponent, GameCore::PlotCoord kLocation, int iExperience);
    // XP2 declaration 0x28d56d0
    static bool TryForcedRetreat(GameCore::Unit::Instance * pkAttacker, GameCore::Unit::Instance * pkDefender, const GameCore::Combat::Results & kResults, uint uiParentEventID);
    // XP2 declaration 0x28cf430
    static GameCore::PlotCoord FindRetreatWhenKilledPlot(const GameCore::Unit::Instance * pUnit, bool bExclusionTest);
};

} // namespace GameCore::Combat

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

namespace GameCore::Combat {

// XP2 declaration 0x28c9640
void SendUnitDeathNotification(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Instance * pkKillerUnit, const GameCore::PlotCoord & kLocation, Localization::String & szDeathReportString);

} // namespace GameCore::Combat
