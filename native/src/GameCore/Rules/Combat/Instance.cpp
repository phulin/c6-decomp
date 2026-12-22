#include "GameCore/Unit/CombatModifiers.hpp"
#include "FixedPointT.inl"
#include <climits>
#include <cmath>
#include "Platform/Memory.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Unit/ConstInstanceArray.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoord.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bd88b0
bool Instance::IsKindOf(uint type) const {
    if (type == 0x8256dbe1) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bd88d0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x8256dbe1;
}

// Linux XP2 RVA 0x2bd8920
void Instance::Write(::Serialization::OStream &) {}

} // namespace GameCore::Rules::Combat

// Linux XP2 RVA 0x2bd8940
void GameCore::Rules::Combat::Instance::InitializePostLoad() {}

namespace GameCore::Rules::Combat {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd8820
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Combat.cpp",
            68, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd88a0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd88e0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd8910
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd8930
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd8950
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2be25d0
uint Instance::GetID() const { return 0x8256dbe1; }

} // namespace GameCore::Rules::Combat

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2be20e0
Instance::DamageParameters::DamageParameters()
    : xAttackerStrength(0), xDefenderStrength(0), iDefenderMaxHitPoints(0),
      iOuterDefenseDamage(0), iOuterDefenseMaxHitPoints(0), eDefenseType(DefenseTypes::NO_DEFENSE),
      xPowerScaling(1), iMinimumDamage(0), iBaseDamage(0), iPowerDampener(0),
      iMaxExtraDamage(0), bUseAverage(false), bBypassDefenses(false) {}

// Linux XP2 RVA 0x2bd8980
int Instance::CalculateDamage(const DamageParameters& kParams) {
    int iRtnValue;
    int iBaseDamage = kParams.iBaseDamage;
    if (kParams.bUseAverage) {
        iRtnValue = Context::Globals::GetParameters()->COMBAT_MAX_EXTRA_DAMAGE() / 2;
    } else {
        iRtnValue = Context::Globals::GetGame()->GetRandNum(
            Context::Globals::GetParameters()->COMBAT_MAX_EXTRA_DAMAGE(), "Unit Combat Damage");
    }

    if (kParams.xDefenderStrength == FixedPoint(0)) return kParams.iDefenderMaxHitPoints;
    if (kParams.xAttackerStrength == FixedPoint(0)) return kParams.iMinimumDamage;

    iRtnValue += iBaseDamage;
    FixedPoint xStrengthDifference = kParams.xAttackerStrength - kParams.xDefenderStrength;
    const float fComputedDamage = ::floorf(
        static_cast<float>(iRtnValue) *
        ::expf((kParams.xPowerScaling * xStrengthDifference).AsFloat()) + 0.5f);
    iRtnValue = static_cast<int>(fComputedDamage);

    if (kParams.eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON && !kParams.bBypassDefenses) {
        FixedPoint xMitigatedDamage(0);
        FixedPoint xOuterDefenseHitPoints =
            FixedPoint(kParams.iOuterDefenseMaxHitPoints) - FixedPoint(kParams.iOuterDefenseDamage);
        if (xOuterDefenseHitPoints > FixedPoint(0) && kParams.iOuterDefenseMaxHitPoints > 0) {
            FixedPoint xComputedDamage(iRtnValue);
            FixedPoint xMitigationRatio =
                xOuterDefenseHitPoints / FixedPoint(kParams.iOuterDefenseMaxHitPoints);
            xMitigatedDamage = xComputedDamage * xMitigationRatio;
            iRtnValue -= xMitigatedDamage.AsInt();
        }
    }
    if (iRtnValue < kParams.iMinimumDamage) return kParams.iMinimumDamage;
    if (iRtnValue > kParams.iDefenderMaxHitPoints) iRtnValue = kParams.iDefenderMaxHitPoints;
    return iRtnValue;
}

// Linux XP2 RVA 0x2bd8b80
int Instance::CalculateUnitVsUnitDamage(FixedPoint xDefenderStrength,
                                        FixedPoint xDefenderStrengthModifier,
                                        FixedPoint xAttackerStrength,
                                        FixedPoint xAttackerStrengthModifier,
                                        bool bUseAverage) {
    if (xDefenderStrength > FixedPoint(0)) {
        DamageParameters kParams;
        kParams.xDefenderStrength = xDefenderStrength + xDefenderStrengthModifier;
        kParams.xAttackerStrength = xAttackerStrength + xAttackerStrengthModifier;
        kParams.bUseAverage = bUseAverage;
        kParams.iDefenderMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        kParams.iMinimumDamage = Context::Globals::GetParameters()->COMBAT_MINIMUM_DAMAGE();
        kParams.xPowerScaling = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
        kParams.iBaseDamage = Context::Globals::GetParameters()->COMBAT_BASE_DAMAGE();
        kParams.iPowerDampener = Context::Globals::GetParameters()->COMBAT_POWER_DAMPENER();
        return CalculateDamage(kParams);
    }
    const float fMaximumHitPoints = static_cast<float>(
        Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS());
    return static_cast<int>(Context::Globals::GetParameters()->COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT() *
                            0.01f * fMaximumHitPoints);
}

// Linux XP2 RVA 0x2bd8cc0
int Instance::CalculateDamage(const Unit::Instance* pkAttacker,
                              FixedPoint xAttackerStrength,
                              const District::Instance* pkDefender,
                              FixedPoint xDefenderStrength,
                              DefenseTypes eDefenseType,
                              CombatTypes eCombatType,
                              bool bUseAverage) {
    DamageParameters kParams;
    kParams.xAttackerStrength = xAttackerStrength;
    kParams.xDefenderStrength = xDefenderStrength;
    kParams.iOuterDefenseDamage = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);
    kParams.iOuterDefenseMaxHitPoints = pkDefender->GetMaxDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);
    kParams.eDefenseType = eDefenseType;
    kParams.bUseAverage = bUseAverage;

    int iUrbanDefenses = 0;
    const PlayerTypes eDistrictOwner = pkDefender->GetOwner();
    if (eDistrictOwner != PlayerTypes::NO_PLAYER) {
        const Player::Instance& kPlayer = Context::Globals::GetPlayer(eDistrictOwner);
        if (kPlayer.IsFreeCities()) {
            if (pkDefender->IsDefensible()) {
                const City::Instance* pkCity = pkDefender->GetCity();
                const FreeCities::Instance* pkFreeCity =
                    FreeCities::Manager::Get().GetFreeCityAt(pkCity->GetLocation());
                if (pkFreeCity) iUrbanDefenses = pkFreeCity->GetUrbanDefenses();
            }
        } else {
            iUrbanDefenses = kPlayer.GetCities().GetCityUrbanDefenses();
        }
    }

    bool bPreventBypassOuterDefenses = false;
    bool bMeleeAttackOuterDefenses = false;
    if (pkDefender->IsDefensible()) {
        const City::Instance* pkCity = pkDefender->GetCity();
        if (pkCity) {
            bPreventBypassOuterDefenses = pkCity->GetPreventBypassOuterDefenses();
            bMeleeAttackOuterDefenses = pkCity->GetPreventMeleeAttackOuterDefenses();
        }
    }
    kParams.bBypassDefenses = iUrbanDefenses == 0 &&
        CanBypassOuterDefenses(pkDefender, pkAttacker) && !bPreventBypassOuterDefenses;
    kParams.iDefenderMaxHitPoints = pkDefender->GetMaxDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    kParams.iMinimumDamage = Context::Globals::GetParameters()->COMBAT_MINIMUM_DAMAGE();
    kParams.xPowerScaling = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
    kParams.iBaseDamage = Context::Globals::GetParameters()->COMBAT_BASE_DAMAGE();
    kParams.iPowerDampener = Context::Globals::GetParameters()->COMBAT_POWER_DAMPENER();

    int iDamage = 0;
    if (CanAttackTarget(pkAttacker, pkDefender, eCombatType)) {
        iDamage = CalculateDamage(kParams);
    }
    if (eDefenseType != DefenseTypes::DISTRICT_DEFENSE_OUTER || iDamage <= 0) {
        return iDamage;
    }

    int iPercentToDefenses = 0;
    if (eCombatType == CombatTypes::COMBAT_BOMBARD) {
        iPercentToDefenses =
            Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD();
    } else if (eCombatType == CombatTypes::COMBAT_RANGED) {
        iPercentToDefenses =
            Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED();
        if (pkAttacker->GetCombatModifiers().GetIgnoreRangedVsDistrictPenalty()) {
            iPercentToDefenses =
                Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD();
        }
    } else if (eCombatType == CombatTypes::COMBAT_MELEE) {
        bool bCanAttackOuterDefenses = iUrbanDefenses > 0 || bMeleeAttackOuterDefenses;
        if (!bCanAttackOuterDefenses) {
            bCanAttackOuterDefenses = CanMeleeAttackOuterDefenses(pkDefender, pkAttacker);
        }
        bool bWholeGamePromotionClass = false;
        bool bWholeGameSameReligion = false;
        const PlayerTypes eAttackerOwner = pkAttacker->GetOwner();
        if (eAttackerOwner != PlayerTypes::NO_PLAYER) {
            const Player::Instance& kAttackingPlayer =
                Context::Globals::GetPlayer(eAttackerOwner);
            const auto& unitDefs = Definitions::GetUnitDefinitions();
            const auto* classRef = unitDefs.Find(static_cast<uint32>(pkAttacker->GetType()))
                ->GetPromotionClassReference();
            if (classRef) {
                const UnitPromotionClassTypes ePromotionClass =
                    static_cast<UnitPromotionClassTypes>(classRef->GetCollectionIndex());
                bWholeGamePromotionClass =
                    kAttackingPlayer.GetUnits().GetEnableWallAttackWholeGamePromotionClass(
                        ePromotionClass);
                const Player::Religion& religion = kAttackingPlayer.GetReligion();
                const UnitPromotionClassTypes eUnitPromotionClass =
                    static_cast<UnitPromotionClassTypes>(
                        pkAttacker->GetDefinition()->GetPromotionClassHash());
                if (religion.GetEnableWallAttackWholeGameSameReligion() ||
                    religion.GetEnableWallAttackWholeGameSameReligionPromotionClass(
                        eUnitPromotionClass)) {
                    const City::Instance* pkCity = pkDefender->GetCity();
                    bWholeGameSameReligion = pkCity &&
                        religion.GetReligionTypeCreated() ==
                            pkCity->GetReligion().GetMajorityReligion();
                }
            }
        }
        if (bCanAttackOuterDefenses || bWholeGamePromotionClass || bWholeGameSameReligion) {
            iPercentToDefenses =
                Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD();
        } else {
            iPercentToDefenses =
                Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE();
        }
    }
    return iDamage * iPercentToDefenses / 100;
}

// Linux XP2 RVA 0x2bd93b0
int Instance::CalculateExperienceEarned(bool bComputeForAttacker,
                                        const Unit::Instance* pkAttacker,
                                        const Unit::Instance* pkDefender,
                                        CombatTypes eCombatType,
                                        CombatVersusTypes eVersusType,
                                        bool bDefeated,
                                        PlayerTypes eDefendingPlayer) {
    if (bComputeForAttacker) {
        if (!pkAttacker) return 0;
        if (!pkAttacker->GetExperience().CanEarnExperience(pkDefender)) return 0;
    } else {
        if (!pkDefender) return 0;
        if (!pkDefender->GetExperience().CanEarnExperience(pkAttacker)) return 0;
        if (!pkDefender->IsCombat()) return 0;
    }

    if (pkAttacker && pkDefender &&
        pkDefender->GetOwner() != PlayerTypes::NO_PLAYER) {
        const Player::Instance& kAttackingPlayer =
            Context::Globals::GetPlayer(pkAttacker->GetOwner());
        const Player::Instance& kDefendingPlayer =
            Context::Globals::GetPlayer(pkDefender->GetOwner());
        const int iMaxBarbLevel =
            Context::Globals::GetParameters()->EXPERIENCE_MAX_BARB_LEVEL();
        if (bComputeForAttacker) {
            if (kDefendingPlayer.IsBarbarian() || kDefendingPlayer.IsFreeCities()) {
                if (pkAttacker->GetExperience().GetLevel() >= iMaxBarbLevel) return 0;
            }
        } else if (kAttackingPlayer.IsBarbarian() || kAttackingPlayer.IsFreeCities()) {
            if (pkDefender->GetExperience().GetLevel() >= iMaxBarbLevel) return 0;
        }
    }

    const FixedPoint xAttackerModifier = pkAttacker
        ? pkAttacker->GetExperience().GetExperienceModifier(true)
        : FixedPoint(1);
    if (eVersusType == CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT) {
        return Context::Globals::GetParameters()->EXPERIENCE_DISTRICT_VS_UNIT();
    }
    if (eVersusType == CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT) {
        if (!bComputeForAttacker) return 0;
        int iBaseExperience = bDefeated
            ? Context::Globals::GetParameters()->EXPERIENCE_CITY_CAPTURED()
            : Context::Globals::GetParameters()->EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED();
        bool bAttackingFreeCity = false;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER) {
            bAttackingFreeCity = Context::Globals::GetPlayer(eDefendingPlayer).IsFreeCities();
        }
        if (bAttackingFreeCity &&
            pkAttacker->GetExperience().GetLevel() >=
                Context::Globals::GetParameters()->EXPERIENCE_MAX_BARB_LEVEL()) {
            iBaseExperience =
                Context::Globals::GetParameters()->EXPERIENCE_BARB_SOFT_CAP();
        }
        return (FixedPoint(iBaseExperience) * xAttackerModifier).Ceil();
    }

    if (!pkAttacker || !pkDefender) return 0;
    FixedPoint xRanged(Context::Globals::GetParameters()->EXPERIENCE_NOT_COMBAT_RANGED());
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(false));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xDefenderModifier(
        pkDefender->GetExperience().GetExperienceModifier(false));
    FixedPoint xDefeated(1);
    if (bDefeated) {
        xDefeated = Context::Globals::GetParameters()->EXPERIENCE_KILL_BONUS();
    }
    if (eCombatType == CombatTypes::COMBAT_RANGED) {
        xRanged = Context::Globals::GetParameters()->EXPERIENCE_COMBAT_RANGED();
        xAttackerStrength = pkAttacker->GetRangedCombat();
    } else if (eCombatType == CombatTypes::COMBAT_BOMBARD) {
        xRanged = Context::Globals::GetParameters()->EXPERIENCE_COMBAT_RANGED();
        xAttackerStrength = pkAttacker->GetBombardCombat();
    }
    if (xAttackerStrength <= FixedPoint(0) || xDefenderStrength <= FixedPoint(0)) return 0;

    int iExperience = 0;
    if (bComputeForAttacker) {
        const FixedPoint xAttackerBonus(
            Context::Globals::GetParameters()->EXPERIENCE_COMBAT_ATTACKER_BONUS());
        const FixedPoint xStrengthRatio =
            (xDefeated * xDefenderStrength) / xAttackerStrength;
        iExperience = (FixedPoint((xAttackerBonus + xRanged + xStrengthRatio).Ceil()) *
                       xDefenderModifier).Ceil();
    } else {
        const FixedPoint xStrengthRatio =
            (xDefeated * xAttackerStrength) / xDefenderStrength;
        iExperience = (FixedPoint((xRanged + xStrengthRatio).Ceil()) *
                       xDefenderModifier).Ceil();
    }
    const int iMaximumExperience =
        Context::Globals::GetParameters()->EXPERIENCE_MAXIMUM_ONE_COMBAT();
    if (iExperience > iMaximumExperience) iExperience = iMaximumExperience;
    return iExperience;
}

