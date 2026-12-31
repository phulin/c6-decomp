#pragma once
namespace GameCore::Exports { class Unit; }

#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace Data { class TypedVariantMap; }
namespace Data { class VariantMap; }
class FAutoArchive;
class FAutoVariableBase;
namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Definition { class UnitOperation; }
namespace GameCore::Formation { class Instance; }
namespace GameCore::Player { class Units; }
namespace GameCore::Unit { struct InitializationParameters; }
namespace GameCore::Unit { class Manager; }
namespace GameCore::Unit::Operations { class Manager; }
namespace GameCore::Unit::Sight { class Manager; }
namespace GameCore::Unit::Sight { class PlotEntry; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

class AutoVariableString;

namespace GameCore::Unit {

class AttackRangeModifiers {
public:
    int m_iAttackRange;
    // XP2 declaration 0x2c2c530
    void ChangeAttackRange(int iDelta);
    // XP2 declaration 0x2c2c0f0
    void Reset();
    // XP2 declaration 0x2c2cbc0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

class AutoVariableString;

namespace GameCore::Unit {

class CombatModifiers {
public:
    int m_iBonusAttacks;
    int m_iVersusBarbarians;
    int m_iFriendlyTerritoryCombatMod;
    int m_iFlankingBonusModifier;
    int m_iSupportBonusModifier;
    int m_iPerLuxuryAttackModifier;
    int m_iPlunderYieldModifier;
    int m_iRaidBonus;
    int m_iPostCombatHeal;
    GameCore::UnitTypes m_eCapturedCombatUnitType;
    int m_iStrengthReductionForDamageModifier;
    int m_iHigherDiploVizCombatMod;
    int m_iEachDiploVizCombatMod;
    int m_iAdjacentLevyCombatModifier;
    int m_iNumberAlliesCombatModifier;
    int m_iStrengthReductionInsufficientFuel;
    int m_iPerUnusedMovementCombatModifier;
    int m_iAdvancedCoastalRaid;
    int m_iCombatBonusAgainstDistrict;
    int m_iWMDBlastResistance;
    int m_iWMDFalloutResistance;
    int m_iWaterDamageResistance;
    int m_iNumberHolyCitiesCombatModifier;
    int m_iNumberMilitaryPoliciesCombatModifier;
    int m_iNumberNeighborCombatBonus;
    int m_iDirectLoyaltyDamage;
    int m_iCombatStrengthModifier;
    int m_iRangedStrengthModifier;
    int m_iBombardStrengthModifier;
    int m_iAntiAirStrengthModifier;
    bool m_bBypassWalls;
    bool m_bEnableWallAttack;
    bool m_bCannotAttack;
    bool m_bAdvancedPillaging;
    bool m_bBypassCombatUnits;
    bool m_bConductRaid;
    bool m_bNoReductionForDamage;
    bool m_bCaptureCombatUnits;
    bool m_bCanForceRetreat;
#ifdef _WIN32 // added by the 2024 Windows release; the name is a guess from EFFECT_ADJUST_UNIT_NO_BARB_XP_LIMIT
    bool m_bNoBarbXPLimit;
#endif
    bool m_bIgnoreRangedVsDistrictPenalty;
    bool m_bFightWhileEmbarked;
    // XP2 declaration 0x2c2c490
    int GetBonusAttacks() const;
    // XP2 declaration 0x2422d60
    void ChangeBonusAttacks(int iDelta);
    // XP2 declaration 0x2be22c0
    int GetVersusBarbarian() const;
    // XP2 declaration 0x2422530
    void ChangeVersusBarbarian(int iChange);
    // XP2 declaration 0x2be22d0
    int GetFriendlyTerritoryCombatMod() const;
    // XP2 declaration 0x2422940
    void ChangeFriendlyTerritoryCombatMod(int iDelta);
    // XP2 declaration 0x2167880
    bool IsBypassWalls() const;
    // XP2 declaration 0x24225f0
    void SetBypassWalls(bool bNewValue);
    // XP2 declaration 0x2167890
    bool IsEnableWallAttack() const;
    // XP2 declaration 0x2422740
    void SetEnableWallAttack(bool bNewValue);
    // XP2 declaration 0x213ceb0
    bool IsCannotAttack() const;
    // XP2 declaration 0x2422610
    void SetCannotAttack(bool bNewValue);
    // XP2 declaration 0x2be2350
    int GetFlankingBonusModifier() const;
    // XP2 declaration 0x24228e0
    void ChangeFlankingBonusModifier(int iChange);
    // XP2 declaration 0x2be2370
    int GetSupportBonusModifier() const;
    // XP2 declaration 0x2423150
    void ChangeSupportBonusModifier(int iChange);
    // XP2 declaration 0x2907720
    int GetPerLuxuryAttackModifier() const;
    // XP2 declaration 0x2422d90
    void ChangePerLuxuryAttackModifier(int iChange);
    // XP2 declaration 0x2be2480
    bool GetAdvancedPillaging() const;
    // XP2 declaration 0x24224e0
    void SetAdvancedPillaging(bool bAdvanced);
    // XP2 declaration 0x2c0d5e0
    int GetPlunderYieldModifier() const;
    // XP2 declaration 0x2422db0
    void ChangePlunderYieldModifier(int iChange);
    // XP2 declaration 0x28e04e0
    bool CanBypassCombatUnits() const;
    // XP2 declaration 0x24225d0
    void SetBypassCombatUnits(bool bCanAttack);
    // XP2 declaration 0x21435d0
    bool CanConductRaid() const;
    // XP2 declaration 0x2423050
    void SetConductRaid(bool bCanRaid);
    // XP2 declaration 0x2d9af40
    int GetRaidBonus() const;
    // XP2 declaration 0x2423060
    void ChangeRaidBonus(int iDelta);
    // XP2 declaration 0x28e11c0
    int GetPostCombatHeal() const;
    void SetPostCombatHeal(int);
    // XP2 declaration 0x2422dd0
    void ChangePostCombatHeal(int iPostCombatHeal);
    // XP2 declaration 0x28e07b0
    bool IsNoReductionForDamage() const;
    // XP2 declaration 0x2422d40
    void SetNoReductionForDamage(bool bNewValue);
    // XP2 declaration 0x28e07a0
    int GetStrengthReductionForDamageModifier() const;
    // XP2 declaration 0x2423120
    void ChangeStrengthReductionForDamageModifier(int iDelta);
    // XP2 declaration 0x28e0810
    bool CanForceRetreat() const;
    // XP2 declaration 0x2422900
    void SetForceRetreat(bool bCanForce);
    // XP2 declaration 0x28e1430
    bool CanCaptureCombatUnits() const;
    // XP2 declaration 0x2422660
    void SetCaptureCombatUnits(bool bCanCapture);
    GameCore::UnitTypes GetCapturedCombatUnitType() const;
    // XP2 declaration 0x2422670
    void SetCapturedCombatUnitType(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2be23e0
    int GetHigherDiploVizCombatModifier() const;
    // XP2 declaration 0x2428f30
    void ChangeHigherDiploVizCombatModifier(int iDelta);
    // XP2 declaration 0x2be23d0
    int GetEachDiploVizCombatModifier() const;
    // XP2 declaration 0x2428f50
    void ChangeEachDiploVizCombatModifier(int iDelta);
    // XP2 declaration 0x2be2400
    int GetAdjacentLevyCombatModifier() const;
    // XP2 declaration 0x242ae20
    void ChangeAdjacentLevyCombatModifier(int iChange);
    // XP2 declaration 0x2be2410
    int GetNumberAlliesCombatModifier() const;
    // XP2 declaration 0x242bfe0
    void ChangeNumberAlliesCombatModifier(int iChange);
    // XP2 declaration 0x2be2270
    int GetFuelStrengthReductionModifier() const;
    // XP2 declaration 0x2bab2f0
    void SetFuelStrengthReductionModifier(int iValue);
    // XP2 declaration 0x2be2420
    int GetPerUnusedMovementCombatModifier() const;
    // XP2 declaration 0x242cf90
    void ChangePerUnusedMovementCombatModifier(int iChange);
    // XP2 declaration 0x2be25a0
    bool GetAdvancedCoastalRaid() const;
    // XP2 declaration 0x242cdd0
    void ChangeAdvancedCoastalRaid(int iChange);
    // XP2 declaration 0x2be2440
    int GetCombatBonusAgainstDistrict() const;
    // XP2 declaration 0x242cdf0
    void ChangeCombatBonusAgainstDistrict(int iChange);
    // XP2 declaration 0x2be21c0
    bool GetIgnoreRangedVsDistrictPenalty() const;
    // XP2 declaration 0x242cf10
    void SetIgnoreRangedVsDistrictPenalty(bool bIgnore);
    // XP2 declaration 0x28e0ed0
    int GetWMDBlastResistance() const;
    // XP2 declaration 0x24231b0
    void ChangeWMDBlastResistance(int iDelta);
    // XP2 declaration 0x2bab300
    int GetWMDFalloutResistance() const;
    // XP2 declaration 0x24231c0
    void ChangeWMDFalloutResistance(int iDelta);
    // XP2 declaration 0x2bab310
    int GetWaterDamageResistance() const;
    // XP2 declaration 0x24231e0
    void ChangeWaterDamageResistance(int iDelta);
    // XP2 declaration 0x217a2a0
    int GetNumberHolyCitiesCombatModifier() const;
    // XP2 declaration 0x2422a40
    void ChangeNumberHolyCitiesCombatModifier(int iDelta);
    // XP2 declaration 0x26acd40
    int GetNumberMilitaryPoliciesCombatModifier() const;
    // XP2 declaration 0x2422c70
    void ChangeNumberMilitaryPoliciesCombatModifier(int iDelta);
    // XP2 declaration 0x26acd30
    int GetNumberNeighborCombatModifier() const;
    // XP2 declaration 0x2422d00
    void ChangeNumberNeighborCombatModifier(int iDelta);
    // XP2 declaration 0x28e0500
    bool CanFightWhileEmbarked() const;
    // XP2 declaration 0x242cef0
    void SetFightWhileEmbarked(bool bCanFight);
    // XP2 declaration 0x2d914c0
    int GetDirectLoyaltyDamage() const;
    // XP2 declaration 0x2428f80
    void ChangeDirectLoyaltyDamage(int iDelta);
    // XP2 declaration 0x2c2c4d0
    int GetCombatStrengthModifier() const;
    // XP2 declaration 0x2422690
    void ChangeCombatStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c4e0
    int GetRangedStrengthModifier() const;
    // XP2 declaration 0x24226a0
    void ChangeRangedStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c4f0
    int GetBombardStrengthModifier() const;
    // XP2 declaration 0x24226b0
    void ChangeBombardStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c520
    int GetAntiAirStrengthModifier() const;
    // XP2 declaration 0x24226c0
    void ChangeAntiAirStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c000
    void Reset();
    // XP2 declaration 0x2c2c780
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

class AutoVariableString;

namespace GameCore::Unit {

class HealthModifiers {
public:
    int m_iExtraEnemyHeal;
    int m_iExtraNeutralHeal;
    int m_iExtraFriendlyHeal;
    bool m_bCanHealAfterAction;
    // XP2 declaration 0x2c2c2e0
    void ChangeUniversalHealing(int iChange);
    // XP2 declaration 0x2c2c2f0
    void ChangeFriendlyTerritoryHeal(int iChange);
    // XP2 declaration 0x2c2c300
    void ChangeNeutralTerritoryHeal(int iChange);
    // XP2 declaration 0x2c2c310
    void ChangeEnemyTerritoryHeal(int iChange);
    // XP2 declaration 0x2bf55f0
    int GetExtraEnemyHeal() const;
    // XP2 declaration 0x2bf5610
    int GetExtraNeutralHeal() const;
    // XP2 declaration 0x2bf55d0
    int GetExtraFriendlyHeal() const;
    // XP2 declaration 0x26b0c80
    bool CanHealAfterAction() const;
    // XP2 declaration 0x2423e70
    void SetHealAfterAction(bool bCanHeal);
    // XP2 declaration 0x2c2bfe0
    void Reset();
    // XP2 declaration 0x2c2ca00
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

class AutoVariableString;

namespace GameCore::Unit {

class HealthReligionModifiers {
public:
    int m_iExtraEnemyHealReligion;
    int m_iExtraNeutralHealReligion;
    int m_iExtraFriendlyHealReligion;
    bool m_bCanHealAfterActionReligion;
    // XP2 declaration 0x2c2c320
    void ChangeUniversalHealingReligion(int iChange);
    // XP2 declaration 0x2c2c330
    void ChangeFriendlyTerritoryHealReligion(int iChange);
    // XP2 declaration 0x2c2c340
    void ChangeNeutralTerritoryHealReligion(int iChange);
    // XP2 declaration 0x2c2c350
    void ChangeEnemyTerritoryHealReligion(int iChange);
    // XP2 declaration 0x2bf5650
    int GetExtraEnemyHealReligion() const;
    // XP2 declaration 0x2bf5660
    int GetExtraNeutralHealReligion() const;
    // XP2 declaration 0x2bf5640
    int GetExtraFriendlyHealReligion() const;
    bool CanHealAfterActionReligion() const;
    void SetHealAfterActionReligion(bool);
    // XP2 declaration 0x2c2bff0
    void Reset();
    // XP2 declaration 0x2c2ca60
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

class AutoVariableString;

namespace GameCore::Unit {

class MovementModifiers {
public:
    int m_iExtraMoves;
    int m_iClearTerrainStartMovement;
    int m_iFriendlyTerritoryStartMovement;
    int m_iEnemyTerritoryStartMovement;
    int m_iJumpRange;
    bool m_bEnterForeignLands;
    bool m_bIgnoreRivers;
    bool m_bIgnoreCliffs;
    bool m_bIgnoreShores;
    bool m_bEscortMobility;
    bool m_bCanParadrop;
    // XP2 declaration 0x2c2c390
    int GetExtraMoves() const;
    // XP2 declaration 0x2422cc0
    void ChangeExtraMoves(int iChange);
    // XP2 declaration 0x2c2c3a0
    int GetClearTerrainStartMovement() const;
    // XP2 declaration 0x2422640
    void ChangeClearTerrainStartMovement(int iChange);
    // XP2 declaration 0x2c2c3b0
    int GetFriendlyTerritoryStartMovement() const;
    // XP2 declaration 0x2422960
    void ChangeFriendlyTerritoryStartMovement(int iChange);
    // XP2 declaration 0x2c2c3c0
    int GetEnemyTerritoryStartMovement() const;
    // XP2 declaration 0x242ced0
    void ChangeEnemyTerritoryStartMovement(int iChange);
    // XP2 declaration 0x2ad8180
    bool IsEnterForeignLands() const;
    // XP2 declaration 0x24227d0
    void SetEnterForeignLands(bool bNewValue);
    // XP2 declaration 0x293ea20
    bool CanIgnoreRivers() const;
    // XP2 declaration 0x2422ab0
    void SetIgnoreRivers(bool bCanIgnore);
    // XP2 declaration 0x293ea10
    bool CanIgnoreCliffs() const;
    // XP2 declaration 0x2422a60
    void SetIgnoreCliffs(bool bCanIgnore);
    // XP2 declaration 0x293ea00
    bool CanIgnoreShores() const;
    // XP2 declaration 0x2422ad0
    void SetIgnoreShores(bool bCanIgnore);
    // XP2 declaration 0x293e9f0
    bool HasEscortMobility() const;
    // XP2 declaration 0x2422820
    void SetEscortMobility(bool bNewValue);
    // XP2 declaration 0x2702c70
    bool CanParadrop() const;
    // XP2 declaration 0x2429000
    void SetCanParadrop(bool bNewValue);
    // XP2 declaration 0x2d8b370
    int GetJumpRange() const;
    // XP2 declaration 0x242cf70
    void SetJumpRange(int iNewValue);
    // XP2 declaration 0x2c2c050
    void Reset();
    // XP2 declaration 0x2c2cac0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Unit { class SightModifiers; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::SightModifiers &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::SightModifiers &);
}

namespace GameCore::Unit {

class SightModifiers {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::SightModifiers &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::SightModifiers &);
    int m_iSightRange;
    GameCore::HiddenVisibilityTypes m_eCanSeeHiddenType;
public:
    // XP2 declaration 0x20e1c00
    int GetSightRange() const;
    // XP2 declaration 0x2c2c100
    void SetSightRange(int iSightRange);
    // XP2 declaration 0x2c2c560
    void SetSeeHiddenType(GameCore::HiddenVisibilityTypes eType);
    // XP2 declaration 0x2c2c550
    GameCore::HiddenVisibilityTypes GetSeeHiddenType() const;
    // XP2 declaration 0x2c2c0a0
    void Reset();
    // XP2 declaration 0x2c2cb60
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Unit { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Instance &);
}

namespace GameCore::Unit {

class Instance : public GameCore::Unit::CInstance {
    friend class ::GameCore::Exports::Unit;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Instance &);
    using CInstance::Initialize;
    friend class GameCore::Cache::Unit::Instance;
    friend class GameCore::Player::Units;
    friend class GameCore::Unit::Sight::Manager;
    friend class Manager;
    friend class GameCore::Unit::Operations::Manager;
    using TerrainTypesVector = ::Types::Vector<GameCore::TerrainTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using UnitAbilitiesTypesVector = ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    FAutoVariable<unsigned int, GameCore::Unit::Instance> m_aiController;
    FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance> m_aiGoal;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIsLevied;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_aiAbilitiesPossessed;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_abInvalidTerrainTypes;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_abIgnoreTerrainTypes;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_abIgnoreFeatureTypes;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_aiBonusPointsPerKill;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_aiBonusPointsPerKillStrength;
    FAutoVariable<::Types::HashTable<unsigned char, 1, 0>, GameCore::Unit::Instance> m_aiBypassWallsPromotionClass;
    FAutoVariable<::Types::HashTable<unsigned char, 1, 0>, GameCore::Unit::Instance> m_aiEnableWallAttackPromotionClass;
    FAutoVariable<GameCore::MilitaryFormationTypes, GameCore::Unit::Instance> m_eMilitaryFormation;
    FAutoVariable<int, GameCore::Unit::Instance> m_iDamage;
    FAutoVariable<int, GameCore::Unit::Instance> m_iFortifyTurns;
    FAutoVariable<FixedPointT<8>, GameCore::Unit::Instance> m_xMovesRemaining;
    FAutoVariable<int, GameCore::Unit::Instance> m_iAttacksRemaining;
    FAutoVariable<int, GameCore::Unit::Instance> m_iOperationTimer;
    FAutoVariable<int, GameCore::Unit::Instance> m_iBuildCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iParkCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iActionCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iAirSlotModifier;
    FAutoVariable<bool, GameCore::Unit::Religion> m_bDominantConquer;
    FAutoVariable<int, GameCore::Unit::Instance> m_iUpgradeDiscount;
    FAutoVariable<int, GameCore::Unit::Instance> m_iDisasterCharges;
    FAutoVariable<int, GameCore::Unit::Instance> m_iEraStrengthModifier;
    FAutoVariable<int, GameCore::Unit::Instance> m_iBarbarianTribeIndex;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::Instance> m_eBarbarianPlayerTarget;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bAttackAfterMoving;
    FAutoVariable<int, GameCore::Unit::Instance> m_iMoveAfterAttacking;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIgnoreTerrainCost;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIgnoreZOC;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bExertZOC;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bCanSeeThroughFeatures;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bCanSeeThroughTerrain;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bNeedsMovementCompletion;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bEligibleToHeal;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bHasHiddenVisibility;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bHiddenVisibilityForfeited;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bNeedsAttention;
    FAutoVariable<bool, GameCore::Unit::Instance> m_bIgnoreResourceMaintenance;
    FAutoVariable<GameCore::Unit::HealthModifiers, GameCore::Unit::Instance> m_kHealthModifiers;
    FAutoVariable<GameCore::Unit::HealthReligionModifiers, GameCore::Unit::Instance> m_kHealthReligionModifiers;
    FAutoVariable<GameCore::Unit::CombatModifiers, GameCore::Unit::Instance> m_kCombatModifers;
    FAutoVariable<GameCore::Unit::MovementModifiers, GameCore::Unit::Instance> m_kMovementModifiers;
    FAutoVariable<GameCore::Unit::SightModifiers, GameCore::Unit::Instance> m_kSightModifiers;
    FAutoVariable<GameCore::Unit::AttackRangeModifiers, GameCore::Unit::Instance> m_kAttackRangeModifiers;
    FAutoVariable<GameCore::Unit::Archaeology, GameCore::Unit::Instance> m_kArchaeology;
    FAutoVariable<GameCore::Unit::Espionage, GameCore::Unit::Instance> m_kEspionage;
    FAutoVariable<GameCore::Unit::Experience, GameCore::Unit::Instance> m_kExperience;
    FAutoVariable<GameCore::Unit::GreatPerson, GameCore::Unit::Instance> m_kGreatPerson;
    FAutoVariable<GameCore::Unit::Religion, GameCore::Unit::Instance> m_kReligion;
    FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance> m_kRockBand;
    FAutoVariable<GameCore::Unit::Trade, GameCore::Unit::Instance> m_kTrade;
    FAutoVariable<::Types::Vector<GameCore::Unit::Sight::PlotEntry, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance> m_kSightPlots;
    FAutoVariable<unsigned int, GameCore::Unit::Instance> m_formationID;
    GameCore::Formation::Instance * m_pkFormation;
    GameCore::AI::Planning::Instance * m_aiPlanner;
    FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>, GameCore::Unit::Instance> m_kOperationsDisabled;
    FAutoVariable<GameCore::Unit::Operations::OperationQueue, GameCore::Unit::Instance> m_kOperations;
    FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance> m_kHero;
    GameEffects::ModifierObjectReference m_ModifierObject;
public:
    // XP2 declaration 0x2c24f10
    Instance();
    // XP2 declaration 0x2c263f0
    // XP2 declaration 0x2c26a70
    virtual ~Instance();
    // XP2 declaration 0x2c26a90
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2c26aa0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x1fe4e10
    void SetAIType(GameCore::UnitAITypes aiType);
    // XP2 declaration 0x1fe4f00
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x1fe5c10
    void SetAiController(GameCore::IDType controller);
    // XP2 declaration 0x26d75c0
    GameCore::PlotCoord GetAiGoal() const;
    // XP2 declaration 0x26d74f0
    void SetAiGoal(const GameCore::PlotCoord & goal);
    // XP2 declaration 0x21b9e20
    void SetAiPlanner(GameCore::AI::Planning::Instance * planner);
    // XP2 declaration 0x213ca00
    const GameCore::AI::Planning::Instance * GetAiPlanner() const;
    // XP2 declaration 0x1fe4e30
    void SetBarbarianTribeIndex(int index);
    // XP2 declaration 0x1fe4df0
    int GetBarbarianTribeIndex() const;
    // XP2 declaration 0x28296f0
    void SetBarbarianTargetPlayer(GameCore::PlayerTypes index);
    // XP2 declaration 0x2805b90
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x2c26ab0
    bool Initialize(const GameCore::Unit::InitializationParameters & kParams, bool bScratch);
    // XP2 declaration 0x2c23dc0
    void Reset();
    // XP2 declaration 0x2c29880
    bool RestoreVisualState();
    // XP2 declaration 0x2c299b0
    bool RestoreVisibility();
    // XP2 declaration 0x2c439a0
    void SetLocation(const GameCore::PlotCoord & newLocation);
    // XP2 declaration 0x263d9c0
    void SetOriginalOwner(GameCore::PlayerTypes owner);
    // XP2 declaration 0x24304b0
    bool IsLevied() const;
    // XP2 declaration 0x2c27390
    void SetLevied(bool bLevied);
    // XP2 declaration 0x2c273d0
    bool CanBeLevied(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x2c27420
    bool IsBarbarian() const;
    // XP2 declaration 0x21a36e0
    GameCore::MilitaryFormationTypes GetMilitaryFormation() const;
    // XP2 declaration 0x2c27440
    void SetMilitaryFormation(GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2c27370
    void SetImmobile(bool bValue);
    ::Data::VariantMap & EditAttributes();
    // XP2 declaration 0x2c2c2c0
    int GetOperationTimer() const;
    // XP2 declaration 0x20a8dc0
    bool IsDead() const;
    // XP2 declaration 0x2c27360
    bool IsBusy() const;
    // XP2 declaration 0x2b5cb10
    bool NeedsAttention() const;
    // XP2 declaration 0x293e9c0
    void SetNeedsAttention(bool bState);
    // XP2 declaration 0x2c27f70
    void SetProcessedTurn(bool bNewValue);
    void ChangeAllHealing(int);
    // XP2 declaration 0x2c27640
    void ChangeTerritoryHealing(GameCore::TerritoryTypes eTerritory, int iChange);
    void ChangeAllHealingReligion(int);
    // XP2 declaration 0x2c276c0
    void ChangeTerritoryHealingReligion(GameCore::TerritoryTypes eTerritory, int iChange);
    // XP2 declaration 0x20a9180
    int GetDamage() const;
    // XP2 declaration 0x2c27520
    void SetDamage(int iNewValue);
    // XP2 declaration 0x2c27630
    void ChangeDamage(int iChange);
    // XP2 declaration 0x2c27600
    int GetMaxDamage() const;
    // XP2 declaration 0x24228b0
    GameCore::Unit::Archaeology & EditArchaeology();
    // XP2 declaration 0x203b760
    const GameCore::Unit::Archaeology & GetArchaeology() const;
    // XP2 declaration 0x2421030
    GameCore::Unit::Espionage & EditEspionage();
    // XP2 declaration 0x206dfd0
    const GameCore::Unit::Espionage & GetEspionage() const;
    // XP2 declaration 0x213d020
    GameCore::Unit::Experience & EditExperience();
    // XP2 declaration 0x20037e0
    const GameCore::Unit::Experience & GetExperience() const;
    // XP2 declaration 0x241fee0
    GameCore::Unit::Religion & EditReligion();
    // XP2 declaration 0x20e0900
    const GameCore::Unit::Religion & GetReligion() const;
    // XP2 declaration 0x2423180
    GameCore::Unit::Trade & EditTrade();
    // XP2 declaration 0x21ac9e0
    const GameCore::Unit::Trade & GetTrade() const;
    // XP2 declaration 0x242cb80
    GameCore::Unit::RockBand & EditRockBand();
    // XP2 declaration 0x203efc0
    const GameCore::Unit::RockBand & GetRockBand() const;
    // XP2 declaration 0x2c28a70
    void SetEmbarked(bool bValue);
    // XP2 declaration 0x2c27a90
    bool CanEmbark() const;
    // XP2 declaration 0x2c43a70
    bool GetNeedsMovementCompletion() const;
    // XP2 declaration 0x2c439b0
    void SetNeedsMovementCompletion(bool newMoveComplete);
    // XP2 declaration 0x28e04f0
    bool IsCargo() const;
    // XP2 declaration 0x28e09a0
    bool IsSuicide() const;
    // XP2 declaration 0x213cc90
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x2c27740
    GameCore::FixedPoint GetMovementMovesRemaining() const;
    // XP2 declaration 0x2c277a0
    GameCore::FixedPoint GetFormationMovesRemaining() const;
    // XP2 declaration 0x2c277d0
    int GetFormationMaxMoves() const;
    // XP2 declaration 0x2c277f0
    bool ChangeMovesRemaining(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2c27930
    bool CanMove() const;
    // XP2 declaration 0x2c27780
    bool MovementDisabledThisTurn() const;
    // XP2 declaration 0x2c27990
    int GetBaseMoves(GameCore::DomainTypes eMovementDomain) const;
    // XP2 declaration 0x2c27180
    int GetMaxMoves() const;
    // XP2 declaration 0x2c27b50
    bool HasMoved() const;
    // XP2 declaration 0x2c27970
    bool HasAttacked() const;
    // XP2 declaration 0x2c27d40
    void FinishMoves();
    // XP2 declaration 0x2c27140
    int GetMaxNumAttacks() const;
    // XP2 declaration 0x26b0d90
    int GetAttacksRemaining() const;
    // XP2 declaration 0x2c27e40
    bool ChangeAttacksRemaining(int iDelta);
    // XP2 declaration 0x2c27eb0
    void SetAttacksRemaining(int iNewAttacksRemaining);
    // XP2 declaration 0x2c27f20
    bool GetCanAttackAfterMoving() const;
    // XP2 declaration 0x2422c90
    void SetCanAttackAfterMoving(bool bCanAttack);
    // XP2 declaration 0x2c27ba0
    GameCore::Unit::Instance::TerrainTypesVector GetInvalidTerrains() const;
    // XP2 declaration 0x2c27c30
    bool GetInvalidTerrain(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2429090
    void SetInvalidTerrain(GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x2c27c70
    void RemoveInvalidTerrain(GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x293e9e0
    bool GetIgnoreTerrainCost() const;
    void SetIgnoreTerrainCost(bool);
    // XP2 declaration 0x2c27cc0
    bool GetIgnoreTerrain(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2422af0
    void SetIgnoreTerrain(GameCore::TerrainTypes eTerrain, bool bIgnore);
    // XP2 declaration 0x2c27d00
    bool GetIgnoreFeature(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2422b20
    void SetIgnoreFeature(GameCore::FeatureTypes eFeature, bool bIgnore);
    // XP2 declaration 0x2420460
    void SetDominantOnConquer(bool bChange);
    // XP2 declaration 0x28bcef0
    bool IsDominantOnConquer() const;
    // XP2 declaration 0x2c29090
    int GetBonusPointsPerKill(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2c290d0
    void ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes eClass, int iChange);
    // XP2 declaration 0x2c29120
    int GetBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2c29160
    void ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass, int iChange);
    // XP2 declaration 0x24224d0
    GameCore::Unit::CombatModifiers & EditCombatModifiers();
    // XP2 declaration 0x213cea0
    const GameCore::Unit::CombatModifiers & GetCombatModifiers() const;
    // XP2 declaration 0x2422630
    GameCore::Unit::MovementModifiers & EditMovementModifiers();
    // XP2 declaration 0x2702c60
    const GameCore::Unit::MovementModifiers & GetMovementModifiers() const;
    // XP2 declaration 0x2423e60
    GameCore::Unit::HealthModifiers & EditHealthModifiers();
    // XP2 declaration 0x26b0c70
    const GameCore::Unit::HealthModifiers & GetHealthModifiers() const;
    GameCore::Unit::HealthReligionModifiers & EditHealthReligionModifiers();
    // XP2 declaration 0x2bf5630
    const GameCore::Unit::HealthReligionModifiers & GetHealthReligionModifiers() const;
    // XP2 declaration 0x2c2c540
    const GameCore::Unit::SightModifiers & GetSightModifiers() const;
    // XP2 declaration 0x20deef0
    int GetBuildCharges() const;
    // XP2 declaration 0x2c28ae0
    void ChangeBuildCharges(int iChange);
    // XP2 declaration 0x2d81920
    void SetBuildCharges(int iSetValue);
    // XP2 declaration 0x242ce30
    int GetDisasterCharges() const;
    // XP2 declaration 0x2c28c90
    void ChangeDisasterCharges(int iChange);
    void SetDisasterCharges(int);
    // XP2 declaration 0x1fe4e00
    int GetParkCharges() const;
    // XP2 declaration 0x2c28b70
    void ChangeParkCharges(int iChange);
    // XP2 declaration 0x2d81940
    void SetParkCharges(int iSetValue);
    // XP2 declaration 0x213ccd0
    int GetActionCharges() const;
    // XP2 declaration 0x2c28c00
    void ChangeActionCharges(int iDelta);
    // XP2 declaration 0x265b1c0
    void SetActionCharges(int iSetValue);
    // XP2 declaration 0x2c291b0
    int GetAirSlots() const;
    int GetAirSlotModifier() const;
    // XP2 declaration 0x2423ac0
    void ChangeAirSlotModifier(int iChange);
    // XP2 declaration 0x2c27ff0
    bool IsReadyToSelect() const;
    // XP2 declaration 0x2c28020
    bool IsReadyToMove() const;
    // XP2 declaration 0x2c280f0
    bool CanCyclePast() const;
    // XP2 declaration 0x2c28200
    bool HasAdjacentMove() const;
    // XP2 declaration 0x2c28320
    bool IsReadyToAutomate() const;
    // XP2 declaration 0x2bf5590
    bool IsEligibleToHeal() const;
    // XP2 declaration 0x26b0c90
    void SetEligibleToHeal(bool bValue);
    // XP2 declaration 0x20f33b0
    int GetFortifyTurns() const;
    // XP2 declaration 0x2c29020
    void SetFortifyTurns(int iTurns);
    // XP2 declaration 0x2c28da0
    bool IsFortifyable() const;
    // XP2 declaration 0x2c28db0
    bool IsEverFortifyable() const;
    // XP2 declaration 0x2c28df0
    bool NoDefensiveBonus() const;
    // XP2 declaration 0x2c28e00
    int GetNoDefensiveBonusCount() const;
    // XP2 declaration 0x21ac9a0
    bool HasHiddenVisibility() const;
    // XP2 declaration 0x28e0460
    void SetForfeitHiddenVisibility();
    // XP2 declaration 0x2423000
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x21a3c00
    GameCore::Formation::Instance * EditFormation();
    // XP2 declaration 0x20214e0
    const GameCore::Formation::Instance * GetFormation() const;
    // XP2 declaration 0x2c28340
    void SetFormation(GameCore::Formation::Instance * newFormation);
    // XP2 declaration 0x2c281e0
    int GetFormationUnitCount() const;
    // XP2 declaration 0x2c283a0
    int GetFormationID() const;
    // XP2 declaration 0x2c283c0
    void PostAutoArchiveCreate();
    // XP2 declaration 0x2c28450
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x2c285d0
    int GetCombat(bool bIgnoreEmbarked) const;
    // XP2 declaration 0x2c287f0
    int GetRangedCombat() const;
    // XP2 declaration 0x2c288d0
    int GetBombardCombat() const;
    // XP2 declaration 0x2c28960
    int GetAntiAirCombat() const;
    // XP2 declaration 0x2c289f0
    int GetRange() const;
    // XP2 declaration 0x2c28a00
    void ChangeAttackRange(int iDelta);
    // XP2 declaration 0x2c287a0
    int GetEraStrengthModifier() const;
    // XP2 declaration 0x24227f0
    void ChangeEraStrengthModifier(int iDelta);
    // XP2 declaration 0x20dee90
    bool IsCombat() const { return GetCombat(false) > 0 || GetRangedCombat() > 0 || GetBombardCombat() > 0; }
    // XP2 declaration 0x2182390
    bool CanAttack() const;
    // XP2 declaration 0x28e0800
    bool GetCanMoveAfterAttacking() const;
    // XP2 declaration 0x2c28a20
    void SetCanMoveAfterAttacking(int delta);
    // XP2 declaration 0x2422b80
    void SetIgnoreZOC(bool bIgnore);
    // XP2 declaration 0x20df190
    bool IgnoresZOC() const;
    // XP2 declaration 0x2422860
    void SetExertsZOC(bool bExertZOC);
    // XP2 declaration 0x2c28e10
    bool ExertsZOC() const;
    // XP2 declaration 0x2c28e30
    bool HasMovedIntoZOC() const;
    // XP2 declaration 0x2c28f40
    void SetCanSeeThroughFeatures(bool bCanSee);
    // XP2 declaration 0x2c48010
    bool CanSeeThroughFeatures() const;
    // XP2 declaration 0x2c28fb0
    void SetCanSeeThroughTerrain(bool bCanSee);
    // XP2 declaration 0x2c48020
    bool CanSeeThroughTerrain() const;
    // XP2 declaration 0x2422a80
    void SetIgnoreResourceMaintenance(bool bIgnore);
    // XP2 declaration 0x2bab290
    bool GetIgnoreResourceMaintenance();
    // XP2 declaration 0x20df400
    int GetSightRange() const;
    // XP2 declaration 0x2c28e50
    void ChangeSightRange(int iRangeDelta);
    // XP2 declaration 0x2c28ed0
    void SetSeeHiddenType(GameCore::HiddenVisibilityTypes eHiddenVisibilityType);
    // XP2 declaration 0x2b35a80
    const GameCore::Unit::Sight::PlotArray & GetSightPlots() const;
    // XP2 declaration 0x2c28d20
    virtual const char * GetName() const;
    // XP2 declaration 0x2c29040
    void ChangeUpgradeDiscount(int iDiscount);
    // XP2 declaration 0x2c49680
    int GetUpgradeDiscount() const;
    // XP2 declaration 0x2c291e0
    bool CanHaveAbility(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c29320
    GameCore::Unit::Instance::UnitAbilitiesTypesVector GetAbilities() const;
    // XP2 declaration 0x2c27260
    void AddInitialAbilities();
    // XP2 declaration 0x2c295a0
    bool AddAbilityCount(GameCore::UnitAbilityTypes eAbility);
    // XP2 declaration 0x2c29400
    bool RemoveAbilityCount(GameCore::UnitAbilityTypes eAbility);
    // XP2 declaration 0x2c29410
    bool ChangeAbilityCount(GameCore::UnitAbilityTypes eAbility, int iDelta);
    // XP2 declaration 0x2c295b0
    int GetAbilityCount(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c293b0
    bool HasAbility(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c240f0
    void AddBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c29600
    void RemoveBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c29680
    bool HasBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const;
    // XP2 declaration 0x2c296d0
    bool HasAnyBypassWallsPromotionClass() const;
    // XP2 declaration 0x2c24160
    void AddEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c296f0
    void RemoveEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2c29770
    bool HasEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const;
    // XP2 declaration 0x2c297c0
    bool HasAnyEnableWallAttackPromotionClass() const;
    // XP2 declaration 0x213ccb0
    bool IsGreatPerson() const;
    // XP2 declaration 0x24229e0
    GameCore::Unit::GreatPerson & EditGreatPerson();
    // XP2 declaration 0x203b880
    const GameCore::Unit::GreatPerson & GetGreatPerson() const;
    // XP2 declaration 0x2c297e0
    bool IsOperationDisabled(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2c29830
    void SetOperationDisabled(GameCore::UnitOperationTypes eOperation, bool newValue);
    // XP2 declaration 0x20e0710
    const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & GetOperationQueue() const;
    // XP2 declaration 0x2702cd0
    bool HasPendingOperations() const;
    // XP2 declaration 0x265af30
    bool IsHero() const;
    // XP2 declaration 0x265ae50
    GameCore::Unit::Hero & EditHero();
    // XP2 declaration 0x265ae30
    const GameCore::Unit::Hero & GetHero() const;
    // XP2 declaration 0x26b0d10
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2c29b40
    GameEffects::ModifierObjectReference GetModifierObject() const;
    // XP2 declaration 0x2c26a20
    void SetModifierObject(GameEffects::ModifierObjectReference o) const;
protected:
    // XP2 declaration 0x2c263c0
    void OnFormationIDChanged(FAutoVariableBase * desyncedVariable);
    // XP2 declaration 0x2c28180
    bool IsFormationMemberReadyToMove(const GameCore::Unit::Instance * compUnit) const;
    // XP2 declaration 0x26b0cc0
    void SetHiddenVisibility(bool bIsHidden);
};

} // namespace GameCore::Unit

// Linux XP2 RVA 0x28e0ed0
inline int GameCore::Unit::CombatModifiers::GetWMDBlastResistance() const { return m_iWMDBlastResistance; }

// Linux XP2 RVA 0x28e07b0
inline bool GameCore::Unit::CombatModifiers::IsNoReductionForDamage() const { return m_bNoReductionForDamage; }

// Linux XP2 RVA 0x28e07a0
inline int GameCore::Unit::CombatModifiers::GetStrengthReductionForDamageModifier() const { return m_iStrengthReductionForDamageModifier; }

// Linux XP2 RVA 0x28e0810
inline bool GameCore::Unit::CombatModifiers::CanForceRetreat() const { return m_bCanForceRetreat; }

// Linux XP2 RVA 0x2bab300
inline int GameCore::Unit::CombatModifiers::GetWMDFalloutResistance() const { return m_iWMDFalloutResistance; }

// Linux XP2 RVA 0x2bab310
inline int GameCore::Unit::CombatModifiers::GetWaterDamageResistance() const { return m_iWaterDamageResistance; }

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
namespace GameCore::Unit {
inline void CombatModifiers::Reset() {
    m_iPerLuxuryAttackModifier = 0;
    m_iPlunderYieldModifier = 0;
    m_iRaidBonus = 0;
    m_iPostCombatHeal = 0;
    m_iVersusBarbarians = 0;
    m_iFriendlyTerritoryCombatMod = 0;
    m_iFlankingBonusModifier = 0;
    m_iSupportBonusModifier = 0;
    m_bBypassWalls = false;
    m_bEnableWallAttack = false;
    m_bCannotAttack = false;
    m_bAdvancedPillaging = false;
    m_bBypassCombatUnits = false;
    m_bConductRaid = false;
    m_bNoReductionForDamage = false;
    m_bCaptureCombatUnits = false;
    m_eCapturedCombatUnitType = UnitTypes::NO_UNIT;
    m_iBonusAttacks = 0;
    m_bCanForceRetreat = false;
#ifdef _WIN32
    m_bNoBarbXPLimit = false;
#endif
    m_bIgnoreRangedVsDistrictPenalty = false;
    m_bFightWhileEmbarked = false;
    m_iCombatStrengthModifier = 0;
    m_iRangedStrengthModifier = 0;
    m_iBombardStrengthModifier = 0;
    m_iAntiAirStrengthModifier = 0;
    m_iNumberHolyCitiesCombatModifier = 0;
    m_iNumberMilitaryPoliciesCombatModifier = 0;
    m_iNumberNeighborCombatBonus = 0;
    m_iDirectLoyaltyDamage = 0;
    m_iCombatBonusAgainstDistrict = 0;
    m_iWMDBlastResistance = 0;
    m_iWMDFalloutResistance = 0;
    m_iWaterDamageResistance = 0;
    m_iNumberAlliesCombatModifier = 0;
    m_iStrengthReductionInsufficientFuel = 0;
    m_iPerUnusedMovementCombatModifier = 0;
    m_iAdvancedCoastalRaid = 0;
    m_iStrengthReductionForDamageModifier = 0;
    m_iHigherDiploVizCombatMod = 0;
    m_iEachDiploVizCombatMod = 0;
    m_iAdjacentLevyCombatModifier = 0;
}
}
inline int GameCore::Unit::CombatModifiers::GetBonusAttacks() const { return m_iBonusAttacks; }
inline void GameCore::Unit::CombatModifiers::ChangeBonusAttacks(int value) { this->m_iBonusAttacks += value; }
inline int GameCore::Unit::CombatModifiers::GetVersusBarbarian() const { return m_iVersusBarbarians; }
inline void GameCore::Unit::CombatModifiers::ChangeVersusBarbarian(int value) { this->m_iVersusBarbarians += value; }
inline int GameCore::Unit::CombatModifiers::GetFriendlyTerritoryCombatMod() const { return m_iFriendlyTerritoryCombatMod; }
inline void GameCore::Unit::CombatModifiers::ChangeFriendlyTerritoryCombatMod(int value) { this->m_iFriendlyTerritoryCombatMod += value; }
inline void GameCore::Unit::CombatModifiers::SetBypassWalls(bool value) { this->m_bBypassWalls = value; }
inline void GameCore::Unit::CombatModifiers::SetEnableWallAttack(bool value) { this->m_bEnableWallAttack = value; }
inline bool GameCore::Unit::CombatModifiers::IsCannotAttack() const { return m_bCannotAttack; }
inline void GameCore::Unit::CombatModifiers::SetCannotAttack(bool value) { this->m_bCannotAttack = value; }
inline int GameCore::Unit::CombatModifiers::GetFlankingBonusModifier() const { return m_iFlankingBonusModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeFlankingBonusModifier(int value) { this->m_iFlankingBonusModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetSupportBonusModifier() const { return m_iSupportBonusModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeSupportBonusModifier(int value) { this->m_iSupportBonusModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetPerLuxuryAttackModifier() const { return m_iPerLuxuryAttackModifier; }
inline void GameCore::Unit::CombatModifiers::ChangePerLuxuryAttackModifier(int value) { this->m_iPerLuxuryAttackModifier += value; }
inline bool GameCore::Unit::CombatModifiers::GetAdvancedPillaging() const { return m_bAdvancedPillaging; }
inline void GameCore::Unit::CombatModifiers::SetAdvancedPillaging(bool value) { this->m_bAdvancedPillaging = value; }
inline int GameCore::Unit::CombatModifiers::GetPlunderYieldModifier() const { return m_iPlunderYieldModifier; }
inline void GameCore::Unit::CombatModifiers::ChangePlunderYieldModifier(int value) { this->m_iPlunderYieldModifier += value; }
inline bool GameCore::Unit::CombatModifiers::CanBypassCombatUnits() const { return m_bBypassCombatUnits; }
inline void GameCore::Unit::CombatModifiers::SetBypassCombatUnits(bool value) { this->m_bBypassCombatUnits = value; }
inline void GameCore::Unit::CombatModifiers::SetConductRaid(bool value) { this->m_bConductRaid = value; }
inline int GameCore::Unit::CombatModifiers::GetRaidBonus() const { return m_iRaidBonus; }
inline void GameCore::Unit::CombatModifiers::ChangeRaidBonus(int value) { this->m_iRaidBonus += value; }
inline int GameCore::Unit::CombatModifiers::GetPostCombatHeal() const { return m_iPostCombatHeal; }
inline void GameCore::Unit::CombatModifiers::ChangePostCombatHeal(int value) { this->m_iPostCombatHeal += value; }
inline void GameCore::Unit::CombatModifiers::SetNoReductionForDamage(bool value) { this->m_bNoReductionForDamage = value; }
inline void GameCore::Unit::CombatModifiers::ChangeStrengthReductionForDamageModifier(int iDelta) {
    m_iStrengthReductionForDamageModifier += iDelta;
    const int value = m_iStrengthReductionForDamageModifier;
    m_iStrengthReductionForDamageModifier = value < 0 ? 0 : (100 < value ? 100 : value);
}
inline void GameCore::Unit::CombatModifiers::SetForceRetreat(bool value) { this->m_bCanForceRetreat = value; }
inline bool GameCore::Unit::CombatModifiers::CanCaptureCombatUnits() const { return m_bCaptureCombatUnits; }
inline void GameCore::Unit::CombatModifiers::SetCaptureCombatUnits(bool value) { this->m_bCaptureCombatUnits = value; }
inline void GameCore::Unit::CombatModifiers::SetCapturedCombatUnitType(GameCore::UnitTypes value) { this->m_eCapturedCombatUnitType = value; }
inline int GameCore::Unit::CombatModifiers::GetHigherDiploVizCombatModifier() const { return m_iHigherDiploVizCombatMod; }
inline void GameCore::Unit::CombatModifiers::ChangeHigherDiploVizCombatModifier(int iDelta) {
    m_iHigherDiploVizCombatMod += iDelta;
    m_iHigherDiploVizCombatMod = m_iHigherDiploVizCombatMod < 0 ? 0 : (m_iHigherDiploVizCombatMod > 100 ? 100 : m_iHigherDiploVizCombatMod);
}
inline int GameCore::Unit::CombatModifiers::GetEachDiploVizCombatModifier() const { return m_iEachDiploVizCombatMod; }
inline void GameCore::Unit::CombatModifiers::ChangeEachDiploVizCombatModifier(int iDelta) {
    m_iEachDiploVizCombatMod += iDelta;
    m_iEachDiploVizCombatMod = m_iEachDiploVizCombatMod < 0 ? 0 : (m_iEachDiploVizCombatMod > 100 ? 100 : m_iEachDiploVizCombatMod);
}
inline int GameCore::Unit::CombatModifiers::GetAdjacentLevyCombatModifier() const { return m_iAdjacentLevyCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeAdjacentLevyCombatModifier(int value) { this->m_iAdjacentLevyCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberAlliesCombatModifier() const { return m_iNumberAlliesCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberAlliesCombatModifier(int value) { this->m_iNumberAlliesCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetFuelStrengthReductionModifier() const { return m_iStrengthReductionInsufficientFuel; }
inline void GameCore::Unit::CombatModifiers::SetFuelStrengthReductionModifier(int value) { this->m_iStrengthReductionInsufficientFuel = value; }
inline int GameCore::Unit::CombatModifiers::GetPerUnusedMovementCombatModifier() const { return m_iPerUnusedMovementCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangePerUnusedMovementCombatModifier(int value) { this->m_iPerUnusedMovementCombatModifier += value; }
inline bool GameCore::Unit::CombatModifiers::GetAdvancedCoastalRaid() const { return m_iAdvancedCoastalRaid > 0; }
inline void GameCore::Unit::CombatModifiers::ChangeAdvancedCoastalRaid(int value) { this->m_iAdvancedCoastalRaid += value; }
inline int GameCore::Unit::CombatModifiers::GetCombatBonusAgainstDistrict() const { return m_iCombatBonusAgainstDistrict; }
inline void GameCore::Unit::CombatModifiers::ChangeCombatBonusAgainstDistrict(int value) { this->m_iCombatBonusAgainstDistrict += value; }
inline bool GameCore::Unit::CombatModifiers::GetIgnoreRangedVsDistrictPenalty() const { return m_bIgnoreRangedVsDistrictPenalty; }
inline void GameCore::Unit::CombatModifiers::SetIgnoreRangedVsDistrictPenalty(bool value) { this->m_bIgnoreRangedVsDistrictPenalty = value; }
inline void GameCore::Unit::CombatModifiers::ChangeWMDBlastResistance(int value) { this->m_iWMDBlastResistance += value; }
inline void GameCore::Unit::CombatModifiers::ChangeWMDFalloutResistance(int value) { this->m_iWMDFalloutResistance += value; }
inline void GameCore::Unit::CombatModifiers::ChangeWaterDamageResistance(int value) { this->m_iWaterDamageResistance += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberHolyCitiesCombatModifier() const { return m_iNumberHolyCitiesCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberHolyCitiesCombatModifier(int value) { this->m_iNumberHolyCitiesCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberMilitaryPoliciesCombatModifier() const { return m_iNumberMilitaryPoliciesCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberMilitaryPoliciesCombatModifier(int value) { this->m_iNumberMilitaryPoliciesCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberNeighborCombatModifier() const { return m_iNumberNeighborCombatBonus; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberNeighborCombatModifier(int value) { this->m_iNumberNeighborCombatBonus += value; }
inline bool GameCore::Unit::CombatModifiers::CanFightWhileEmbarked() const { return m_bFightWhileEmbarked; }
inline void GameCore::Unit::CombatModifiers::SetFightWhileEmbarked(bool value) { this->m_bFightWhileEmbarked = value; }
inline int GameCore::Unit::CombatModifiers::GetDirectLoyaltyDamage() const { return m_iDirectLoyaltyDamage; }
inline void GameCore::Unit::CombatModifiers::ChangeDirectLoyaltyDamage(int iDelta) {
    m_iDirectLoyaltyDamage += iDelta;
    const int maximum = GameCore::Context::Globals::GetParameters()->UNIT_MAX_DIRECT_LOYALTY_DAMAGE();
    m_iDirectLoyaltyDamage = m_iDirectLoyaltyDamage < 0 ? 0 :
        (m_iDirectLoyaltyDamage > maximum ? maximum : m_iDirectLoyaltyDamage);
}
inline int GameCore::Unit::CombatModifiers::GetCombatStrengthModifier() const { return m_iCombatStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeCombatStrengthModifier(int value) { this->m_iCombatStrengthModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetRangedStrengthModifier() const { return m_iRangedStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeRangedStrengthModifier(int value) { this->m_iRangedStrengthModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetBombardStrengthModifier() const { return m_iBombardStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeBombardStrengthModifier(int value) { this->m_iBombardStrengthModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetAntiAirStrengthModifier() const { return m_iAntiAirStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeAntiAirStrengthModifier(int value) { this->m_iAntiAirStrengthModifier += value; }
namespace GameCore::Unit {
inline AutoVariableString CombatModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iVersusBarbarians: %i, m_bBypassWalls: %i, m_bEnableWallAttack: %i, m_iFriendlyTerritoryCombatMod: %i m_bCannotAtack: %i m_iFlankingBonusModifier: %i m_iSupportBonusModifier: i% m_iPerLuxuryAttackModifier: %i m_bAdvancedPillaging: %i m_iPlunderYieldModifier: %i m_bBypassCombatUnits: %i, m_iPostCombatHeal: %i, m_bNoReductionForDamage=%i, m_bCaptureCombatUnits=%i, m_eCapturedCombatUnitType=%i, m_iBonusAttacks: %i, m_bConductRaid: %i, m_iRaidBonus: %i, m_iStrengthReductionForDamageModifier: %i, m_bCanForceRetreat: %i, m_iNumberHolyCitiesCombatModifier: %i, m_iNumberMilitaryPoliciesCombatModifier: %i, m_iNumberNeighborCombatModifier: %i, m_iHigherDiploVizCombatMod: %i, m_iEachDiploVizCombatMod: %i, m_iAdjacentLevyCombatModifier: %i, m_iNumberAlliesCombatModifier: %i, m_iStrengthReductionInsufficientFuel: %i, m_iPerUnusedMovementCombatModifier: %i, m_iAdvancedCoastalRaid: %i, m_iCombatBonusAgainstDistrict: %i, m_bIgnoreRangedVsDistrictPenalty: %i, m_iWMDBlastResistance: %i, m_iWMDFalloutResistance: %i, m_bFightWhileEmbarked: %i, m_iCombatStrengthModifier: %i, m_iRangedStrengthModifier: %i, m_iBombardStrengthModifier: %i, m_iAntiAirStrengthModifier: %i, m_iDirectLoyaltyDamage: %i",
        m_iVersusBarbarians, m_bBypassWalls, m_bEnableWallAttack, m_iFriendlyTerritoryCombatMod,
        m_bCannotAttack, m_iFlankingBonusModifier, m_iSupportBonusModifier,
        m_iPerLuxuryAttackModifier, m_bAdvancedPillaging, m_iPlunderYieldModifier,
        m_bBypassCombatUnits, m_iPostCombatHeal, m_bNoReductionForDamage, m_bCaptureCombatUnits,
        m_eCapturedCombatUnitType, m_iBonusAttacks, m_bConductRaid, m_iRaidBonus,
        m_iStrengthReductionForDamageModifier, m_bCanForceRetreat,
        m_iNumberHolyCitiesCombatModifier, m_iNumberMilitaryPoliciesCombatModifier,
        m_iNumberNeighborCombatBonus, m_iHigherDiploVizCombatMod, m_iEachDiploVizCombatMod,
        m_iAdjacentLevyCombatModifier, m_iNumberAlliesCombatModifier,
        m_iStrengthReductionInsufficientFuel, m_iPerUnusedMovementCombatModifier,
        m_iAdvancedCoastalRaid, m_iCombatBonusAgainstDistrict, m_bIgnoreRangedVsDistrictPenalty,
        m_iWMDBlastResistance, m_iWMDFalloutResistance, m_bFightWhileEmbarked,
        m_iCombatStrengthModifier, m_iRangedStrengthModifier, m_iBombardStrengthModifier,
        m_iAntiAirStrengthModifier, m_iDirectLoyaltyDamage);
    return text;
}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2167880
inline bool CombatModifiers::IsBypassWalls() const { return m_bBypassWalls; }

// Linux XP2 RVA 0x2167890
inline bool CombatModifiers::IsEnableWallAttack() const { return m_bEnableWallAttack; }

} // namespace GameCore::Unit

// Linux XP2 RVA 0x21435d0
inline bool GameCore::Unit::CombatModifiers::CanConductRaid() const { return m_bConductRaid; }

namespace GameCore::Unit {
inline int HealthModifiers::GetExtraFriendlyHeal() const {
    return m_iExtraFriendlyHeal;
}
}
namespace GameCore::Unit {
inline int HealthModifiers::GetExtraEnemyHeal() const {
    return m_iExtraEnemyHeal;
}
}
namespace GameCore::Unit {
inline int HealthModifiers::GetExtraNeutralHeal() const {
    return m_iExtraNeutralHeal;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeFriendlyTerritoryHeal(int iChange) {
    m_iExtraFriendlyHeal += iChange;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeNeutralTerritoryHeal(int iChange) {
    m_iExtraNeutralHeal += iChange;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeEnemyTerritoryHeal(int iChange) {
    m_iExtraEnemyHeal += iChange;
}
}
namespace GameCore::Unit {
inline void HealthModifiers::Reset() {
    *this = {};
}
}
namespace GameCore::Unit {
inline void HealthModifiers::ChangeUniversalHealing(int iChange) {
    m_iExtraEnemyHeal += iChange;
    m_iExtraNeutralHeal += iChange;
    m_iExtraFriendlyHeal += iChange;
}
}
inline bool GameCore::Unit::HealthModifiers::CanHealAfterAction() const { return m_bCanHealAfterAction; }
inline void GameCore::Unit::HealthModifiers::SetHealAfterAction(bool value) { this->m_bCanHealAfterAction = value; }
namespace GameCore::Unit {
inline AutoVariableString HealthModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHeal: %i, m_iExtraNeutralHeal: %i, m_iExtraFriendlyHeal: %i, m_bCanHealAfterAction: %i",
        m_iExtraEnemyHeal, m_iExtraNeutralHeal, m_iExtraFriendlyHeal, m_bCanHealAfterAction);
    return text;
}
}

namespace GameCore::Unit {
inline int HealthReligionModifiers::GetExtraFriendlyHealReligion() const {
    return m_iExtraFriendlyHealReligion;
}
}
namespace GameCore::Unit {
inline int HealthReligionModifiers::GetExtraEnemyHealReligion() const {
    return m_iExtraEnemyHealReligion;
}
}
namespace GameCore::Unit {
inline int HealthReligionModifiers::GetExtraNeutralHealReligion() const {
    return m_iExtraNeutralHealReligion;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeFriendlyTerritoryHealReligion(int iChange) {
    m_iExtraFriendlyHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeNeutralTerritoryHealReligion(int iChange) {
    m_iExtraNeutralHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeEnemyTerritoryHealReligion(int iChange) {
    m_iExtraEnemyHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::Reset() {
    *this = {};
}
}
namespace GameCore::Unit {
inline void HealthReligionModifiers::ChangeUniversalHealingReligion(int iChange) {
    m_iExtraEnemyHealReligion += iChange;
    m_iExtraNeutralHealReligion += iChange;
    m_iExtraFriendlyHealReligion += iChange;
}
}
namespace GameCore::Unit {
inline AutoVariableString HealthReligionModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHealReligion: %i, m_iExtraNeutralHealReligion: %i, m_iExtraFriendlyHealReligion: %i, m_bCanHealAfterActionReligion: %i",
        m_iExtraEnemyHealReligion, m_iExtraNeutralHealReligion, m_iExtraFriendlyHealReligion,
        m_bCanHealAfterActionReligion);
    return text;
}
}

namespace GameCore::Unit {
inline void MovementModifiers::Reset() {
    m_iExtraMoves = 0;
    m_iClearTerrainStartMovement = 0;
    m_iFriendlyTerritoryStartMovement = 0;
    m_iEnemyTerritoryStartMovement = 0;
    m_iJumpRange = 0;
    m_bEnterForeignLands = false;
    m_bIgnoreRivers = false;
    m_bIgnoreCliffs = false;
    m_bIgnoreShores = false;
    m_bEscortMobility = false;
    m_bCanParadrop = false;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeClearTerrainStartMovement(int iChange) {
    m_iClearTerrainStartMovement += iChange;
    if (m_iClearTerrainStartMovement < 0) m_iClearTerrainStartMovement = 0;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeFriendlyTerritoryStartMovement(int iChange) {
    m_iFriendlyTerritoryStartMovement += iChange;
    if (m_iFriendlyTerritoryStartMovement < 0) m_iFriendlyTerritoryStartMovement = 0;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeExtraMoves(int iChange) {
    m_iExtraMoves += iChange;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::SetCanParadrop(bool bNewValue) {
    m_bCanParadrop = bNewValue;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::ChangeEnemyTerritoryStartMovement(int iChange) {
    m_iEnemyTerritoryStartMovement += iChange;
    if (m_iEnemyTerritoryStartMovement < 0) m_iEnemyTerritoryStartMovement = 0;
}
}
namespace GameCore::Unit {
inline void MovementModifiers::SetJumpRange(int iNewValue) {
    m_iJumpRange = iNewValue;
}
}
namespace GameCore::Unit {
inline bool MovementModifiers::CanParadrop() const {
    return m_bCanParadrop;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetExtraMoves() const {
    return m_iExtraMoves;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetClearTerrainStartMovement() const {
    return m_iClearTerrainStartMovement;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetFriendlyTerritoryStartMovement() const {
    return m_iFriendlyTerritoryStartMovement;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetEnemyTerritoryStartMovement() const {
    return m_iEnemyTerritoryStartMovement;
}
}
namespace GameCore::Unit {
inline int MovementModifiers::GetJumpRange() const {
    return m_iJumpRange;
}
}
inline bool GameCore::Unit::MovementModifiers::IsEnterForeignLands() const { return m_bEnterForeignLands; }
inline void GameCore::Unit::MovementModifiers::SetEnterForeignLands(bool value) { this->m_bEnterForeignLands = value; }
inline void GameCore::Unit::MovementModifiers::SetIgnoreRivers(bool value) { this->m_bIgnoreRivers = value; }
inline bool GameCore::Unit::MovementModifiers::CanIgnoreCliffs() const { return m_bIgnoreCliffs; }
inline void GameCore::Unit::MovementModifiers::SetIgnoreCliffs(bool value) { this->m_bIgnoreCliffs = value; }
inline bool GameCore::Unit::MovementModifiers::CanIgnoreShores() const { return m_bIgnoreShores; }
inline void GameCore::Unit::MovementModifiers::SetIgnoreShores(bool value) { this->m_bIgnoreShores = value; }
inline bool GameCore::Unit::MovementModifiers::HasEscortMobility() const { return m_bEscortMobility; }
inline void GameCore::Unit::MovementModifiers::SetEscortMobility(bool value) { this->m_bEscortMobility = value; }
namespace GameCore::Unit {
inline AutoVariableString MovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iClearTerrainStartMovement: %i, m_iFriendlyTerritoryStartMovement: %i, m_iEnemyTerritoryStartMovement: %i, m_iExtraMoves: %i, m_bEnterForeignLands: %i, m_bIgnoreRivers: %i, m_bIgnoreCliffs: %i, m_bIgnoreShores: %i, m_bEscortMobility: %i, m_bCanParadrop: %i, m_iJumpRange: %i",
        m_iClearTerrainStartMovement, m_iFriendlyTerritoryStartMovement,
        m_iEnemyTerritoryStartMovement, m_iExtraMoves, m_bEnterForeignLands, m_bIgnoreRivers,
        m_bIgnoreCliffs, m_bIgnoreShores, m_bEscortMobility, m_bCanParadrop, m_iJumpRange);
    return text;
}
}

// Linux XP2 RVA 0x293ea20
inline bool GameCore::Unit::MovementModifiers::CanIgnoreRivers() const { return m_bIgnoreRivers; }

namespace GameCore::Unit {
inline void SightModifiers::SetSightRange(int iSightRange) {
    m_iSightRange = iSightRange;
}
}
namespace GameCore::Unit {
inline HiddenVisibilityTypes SightModifiers::GetSeeHiddenType() const {
    return m_eCanSeeHiddenType;
}
}
namespace GameCore::Unit {
inline void SightModifiers::SetSeeHiddenType(HiddenVisibilityTypes eType) {
    m_eCanSeeHiddenType = eType;
}
}
namespace GameCore::Unit {
inline void SightModifiers::Reset() {
    m_iSightRange = 0;
    m_eCanSeeHiddenType = HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY;
}
}
namespace GameCore::Unit {
inline AutoVariableString SightModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iSightRange: %i, m_eCanSeeHiddenType: %i", m_iSightRange, m_eCanSeeHiddenType);
    return text;
}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e1c00
inline int SightModifiers::GetSightRange() const {
    return m_iSightRange;
}

inline void AttackRangeModifiers::ChangeAttackRange(int iDelta) {
    m_iAttackRange += iDelta;
}
}
namespace GameCore::Unit {
inline void AttackRangeModifiers::Reset() {
    m_iAttackRange = 0;
}
}
namespace GameCore::Unit {
inline AutoVariableString AttackRangeModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iAttackRange: %i", m_iAttackRange);
    return text;
}
}

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

namespace GameCore::Unit {

struct InitializationParameters {
    GameCore::Unit::TemplateType m_eTemplate;
    uint m_eUnitTypeHash;
    GameCore::IDType m_uiID;
    uint m_uiFormationID;
    GameCore::Player::CityID m_CityID;
    bool m_bDoNotName;
    bool m_StartsLevied;
    // XP2 declaration 0x21c0fb0
    InitializationParameters();
};

enum class DynamicParameters : uint { HEAL_ON_PILLAGE = 738346981, LEVY_TURN = static_cast<uint>(-1508168308), LEVY_DURATION = 584296042, };

inline InitializationParameters::InitializationParameters() : m_eTemplate(NO_TEMPLATE), m_eUnitTypeHash(~0u), m_uiID(~0u), m_uiFormationID(~0u),
      m_bDoNotName(false), m_StartsLevied(false) {}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x20a9180
inline int Instance::GetDamage() const {
    return m_iDamage.get();
}

// Linux XP2 RVA 0x20a8dc0
inline bool Instance::IsDead() const {
    return GetDamage() >= GetMaxDamage();
}

// Linux XP2 RVA 0x213d020
inline Experience& Instance::EditExperience() {
    return m_kExperience.edit();
}

// Linux XP2 RVA 0x241fee0
inline Religion& Instance::EditReligion() {
    return m_kReligion.edit();
}

// Linux XP2 RVA 0x2421030
inline Espionage& Instance::EditEspionage() {
    return m_kEspionage.edit();
}

// Linux XP2 RVA 0x24224d0
inline CombatModifiers& Instance::EditCombatModifiers() {
    return m_kCombatModifers.edit();
}

// Linux XP2 RVA 0x2422630
inline MovementModifiers& Instance::EditMovementModifiers() {
    return m_kMovementModifiers.edit();
}

// Linux XP2 RVA 0x24228b0
inline Archaeology& Instance::EditArchaeology() {
    return m_kArchaeology.edit();
}

// Linux XP2 RVA 0x24229e0
inline GreatPerson& Instance::EditGreatPerson() {
    return m_kGreatPerson.edit();
}

// Linux XP2 RVA 0x2423000
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x2423180
inline Trade& Instance::EditTrade() {
    return m_kTrade.edit();
}

// Linux XP2 RVA 0x2423e60
inline HealthModifiers& Instance::EditHealthModifiers() {
    return m_kHealthModifiers.edit();
}

// Linux XP2 RVA 0x242cb80
inline RockBand& Instance::EditRockBand() {
    return m_kRockBand.edit();
}

// Linux XP2 RVA 0x265ae50
inline Hero& Instance::EditHero() {
    return m_kHero.edit();
}

// Linux XP2 RVA 0x20e0900
inline const Religion& Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x213ca00
inline const AI::Planning::Instance* Instance::GetAiPlanner() const {
    return m_aiPlanner;
}

// Linux XP2 RVA 0x203b880
inline const GreatPerson& Instance::GetGreatPerson() const {
    return m_kGreatPerson.get();
}

// Linux XP2 RVA 0x213ccb0
inline bool Instance::IsGreatPerson() const {
    return m_kGreatPerson.get().IsGreatPerson();
}

// Linux XP2 RVA 0x20214e0
inline const Formation::Instance* Instance::GetFormation() const {
    return m_pkFormation;
}

// Linux XP2 RVA 0x21a3c00
inline Formation::Instance* Instance::EditFormation() {
    return m_pkFormation;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x20deef0
inline int GameCore::Unit::Instance::GetBuildCharges() const {
    return m_iBuildCharges.get();
}

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableBase.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
namespace GameCore::Unit {
inline void Instance::SetAIType(UnitAITypes aiType) {
    m_eAIType = aiType;
}
}
namespace GameCore::Unit {
inline void Instance::SetBarbarianTribeIndex(int index) {
    m_iBarbarianTribeIndex = index;
}
}
namespace GameCore::Unit {
inline IDType Instance::GetAiController() const {
    return m_aiController.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetAiController(IDType controller) {
    m_aiController = controller;
}
}
namespace GameCore::Unit {
inline const Experience& Instance::GetExperience() const {
    return m_kExperience.get();
}
}
namespace GameCore::Unit {
inline const Archaeology& Instance::GetArchaeology() const {
    return m_kArchaeology.get();
}
}
namespace GameCore::Unit {
inline const RockBand& Instance::GetRockBand() const {
    return m_kRockBand.get();
}
}
namespace GameCore::Unit {
inline const Espionage& Instance::GetEspionage() const {
    return m_kEspionage.get();
}
}
namespace GameCore::Unit {
inline const Utilities::Queue<Operations::Node, 4>& Instance::GetOperationQueue() const {
    return m_kOperations.get();
}
}
namespace GameCore::Unit {
inline int Instance::GetActionCharges() const {
    return m_iActionCharges.get();
}
}
namespace GameCore::Unit {
inline const CombatModifiers& Instance::GetCombatModifiers() const {
    return m_kCombatModifers.get();
}
}
namespace GameCore::Unit {
inline const Trade& Instance::GetTrade() const {
    return m_kTrade.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetAiPlanner(AI::Planning::Instance* planner) {
    m_aiPlanner = planner;
}
}
namespace GameCore::Unit {
inline void Instance::SetDominantOnConquer(bool bChange) {
    m_bDominantConquer.edit() = bChange;
}
}
namespace GameCore::Unit {
inline void Instance::SetExertsZOC(bool bExertZOC) {
    m_bExertZOC = bExertZOC;
}
}
namespace GameCore::Unit {
inline void Instance::SetCanAttackAfterMoving(bool bCanAttack) {
    m_bAttackAfterMoving.edit() = bCanAttack;
}
}
namespace GameCore::Unit {
inline int Instance::GetDisasterCharges() const {
    return m_iDisasterCharges.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetActionCharges(int iSetValue) {
    m_iActionCharges.edit() = iSetValue;
}
}
namespace GameCore::Unit {
inline void Instance::SetAiGoal(const PlotCoord& goal) {
    m_aiGoal = goal;
}
}
namespace GameCore::Unit {
inline PlotCoord Instance::GetAiGoal() const {
    return m_aiGoal.get();
}
}
namespace GameCore::Unit {
inline PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    return m_eBarbarianPlayerTarget.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetBarbarianTargetPlayer(PlayerTypes index) {
    m_eBarbarianPlayerTarget = index;
}
}
namespace GameCore::Unit {
inline bool Instance::IsDominantOnConquer() const {
    return m_bDominantConquer.get();
}
}
namespace GameCore::Unit {
inline const Sight::PlotArray& Instance::GetSightPlots() const {
    return m_kSightPlots.get();
}
}
namespace GameCore::Unit {
inline GameCore::FixedPoint Instance::GetMovesRemaining() const {
    return m_xMovesRemaining.get();
}
}
namespace GameCore::Unit {
inline bool Instance::HasHiddenVisibility() const {
    return m_bHasHiddenVisibility.get() && !m_bHiddenVisibilityForfeited.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreResourceMaintenance(bool bIgnore) {
    m_bIgnoreResourceMaintenance.edit() = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreTerrain(GameCore::TerrainTypes eTerrain, bool bIgnore) {
    m_abIgnoreTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreFeature(GameCore::FeatureTypes eFeature, bool bIgnore) {
    m_abIgnoreFeatureTypes.edit()[static_cast<std::size_t>(eFeature)] = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreZOC(bool bIgnore) {
    m_bIgnoreZOC = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetInvalidTerrain(GameCore::TerrainTypes eTerrain) {
    m_abInvalidTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = true;
}
}
namespace GameCore::Unit {
inline void Instance::SetOriginalOwner(GameCore::PlayerTypes owner) {
    m_eOriginalOwner = owner;
}
}
namespace GameCore::Unit {
inline void Instance::SetEligibleToHeal(bool bValue) {
    m_bEligibleToHeal = bValue;
}
}
namespace GameCore::Unit {
inline void Instance::SetHiddenVisibility(bool bIsHidden) {
    m_bHasHiddenVisibility = bIsHidden;
}
}
namespace GameCore::Unit {
inline bool Instance::HasPendingOperations() const {
    return m_kOperations.get().GetSize() != 0;
}
}
namespace GameCore::Unit {
inline void Instance::SetForfeitHiddenVisibility() {
    m_bHiddenVisibilityForfeited = true;
}
}
namespace GameCore::Unit {
inline bool Instance::GetCanMoveAfterAttacking() const {
    return m_iMoveAfterAttacking.get() > 0;
}
}
namespace GameCore::Unit {
inline void Instance::SetNeedsAttention(bool bState) {
    m_bNeedsAttention.edit() = bState;
}
}
namespace GameCore::Unit {
inline void Instance::SetLocation(const GameCore::PlotCoord& newLocation) {
    m_kLocation = newLocation;
}
}
namespace GameCore::Unit {
inline void Instance::SetNeedsMovementCompletion(bool newMoveComplete) {
    m_bNeedsMovementCompletion = newMoveComplete;
}
}
namespace GameCore::Unit {
inline void Instance::SetBuildCharges(int iSetValue) {
    m_iBuildCharges.edit() = iSetValue;
}
}
namespace GameCore::Unit {
inline void Instance::SetParkCharges(int iSetValue) {
    m_iParkCharges.edit() = iSetValue;
}
}
namespace GameCore::Unit {
inline const SightModifiers& Instance::GetSightModifiers() const {
    return m_kSightModifiers.get();
}
}
namespace GameCore::Unit {
inline int Instance::GetSightRange() const {
    return m_kSightModifiers.get().GetSightRange();
}
}

namespace GameCore::Unit {
inline void Instance::ChangeEraStrengthModifier(int iDelta) {
    m_iEraStrengthModifier += iDelta;
}
}
namespace GameCore::Unit {
inline void Instance::ChangeAirSlotModifier(int iChange) {
    m_iAirSlotModifier += iChange;
}
}
namespace GameCore::Unit {
inline FAutoArchive& Instance::GetAutoArchive() {
    return m_syncArchive;
}
}

inline bool GameCore::Unit::Instance::IsLevied() const { return m_bIsLevied.get(); }
inline GameCore::MilitaryFormationTypes GameCore::Unit::Instance::GetMilitaryFormation() const { return m_eMilitaryFormation.get(); }
inline bool GameCore::Unit::Instance::NeedsAttention() const { return m_bNeedsAttention.get(); }
inline bool GameCore::Unit::Instance::GetNeedsMovementCompletion() const { return m_bNeedsMovementCompletion.get(); }
inline bool GameCore::Unit::Instance::IsCargo() const { return false; }
inline bool GameCore::Unit::Instance::IsSuicide() const { return false; }
inline int GameCore::Unit::Instance::GetAttacksRemaining() const { return m_iAttacksRemaining.get(); }
inline bool GameCore::Unit::Instance::GetIgnoreTerrainCost() const { return m_bIgnoreTerrainCost.get(); }
inline const GameCore::Unit::MovementModifiers & GameCore::Unit::Instance::GetMovementModifiers() const { return m_kMovementModifiers.get(); }
inline const GameCore::Unit::HealthModifiers & GameCore::Unit::Instance::GetHealthModifiers() const { return m_kHealthModifiers.get(); }
inline const GameCore::Unit::HealthReligionModifiers & GameCore::Unit::Instance::GetHealthReligionModifiers() const { return m_kHealthReligionModifiers.get(); }
inline int GameCore::Unit::Instance::GetParkCharges() const { return m_iParkCharges.get(); }
inline bool GameCore::Unit::Instance::IsEligibleToHeal() const { return m_bEligibleToHeal.get(); }
inline int GameCore::Unit::Instance::GetFortifyTurns() const { return m_iFortifyTurns.get(); }
inline bool GameCore::Unit::Instance::IgnoresZOC() const { return m_bIgnoreZOC.get(); }
inline bool GameCore::Unit::Instance::GetIgnoreResourceMaintenance() { return m_bIgnoreResourceMaintenance.get(); }
inline int GameCore::Unit::Instance::GetUpgradeDiscount() const { return m_iUpgradeDiscount.get(); }

namespace GameCore::Unit {
inline bool Instance::CanAttack() const {
    return (IsCombat() || GetReligion().GetReligiousStrength() > 0) && !GetCombatModifiers().IsCannotAttack();
}
}

inline int GameCore::Unit::Instance::GetOperationTimer() const { return m_iOperationTimer.get(); }

// Linux XP2 RVA 0x1fe4df0
inline int GameCore::Unit::Instance::GetBarbarianTribeIndex() const {
    return m_iBarbarianTribeIndex.get();
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c48010
inline bool Instance::CanSeeThroughFeatures() const {
    return m_bCanSeeThroughFeatures.get();
}

// Linux XP2 RVA 0x2c48020
inline bool Instance::CanSeeThroughTerrain() const {
    return m_bCanSeeThroughTerrain.get();
}

// Linux XP2 RVA 0x265ae30
inline const Hero& Instance::GetHero() const {
    return m_kHero.get();
}

// Linux XP2 RVA 0x265af30
inline bool Instance::IsHero() const {
    return m_kHero.get().IsHero();
}

} // namespace GameCore::Unit
