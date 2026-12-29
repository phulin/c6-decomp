#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Combat {

enum InstanceKind { COMBAT = -2108236831, };

} // namespace GameCore::Rules::Combat

namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Formation { class Instance; }
namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Combat_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Combat {

class Instance : public GameCore::Rules::Combat::Shared::Instance, public GameCore::Rules::IInstance {
    struct DamageParameters;
    struct DamageParameters {
        GameCore::FixedPoint xAttackerStrength;
        GameCore::FixedPoint xDefenderStrength;
        int iDefenderMaxHitPoints;
        int iOuterDefenseDamage;
        int iOuterDefenseMaxHitPoints;
        GameCore::DefenseTypes eDefenseType;
        GameCore::FixedPoint xPowerScaling;
        int iMinimumDamage;
        int iBaseDamage;
        int iPowerDampener;
        int iMaxExtraDamage;
        bool bUseAverage;
        bool bBypassDefenses;
        // XP2 declaration 0x2be20e0
        DamageParameters();
    };
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bd88e0
    Instance();
    // XP2 declaration 0x2bd88b0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bd88d0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2be25d0
    virtual uint GetID() const;
    // XP2 declaration 0x2bd8930
    virtual void Initialize();
    // XP2 declaration 0x2bd8940
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd8950
    virtual void Uninitialize();
    // XP2 declaration 0x2bd8910
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bd8920
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bd8b80
    int CalculateUnitVsUnitDamage(GameCore::FixedPoint xDefenderStrength, GameCore::FixedPoint xDefenderStrengthModifier, GameCore::FixedPoint xAttackerStrength, GameCore::FixedPoint xAttackerStrengthModifier, bool bUseAverage);
    // XP2 declaration 0x2bd8cc0
    int CalculateDamage(const GameCore::Unit::Instance * pkAttacker, GameCore::FixedPoint xAttackerStrength, const GameCore::District::Instance * pkDefender, GameCore::FixedPoint xDefenderStrength, GameCore::DefenseTypes eDefenseType, GameCore::CombatTypes eCombatType, bool bUseAverage);
    // XP2 declaration 0x2bd9300
    int CalculateDamage(const GameCore::District::Instance * pkAttacker, GameCore::FixedPoint xAttackerStrength, const GameCore::Unit::Instance * pkDefender, GameCore::FixedPoint xDefenderStrength, GameCore::CombatTypes eCombatType, bool bUseAverage);
    // XP2 declaration 0x2bd93b0
    int CalculateExperienceEarned(bool bComputeForAttacker, const GameCore::Unit::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, GameCore::CombatVersusTypes eVersusType, bool bDefeated, GameCore::PlayerTypes eDefendingPlayer);
    // XP2 declaration 0x2bd98f0
    GameCore::FixedPoint GetDefenseStrengthModifier(const GameCore::Unit::Instance * pkDefender, const GameCore::Map::Plot::Instance * pkLocation, const GameCore::Unit::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults, GameCore::Combat::CombatMemberTypes eMemberType);
    // XP2 declaration 0x2bd99d0
    GameCore::FixedPoint GetDefenseStrengthModifier(const GameCore::Unit::Instance * pkDefender, const GameCore::Map::Plot::Instance * pkLocation, const GameCore::Unit::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameEffects::CombatProposals::Handle handle, GameCore::Combat::Results * pkResults, GameCore::Combat::CombatMemberTypes eMemberType);
    // XP2 declaration 0x2bdc870
    GameCore::FixedPoint GetDefenseStrengthModifier(const GameCore::Unit::Instance * pkDefender, const GameCore::Map::Plot::Instance * pkLocation, const GameCore::District::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults, GameCore::Combat::CombatMemberTypes eMemberType);
    // XP2 declaration 0x2bdc950
    GameCore::FixedPoint GetDefenseStrengthModifier(const GameCore::Unit::Instance * pkDefender, const GameCore::Map::Plot::Instance * pkLocation, const GameCore::District::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameEffects::CombatProposals::Handle handle, GameCore::Combat::Results * pkResults, GameCore::Combat::CombatMemberTypes eMemberType);
    // XP2 declaration 0x2bdd180
    GameCore::FixedPoint GetDefenseStrengthModifier(const GameCore::District::Instance * pkDefender, GameCore::DefenseTypes eDefenseType, const GameCore::Unit::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults, GameCore::Combat::CombatMemberTypes eMemberType);
    // XP2 declaration 0x2bdd250
    GameCore::FixedPoint GetDefenseStrengthModifier(const GameCore::District::Instance * pkDefender, GameCore::DefenseTypes eDefenseType, const GameCore::Unit::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameEffects::CombatProposals::Handle handle, GameCore::Combat::Results * pkResults, GameCore::Combat::CombatMemberTypes eMemberType);
    // XP2 declaration 0x2bda540
    GameCore::FixedPoint GetBonusesVsOpponent(const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes eOpponent, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdadd0
    GameCore::FixedPoint GetTerritoryBonus(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkDefensePlot, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdb060
    GameCore::FixedPoint GetTerrainBonus(const GameCore::Map::Plot::Instance * pkDefensePlot, const GameCore::Map::Plot::Instance * pkAttackPlot, const GameCore::Unit::Instance * pkAttacker, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdb580
    GameCore::FixedPoint GetFortificationBonus(const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdda90
    GameCore::FixedPoint GetFlankingBonus(const GameCore::Unit::Instance * pkAttacker, const GameCore::Map::Plot::Instance * pkDefensePlot, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdde00
    GameCore::FixedPoint GetReligiousFlankingBonus(const GameCore::Unit::Instance * pkAttacker, const GameCore::Map::Plot::Instance * pkDefensePlot, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdb8d0
    GameCore::FixedPoint GetSupportBonus(const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdb630
    GameCore::FixedPoint GetReligiousSupportBonus(const GameCore::Unit::Instance * pkDefender, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bda640
    GameCore::FixedPoint GetAirSupportBonus(const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, const GameCore::Map::Plot::Instance * pkTargetPlot, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bda970
    GameCore::FixedPoint GetAntiAirSupportBonus(const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, const GameCore::Map::Plot::Instance * pkTargetPlot, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdac80
    GameCore::FixedPoint GetAntiAirDefenseBonus(const GameCore::Unit::Instance * pkDefender, const GameCore::Map::Plot::Instance * pkTargetPlot, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bde1a0
    GameCore::FixedPoint GetPopulationDefenseBoost(int iPopulation);
    // XP2 declaration 0x2bde220
    GameCore::FixedPoint GetAmphibiousAttackPenalty(const GameCore::Unit::Instance * pkAttacker, const GameCore::Map::Plot::Instance * pkDefensePlot, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdbbd0
    GameCore::FixedPoint GetDiplomaticCombatBonus(const GameCore::Unit::Instance * pkCombatUnit, GameCore::CombatTypes eCombatType, bool bAttacker, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdbce0
    GameCore::FixedPoint GetEspionageCombatBonus(const GameCore::Unit::Instance * pkCombatUnit, GameCore::CombatTypes eCombatType, GameCore::PlayerTypes eOpponent, bool bAttacker, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdbed0
    GameCore::FixedPoint GetCityCombatBonus(const GameCore::Unit::Instance * pkCombatant, const GameCore::Map::Plot::Instance * pkDefensePlot, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdc010
    GameCore::FixedPoint GetAdjacentLevyBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdc310
    GameCore::FixedPoint GetNumberAlliesCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdc460
    GameCore::FixedPoint GetUnusedMovementCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdc590
    GameCore::FixedPoint GetCityFriendlyCombatBonus(const GameCore::Unit::Instance * pkCombatant, const GameCore::Map::Plot::Instance * pkDefensePlot, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bde350
    GameCore::FixedPoint GetGovernorAgainstDistrictCombatBonus(const GameCore::Unit::Instance * pkCombatant, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdc740
    GameCore::FixedPoint GetPlayerReligionSpecificReligionCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdd6b0
    int GetReligiousTerrainBonus(const GameCore::Map::Plot::Instance * pkDefensePlot);
    // XP2 declaration 0x2bde0b0
    GameCore::FixedPoint GetMiscellaneousAttackBonus(const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes eOpponent, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bde430
    GameCore::FixedPoint GetAttackStrengthModifier(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kFromLocation, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults, bool bShowDamage);
    // XP2 declaration 0x2bde530
    GameCore::FixedPoint GetAttackStrengthModifier(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kFromLocation, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, GameEffects::CombatProposals::Handle handle, GameCore::Combat::Results * pkResults, bool bShowDamage);
    // XP2 declaration 0x2bdf470
    GameCore::FixedPoint GetAttackStrengthModifier(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kFromLocation, const GameCore::District::Instance * pkDefender, GameCore::DefenseTypes eDefenseType, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults, bool bShowDamage);
    // XP2 declaration 0x2bdf560
    GameCore::FixedPoint GetAttackStrengthModifier(const GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kFromLocation, const GameCore::District::Instance * pkDefender, GameCore::DefenseTypes eDefenseType, GameCore::CombatTypes eCombatType, GameEffects::CombatProposals::Handle handle, GameCore::Combat::Results * pkResults, bool bShowDamage);
    // XP2 declaration 0x2bdefe0
    GameCore::FixedPoint GetAttackStrengthModifier(const GameCore::District::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType, GameEffects::CombatProposals::Handle handle, GameCore::Combat::Results * pkResults, bool bShowDamage);
    // XP2 declaration 0x2bda490
    GameCore::FixedPoint GetStrengthReductionForDamage(int iPercentDamaged, int iStrengthReductionModifier, int iReduction, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdd140
    GameCore::FixedPoint GetDistrictStrengthReductionForDamage(int iPercentDamaged, int iStrengthReductionModifier, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2bdfdb0
    bool IsBetterDefenderThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::Unit::Instance * pkAttacker);
    // XP2 declaration 0x2bdfdf0
    bool IsBetterDefenderThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance *);
    // XP2 declaration 0x2bdfe30
    bool IsBetterInterceptorThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::Unit::Instance * pkAttacker);
    // XP2 declaration 0x2bdff40
    bool IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::Unit::Instance * pkAttacker);
    // XP2 declaration 0x2be0030
    bool IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker);
    // XP2 declaration 0x2be0120
    bool IsBetterReligiousDefenderThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::Unit::Instance * pkAttacker);
    // XP2 declaration 0x2be01e0
    GameCore::DefenseTypes GetDefenseType(const GameCore::District::Instance * pkDefender, const GameCore::PlotCoord & kFromLocation, const GameCore::Unit::Instance * pkAttacker, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be1b80
    int GetMinimumCoastalRaidMovement(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bd8980
    int CalculateDamage(const GameCore::Rules::Combat::Instance::DamageParameters & kParams);
    // XP2 declaration 0x2bd91a0
    bool CanAttackTarget(const GameCore::Unit::Instance * pkAttacker, const GameCore::District::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be0240
    bool CanAttackTarget(GameCore::PlayerTypes eAttackngPlayer, const GameCore::District::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be0340
    bool CanAttackTarget(const GameCore::Unit::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be0630
    bool CanAttackTarget(GameCore::PlayerTypes eAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be05b0
    bool CanAttackTarget(const GameCore::District::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be0660
    bool CanAttackPlot(const GameCore::Unit::Instance * pkAttacker, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2be0290
    bool CanAttackPlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be06d0
    bool CanCapture(const GameCore::Unit::Instance * pkAttacker, const GameCore::District::Instance * pkDefender);
    // XP2 declaration 0x2be0720
    bool CanAttackDomain(const GameCore::Unit::Instance * pkAttacker, GameCore::DomainTypes eDomain, uint uiModifiers);
    // XP2 declaration 0x2be0760
    int CalculatePlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be0830
    int CalculatePlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2be0900
    int CalculateAdditionalPlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::DistrictTypes eDistrict, int iAmount);
    // XP2 declaration 0x2be09d0
    int CalculateAdditionalPlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::ImprovementTypes eImprovement, int iAmount);
    // XP2 declaration 0x2be0aa0
    bool CanPillage(const GameCore::Unit::Instance * pkAttacker);
    // XP2 declaration 0x2be0af0
    bool CanAirPillage(const GameCore::Unit::Instance * pkAttacker, int iInitialDamage, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2be0cb0
    bool CanDeployWMD(const GameCore::Unit::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2be0dd0
    bool CanDeployWMD(const GameCore::District::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2be0d80
    bool CanUseWMD(const GameCore::Unit::Instance * pkUnit, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x2be0e60
    bool CanWMDStrikePlot(const GameCore::PlayerTypes eAttacker, const GameCore::WMDTypes eWMD, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2be10c0
    int GetCaptureChance(GameCore::Unit::Instance * pUnit, GameCore::Unit::Instance * pCapturingUnit);
    // XP2 declaration 0x2be11f0
    bool CanFightWhileEmbarked(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombat);
    // XP2 declaration 0x2be1250
    bool AreRivalUnits(const GameCore::Unit::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender);
    // XP2 declaration 0x2be1310
    bool HasRivalUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kCompareList);
    // XP2 declaration 0x2be1410
    bool HasRivalUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Unit::ConstInstanceArray & kCompareList);
    // XP2 declaration 0x2be14e0
    bool HasRivalUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Unit::ConstInstanceArray & kCompareList, bool * pbIsCombat);
    // XP2 declaration 0x2be15f0
    bool HasRivalUnit(const GameCore::Map::ComponentIDFixedVector & kList1, const GameCore::Map::ComponentIDFixedVector & kList2);
    // XP2 declaration 0x2be16c0
    bool HasEnemyUnit(GameCore::PlayerTypes ePlayer, const GameCore::Unit::ConstInstanceArray & kCompareList);
    // XP2 declaration 0x2be1780
    bool HasEnemyUnit(GameCore::PlayerTypes ePlayer, const GameCore::Unit::ConstInstanceArray & kCompareList, bool * pbIsCombat);
    // XP2 declaration 0x2be1880
    bool IsPromotionOfValidClass(GameCore::UnitTypes eUnit, const GameCore::UnitPromotionTypes ePromotion);
    // XP2 declaration 0x2bd9100
    bool CanBypassOuterDefenses(const GameCore::District::Instance * pkDistrict, const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2bd9260
    bool CanMeleeAttackOuterDefenses(const GameCore::District::Instance * pkDistrict, const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2be1ab0
    void CheckForSiegeNear(GameCore::PlotCoord kLocation, GameCore::PlayerTypes eBesiegingPlayer);
protected:
    // XP2 declaration 0x2be0e50
    bool CanWMDStrikePlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer);
};

inline uint Instance::GetID() const { return 0x8256dbe1; }

// Linux XP2 RVA 0x2be20e0
inline Instance::DamageParameters::DamageParameters()
    : xAttackerStrength(0), xDefenderStrength(0), iDefenderMaxHitPoints(0),
      iOuterDefenseDamage(0), iOuterDefenseMaxHitPoints(0), eDefenseType(DefenseTypes::NO_DEFENSE),
      xPowerScaling(1), iMinimumDamage(0), iBaseDamage(0), iPowerDampener(0),
      iMaxExtraDamage(0), bUseAverage(false), bBypassDefenses(false) {}

} // namespace GameCore::Rules::Combat

namespace GameCore::District { class Instance; }
namespace GameCore::Rules::Combat { class Instance; }
namespace GameCore::Rules { class IInstance; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Rules::Combat {

// XP2 declaration 0x2bd8820
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd88a0
GameCore::Rules::Combat::Instance & Get();
// XP2 declaration 0x2be18e0
bool TestAdjacentEnemyUnits(const GameCore::District::Instance * pkDistrict, GameCore::PlayerTypes eEnemy, std::function<bool (const GameCore::Unit::Instance *)> kFunc);

} // namespace GameCore::Rules::Combat