// Linux XP2 RVA 0x2bd9300
int Instance::CalculateDamage(const District::Instance* pkAttacker,
                              FixedPoint xAttackerStrength,
                              const Unit::Instance* pkDefender,
                              FixedPoint xDefenderStrength,
                              CombatTypes,
                              bool bUseAverage) {
    DamageParameters kParams;
    kParams.xDefenderStrength = xDefenderStrength;
    kParams.xAttackerStrength = xAttackerStrength;
    kParams.bUseAverage = bUseAverage;
    kParams.iDefenderMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    kParams.iMinimumDamage = Context::Globals::GetParameters()->COMBAT_MINIMUM_DAMAGE();
    kParams.xPowerScaling = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
    kParams.iBaseDamage = Context::Globals::GetParameters()->COMBAT_BASE_DAMAGE();
    kParams.iPowerDampener = Context::Globals::GetParameters()->COMBAT_POWER_DAMPENER();
    return CalculateDamage(kParams);
}

// Linux XP2 RVA 0x2be1b80
int Instance::GetMinimumCoastalRaidMovement(const Unit::Instance* unit) {
    const int raid = Context::Globals::GetParameters()->COASTAL_RAID_ADVANCED_MOVEMENT_COST();
    const int pillage = Context::Globals::GetParameters()->PILLAGE_ADVANCED_MOVEMENT_COST();
    const int normal = Context::Globals::GetParameters()->PILLAGE_MOVEMENT_COST();
    int cost = unit->GetCombatModifiers().GetAdvancedCoastalRaid() ? raid : INT_MAX;
    if (raid == INT_MAX) cost = raid;
    const bool advancedPillaging = unit->GetCombatModifiers().GetAdvancedPillaging();
    int pillageCost = std::min(cost, pillage);
    if (!advancedPillaging) pillageCost = cost;
    cost = std::min(pillageCost, normal);
    return cost == INT_MAX ? unit->GetMaxMoves() : cost;
}

// Linux XP2 RVA 0x2be0760
int Instance::CalculatePlunder(const Unit::Instance* pkAttacker, DistrictTypes eDistrict) {
    const auto* pkDistrictDefinition = Definitions::GetDistrictDefinitions().Find(
        static_cast<uint32>(eDistrict));
    if (!pkDistrictDefinition) return 0;
    int iPlunder = pkDistrictDefinition->GetPlunderAmount();
    const Player::Instance* pkPlayer = nullptr;
    int iProgress = 0;
    if (pkAttacker && pkAttacker->GetOwner() != PlayerTypes::NO_PLAYER) {
        pkPlayer = &Context::Globals::GetPlayer(pkAttacker->GetOwner());
        iProgress = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
        const int iCivicProgress = pkPlayer->GetCulture().GetPercentCompleteAllCivics();
        iProgress = std::max(iProgress, iCivicProgress);
        iPlunder = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iPlunder,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, pkPlayer);
    }
    return Rules::Economic::Get().AdjustForGameSpeed(iPlunder);
}

// Linux XP2 RVA 0x2be0830
int Instance::CalculatePlunder(const Unit::Instance* pkAttacker, ImprovementTypes eImprovement) {
    const auto* pkImprovementDefinition = Definitions::GetImprovementDefinitions().Find(
        static_cast<uint32>(eImprovement));
    if (!pkImprovementDefinition) return 0;
    int iPlunder = pkImprovementDefinition->GetPlunderAmount();
    const Player::Instance* pkPlayer = nullptr;
    int iProgress = 0;
    if (pkAttacker && pkAttacker->GetOwner() != PlayerTypes::NO_PLAYER) {
        pkPlayer = &Context::Globals::GetPlayer(pkAttacker->GetOwner());
        iProgress = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
        const int iCivicProgress = pkPlayer->GetCulture().GetPercentCompleteAllCivics();
        iProgress = std::max(iProgress, iCivicProgress);
        iPlunder = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iPlunder,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, pkPlayer);
    }
    return Rules::Economic::Get().AdjustForGameSpeed(iPlunder);
}

// Linux XP2 RVA 0x2be0900
int Instance::CalculateAdditionalPlunder(const Unit::Instance* pkAttacker,
                                         DistrictTypes eDistrict,
                                         int iAmount) {
    if (!Definitions::GetDistrictDefinitions().Find(static_cast<uint32>(eDistrict))) return 0;
    const Player::Instance* pkPlayer = nullptr;
    int iProgress = 0;
    if (pkAttacker && pkAttacker->GetOwner() != PlayerTypes::NO_PLAYER) {
        pkPlayer = &Context::Globals::GetPlayer(pkAttacker->GetOwner());
        iProgress = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
        iProgress = std::max(iProgress, pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        iAmount = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iAmount,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, pkPlayer);
    }
    return Rules::Economic::Get().AdjustForGameSpeed(iAmount);
}

// Linux XP2 RVA 0x2be09d0
int Instance::CalculateAdditionalPlunder(const Unit::Instance* pkAttacker,
                                         ImprovementTypes eImprovement,
                                         int iAmount) {
    if (!Definitions::GetImprovementDefinitions().Find(static_cast<uint32>(eImprovement))) return 0;
    const Player::Instance* pkPlayer = nullptr;
    int iProgress = 0;
    if (pkAttacker && pkAttacker->GetOwner() != PlayerTypes::NO_PLAYER) {
        pkPlayer = &Context::Globals::GetPlayer(pkAttacker->GetOwner());
        iProgress = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
        iProgress = std::max(iProgress, pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        iAmount = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iAmount,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, pkPlayer);
    }
    return Rules::Economic::Get().AdjustForGameSpeed(iAmount);
}


// Linux XP2 RVA 0x2bdfdb0
bool Instance::IsBetterDefenderThan(const Unit::Instance* pNewUnit,
                                    const Unit::Instance* pExistingUnit,
                                    const Unit::Instance*) {
    if (!pExistingUnit) return true;
    if (!pNewUnit) return false;
    const int iNewDefense = pNewUnit->GetCombat(false);
    const int iExistingDefense = pExistingUnit->GetCombat(false);
    return iNewDefense > iExistingDefense;
}

// Linux XP2 RVA 0x2bdfdf0
bool Instance::IsBetterDefenderThan(const Unit::Instance* pNewUnit,
                                    const Unit::Instance* pExistingUnit,
                                    const District::Instance*) {
    if (!pExistingUnit) return true;
    if (!pNewUnit) return false;
    const int iNewDefense = pNewUnit->GetCombat(false);
    const int iExistingDefense = pExistingUnit->GetCombat(false);
    return iNewDefense > iExistingDefense;
}

// Linux XP2 RVA 0x2bdfe30
bool Instance::IsBetterInterceptorThan(const Unit::Instance* pNewUnit,
                                       const Unit::Instance* pExistingUnit,
                                       const Unit::Instance* pkAttacker) {
    if (!pExistingUnit) return true;
    if (!pNewUnit) return false;
    FixedPoint xNewStrength;
    FixedPoint xExistingStrength;
    if (pkAttacker) {
        xNewStrength = pNewUnit->GetCombat(false);
        xNewStrength += GetDefenseStrengthModifier(
            pNewUnit, nullptr, pkAttacker, CombatTypes::COMBAT_AIR, nullptr,
            ::GameCore::Combat::MEMBER_DEFENDER);
        xExistingStrength = pExistingUnit->GetCombat(false);
        xExistingStrength += GetDefenseStrengthModifier(
            pExistingUnit, nullptr, pkAttacker, CombatTypes::COMBAT_AIR, nullptr,
            ::GameCore::Combat::MEMBER_DEFENDER);
    }
    return xNewStrength > xExistingStrength;
}

// Linux XP2 RVA 0x2bdff40
bool Instance::IsBetterAntiAirThan(const Unit::Instance* pNewUnit,
                                   const Unit::Instance* pExistingUnit,
                                   const Unit::Instance* pkAttacker) {
    if (!pExistingUnit) return true;
    if (!pNewUnit) return false;
    FixedPoint xNewStrength(pNewUnit->GetAntiAirCombat());
    FixedPoint xExistingStrength(pExistingUnit->GetAntiAirCombat());
    if (pkAttacker) {
        xNewStrength += GetDefenseStrengthModifier(
            pNewUnit, nullptr, pkAttacker, CombatTypes::COMBAT_AIR, nullptr,
            ::GameCore::Combat::MEMBER_DEFENDER);
        xExistingStrength += GetDefenseStrengthModifier(
            pExistingUnit, nullptr, pkAttacker, CombatTypes::COMBAT_AIR, nullptr,
            ::GameCore::Combat::MEMBER_DEFENDER);
    }
    return xNewStrength > xExistingStrength;
}

// Linux XP2 RVA 0x2be0030
bool Instance::IsBetterAntiAirThan(const Unit::Instance* pNewUnit,
                                   const Unit::Instance* pExistingUnit,
                                   const District::Instance* pkAttacker) {
    if (!pExistingUnit) return true;
    if (!pNewUnit) return false;
    FixedPoint xNewStrength(pNewUnit->GetAntiAirCombat());
    FixedPoint xExistingStrength(pExistingUnit->GetAntiAirCombat());
    if (pkAttacker) {
        xNewStrength += GetDefenseStrengthModifier(
            pNewUnit, nullptr, pkAttacker, CombatTypes::COMBAT_AIR, nullptr,
            ::GameCore::Combat::MEMBER_DEFENDER);
        xExistingStrength += GetDefenseStrengthModifier(
            pExistingUnit, nullptr, pkAttacker, CombatTypes::COMBAT_AIR, nullptr,
            ::GameCore::Combat::MEMBER_DEFENDER);
    }
    return xNewStrength > xExistingStrength;
}

// Linux XP2 RVA 0x2be0120
bool Instance::IsBetterReligiousDefenderThan(const Unit::Instance* pNewUnit,
                                             const Unit::Instance* pExistingUnit,
                                             const Unit::Instance* pkAttacker) {
    if (pNewUnit && pkAttacker &&
        pkAttacker->GetReligion().GetReligionType() ==
            pNewUnit->GetReligion().GetReligionType()) {
        return false;
    }
    if (!pExistingUnit) return true;
    if (!pNewUnit) return false;
    FixedPoint xNewUnitStrength;
    FixedPoint xExistingUnitStrength;
    if (pkAttacker) {
        xNewUnitStrength = pNewUnit->GetReligion().GetReligiousStrength();
        xExistingUnitStrength = pExistingUnit->GetReligion().GetReligiousStrength();
    }
    return xNewUnitStrength > xExistingUnitStrength;
}


// Linux XP2 RVA 0x2be01e0
DefenseTypes Instance::GetDefenseType(const District::Instance* pkDefender,
                                      const PlotCoord& kFromLocation,
                                      const Unit::Instance* pkAttacker,
                                      CombatTypes) {
    const int iOuterDamage = pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
    if (iOuterDamage != pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) &&
        CanBypassOuterDefenses(pkDefender, pkAttacker)) {
        return DefenseTypes::DISTRICT_DEFENSE_GARRISON;
    }
    return DefenseTypes::DISTRICT_DEFENSE_OUTER;
}

// Linux XP2 RVA 0x2be0240
bool Instance::CanAttackTarget(PlayerTypes eAttackingPlayer,
                               const District::Instance* pkDefender,
                               CombatTypes eCombatType) {
    if (eAttackingPlayer == PlayerTypes::NO_PLAYER || !pkDefender ||
        eCombatType == CombatTypes::COMBAT_RELIGIOUS || !pkDefender->IsDefensible()) {
        return false;
    }
    return CanAttackPlayer(eAttackingPlayer, pkDefender->GetOwner(), eCombatType);
}

// Linux XP2 RVA 0x2be0340
bool Instance::CanAttackTarget(const Unit::Instance* pkAttacker,
                               const Unit::Instance* pkDefender,
                               CombatTypes eCombatType) {
    if (!pkAttacker->GetCanAttackAfterMoving() && pkAttacker->HasMoved()) return false;
    if (eCombatType == CombatTypes::COMBAT_RELIGIOUS &&
        pkAttacker->GetReligion().GetReligiousStrength() > 0) {
        return pkDefender->GetReligion().GetReligiousStrength() > 0;
    }
    if (!pkAttacker->IsCombat()) return false;
    if (!pkAttacker->GetDefinition()->IsCanTargetAir() &&
        pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) {
        return false;
    }
    if (eCombatType == CombatTypes::COMBAT_MELEE) {
        if (pkAttacker->GetRangedCombat() >= pkAttacker->GetCombat(false)) return false;
        if (pkAttacker->GetBombardCombat() >= pkAttacker->GetCombat(false)) return false;
        if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_LAND && pkDefender->IsEmbarked()) return false;
        if (pkAttacker->GetDomain() != pkDefender->GetDomain() && !pkDefender->IsEmbarked()) return false;
        bool bCanAttack = pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_LAND_COMBAT;
        if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
            bCanAttack = false;
        }
        if ((pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT ||
             pkDefender->IsEmbarked()) && pkAttacker->GetCombatModifiers().CanBypassCombatUnits()) {
            bCanAttack = true;
        }
        if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT &&
            pkDefender->GetCombat(true) != 0 && pkDefender->GetFormationUnitCount() == 1) {
            bCanAttack = true;
        }
        if (!bCanAttack) return false;
    } else if (eCombatType == CombatTypes::COMBAT_RANGED ||
               eCombatType == CombatTypes::COMBAT_BOMBARD) {
        if (pkAttacker->GetRangedCombat() <= 0 && pkAttacker->GetBombardCombat() <= 0) return false;
        if (pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_LAND_COMBAT &&
            pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_NAVAL) {
            bool bCanAttack = false;
            if (pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_SUPPORT &&
                !pkDefender->IsEmbarked()) {
                bCanAttack = pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN;
            }
            if ((pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT ||
                 pkDefender->IsEmbarked()) && pkAttacker->GetCombatModifiers().CanBypassCombatUnits()) {
                bCanAttack = true;
            }
            if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT &&
                pkDefender->GetCombat(true) != 0 && pkDefender->GetFormationUnitCount() == 1) {
                bCanAttack = true;
            }
            if (!bCanAttack) return false;
        }
    } else if (eCombatType == CombatTypes::COMBAT_AIR) {
        if (pkDefender->GetDomain() != DomainTypes::DOMAIN_AIR &&
            pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
            return false;
        }
        if (pkAttacker->GetBombardCombat() <= 0 && pkAttacker->GetRangedCombat() <= 0) return false;
    } else {
        return false;
    }
    return CanAttackPlayer(pkAttacker->GetOwner(), pkDefender->GetOwner(), eCombatType);
}

// Linux XP2 RVA 0x2be11f0
bool Instance::CanFightWhileEmbarked(const Unit::Instance* pkUnit, CombatTypes eCombat) {
    if ((eCombat == CombatTypes::COMBAT_BOMBARD || eCombat == CombatTypes::COMBAT_RANGED) &&
        pkUnit->GetDomain() == DomainTypes::DOMAIN_LAND && pkUnit->IsEmbarked() && pkUnit->IsEmbarked()) {
        if (!pkUnit->GetCombatModifiers().CanFightWhileEmbarked()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2be1250
bool Instance::AreRivalUnits(const Unit::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    bool bAreRivalUnits = false;
    const PlayerTypes eAttackerOwner = pkAttacker->GetOwner();
    if (eAttackerOwner != pkDefender->GetOwner() &&
        pkAttacker->GetReligion().GetReligiousStrength() > 0 &&
        pkDefender->GetReligion().GetReligiousStrength() > 0 &&
        pkAttacker->GetReligion().GetReligionType() != pkDefender->GetReligion().GetReligionType() &&
        pkAttacker->GetOwner() != pkDefender->GetOwner()) {
        bAreRivalUnits = true;
        if (Rules::Players::Get().AreOnSameTeam(pkAttacker->GetOwner(), pkDefender->GetOwner())) {
            bAreRivalUnits = false;
        }
    }
    return bAreRivalUnits;
}

// Linux XP2 RVA 0x2be1880
bool Instance::IsPromotionOfValidClass(UnitTypes eUnit, UnitPromotionTypes ePromotion) {
    const auto* pkUnitDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint32_t>(eUnit));
    const auto* pkPromotionDefinition = Definitions::GetUnitPromotionDefinitions().At(static_cast<uint32_t>(ePromotion));
    if (pkUnitDefinition && pkPromotionDefinition) {
        const uint32 unitPromotionClass = pkUnitDefinition->GetPromotionClassHash();
        const uint32 promotionClass = pkPromotionDefinition->GetPromotionClassHash();
        if (unitPromotionClass == promotionClass) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be1310
bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
                            const Map::ComponentIDFixedVector& kCompareList) {
    Unit::ConstInstanceArray kFormationUnits;
    if (!pkFormation->GetUnits(&kFormationUnits)) return false;
    for (auto formationIt = kFormationUnits.begin(); formationIt != kFormationUnits.end(); ++formationIt) {
        const Unit::Instance* pkFormationUnit = *formationIt;
        for (auto compareIt = kCompareList.begin(); compareIt != kCompareList.end(); ++compareIt) {
            Player::ComponentID kUnitID(*compareIt);
            const Unit::Instance* pkCompareUnit = Unit::CManager::GetUnit(kUnitID);
            if (pkCompareUnit && AreRivalUnits(pkFormationUnit, pkCompareUnit)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be1410
bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
                            const Unit::ConstInstanceArray& kCompareList) {
    Unit::ConstInstanceArray kFormationUnits;
    if (!pkFormation->GetUnits(&kFormationUnits)) return false;
    for (auto formationIt = kFormationUnits.begin(); formationIt != kFormationUnits.end(); ++formationIt) {
        const Unit::Instance* pkFormationUnit = *formationIt;
        for (auto compareIt = kCompareList.begin(); compareIt != kCompareList.end(); ++compareIt) {
            if (AreRivalUnits(pkFormationUnit, *compareIt)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be14e0
bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
                            const Unit::ConstInstanceArray& kCompareList,
                            bool* pbIsCombat) {
    if (pbIsCombat) *pbIsCombat = false;
    Unit::ConstInstanceArray kFormationUnits;
    bool bHasRivalUnit = false;
    if (pkFormation->GetUnits(&kFormationUnits)) {
        for (auto formationIt = kFormationUnits.begin(); formationIt != kFormationUnits.end(); ++formationIt) {
            const Unit::Instance* pkFormationUnit = *formationIt;
            for (auto compareIt = kCompareList.begin(); compareIt != kCompareList.end(); ++compareIt) {
                const bool bAreRivalUnits = AreRivalUnits(pkFormationUnit, *compareIt);
                if (pbIsCombat && bAreRivalUnits) *pbIsCombat = true;
                if (bAreRivalUnits) bHasRivalUnit = true;
            }
        }
    }
    return bHasRivalUnit;
}

// Linux XP2 RVA 0x2be15f0
bool Instance::HasRivalUnit(const Map::ComponentIDFixedVector& kList1,
                            const Map::ComponentIDFixedVector& kList2) {
    for (auto firstIt = kList1.begin(); firstIt != kList1.end(); ++firstIt) {
        Player::ComponentID kFirstID(*firstIt);
        const Unit::Instance* pkFirstUnit = Unit::CManager::GetUnit(kFirstID);
        if (!pkFirstUnit) continue;
        for (auto secondIt = kList2.begin(); secondIt != kList2.end(); ++secondIt) {
            Player::ComponentID kSecondID(*secondIt);
            const Unit::Instance* pkSecondUnit = Unit::CManager::GetUnit(kSecondID);
            if (pkSecondUnit && AreRivalUnits(pkFirstUnit, pkSecondUnit)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be16c0
bool Instance::HasEnemyUnit(PlayerTypes ePlayer, const Unit::ConstInstanceArray& kCompareList) {
    const Player::Instance* pkPlayer = Player::Manager::Get().GetValidPlayer(ePlayer);
    if (!pkPlayer) return false;
    const Player::Diplomacy& kDiplomacy = pkPlayer->GetDiplomacy();
    for (auto outerIt = kCompareList.begin(); outerIt != kCompareList.end(); ++outerIt) {
        for (auto compareIt = kCompareList.begin(); compareIt != kCompareList.end(); ++compareIt) {
            if (kDiplomacy.IsAtWarWith((*compareIt)->GetOwner())) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be1780
bool Instance::HasEnemyUnit(PlayerTypes ePlayer,
                            const Unit::ConstInstanceArray& kCompareList,
                            bool* pbIsCombat) {
    if (pbIsCombat) *pbIsCombat = false;
    const Player::Instance* pkPlayer = Player::Manager::Get().GetValidPlayer(ePlayer);
    if (!pkPlayer) return false;
    const Player::Diplomacy& kDiplomacy = pkPlayer->GetDiplomacy();
    bool bHasEnemyUnit = false;
    for (auto outerIt = kCompareList.begin(); outerIt != kCompareList.end(); ++outerIt) {
        for (auto compareIt = kCompareList.begin(); compareIt != kCompareList.end(); ++compareIt) {
            const Unit::Instance* pkUnit = *compareIt;
            if (kDiplomacy.IsAtWarWith(pkUnit->GetOwner())) {
                bHasEnemyUnit = true;
                if (pbIsCombat && pkUnit->IsCombat()) *pbIsCombat = true;
            }
        }
    }
    return bHasEnemyUnit;
}


// Linux XP2 RVA 0x2be0290
bool Instance::CanAttackPlayer(PlayerTypes eAttackingPlayer,
                               PlayerTypes eDefendingPlayer,
                               CombatTypes) {
    if (eAttackingPlayer == PlayerTypes::NO_PLAYER || eDefendingPlayer == PlayerTypes::NO_PLAYER) {
        return false;
    }
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
    if (kPlayer.IsAtWarWith(eDefendingPlayer)) return true;
    const Player::Diplomacy& kPlayerDiplomacy = kPlayer.GetDiplomacy();
    if (!kPlayerDiplomacy.CanDeclareWarOn(eDefendingPlayer, WarTypes::NO_WAR, false, false, -1, nullptr)) {
        return false;
    }
    const AI::DiplomaticActions eDeclareWar = AI::DiplomaticActions::DIPLOACTION_DECLARE_SURPRISE_WAR;
    bool bCanAttack = false;
    if (!kPlayerDiplomacy.GetBannedDiploActions(eDeclareWar)) {
        bCanAttack = !Context::Globals::GetPlayer(eDefendingPlayer).GetDiplomacy().GetBannedDiploActions(eDeclareWar);
    }
    return bCanAttack;
}


// Linux XP2 RVA 0x2bde0b0
FixedPoint Instance::GetMiscellaneousAttackBonus(
    const Unit::Instance* pkUnit, PlayerTypes, ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const int iPerLuxuryAttackModifier =
        pkUnit->GetCombatModifiers().GetPerLuxuryAttackModifier();
    if (iPerLuxuryAttackModifier > 0) {
        const int iOwnedLuxuryCount = Context::Globals::GetPlayer(pkUnit->GetOwner())
            .GetResources().GetNumOwnedLuxuries();
        xReturnValue = pkUnit->GetCombatModifiers().GetPerLuxuryAttackModifier() *
            iOwnedLuxuryCount;
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_LUXURY_ATTACK_BONUS_DESC");
            szString << xReturnValue.AsInt();
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                      ::GameCore::Combat::Member::ASSIST, szString);
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bda540
FixedPoint Instance::GetBonusesVsOpponent(
    const Unit::Instance* pkUnit,
    PlayerTypes eOpponent,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xBonus(0);
    if (Player::Manager::GetInstance().IsBarbarian(eOpponent)) {
        const int iBonus = pkUnit->GetCombatModifiers().GetVersusBarbarian();
        if (iBonus != 0) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_BONUS_VS_BARBARIANS");
                szString << iBonus;
                if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                              ::GameCore::Combat::Member::MODIFIER,
                                              szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                              ::GameCore::Combat::Member::MODIFIER,
                                              szString);
                }
            }
            xBonus = FixedPoint(iBonus);
        }
    }
    return xBonus;
}

// Linux XP2 RVA 0x2bdd6b0
int Instance::GetReligiousTerrainBonus(const Map::Plot::Instance* pkDefensePlot) {
    if (!pkDefensePlot) return 0;

    ReligionTypes eReligion = ReligionTypes::NO_RELIGION;
    const Map::UnitContainer& kMapUnits = Map::GetInstance().GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
        const auto& plotUnits = kMapUnits.GetUnitsByIndex(
            pkDefensePlot->GetLocation(), iLayerIndex);
        for (auto unitIt = plotUnits.begin(); unitIt != plotUnits.end(); ++unitIt) {
            const Unit::Instance* plotUnit = Unit::CManager::GetUnit(*unitIt);
            if (plotUnit && plotUnit->GetReligion().GetReligiousStrength() > 0) {
                eReligion = plotUnit->GetReligion().GetReligionType();
                break;
            }
        }
        if (eReligion != ReligionTypes::NO_RELIGION) break;
    }
    if (eReligion == ReligionTypes::NO_RELIGION) return 0;

    int iReturnValue = 0;
    const Player::CityID kOwningCity = pkDefensePlot->GetCityAttributes().GetOwningCity();
    const PlayerTypes eCityOwner = kOwningCity.GetOwner();
    if (eCityOwner != PlayerTypes::NO_PLAYER) {
        const City::Instance* pkCity = Context::Globals::GetPlayer(eCityOwner)
            .GetCities().Find(kOwningCity.GetID());
        if (pkCity && pkCity->GetReligion().GetMajorityReligion() == eReligion) {
            iReturnValue = Context::Globals::GetParameters()
                ->COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE();
            const Game::ReligionData* pkReligion = Game::Religion::Get().GetReligion(eReligion);
            if (pkReligion && pkCity->GetLocation() == pkReligion->m_kHolyCityCoord) {
                iReturnValue = Context::Globals::GetParameters()
                    ->COMBAT_RELIGIOUS_HOLY_CITY_TILE();
            }
        }
    }

    DistrictTypes eHolyDistrict = DistrictTypes::NO_DISTRICT;
    const auto& kDistricts = Definitions::GetDistrictDefinitions();
    for (auto districtIt = kDistricts.begin(); districtIt != kDistricts.end(); ++districtIt) {
        const auto* districtDef = *districtIt;
        if (districtDef->IsAllowsHolyCity()) {
            eHolyDistrict = static_cast<DistrictTypes>(districtDef->GetCollectionIndex());
        }
    }

    int iHolyCityYield = 0;
    if (pkDefensePlot->GetDistrictType() == eHolyDistrict) {
        const Player::DistrictID kDistrictID = pkDefensePlot->GetCityAttributes().GetDistrict();
        if (kDistrictID.IsValid()) {
            const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
            if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() == eReligion) {
                iHolyCityYield = pkDistrict->GetYieldIncludingBuildings(
                    YieldTypes::OLD_YIELD_FAITH);
            }
        }
    }

    int iBestAdjacentHolyCityYield = iHolyCityYield;
    const Map::Instance* pkMap = Context::Globals::GetMap();
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const Map::Plot::Instance* neighbor = pkMap->GetAdjacentPlot(
            pkDefensePlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
        if (!neighbor || neighbor->GetDistrictType() != eHolyDistrict) continue;
        const Player::DistrictID kDistrictID = neighbor->GetCityAttributes().GetDistrict();
        if (!kDistrictID.IsValid()) continue;
        const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
        if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() != eReligion) continue;
        const int iYield = pkDistrict->GetYieldIncludingBuildings(
            YieldTypes::OLD_YIELD_FAITH);
        if (iYield > iBestAdjacentHolyCityYield) iBestAdjacentHolyCityYield = iYield;
    }
    return iReturnValue + iBestAdjacentHolyCityYield;
}

// Linux XP2 RVA 0x2bdb060
FixedPoint Instance::GetTerrainBonus(
    const Map::Plot::Instance* pkDefensePlot,
    const Map::Plot::Instance* pkAttackPlot,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (!pkDefensePlot) return xReturnValue;

    Localization::String szString;
    int iDefenseModifier = 0;
    if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
        iDefenseModifier = GetReligiousTerrainBonus(pkDefensePlot);
        if (pkResults && iDefenseModifier > 0) {
            Localization::String szReligiousText = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_RELIGIOUS_TERRAIN_BONUS_DESC");
            szString = szReligiousText;
            szString << iDefenseModifier;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::TERRAIN, szString);
        }
    } else {
        iDefenseModifier = pkDefensePlot->GetDefenseModifier();
        if (pkResults && iDefenseModifier != 0) {
            if (iDefenseModifier > 0) {
                Localization::String szTerrainText = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_TERRAIN_BONUS_DESC");
                szString = szTerrainText;
            } else {
                Localization::String szTerrainText = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_TERRAIN_PENALTY");
                szString = szTerrainText;
            }
            szString << iDefenseModifier;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::TERRAIN, szString);
        }

        const ImprovementTypes eImprovement = pkDefensePlot->GetImprovementType();
        if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            const auto* improvementDef =
                Definitions::GetImprovementDefinitions().At(static_cast<uint32>(eImprovement));
            const int iImprovementDefenseModifier = improvementDef->GetDefenseModifier();
            if (iImprovementDefenseModifier > 0 &&
                !pkDefensePlot->IsImprovementPillaged()) {
                iDefenseModifier += iImprovementDefenseModifier;
                if (pkResults) {
                    Localization::String szImprovementText = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                    szString = szImprovementText;
                    szString << iImprovementDefenseModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::TERRAIN, szString);
                }
            }
        } else {
            Types::Vector<BuildingTypes, Types::LinearAlloc::Default<1u, 0u>> kBuildingList;
            const Player::CityID kOwningCity =
                pkDefensePlot->GetCityAttributes().GetOwningCity();
            const City::Instance* pkCity = City::CManager::GetCity(kOwningCity);
            if (pkCity) {
                pkCity->GetBuildings().GetBuildingsAtLocation(
                    pkDefensePlot->GetIndex(), kBuildingList);
                for (auto buildingIt = kBuildingList.begin();
                     buildingIt != kBuildingList.end(); ++buildingIt) {
                    const auto* buildingDef =
                        Definitions::GetBuildingDefinitions().At(
                            static_cast<uint32>(*buildingIt));
                    const int iBuildingDefenseModifier = buildingDef->GetDefenseModifier();
                    if (iBuildingDefenseModifier > 0) {
                        iDefenseModifier += iBuildingDefenseModifier;
                        if (pkResults) {
                            Localization::String szBuildingText = Localization::Lookup(
                                "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                            szString = szBuildingText;
                            szString << iBuildingDefenseModifier;
                            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                ::GameCore::Combat::Member::TERRAIN, szString);
                        }
                    }
                }
            }
        }

        if (pkAttackPlot && eCombatType == CombatTypes::COMBAT_MELEE) {
            const DirectionTypes eDirection = Context::Globals::GetMap()->GetDirectionToPlot(
                pkDefensePlot->GetLocation(), pkAttackPlot->GetLocation());
            if (pkDefensePlot->IsRiverCrossing(eDirection) &&
                (!pkAttacker || !pkAttacker->GetMovementModifiers().CanIgnoreRivers())) {
                const int iRiverDefenseModifier =
                    Context::Globals::GetParameters()->COMBAT_RIVER_DEFENSE();
                iDefenseModifier += iRiverDefenseModifier;
                if (pkResults && iRiverDefenseModifier > 0) {
                    Localization::String szRiverText = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_RIVER_DEFENSE_DESC");
                    szString = szRiverText;
                    szString << iRiverDefenseModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::TERRAIN, szString);
                }
            }
        }
    }

    if (iDefenseModifier != 0) xReturnValue = iDefenseModifier;
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdadd0
FixedPoint Instance::GetTerritoryBonus(
    const Unit::Instance* pkUnit,
    const Map::Plot::Instance* pkDefensePlot,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const int iFriendlyTerritoryCombatMod =
        pkUnit->GetCombatModifiers().GetFriendlyTerritoryCombatMod();
    if (eCombatType != CombatTypes::COMBAT_AIR &&
        iFriendlyTerritoryCombatMod != 0 &&
        pkDefensePlot->GetOwner() == pkUnit->GetOwner()) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_FRIENDLY_TERRITORY_BONUS");
            szString << iFriendlyTerritoryCombatMod;
            if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::TERRAIN, szString);
            } else {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::TERRAIN, szString);
            }
        }
        xReturnValue = iFriendlyTerritoryCombatMod;
    }

    if (pkDefensePlot) {
        Localization::String szString;
        if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
            const auto& cityID = pkDefensePlot->GetCityAttributes().GetOwningCity();
            const City::Instance* pkCity = City::CManager::GetCity(cityID);
            if (pkUnit && pkCity && pkUnit->GetReligion().GetReligionType() ==
                              pkCity->GetReligion().GetMajorityReligion()) {
                const int iReligiousCombatBonus =
                    pkCity->GetReligion().GetReligiousCombatBonus();
                if (pkResults && iReligiousCombatBonus > 0) {
                    {
                        Localization::String szReligiousText = Localization::Lookup(
                            "LOC_COMBAT_PREVIEW_RELIGIOUS_CITY_BONUS");
                        szString = szReligiousText;
                    }
                    szString << iReligiousCombatBonus;
                    if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                            ::GameCore::Combat::Member::PROMOTION, szString);
                    } else {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::PROMOTION, szString);
                    }
                }
                xReturnValue = xReturnValue + FixedPoint(iReligiousCombatBonus);
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bda640
FixedPoint Instance::GetAirSupportBonus(
    const Unit::Instance* pkDefender,
    CombatTypes,
    const Map::Plot::Instance* pkTargetPlot,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkDefender && pkTargetPlot) {
        int iSupportCount = 0;
        const Map::Instance* pkMap = Context::Globals::GetMap();
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
                pkTargetPlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!pkAdjacentPlot) continue;

            const Map::UnitContainer& kUnitContainer =
                Context::Globals::GetMap()->GetUnits();
            for (int iLayerIndex = 0; iLayerIndex < kUnitContainer.GetLayerCount();
                 ++iLayerIndex) {
                const auto& kUnitIDs = kUnitContainer.GetUnitsByIndex(
                    pkAdjacentPlot->GetLocation(), iLayerIndex);
                for (auto unitIt = kUnitIDs.begin(); unitIt != kUnitIDs.end(); ++unitIt) {
                    if (!unitIt->IsValid()) continue;
                    const Player::Instance& kPlayer =
                        Context::Globals::GetPlayer(unitIt->GetOwner());
                    const Unit::Instance* pkUnit = kPlayer.GetUnits().Find(unitIt->GetID());
                    if (pkUnit && pkUnit->IsCombat() &&
                        pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR &&
                        pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT &&
                        pkUnit->GetOwner() == pkDefender->GetOwner() &&
                        pkUnit->GetComponentID() != pkDefender->GetComponentID()) {
                        const int iDamagePercent = pkUnit->GetDamage() * 100 /
                            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
                        const FixedPoint xDamagePercent(
                            static_cast<float>(iDamagePercent) * 0.01f);
                        const FixedPoint xHealthyPercent = FixedPoint(1) - xDamagePercent;
                        const FixedPoint xBonus = xHealthyPercent * FixedPoint(
                            Context::Globals::GetParameters()
                                ->COMBAT_AIR_SUPPORT_BONUS_MODIFIER());
                        xReturnValue += xBonus;
                        ++iSupportCount;
                    }
                }
            }
        }

        if (pkResults && iSupportCount > 0) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_AIR_SUPPORT_BONUS_DESC");
            szString << xReturnValue.AsInt();
            szString << iSupportCount;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_INTERCEPTOR,
                ::GameCore::Combat::Member::ASSIST, szString);
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bda970
FixedPoint Instance::GetAntiAirSupportBonus(
    const Unit::Instance* pkDefender,
    CombatTypes,
    const Map::Plot::Instance* pkTargetPlot,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkDefender && pkTargetPlot) {
        int iSupportCount = 0;
        const Map::Instance* pkMap = Context::Globals::GetMap();
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
                pkTargetPlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!pkAdjacentPlot) continue;

            const Map::UnitContainer& kUnitContainer =
                Context::Globals::GetMap()->GetUnits();
            for (int iLayerIndex = 0; iLayerIndex < kUnitContainer.GetLayerCount();
                 ++iLayerIndex) {
                const auto& kUnitIDs = kUnitContainer.GetUnitsByIndex(
                    pkAdjacentPlot->GetLocation(), iLayerIndex);
                for (auto unitIt = kUnitIDs.begin(); unitIt != kUnitIDs.end(); ++unitIt) {
                    if (!unitIt->IsValid()) continue;
                    const Player::Instance& kPlayer =
                        Context::Globals::GetPlayer(unitIt->GetOwner());
                    const Unit::Instance* pkUnit = kPlayer.GetUnits().Find(unitIt->GetID());
                    if (pkUnit && pkUnit->GetAntiAirCombat() > 0 &&
                        pkUnit->GetOwner() == pkDefender->GetOwner() &&
                        pkUnit->GetComponentID() != pkDefender->GetComponentID()) {
                        const int iDamagePercent = pkUnit->GetDamage() * 100 /
                            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
                        const FixedPoint xDamagePercent(
                            static_cast<float>(iDamagePercent) * 0.01f);
                        const FixedPoint xHealthyPercent = FixedPoint(1) - xDamagePercent;
                        const FixedPoint xBonus = xHealthyPercent * FixedPoint(
                            Context::Globals::GetParameters()
                                ->COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER());
                        xReturnValue += xBonus;
                        ++iSupportCount;
                    }
                }
            }
        }

        if (pkResults && iSupportCount > 0) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_ANTI_AIR_SUPPORT_BONUS_DESC");
            szString << xReturnValue.AsInt();
            szString << iSupportCount;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ANTI_AIR,
                ::GameCore::Combat::Member::ASSIST, szString);
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdac80
FixedPoint Instance::GetAntiAirDefenseBonus(
    const Unit::Instance* pkDefender,
    const Map::Plot::Instance* pkTargetPlot,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkDefender) {
        const int iAntiAirCombat = pkDefender->GetAntiAirCombat();
        if (pkTargetPlot && iAntiAirCombat > 0) {
            const Player::ComponentID& kCityID =
                pkTargetPlot->GetCityAttributes().GetOwningCity();
            if (kCityID.GetOwner() != pkDefender->GetOwner()) return xReturnValue;
            const City::Instance* pkCity = City::CManager::GetCity(kCityID);
            if (pkCity) {
                xReturnValue = pkCity->GetCombat().GetAntiAirDefenseBonus();
            }
            if (pkResults && xReturnValue.AsInt() > 0) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_ANTI_AIR_DEFENSE_BONUS_DESC");
                szString << xReturnValue.AsInt();
                if (pkDefender->GetPlot() != pkTargetPlot) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ANTI_AIR,
                        ::GameCore::Combat::Member::DEFENSES, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::DEFENSES, szString);
                }
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdb580
FixedPoint Instance::GetFortificationBonus(
    const Unit::Instance* pkDefender, CombatTypes, ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    int iFortificationLevel = pkDefender->GetFortifyTurns();
    if (iFortificationLevel > 0) {
        int iBaseFortificationBonus =
            Context::Globals::GetParameters()->FORTIFY_BONUS_PER_TURN();
        xReturnValue = iFortificationLevel * iBaseFortificationBonus;
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_FORTIFIED_DEFENSE_DESC");
            szString << xReturnValue.AsInt();
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                      ::GameCore::Combat::Member::TERRAIN, szString);
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdb8d0
FixedPoint Instance::GetSupportBonus(
    const Unit::Instance* pkDefender,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const PlayerTypes eDefenderOwner = pkDefender->GetOwner();
    const bool bHasCombatAdjacency =
        Context::Globals::GetPlayer(eDefenderOwner).HasCombatAdjacency();
    if (pkDefender && eCombatType == CombatTypes::COMBAT_MELEE && bHasCombatAdjacency) {
        int iSupportCount = 0;
        const Map::Instance* pkMap = Context::Globals::GetMap();
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
                pkDefender->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!pkAdjacentPlot) continue;

            const Map::UnitContainer& kUnitContainer =
                Context::Globals::GetMap()->GetUnits();
            for (int iLayerIndex = 0; iLayerIndex < kUnitContainer.GetLayerCount();
                 ++iLayerIndex) {
                const auto& kUnitIDs = kUnitContainer.GetUnitsByIndex(
                    pkAdjacentPlot->GetLocation(), iLayerIndex);
                for (auto unitIt = kUnitIDs.begin(); unitIt != kUnitIDs.end(); ++unitIt) {
                    if (!unitIt->IsValid()) continue;
                    const Player::Instance& kPlayer =
                        Context::Globals::GetPlayer(unitIt->GetOwner());
                    const Unit::Instance* pkUnit = kPlayer.GetUnits().Find(unitIt->GetID());
                    if (pkUnit && pkUnit->IsCombat() &&
                        pkUnit->GetOwner() == pkDefender->GetOwner() &&
                        pkUnit->GetComponentID() != pkDefender->GetComponentID()) {
                        ++iSupportCount;
                    }
                }
            }
        }

        if (iSupportCount > 0) {
            const int iBaseSupportBonus =
                Context::Globals::GetParameters()->COMBAT_SUPPORT_BONUS_MODIFIER();
            xReturnValue = iSupportCount * iBaseSupportBonus;
            const int iSupportBonusModifier =
                pkDefender->GetCombatModifiers().GetSupportBonusModifier();
            xReturnValue += xReturnValue *
                (FixedPoint(iSupportBonusModifier) / FixedPoint(100));
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_SUPPORT_BONUS_DESC");
                szString << xReturnValue.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::ASSIST, szString);
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdb630
FixedPoint Instance::GetReligiousSupportBonus(
    const Unit::Instance* pkDefender,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const Player::Instance& kDefenderPlayer =
        Context::Globals::GetPlayer(pkDefender->GetOwner());
    if (pkDefender) {
        int iSupportCount = 0;
        const Map::Instance* pkMap = Context::Globals::GetMap();
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
                pkDefender->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!pkAdjacentPlot) continue;

            const auto& kUnitIDs = Context::Globals::GetMap()->GetUnits().GetUnits(
                pkAdjacentPlot->GetLocation(), 3);
            if (kUnitIDs.size() > 0) {
                auto unitIt = kUnitIDs.begin();
                const auto unitEnd = kUnitIDs.end();
                for (; unitIt != unitEnd; ++unitIt) {
                    const Unit::Instance* pkUnit = Unit::CManager::GetUnit(*unitIt);
                    if (pkUnit && pkUnit->GetReligion().GetReligiousStrength() > 0 &&
                        pkUnit->GetReligion().GetReligionType() ==
                            pkDefender->GetReligion().GetReligionType() &&
                        pkUnit->GetComponentID() != pkDefender->GetComponentID()) {
                        ++iSupportCount;
                    }
                }
            }
        }

        if (iSupportCount > 0) {
            const int iBaseSupportBonus =
                Context::Globals::GetParameters()->COMBAT_SUPPORT_BONUS_MODIFIER();
            xReturnValue = iSupportCount * iBaseSupportBonus;
            const int iSupportBonusModifier =
                pkDefender->GetCombatModifiers().GetSupportBonusModifier();
            xReturnValue += xReturnValue *
                (FixedPoint(iSupportBonusModifier) / FixedPoint(100));
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_SUPPORT_BONUS_DESC");
                szString << xReturnValue.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::ASSIST, szString);
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdbbd0
FixedPoint Instance::GetDiplomaticCombatBonus(
    const Unit::Instance* pkCombatUnit,
    CombatTypes eCombatType,
    bool bAttacker,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkCombatUnit) {
        const PlayerTypes eOwner = pkCombatUnit->GetOwner();
        if (eOwner != PlayerTypes::NO_PLAYER) {
            Player::Instance& kPlayer = Context::Globals::EditPlayer(eOwner);
            Player::Diplomacy& kDiplomacy = kPlayer.EditDiplomacy();
            xReturnValue = kDiplomacy.GetCurrentDiplomaticCombatModifier(
                eCombatType == CombatTypes::COMBAT_RELIGIOUS);
            if (xReturnValue != FixedPoint(0) && pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_ESPIONAGE_BONUS");
                szString << xReturnValue.AsInt();
                if (bAttacker) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                }
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdbce0
FixedPoint Instance::GetEspionageCombatBonus(
    const Unit::Instance* pkCombatUnit,
    CombatTypes,
    PlayerTypes eOpponent,
    bool bAttacker,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkCombatUnit) {
        const PlayerTypes eOwner = pkCombatUnit->GetOwner();
        if (eOwner != PlayerTypes::NO_PLAYER &&
            Context::Globals::GetPlayer(eOwner).IsMajor() &&
            eOpponent != PlayerTypes::NO_PLAYER &&
            Context::Globals::GetPlayer(eOpponent).IsMajor()) {
            const int iEachDiploVizCombatModifier =
                pkCombatUnit->GetCombatModifiers().GetEachDiploVizCombatModifier();
            const int iHigherDiploVizCombatModifier =
                pkCombatUnit->GetCombatModifiers().GetHigherDiploVizCombatModifier();
            if ((iEachDiploVizCombatModifier | iHigherDiploVizCombatModifier) != 0) {
                const int iOwnerVisibility = static_cast<int>(
                    Context::Globals::GetPlayer(eOwner).GetDiplomacy().GetVisibilityOn(eOpponent));
                const int iOpponentVisibility = static_cast<int>(
                    Context::Globals::GetPlayer(eOpponent).GetDiplomacy().GetVisibilityOn(eOwner));
                xReturnValue = iEachDiploVizCombatModifier * iOwnerVisibility;
                if (iHigherDiploVizCombatModifier != 0 &&
                    iOwnerVisibility > iOpponentVisibility) {
                    const int iBonus = (iOwnerVisibility - iOpponentVisibility) *
                        iHigherDiploVizCombatModifier;
                    xReturnValue = xReturnValue + FixedPoint(iBonus);
                }
                if (xReturnValue != FixedPoint(0) && pkResults) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_ESPIONAGE_BONUS");
                    szString << xReturnValue.AsInt();
                    if (bAttacker) {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    } else {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdbed0
FixedPoint Instance::GetCityCombatBonus(
    const Unit::Instance* pkCombatant,
    const Map::Plot::Instance* pkDefensePlot,
    ::GameCore::Combat::Results* pkResults) {
    if (pkCombatant->GetReligion().GetReligiousStrength() > 0) return FixedPoint(0);
    if (!pkCombatant || !pkDefensePlot) return FixedPoint(0);

    const Map::Instance* pkMap = Context::Globals::GetMap();
    const City::Instance* pkCity = pkMap->GetCityPlots().GetWorkingCity(
        pkDefensePlot->GetLocation());
    if (pkCity && pkCity->GetOwner() == pkCombatant->GetOwner()) {
        const int iCityCombatBonus = pkCity->GetCombat().GetCityCombatBonus();
        if (pkResults && iCityCombatBonus > 0) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_CITY_COMBAT_BONUS");
            szString << iCityCombatBonus;
            if (pkCombatant->GetPlot() != pkDefensePlot) {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::MODIFIER, szString);
            } else {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::MODIFIER, szString);
            }
        }
        return iCityCombatBonus;
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2bdc010
FixedPoint Instance::GetAdjacentLevyBonus(
    const Unit::Instance* pkUnit,
    CombatTypes,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkUnit) {
        int iAdjacentLevyCount = 0;
        const Map::Instance* pkMap = Context::Globals::GetMap();
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
                pkUnit->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!pkAdjacentPlot) continue;

            const Map::UnitContainer& kUnitContainer =
                Context::Globals::GetMap()->GetUnits();
            for (int iLayerIndex = 0; iLayerIndex < kUnitContainer.GetLayerCount();
                 ++iLayerIndex) {
                const auto& kUnitIDs = kUnitContainer.GetUnitsByIndex(
                    pkAdjacentPlot->GetLocation(), iLayerIndex);
                for (auto unitIt = kUnitIDs.begin(); unitIt != kUnitIDs.end(); ++unitIt) {
                    if (!unitIt->IsValid()) continue;
                    const Player::Instance& kPlayer =
                        Context::Globals::GetPlayer(unitIt->GetOwner());
                    const Unit::Instance* pkAdjacentUnit =
                        kPlayer.GetUnits().Find(unitIt->GetID());
                    if (pkAdjacentUnit && pkAdjacentUnit->IsCombat() &&
                        pkAdjacentUnit->GetOwner() == pkUnit->GetOwner() &&
                        pkAdjacentUnit->GetComponentID() != pkUnit->GetComponentID() &&
                        pkAdjacentUnit->IsLevied()) {
                        ++iAdjacentLevyCount;
                    }
                }
            }
        }

        if (iAdjacentLevyCount > 0) {
            const int iBonus = iAdjacentLevyCount *
                pkUnit->GetCombatModifiers().GetAdjacentLevyCombatModifier();
            xReturnValue += FixedPoint(iBonus);
            if (pkResults && xReturnValue > FixedPoint(0)) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_ADJACENT_LEVIED_BONUS_DESC");
                szString << xReturnValue.AsInt();
                if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                }
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdc310
FixedPoint Instance::GetNumberAlliesCombatBonus(
    const Unit::Instance* pkUnit,
    CombatTypes,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkUnit && pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) {
        const int iNumberAlliances = Context::Globals::GetPlayer(pkUnit->GetOwner())
            .GetDiplomacy().GetNumAlliances();
        if (iNumberAlliances > 0) {
            const int iBonus = iNumberAlliances *
                pkUnit->GetCombatModifiers().GetNumberAlliesCombatModifier();
            xReturnValue += FixedPoint(iBonus);
            if (pkResults && xReturnValue > FixedPoint(0)) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_NUMBER_ALLIES_BONUS_DESC");
                szString << xReturnValue.AsInt();
                if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                }
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdc460
FixedPoint Instance::GetUnusedMovementCombatBonus(
    const Unit::Instance* pkUnit,
    CombatTypes,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const int iPerUnusedMovementModifier =
        pkUnit->GetCombatModifiers().GetPerUnusedMovementCombatModifier();
    if (iPerUnusedMovementModifier > 0) {
        const FixedPoint xMovesRemaining = pkUnit->GetMovesRemaining();
        const FixedPoint xModifier(pkUnit->GetCombatModifiers()
            .GetPerUnusedMovementCombatModifier());
        xReturnValue = xMovesRemaining * xModifier;
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_UNUSED_MOVEMENT_COMBAT_BONUS_DESC");
            szString << xReturnValue.AsInt();
            if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::MODIFIER, szString);
            } else {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::MODIFIER, szString);
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdc590
FixedPoint Instance::GetCityFriendlyCombatBonus(
    const Unit::Instance* pkCombatant,
    const Map::Plot::Instance* pkDefensePlot,
    ::GameCore::Combat::Results* pkResults) {
    if (pkCombatant->GetReligion().GetReligiousStrength() > 0) return FixedPoint(0);
    if (!pkCombatant || !pkDefensePlot) return FixedPoint(0);

    const City::Instance* pkCity = Context::Globals::GetMap()->GetCityPlots()
        .GetWorkingCity(pkDefensePlot->GetLocation());
    if (!pkCity) return FixedPoint(0);

    const Player::Instance& kCityOwner =
        Context::Globals::GetPlayer(pkCity->GetOwner());
    const PlayerTypes eSuzerain = kCityOwner.GetInfluence().GetSuzerain();
    if (pkCity->GetOwner() != pkCombatant->GetOwner()) {
        const bool bTeamsFriendly =
            kCityOwner.GetDiplomacy().AreTeamsFriendly(pkCombatant->GetOwner());
        if (!bTeamsFriendly && pkCombatant->GetOwner() != eSuzerain) return FixedPoint(0);
    }

    const int iCityFriendlyCombatBonus =
        pkCity->GetCombat().GetCityFriendlyCombatBonus();
    if (pkResults && iCityFriendlyCombatBonus > 0) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_CITY_FRIENDLY_COMBAT_BONUS");
        szString << iCityFriendlyCombatBonus;
        if (pkCombatant->GetPlot() != pkDefensePlot) {
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                ::GameCore::Combat::Member::MODIFIER, szString);
        } else {
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::MODIFIER, szString);
        }
    }
    return iCityFriendlyCombatBonus;
}

// Linux XP2 RVA 0x2bdc740
FixedPoint Instance::GetPlayerReligionSpecificReligionCombatBonus(
    const Unit::Instance* pkUnit,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    if (eCombatType != CombatTypes::COMBAT_RELIGIOUS &&
        pkUnit->GetReligion().GetReligiousStrength() > 0) {
        return FixedPoint(0);
    }
    if (pkUnit && pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) {
        const Player::Religion& kReligion =
            Context::Globals::GetPlayer(pkUnit->GetOwner()).GetReligion();
        const ReligionTypes eReligion = pkUnit->GetReligion().GetReligionType();
        const int iReligionStrength =
            kReligion.GetUnitsReligionStrengthByReligion(eReligion);
        if (iReligionStrength > 0) {
            Localization::String szString = Localization::Lookup(
                "LOC_WORLD_RELIGION_COMBAT_PREVIEW_DESCRIPTION");
            szString << iReligionStrength;
            if (pkResults) {
                if (pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER) != pkUnit) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                }
            }
            // The preview string is created even when no result object is supplied.
            return iReligionStrength;
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2bdda90
FixedPoint Instance::GetFlankingBonus(
    const Unit::Instance* pkAttacker,
    const Map::Plot::Instance* pkDefensePlot,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const bool bHasCombatAdjacency =
        Context::Globals::GetPlayer(pkAttacker->GetOwner()).HasCombatAdjacency();
    if (eCombatType == CombatTypes::COMBAT_MELEE && bHasCombatAdjacency &&
        pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) {
        return xReturnValue;
    }
    if (!pkAttacker || !pkDefensePlot) return xReturnValue;

    int iFlankingCount = 0;
    const Map::Instance* pkMap = Context::Globals::GetMap();
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
            pkDefensePlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
        if (!pkAdjacentPlot) continue;

        const Map::UnitContainer& kUnitContainer =
            Context::Globals::GetMap()->GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kUnitContainer.GetLayerCount();
             ++iLayerIndex) {
            const auto& kUnitIDs = kUnitContainer.GetUnitsByIndex(
                pkAdjacentPlot->GetLocation(), iLayerIndex);
            for (auto unitIt = kUnitIDs.begin(); unitIt != kUnitIDs.end(); ++unitIt) {
                if (!unitIt->IsValid()) continue;
                const Player::Instance& kPlayer =
                    Context::Globals::GetPlayer(unitIt->GetOwner());
                const Unit::Instance* pkUnit = kPlayer.GetUnits().Find(unitIt->GetID());
                if (pkUnit && pkUnit->GetOwner() == pkAttacker->GetOwner() &&
                    pkUnit->GetComponentID() != pkAttacker->GetComponentID() &&
                    pkUnit->IsCombat() && pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR &&
                    !pkUnit->IsEmbarked()) {
                    ++iFlankingCount;
                }
            }
        }
    }

    if (iFlankingCount > 0) {
        const int iBaseFlankingBonus =
            Context::Globals::GetParameters()->COMBAT_FLANKING_BONUS_MODIFIER();
        xReturnValue = iFlankingCount * iBaseFlankingBonus;
        const int iFlankingBonusModifier =
            pkAttacker->GetCombatModifiers().GetFlankingBonusModifier();
        xReturnValue += xReturnValue *
            (FixedPoint(iFlankingBonusModifier) / FixedPoint(100));
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_FLANKING_BONUS_DESC");
            szString << xReturnValue.AsInt();
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                ::GameCore::Combat::Member::ASSIST, szString);
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bdde00
FixedPoint Instance::GetReligiousFlankingBonus(
    const Unit::Instance* pkAttacker,
    const Map::Plot::Instance* pkDefensePlot,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const Player::Instance& kAttackerPlayer =
        Context::Globals::GetPlayer(pkAttacker->GetOwner());
    if (pkAttacker && pkDefensePlot) {
        int iFlankingCount = 0;
        const Map::Instance* pkMap = Context::Globals::GetMap();
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* pkAdjacentPlot = pkMap->GetAdjacentPlot(
                pkDefensePlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!pkAdjacentPlot) continue;

            const auto& kUnitIDs = Context::Globals::GetMap()->GetUnits().GetUnits(
                pkAdjacentPlot->GetLocation(), 3);
            if (kUnitIDs.size() > 0) {
                auto unitIt = kUnitIDs.begin();
                const auto unitEnd = kUnitIDs.end();
                for (; unitIt != unitEnd; ++unitIt) {
                    const Unit::Instance* pkUnit = Unit::CManager::GetUnit(*unitIt);
                    if (pkUnit && pkUnit->GetReligion().GetReligionType() ==
                            pkAttacker->GetReligion().GetReligionType() &&
                        pkUnit->GetComponentID() != pkAttacker->GetComponentID()) {
                        ++iFlankingCount;
                    }
                }
            }
        }

        if (iFlankingCount > 0) {
            const int iBaseFlankingBonus =
                Context::Globals::GetParameters()->COMBAT_FLANKING_BONUS_MODIFIER();
            xReturnValue = iFlankingCount * iBaseFlankingBonus;
            const int iFlankingBonusModifier =
                pkAttacker->GetCombatModifiers().GetFlankingBonusModifier();
            xReturnValue += xReturnValue *
                (FixedPoint(iFlankingBonusModifier) / FixedPoint(100));
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_FLANKING_BONUS_DESC");
                szString << xReturnValue.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::ASSIST, szString);
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bd98f0
FixedPoint Instance::GetDefenseStrengthModifier(
    const Unit::Instance* pkDefender,
    const Map::Plot::Instance* pkLocation,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults,
    ::GameCore::Combat::CombatMemberTypes eMemberType) {
    ::GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkLocation, eCombatType);
    const unsigned int handle = combatProposals.ProposeCombat(combat);
    FixedPoint modifier = GetDefenseStrengthModifier(
        pkDefender, pkLocation, pkAttacker, eCombatType, handle, pkResults, eMemberType);
    combatProposals.ForgetCombat(handle);
    return modifier;
}

// Linux XP2 RVA 0x2bd99d0
FixedPoint Instance::GetDefenseStrengthModifier(
    const Unit::Instance* pkDefender,
    const Map::Plot::Instance* pkLocation,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    ::GameCore::Combat::CombatMemberTypes eMemberType) {
    FixedPoint xPenalty(0);
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT &&
        pkDefender->GetCombat(false) == 0 && pkDefender->GetAntiAirCombat() == 0) {
        return FixedPoint(0);
    }

    if (!pkDefender->GetCombatModifiers().IsNoReductionForDamage()) {
        const int iMaxHitPoints =
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        if (iMaxHitPoints > 0) {
            const int iPercentDamaged = pkDefender->GetDamage() * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            const int iStrengthReductionForDamageMod =
                pkDefender->GetCombatModifiers().GetStrengthReductionForDamageModifier();
            xPenalty = FixedPoint(0) - GetStrengthReductionForDamage(
                iPercentDamaged, iStrengthReductionForDamageMod, -1, nullptr);
        }
    }
    if (xPenalty.Round() < 0 && pkResults) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_UNIT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(eMemberType,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    if (kPlayer.IsMajor()) {
        const int iStrengthReductionInsufficientFuel =
            pkDefender->GetCombatModifiers().GetFuelStrengthReductionModifier();
        if (iStrengthReductionInsufficientFuel > 0) {
            xPenalty -= FixedPoint(iStrengthReductionInsufficientFuel);
            if (pkResults) {
                const auto& pUnitInfo = Definitions::GetUnitDefinitions().At(
                    static_cast<uint32>(pkDefender->GetType()));
                const auto* pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(
                    pUnitInfo->GetTypeHash());
                const auto* strategic = pUnitXP2Info
                    ? pUnitXP2Info->GetResourceReference() : nullptr;
                if (strategic) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_INSUFFICIENT_FUEL_DESC");
                    szString << iStrengthReductionInsufficientFuel;
                    szString << Localization::Lookup(strategic->GetName());
                    pkResults->AddPreviewText(eMemberType,
                        ::GameCore::Combat::Member::RESOURCES, szString);
                }
            }
        }
    }

    if (pkDefender->IsEmbarked() &&
        !pkDefender->GetCombatModifiers().CanFightWhileEmbarked()) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_EMBARKED_UNIT_STRENGTH");
            pkResults->AddPreviewText(eMemberType,
                                      ::GameCore::Combat::Member::HEALTH, szString);
        }
        return xPenalty;
    }

    FixedPoint xBonus(0);
    xBonus += GetBonusesVsOpponent(pkDefender, pkAttacker->GetOwner(), pkResults);
    if (pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) {
        xBonus += GetAirSupportBonus(pkDefender, eCombatType, pkLocation, pkResults);
    } else if (pkDefender->GetAntiAirCombat() > 0 &&
               pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) {
        xBonus += GetAntiAirSupportBonus(pkDefender, eCombatType, pkLocation, pkResults);
        xBonus += GetAntiAirDefenseBonus(pkDefender, pkLocation, pkResults);
    } else {
        xBonus += GetTerritoryBonus(pkDefender, pkDefender->GetPlot(), eCombatType, pkResults);
        xBonus += GetTerrainBonus(pkLocation, pkAttacker->GetPlot(), pkDefender,
                                  eCombatType, pkResults);
        xBonus += GetFortificationBonus(pkDefender, eCombatType, pkResults);
        if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
            xBonus += GetReligiousSupportBonus(pkDefender, pkResults);
        } else {
            xBonus += GetSupportBonus(pkDefender, eCombatType, pkResults);
        }
        xBonus += GetNumberHolyCitiesCombatBonus(pkDefender, eCombatType, pkResults);
        xBonus += GetNeighborCombatBonus(pkDefender, eCombatType, pkResults);
        xBonus += GetNumberMilitaryPoliciesCombatBonus(pkDefender, eCombatType, pkResults);
        xBonus += GetDiplomaticCombatBonus(pkDefender, eCombatType, false, pkResults);
        xBonus += GetEspionageCombatBonus(
            pkDefender, eCombatType, pkAttacker->GetOwner(), false, pkResults);
        xBonus += GetCityCombatBonus(pkDefender, pkDefender->GetPlot(), pkResults);
        xBonus += GetAdjacentLevyBonus(pkDefender, eCombatType, pkResults);
        xBonus += GetNumberAlliesCombatBonus(pkDefender, eCombatType, pkResults);
        xBonus += GetUnusedMovementCombatBonus(pkDefender, eCombatType, pkResults);
        xBonus += GetCityFriendlyCombatBonus(pkDefender, pkDefender->GetPlot(), pkResults);
        xBonus += GetPlayerReligionSpecificReligionCombatBonus(
            pkDefender, eCombatType, pkResults);
    }

    const PlayerTypes defenderID = pkDefender->GetOwner();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->DefenderStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (auto modifierIt = modifiers.begin(); modifierIt != modifiers.end(); ++modifierIt) {
                std::shared_ptr<GameEffects::IModifier>& mod = *modifierIt;
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface) {
                        if (playerInterface->GetPlayer()->GetID() == defenderID) {
                            Localization::String szString =
                                gameEffects->GetTextProvider().GetTextByContext(
                                    mod, "Preview", owner);
                            pkResults->AddPreviewText(eMemberType,
                                ::GameCore::Combat::Member::MODIFIER, szString);
                        }
                    } else {
                        GameEffects::IAllianceInterface* allianceInterface =
                            owner->QueryInterface<GameEffects::IAllianceInterface>();
                        if (allianceInterface) {
                            const auto [firstPlayer, secondPlayer, allianceType] =
                                allianceInterface->GetAlliance();
                            (void)allianceType;
                            if (firstPlayer == defenderID || secondPlayer == defenderID) {
                                Localization::String szString =
                                    gameEffects->GetTextProvider().GetTextByContext(
                                        mod, "Preview", owner);
                                pkResults->AddPreviewText(eMemberType,
                                    ::GameCore::Combat::Member::MODIFIER, szString);
                            }
                        }
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bdc950
FixedPoint Instance::GetDefenseStrengthModifier(
    const Unit::Instance* pkDefender,
    const Map::Plot::Instance* pkLocation,
    const District::Instance* pkAttacker,
    CombatTypes eCombatType,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    ::GameCore::Combat::CombatMemberTypes eMemberType) {
    FixedPoint xBonus(0);
    const int iMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    if (iMaxHitPoints == 0) return xBonus;

    const int iPercentDamaged = pkDefender->GetDamage() * 100 /
        Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    const int iStrengthReductionForDamageMod =
        pkDefender->GetCombatModifiers().GetStrengthReductionForDamageModifier();
    FixedPoint xPenalty = FixedPoint(0) - GetDistrictStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionForDamageMod, pkResults);
    if (xPenalty.Round() < 0 && pkResults) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_UNIT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(eMemberType,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    if (kPlayer.IsMajor()) {
        const int iStrengthReductionInsufficientFuel =
            pkDefender->GetCombatModifiers().GetFuelStrengthReductionModifier();
        if (iStrengthReductionInsufficientFuel > 0) {
            xPenalty -= FixedPoint(iStrengthReductionInsufficientFuel);
            if (pkResults) {
                const auto& pUnitInfo = Definitions::GetUnitDefinitions().At(
                    static_cast<uint32>(pkDefender->GetType()));
                const auto* pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(
                    pUnitInfo->GetTypeHash());
                const auto* strategic = pUnitXP2Info
                    ? pUnitXP2Info->GetResourceReference() : nullptr;
                if (strategic) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_INSUFFICIENT_FUEL_DESC");
                    szString << iStrengthReductionInsufficientFuel;
                    szString << Localization::Lookup(strategic->GetName());
                    pkResults->AddPreviewText(eMemberType,
                        ::GameCore::Combat::Member::RESOURCES, szString);
                }
            }
        }
    }

    if (pkDefender->IsEmbarked() &&
        !pkDefender->GetCombatModifiers().CanFightWhileEmbarked()) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_EMBARKED_UNIT_STRENGTH");
            pkResults->AddPreviewText(eMemberType,
                                      ::GameCore::Combat::Member::HEALTH, szString);
        }
        return xPenalty;
    }

    xBonus += GetBonusesVsOpponent(pkDefender, pkAttacker->GetOwner(), pkResults);
    xBonus += GetTerritoryBonus(pkDefender, pkDefender->GetPlot(), eCombatType, pkResults);
    xBonus += GetTerrainBonus(pkLocation, pkAttacker->GetPlot(), pkDefender,
                              eCombatType, pkResults);
    xBonus += GetFortificationBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetSupportBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetNumberHolyCitiesCombatBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetNeighborCombatBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetNumberMilitaryPoliciesCombatBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetDiplomaticCombatBonus(pkDefender, eCombatType, false, pkResults);
    xBonus += GetEspionageCombatBonus(
        pkDefender, eCombatType, pkAttacker->GetOwner(), false, pkResults);
    xBonus += GetAdjacentLevyBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetNumberAlliesCombatBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetUnusedMovementCombatBonus(pkDefender, eCombatType, pkResults);
    xBonus += GetCityFriendlyCombatBonus(pkDefender, pkDefender->GetPlot(), pkResults);
    xBonus += GetPlayerReligionSpecificReligionCombatBonus(pkDefender, eCombatType, pkResults);

    const PlayerTypes defenderID = pkDefender->GetOwner();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->DefenderStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (std::shared_ptr<GameEffects::IModifier>& mod : modifiers) {
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface &&
                        playerInterface->GetPlayer()->GetID() == defenderID) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", owner);
                        pkResults->AddPreviewText(eMemberType,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bdc870
FixedPoint Instance::GetDefenseStrengthModifier(
    const Unit::Instance* pkDefender,
    const Map::Plot::Instance* pkLocation,
    const District::Instance* pkAttacker,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults,
    ::GameCore::Combat::CombatMemberTypes eMemberType) {
    ::GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkLocation, eCombatType);
    const unsigned int handle = combatProposals.ProposeCombat(combat);
    FixedPoint modifier = GetDefenseStrengthModifier(
        pkDefender, pkLocation, pkAttacker, eCombatType, handle, pkResults, eMemberType);
    combatProposals.ForgetCombat(handle);
    return modifier;
}

// Linux XP2 RVA 0x2bdd180
FixedPoint Instance::GetDefenseStrengthModifier(
    const District::Instance* pkDefender,
    DefenseTypes eDefenseType,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults,
    ::GameCore::Combat::CombatMemberTypes eMemberType) {
    ::GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, nullptr, eCombatType);
    const unsigned int handle = combatProposals.ProposeCombat(combat);
    FixedPoint modifier = GetDefenseStrengthModifier(
        pkDefender, eDefenseType, pkAttacker, eCombatType, handle, pkResults, eMemberType);
    combatProposals.ForgetCombat(handle);
    return modifier;
}

// Linux XP2 RVA 0x2bdd250
FixedPoint Instance::GetDefenseStrengthModifier(
    const District::Instance* pkDefender,
    DefenseTypes,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    ::GameCore::Combat::CombatMemberTypes eMemberType) {
    FixedPoint xBonus(0);
    if (pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) == 0) {
        return xBonus;
    }
    const int iPercentDamaged = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON) * 100 /
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    const Unit::Instance* pkDefendingUnit = pkDefender->GetGarrisonedUnit();
    int iStrengthReductionForDamageMod = 0;
    if (pkDefendingUnit) {
        iStrengthReductionForDamageMod =
            pkDefendingUnit->GetCombatModifiers().GetStrengthReductionForDamageModifier();
    }
    FixedPoint xPenalty = FixedPoint(0) - GetDistrictStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionForDamageMod, pkResults);
    if (xPenalty.Round() < 0 && pkResults) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_DISTRICT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(eMemberType,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    const Map::Plot::Instance* pkDefensePlot = pkDefender->GetPlot();
    const Map::Plot::Instance* pkAttackPlot = pkAttacker->GetPlot();
    xBonus += GetTerrainBonus(pkDefensePlot, pkAttackPlot, pkAttacker,
                              eCombatType, pkResults);

    const PlayerTypes defenderID = pkDefender->GetOwner();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->DefenderStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (std::shared_ptr<GameEffects::IModifier>& mod : modifiers) {
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface &&
                        playerInterface->GetPlayer()->GetID() == defenderID) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", owner);
                        pkResults->AddPreviewText(eMemberType,
                                                  ::GameCore::Combat::Member::MODIFIER,
                                                  szString);
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bde430
FixedPoint Instance::GetAttackStrengthModifier(
    const Unit::Instance* pkAttacker,
    const PlotCoord& kFromLocation,
    const Unit::Instance* pkDefender,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults,
    bool bShowDamage) {
    const Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(
        pkAttacker, pkDefender, pkMap->GetPlot(kFromLocation), eCombatType);
    const unsigned int handle = combatProposals.ProposeCombat(combat);
    FixedPoint modifier = GetAttackStrengthModifier(
        pkAttacker, kFromLocation, pkDefender, eCombatType, handle, pkResults, bShowDamage);
    combatProposals.ForgetCombat(handle);
    return modifier;
}

// Linux XP2 RVA 0x2bde530
FixedPoint Instance::GetAttackStrengthModifier(
    const Unit::Instance* pkAttacker,
    const PlotCoord&,
    const Unit::Instance* pkDefender,
    CombatTypes eCombatType,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    bool bShowDamage) {
    if (!pkAttacker || pkAttacker->IsDelayedDeath() ||
        !pkDefender || pkDefender->IsDelayedDeath()) {
        return FixedPoint(0);
    }

    FixedPoint xPenalty(0);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        const int iPercentDamaged = pkAttacker->GetDamage() * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        const int iStrengthReductionForDamageMod =
            pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier();
        xPenalty = FixedPoint(0) - GetStrengthReductionForDamage(
            iPercentDamaged, iStrengthReductionForDamageMod, -1, nullptr);
    }
    if (xPenalty.Round() < 0 && pkResults && bShowDamage) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_UNIT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    if (kPlayer.IsMajor()) {
        const int iStrengthReductionInsufficientFuel =
            pkAttacker->GetCombatModifiers().GetFuelStrengthReductionModifier();
        if (iStrengthReductionInsufficientFuel > 0) {
            xPenalty -= FixedPoint(iStrengthReductionInsufficientFuel);
            if (pkResults && bShowDamage) {
                const auto& pUnitInfo = Definitions::GetUnitDefinitions().At(
                    static_cast<uint32>(pkAttacker->GetType()));
                const auto* pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(
                    pUnitInfo->GetTypeHash());
                const auto* strategic = pUnitXP2Info
                    ? pUnitXP2Info->GetResourceReference() : nullptr;
                if (strategic) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_INSUFFICIENT_FUEL_DESC");
                    szString << iStrengthReductionInsufficientFuel;
                    szString << Localization::Lookup(strategic->GetName());
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::RESOURCES, szString);
                }
            }
        }
    }

    xPenalty += GetAmphibiousAttackPenalty(
        pkAttacker, pkDefender->GetPlot(), eCombatType, pkResults);
    FixedPoint xBonus(0);
    xBonus += GetBonusesVsOpponent(pkAttacker, pkDefender->GetOwner(), pkResults);
    xBonus += GetTerritoryBonus(pkAttacker, pkAttacker->GetPlot(), eCombatType, pkResults);
    if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
        xBonus += GetReligiousFlankingBonus(
            pkAttacker, pkAttacker->GetPlot(), pkResults);
    } else {
        xBonus += GetFlankingBonus(pkAttacker, pkAttacker->GetPlot(), eCombatType, pkResults);
    }
    xBonus += GetMiscellaneousAttackBonus(pkAttacker, pkDefender->GetOwner(), pkResults);
    xBonus += GetNumberHolyCitiesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNeighborCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNumberMilitaryPoliciesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetDiplomaticCombatBonus(pkAttacker, eCombatType, true, pkResults);
    xBonus += GetEspionageCombatBonus(
        pkAttacker, eCombatType, pkDefender->GetOwner(), true, pkResults);
    xBonus += GetCityCombatBonus(pkAttacker, pkAttacker->GetPlot(), pkResults);
    xBonus += GetAdjacentLevyBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNumberAlliesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetUnusedMovementCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetCityFriendlyCombatBonus(pkAttacker, pkAttacker->GetPlot(), pkResults);
    xBonus += GetPlayerReligionSpecificReligionCombatBonus(
        pkAttacker, eCombatType, pkResults);

    if (eCombatType == CombatTypes::COMBAT_BOMBARD &&
        pkDefender->GetDomain() == DomainTypes::DOMAIN_LAND) {
        const int iModifier =
            Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
        if (iModifier != 0) {
            xPenalty -= FixedPoint(iModifier);
            if (pkResults && bShowDamage) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_LESS_EFFECTIVE_VS_LAND_UNITS_DESC");
                szString << iModifier;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::OPPONENT, szString);
            }
        }
    } else if (eCombatType == CombatTypes::COMBAT_RANGED &&
               pkAttacker->GetDomain() == DomainTypes::DOMAIN_LAND &&
               pkDefender->GetDomain() == DomainTypes::DOMAIN_SEA) {
        const int iModifier =
            Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
        if (iModifier != 0) {
            xPenalty -= FixedPoint(iModifier);
            if (pkResults && bShowDamage) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_LESS_EFFECTIVE_VS_NAVAL_UNITS_DESC");
                szString << iModifier;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::OPPONENT, szString);
            }
        }
    }

    const PlayerTypes attackerID = pkAttacker->GetOwner();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->AttackerStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (auto modifierIt = modifiers.begin(); modifierIt != modifiers.end(); ++modifierIt) {
                std::shared_ptr<GameEffects::IModifier>& mod = *modifierIt;
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface) {
                        if (playerInterface->GetPlayer()->GetID() == attackerID) {
                            Localization::String szString =
                                gameEffects->GetTextProvider().GetTextByContext(
                                    mod, "Preview", owner);
                            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                ::GameCore::Combat::Member::MODIFIER, szString);
                        }
                    } else {
                        GameEffects::IAllianceInterface* allianceInterface =
                            owner->QueryInterface<GameEffects::IAllianceInterface>();
                        if (allianceInterface) {
                            const auto [firstPlayer, secondPlayer, allianceType] =
                                allianceInterface->GetAlliance();
                            (void)allianceType;
                            if (firstPlayer == attackerID || secondPlayer == attackerID) {
                                Localization::String szString =
                                    gameEffects->GetTextProvider().GetTextByContext(
                                        mod, "Preview", owner);
                                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                    ::GameCore::Combat::Member::MODIFIER, szString);
                            }
                        }
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bdefe0
FixedPoint Instance::GetAttackStrengthModifier(
    const District::Instance* pkAttacker,
    const Unit::Instance* pkDefender,
    CombatTypes,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    bool bShowDamage) {
    const DefenseTypes eDefenseType =
        pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0
        ? DefenseTypes::DISTRICT_DEFENSE_OUTER
        : DefenseTypes::DISTRICT_DEFENSE_GARRISON;
    const int iPercentDamaged = pkAttacker->GetDamage(eDefenseType) * 100 /
        pkAttacker->GetMaxDamage(eDefenseType);
    const Unit::Instance* pkGarrisonedUnit = pkAttacker->GetGarrisonedUnit();
    int iStrengthReductionForDamageMod = 0;
    if (pkGarrisonedUnit) {
        iStrengthReductionForDamageMod =
            pkGarrisonedUnit->GetCombatModifiers().GetStrengthReductionForDamageModifier();
    }
    FixedPoint xPenalty = FixedPoint(0) - GetDistrictStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionForDamageMod, pkResults);
    if (xPenalty.Round() < 0 && pkResults && bShowDamage) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_DISTRICT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    FixedPoint xBonus(0);
    const City::Instance* pkCity = pkAttacker->GetCity();
    if (pkCity) {
        xBonus += FixedPoint(pkCity->GetCombat().GetRangedStrikeStrengthModifier());
        if (xBonus > FixedPoint(0) && pkResults && bShowDamage) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_DISTRICT_ATTACK_BONUS");
            szString << xBonus.AsInt();
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                      ::GameCore::Combat::Member::MODIFIER, szString);
        }
    }

    const PlayerTypes attackerID = pkAttacker->GetOwner();
    GameEffects::Instance* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->AttackerStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (auto modifierIt = modifiers.begin(); modifierIt != modifiers.end(); ++modifierIt) {
                std::shared_ptr<GameEffects::IModifier>& mod = *modifierIt;
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface && playerInterface->GetPlayerId() == attackerID) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", owner);
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bdf470
FixedPoint Instance::GetAttackStrengthModifier(
    const Unit::Instance* pkAttacker,
    const PlotCoord& kFromLocation,
    const District::Instance* pkDefender,
    DefenseTypes eDefenseType,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults,
    bool bShowDamage) {
    const Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(
        pkAttacker, pkDefender, pkMap->GetPlot(kFromLocation), eCombatType);
    const unsigned int handle = combatProposals.ProposeCombat(combat);
    FixedPoint modifier = GetAttackStrengthModifier(
        pkAttacker, kFromLocation, pkDefender, eDefenseType, eCombatType,
        handle, pkResults, bShowDamage);
    combatProposals.ForgetCombat(handle);
    return modifier;
}

// Linux XP2 RVA 0x2bdf560
FixedPoint Instance::GetAttackStrengthModifier(
    const Unit::Instance* pkAttacker,
    const PlotCoord&,
    const District::Instance* pkDefender,
    DefenseTypes,
    CombatTypes eCombatType,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    bool bShowDamage) {
    FixedPoint xPenalty(0);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        const int iPercentDamaged = pkAttacker->GetDamage() * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        const int iStrengthReductionForDamageMod =
            pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier();
        xPenalty = FixedPoint(0) - GetStrengthReductionForDamage(
            iPercentDamaged, iStrengthReductionForDamageMod, -1, nullptr);
    }
    if (xPenalty.Round() < 0 && pkResults && bShowDamage) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_UNIT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    if (kPlayer.IsMajor()) {
        const int iStrengthReductionInsufficientFuel =
            pkAttacker->GetCombatModifiers().GetFuelStrengthReductionModifier();
        if (iStrengthReductionInsufficientFuel > 0) {
            xPenalty -= FixedPoint(iStrengthReductionInsufficientFuel);
            if (pkResults) {
                const auto& pUnitInfo = Definitions::GetUnitDefinitions().At(
                    static_cast<uint32>(pkAttacker->GetType()));
                const auto* pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(
                    pUnitInfo->GetTypeHash());
                const auto* strategic = pUnitXP2Info
                    ? pUnitXP2Info->GetResourceReference() : nullptr;
                if (strategic) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_INSUFFICIENT_FUEL_DESC");
                    szString << iStrengthReductionInsufficientFuel;
                    szString << Localization::Lookup(strategic->GetName());
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::RESOURCES, szString);
                }
            }
        }
    }

    xPenalty += GetAmphibiousAttackPenalty(
        pkAttacker, pkDefender->GetPlot(), eCombatType, pkResults);
    if (eCombatType == CombatTypes::COMBAT_RANGED &&
        pkAttacker->GetDomain() != DomainTypes::DOMAIN_SEA) {
        if (pkAttacker->GetCombatModifiers().GetIgnoreRangedVsDistrictPenalty()) {
            if (pkResults && bShowDamage) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_SIEGE_CANNON_UPGRADE");
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::OPPONENT, szString);
            }
        } else {
            const int iModifier = Context::Globals::GetParameters()
                ->COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER();
            xPenalty -= FixedPoint(iModifier);
            if (pkResults && bShowDamage) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_LESS_EFFECTIVE_VS_WALLS_DESC");
                szString << iModifier;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::OPPONENT, szString);
            }
        }
    }

    FixedPoint xBonus(0);
    xBonus += GetBonusesVsOpponent(pkAttacker, pkDefender->GetOwner(), pkResults);
    xBonus += GetTerritoryBonus(pkAttacker, pkDefender->GetPlot(), eCombatType, pkResults);
    xBonus += GetMiscellaneousAttackBonus(pkAttacker, pkDefender->GetOwner(), pkResults);
    xBonus += GetNumberHolyCitiesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNeighborCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNumberMilitaryPoliciesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetDiplomaticCombatBonus(pkAttacker, eCombatType, true, pkResults);
    xBonus += GetEspionageCombatBonus(
        pkAttacker, eCombatType, pkDefender->GetOwner(), true, pkResults);
    xBonus += GetAdjacentLevyBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNumberAlliesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetUnusedMovementCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetCityFriendlyCombatBonus(pkAttacker, pkDefender->GetPlot(), pkResults);
    xBonus += GetGovernorAgainstDistrictCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetPlayerReligionSpecificReligionCombatBonus(
        pkAttacker, eCombatType, pkResults);

    const PlayerTypes attackerID = pkAttacker->GetOwner();
    GameEffects::Instance* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->AttackerStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (auto modifierIt = modifiers.begin(); modifierIt != modifiers.end(); ++modifierIt) {
                std::shared_ptr<GameEffects::IModifier>& mod = *modifierIt;
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface && playerInterface->GetPlayerId() == attackerID) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", owner);
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bde350
FixedPoint Instance::GetGovernorAgainstDistrictCombatBonus(
    const Unit::Instance* pkCombatant, CombatTypes, ::GameCore::Combat::Results* pkResults) {
    if (pkCombatant->GetReligion().GetReligiousStrength() > 0) return FixedPoint(0);
    if (!pkCombatant) return FixedPoint(0);
    if (pkCombatant->GetCombatModifiers().GetCombatBonusAgainstDistrict() <= 0) {
        return FixedPoint(0);
    }
    int iCombat = pkCombatant->GetCombatModifiers().GetCombatBonusAgainstDistrict();
    Localization::String szString = Localization::Lookup(
        "LOC_COMBAT_PREVIEW_CITY_GOVERNOR_ATTACK_DISTRICT_COMBAT_BONUS");
    szString << iCombat;
    if (pkResults) {
        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                  ::GameCore::Combat::Member::MODIFIER, szString);
    }
    return FixedPoint(iCombat);
}

// Linux XP2 RVA 0x2bde220
FixedPoint Instance::GetAmphibiousAttackPenalty(
    const Unit::Instance* pkAttacker,
    const Map::Plot::Instance* pkDefensePlot,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    const DomainTypes eAttackerDomain = pkAttacker->GetDomain();
    if (!pkAttacker) return xReturnValue;
    if (eAttackerDomain == DomainTypes::DOMAIN_AIR) return xReturnValue;
    if (!pkAttacker->IsEmbarked()) return xReturnValue;
    const bool bCanFightWhileEmbarked =
        pkAttacker->GetCombatModifiers().CanFightWhileEmbarked();
    if (eCombatType == CombatTypes::COMBAT_MELEE && !bCanFightWhileEmbarked) {
        const bool bCanIgnoreShores = pkAttacker->GetMovementModifiers().CanIgnoreShores();
        if (pkDefensePlot && !bCanIgnoreShores && pkDefensePlot->IsCoastalLand(-1)) {
            xReturnValue = FixedPoint(
                Context::Globals::GetParameters()->COMBAT_AMPHIBIOUS_ATTACK_PENALTY());
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_AMPHIBIOUS_ATTACK_PENALTY");
                szString << xReturnValue.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                          ::GameCore::Combat::Member::TERRAIN, szString);
            }
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bda490
FixedPoint Instance::GetStrengthReductionForDamage(int iPercentDamaged,
                                                    int iStrengthReductionModifier,
                                                    int iReduction,
                                                    ::GameCore::Combat::Results*) {
    if (iReduction < 0) {
        iReduction = Context::Globals::GetParameters()->COMBAT_WOUNDED_DAMAGE_MULTIPLIER();
    }
    FixedPoint xWoundedDamageMultiplier(iReduction);
    {
        FixedPoint xPercentDamaged(static_cast<float>(iStrengthReductionModifier) * 0.01f);
        FixedPoint xReduction = xWoundedDamageMultiplier * xPercentDamaged;
        xWoundedDamageMultiplier -= xReduction;
    }
    return FixedPoint(static_cast<float>(iPercentDamaged) * 0.01f) * xWoundedDamageMultiplier;
}

// Linux XP2 RVA 0x2bdd140
FixedPoint Instance::GetDistrictStrengthReductionForDamage(
    int iPercentDamaged, int iStrengthReductionModifier, ::GameCore::Combat::Results* pkResults) {
    return GetStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionModifier,
        Context::Globals::GetParameters()->COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER(), pkResults);
}

// Linux XP2 RVA 0x2bde1a0
FixedPoint Instance::GetPopulationDefenseBoost(int iPopulation) {
    FixedPoint xReturnValue(0);
    int iPopulationPerStrengthBoost =
        Context::Globals::GetParameters()->COMBAT_POPULATION_PER_STRENGTH();
    if (iPopulationPerStrengthBoost != 0) {
        xReturnValue = iPopulation;
        xReturnValue = ::ceilf(
            (xReturnValue / FixedPoint(iPopulationPerStrengthBoost)).AsFloat());
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2bd9100
bool Instance::CanBypassOuterDefenses(const District::Instance* pkDistrict,
                                      const Unit::Instance* pkUnit) {
    const auto* pkUnitDefinition = Definitions::GetUnitDefinitions().Find(
        static_cast<uint32_t>(pkUnit->GetType()));
    const auto* pkPromotionClass = pkUnitDefinition->GetPromotionClassReference();
    const UnitPromotionClassTypes ePromotionClass = pkPromotionClass
        ? static_cast<UnitPromotionClassTypes>(pkPromotionClass->GetTypeHash())
        : UnitPromotionClassTypes::NO_PROMOTION_CLASS;
    const PlayerTypes eUnitOwner = pkUnit->GetOwner();
    const auto hasBypassWalls = [ePromotionClass](const Unit::Instance* pkCandidate) {
        if (!pkCandidate) return false;
        if (pkCandidate->GetCombatModifiers().IsBypassWalls()) return true;
        return pkCandidate->HasBypassWallsPromotionClass(ePromotionClass);
    };
    return TestAdjacentEnemyUnits(pkDistrict, eUnitOwner, hasBypassWalls);
}

// Linux XP2 RVA 0x2bd91a0
bool Instance::CanAttackTarget(const Unit::Instance* pkAttacker,
                               const District::Instance* pkDefender,
                               CombatTypes eCombatType) {
    if (!pkAttacker->IsCombat()) return false;
    if (pkAttacker->GetOwner() == pkDefender->GetOwner()) return false;
    if (pkAttacker->IsEmbarked() && !pkAttacker->GetCombatModifiers().CanFightWhileEmbarked()) {
        const DomainTypes eAttackerDomain = pkAttacker->GetDomain();
        if (eCombatType != CombatTypes::COMBAT_MELEE && eAttackerDomain != DomainTypes::DOMAIN_AIR) {
            return false;
        }
    }
    if (!pkAttacker->GetCanAttackAfterMoving() && pkAttacker->HasMoved()) return false;
    return CanAttackTarget(pkAttacker->GetOwner(), pkDefender, eCombatType);
}


// Linux XP2 RVA 0x2be05b0
bool Instance::CanAttackTarget(const District::Instance* pkAttacker,
                               const Unit::Instance* pkDefender,
                               CombatTypes) {
    if (!pkAttacker || !pkDefender || !pkAttacker->CanAttack()) return false;
    if (pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) return false;
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_CIVILIAN) return false;
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) return false;
    return CanAttackPlayer(pkAttacker->GetOwner(), pkDefender->GetOwner(), CombatTypes::NO_COMBAT);
}

// Linux XP2 RVA 0x2be0630
bool Instance::CanAttackTarget(PlayerTypes eAttacker,
                               const Unit::Instance* pkDefender,
                               CombatTypes) {
    if (eAttacker == PlayerTypes::NO_PLAYER || !pkDefender) return false;
    return CanAttackPlayer(eAttacker, pkDefender->GetOwner(), CombatTypes::NO_COMBAT);
}

// Linux XP2 RVA 0x2be0660
bool Instance::CanAttackPlot(const Unit::Instance* pkAttacker,
                             const Map::Plot::Instance* pkPlot) {
    if (!pkAttacker || !pkPlot) return false;
    if (pkPlot->GetOwner() == PlayerTypes::NO_PLAYER) return false;
    if (pkPlot->GetOwner() == pkAttacker->GetOwner()) return false;
    if (pkPlot->IsImpassable()) return false;
    return CanAttackPlayer(pkAttacker->GetOwner(), pkPlot->GetOwner(), CombatTypes::NO_COMBAT);
}


// Linux XP2 RVA 0x2be06d0
bool Instance::CanCapture(const Unit::Instance* pkAttacker, const District::Instance*) {
    int iCombat = pkAttacker->GetRangedCombat();
    if (iCombat > pkAttacker->GetCombat(false)) return false;
    iCombat = pkAttacker->GetBombardCombat();
    return iCombat <= pkAttacker->GetCombat(false);
}

// Linux XP2 RVA 0x2be0720
bool Instance::CanAttackDomain(const Unit::Instance* pkAttacker, DomainTypes eDomain, uint) {
    if (eDomain != DomainTypes::DOMAIN_AIR) return true;
    const bool bAttackerIsBomber = pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR;
    if (!bAttackerIsBomber) return false;
    return pkAttacker->GetBombardCombat() <= pkAttacker->GetRangedCombat();
}


// Linux XP2 RVA 0x2bd9260
bool Instance::CanMeleeAttackOuterDefenses(const District::Instance* pkDistrict,
                                           const Unit::Instance* pkUnit) {
    const auto* pkUnitDefinition = Definitions::GetUnitDefinitions().Find(
        static_cast<uint32_t>(pkUnit->GetType()));
    const auto* pkPromotionClass = pkUnitDefinition->GetPromotionClassReference();
    const UnitPromotionClassTypes ePromotionClass = pkPromotionClass
        ? static_cast<UnitPromotionClassTypes>(pkPromotionClass->GetTypeHash())
        : UnitPromotionClassTypes::NO_PROMOTION_CLASS;
    const PlayerTypes eUnitOwner = pkUnit->GetOwner();
    const auto canAttackWalls = [ePromotionClass](const Unit::Instance* pkCandidate) {
        if (!pkCandidate) return false;
        if (pkCandidate->GetCombatModifiers().IsEnableWallAttack()) return true;
        return pkCandidate->HasEnableWallAttackPromotionClass(ePromotionClass);
    };
    return TestAdjacentEnemyUnits(pkDistrict, eUnitOwner, canAttackWalls);
}

// Linux XP2 RVA 0x2be0e50
bool Instance::CanWMDStrikePlayer(PlayerTypes eAttackingPlayer, PlayerTypes eDefendingPlayer) {
    return CanAttackPlayer(eAttackingPlayer, eDefendingPlayer, CombatTypes::NO_COMBAT);
}


// Linux XP2 RVA 0x2be0aa0
bool Instance::CanPillage(const Unit::Instance* pkAttacker) {
    if (!pkAttacker->IsCombat()) return false;
    if (pkAttacker->IsEmbarked() && !pkAttacker->GetCombatModifiers().CanFightWhileEmbarked()) return false;
    return pkAttacker->GetDomain() != DomainTypes::DOMAIN_AIR;
}

// Linux XP2 RVA 0x2be0af0
bool Instance::CanAirPillage(const Unit::Instance* pkAttacker,
                             int iInitialDamage,
                             const PlotCoord& kLocation) {
    if (!pkAttacker->IsCombat()) return false;
    if (pkAttacker->GetDomain() != DomainTypes::DOMAIN_AIR) return false;
    if (pkAttacker->GetBombardCombat() <= 0) return false;
    if (pkAttacker->GetBombardCombat() <= pkAttacker->GetRangedCombat()) return false;
    const bool bAdvancedPillaging = pkAttacker->GetCombatModifiers().GetAdvancedPillaging();
    const int iMinHealthPercent = bAdvancedPillaging
        ? Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE()
        : Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE();
    const int iMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    if (iMaxHitPoints > 0) {
        const int iPercentDamaged = (pkAttacker->GetDamage() + iInitialDamage) * 100 / iMaxHitPoints;
        if (100 - iPercentDamaged < iMinHealthPercent) return false;
    }
    const PlayerTypes eAttackingPlayer = pkAttacker->GetOwner();
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
    const Player::Diplomacy& kPlayerDiplomacy = kPlayer.GetDiplomacy();
    (void)kPlayerDiplomacy;
    const Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(kLocation);
    if (!targetPlot || targetPlot->GetOwner() == eAttackingPlayer) return false;
    const auto* pkDistrict = City::CManager::GetDistrictAt(kLocation);
    if (pkDistrict && pkDistrict->IsComplete() && !pkDistrict->GetDefinition()->IsInternalOnly() &&
        CanAttackPlayer(eAttackingPlayer, pkDistrict->GetOwner(), CombatTypes::NO_COMBAT)) {
        return true;
    }
    const ImprovementTypes eImprovement = targetPlot->GetImprovementType();
    if (eImprovement == ImprovementTypes::NO_IMPROVEMENT || targetPlot->IsImprovementPillaged() ||
        targetPlot->GetImprovementOwner() == eAttackingPlayer || targetPlot->IsImpassable()) {
        return false;
    }
    bool bCanAirPillage = false;
    if (CanAttackPlayer(eAttackingPlayer, targetPlot->GetImprovementOwner(), CombatTypes::NO_COMBAT)) {
        bCanAirPillage = true;
    }
    return bCanAirPillage;
}

// Linux XP2 RVA 0x2be0d80
bool Instance::CanUseWMD(const Unit::Instance* pkUnit, ::GameCore::Combat::Results* pkResults) {
    bool bCanUseWMD = pkUnit->GetDefinition()->IsWMDCapable();
    if (!bCanUseWMD) bCanUseWMD = pkUnit->HasAbility(UnitAbilityTypes::ABILITY_WMD_STRIKE);
    if (pkResults && !bCanUseWMD) pkResults->SetWMDStatus(WMD_FAIL_NOT_CAPABLE);
    return bCanUseWMD;
}

// Linux XP2 RVA 0x2be0dd0
bool Instance::CanDeployWMD(const District::Instance* pkAttacker,
                            int iInitialDamage,
                            ::GameCore::Combat::Results* pkResults) {
    bool bCanDeployWMD = false;
    if (pkAttacker) {
        const int iMinHealthPercent = Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE();
        const int iMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        if (100 - iInitialDamage >= iMinHealthPercent || iMaxHitPoints <= 0) {
            bCanDeployWMD = true;
            if (pkResults) pkResults->SetWMDStatus(WMD_OK);
        } else if (pkResults) {
            pkResults->SetWMDStatus(WMD_FAIL_ATTACKER_LOW_HEALTH);
        }
    } else if (pkResults) {
        pkResults->SetWMDStatus(WMD_FAIL_NO_ATTACKER);
    }
    return bCanDeployWMD;
}

// Linux XP2 RVA 0x2be0cb0
bool Instance::CanDeployWMD(const Unit::Instance* pkAttacker,
                            int iInitialDamage,
                            ::GameCore::Combat::Results* pkResults) {
    bool bCanDeployWMD = false;
    if (pkAttacker) {
        if (CanUseWMD(pkAttacker, nullptr)) {
            const bool bAdvancedPillaging = pkAttacker->GetCombatModifiers().GetAdvancedPillaging();
            const int iMinHealthPercent = bAdvancedPillaging
                ? Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE()
                : Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE();
            const int iMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            if (iMaxHitPoints <= 0 ||
                100 - ((pkAttacker->GetDamage() + iInitialDamage) * 100 / iMaxHitPoints) >= iMinHealthPercent) {
                bCanDeployWMD = true;
                if (pkResults) pkResults->SetWMDStatus(WMD_OK);
            } else if (pkResults) {
                pkResults->SetWMDStatus(WMD_FAIL_ATTACKER_LOW_HEALTH);
            }
        } else if (pkResults) {
            pkResults->SetWMDStatus(WMD_FAIL_NOT_CAPABLE);
        }
    } else if (pkResults) {
        pkResults->SetWMDStatus(WMD_FAIL_NO_ATTACKER);
    }
    return bCanDeployWMD;
}

// Linux XP2 RVA 0x2be0e60
bool Instance::CanWMDStrikePlot(PlayerTypes eAttacker,
                                WMDTypes eWMD,
                                const Map::Plot::Instance* pkPlot) {
    if (eAttacker == PlayerTypes::NO_PLAYER || !pkPlot) return false;
    const Player::Diplomacy& kPlayerDiplomacy = Context::Globals::GetPlayer(eAttacker).GetDiplomacy();
    (void)kPlayerDiplomacy;
    bool bCanStrike = true;
    const auto checkPlot = [this, eAttacker, &bCanStrike](const Map::Plot::Instance* pkTarget) {
        const PlayerTypes eOwner = pkTarget->GetOwner();
        if (eOwner != PlayerTypes::NO_PLAYER && eOwner != eAttacker &&
            !CanWMDStrikePlayer(eAttacker, eOwner)) {
            bCanStrike = false;
            return;
        }
        if (pkTarget->GetUnitCount() <= 0) return;
        const auto& kUnitIDs = ::GameCore::Map::GetInstance().GetUnits().GetUnits(pkTarget->GetLocation());
        for (auto unitIt = kUnitIDs.begin(); unitIt != kUnitIDs.end(); ++unitIt) {
            Player::ComponentID kUnitID(*unitIt);
            const Unit::Instance* pkUnit = Unit::CManager::GetUnit(kUnitID);
            if (pkUnit && pkUnit->GetOwner() != eAttacker &&
                !CanWMDStrikePlayer(eAttacker, pkUnit->GetOwner())) {
                bCanStrike = false;
            }
        }
    };
    checkPlot(pkPlot);
    if (!bCanStrike) return false;
    if (const auto* pkWMDDefinition = Definitions::GetWMDDefinitions().At(static_cast<uint32>(eWMD))) {
        ::GameCore::Map::GetInstance().IterateRing(
            pkPlot->GetLocation(), pkWMDDefinition->GetBlastRadius(), checkPlot);
    }
    return bCanStrike;
}

// Linux XP2 RVA 0x2be1ab0
void Instance::CheckForSiegeNear(PlotCoord kLocation, PlayerTypes eBesiegingPlayer) {
    Map::IInstance* pkMap = Context::Globals::EditMap();
    const auto checkPlot = [eBesiegingPlayer, pkMap, iRange = 3, &kLocation](
        const Map::Plot::Instance* pkPlot) {
        const PlotCoord kPlotLocation = pkPlot->GetLocation();
        if (kPlotLocation == kLocation) return;
        if (pkMap->GetPlotDistance(kLocation, kPlotLocation) > iRange) return;
        if (pkPlot->GetOwner() == PlayerTypes::NO_PLAYER) return;
        if (!pkPlot->IsCity()) return;
        if (pkPlot->GetOwner() == eBesiegingPlayer) return;
        const Player::ComponentID kDistrictID = pkPlot->GetCityAttributes().GetDistrict();
        if (!kDistrictID.IsValid()) return;
        District::Instance* pkDistrict = City::CManager::EditDistrict(kDistrictID);
        pkDistrict->SetSiegeStatus(pkDistrict->IsBesieged());
    };
    pkMap->IterateNeighbors(kLocation, 3, checkPlot);
}

// Linux XP2 RVA 0x2be10c0
int Instance::GetCaptureChance(Unit::Instance* pUnit, Unit::Instance* pCapturingUnit) {
    int iCaptureChance = 0;
    int iAttackingStrength = pCapturingUnit->GetCombat(false);
    if (pCapturingUnit->GetRangedCombat() > iAttackingStrength) {
        iAttackingStrength = pCapturingUnit->GetRangedCombat();
    }
    if (pCapturingUnit->GetBombardCombat() > iAttackingStrength) {
        iAttackingStrength = pCapturingUnit->GetBombardCombat();
    }
    FixedPoint xCombatStrengthDifference = FixedPoint(iAttackingStrength) -
        FixedPoint(pUnit->GetCombat(false));
    FixedPoint xCaptureModifier(Context::Globals::GetParameters()->COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE());
    FixedPoint xZero(0);
    if (xCaptureModifier > xZero) {
        FixedPoint xBonusChance = FixedPoint(50) * (xCombatStrengthDifference / xCaptureModifier);
        const int iBonusChance = xBonusChance.AsInt();
        iCaptureChance = 100;
        if (iBonusChance <= 50) {
            iCaptureChance = std::max(iBonusChance + 50, 0);
        }
    }
    return iCaptureChance;
}

} // namespace GameCore::Rules::Combat
