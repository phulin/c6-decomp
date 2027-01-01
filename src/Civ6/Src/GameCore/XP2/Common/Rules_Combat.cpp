#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include <climits>
#include <cmath>
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Combat_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bd88b0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0x8256dbe1) return true;
    return false;
}

// Linux XP2 RVA 0x2bd88d0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x8256dbe1;
}

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd8820
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(XP2\Common\Rules_Combat.cpp)", "XP2/Common/Rules_Combat.cpp"),
            68, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd88a0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd8910
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd8930
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd8950
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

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
    const float fComputedDamage = Platform::floor(
        static_cast<float>(iRtnValue) *
        Platform::exp((kParams.xPowerScaling * xStrengthDifference).AsFloat()) + 0.5f);
    iRtnValue = static_cast<int>(fComputedDamage);

    if (kParams.eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON && !kParams.bBypassDefenses) {
        FixedPoint xMitigatedDamage(0);
        FixedPoint xOuterDefenseHitPoints =
            FixedPoint(kParams.iOuterDefenseMaxHitPoints) - FixedPoint(kParams.iOuterDefenseDamage);
        if (xOuterDefenseHitPoints > FixedPoint(0) && kParams.iOuterDefenseMaxHitPoints > 0) {
            xMitigatedDamage = FixedPoint(iRtnValue) *
                (xOuterDefenseHitPoints / FixedPoint(kParams.iOuterDefenseMaxHitPoints));
        }
        iRtnValue -= xMitigatedDamage.AsInt();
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
    kParams.xDefenderStrength = xDefenderStrength;
    kParams.xAttackerStrength = xAttackerStrength;
    kParams.bUseAverage = bUseAverage;
    kParams.iOuterDefenseDamage = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);
    kParams.iOuterDefenseMaxHitPoints = pkDefender->GetMaxDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);
    kParams.eDefenseType = eDefenseType;
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());

    int iUrbanDefenses = 0;
    bool bPreventBypassOuterDefenses = false;
    bool bPreventMeleeAttackOuterDefenses = false;
    if (pkDefender->GetOwner() != PlayerTypes::NO_PLAYER) {
        if (kPlayer.IsFreeCities()) {
            if (pkDefender->IsDefensible()) {
                const City::Instance* pkCity = pkDefender->GetCity();
                const FreeCities::Manager& kManager = FreeCities::Manager::Get();
                const FreeCities::Instance* pkFreeCity = kManager.GetFreeCityAt(pkCity->GetLocation());
                if (pkFreeCity) iUrbanDefenses = pkFreeCity->GetUrbanDefenses();
            }
        } else {
            iUrbanDefenses = kPlayer.GetCities().GetCityUrbanDefenses();
        }

        if (pkDefender->IsDefensible()) {
            const City::Instance* pkCity = pkDefender->GetCity();
            if (pkCity) {
                bPreventBypassOuterDefenses = pkCity->GetPreventBypassOuterDefenses();
                bPreventMeleeAttackOuterDefenses = pkCity->GetPreventMeleeAttackOuterDefenses();
            }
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
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_OUTER && iDamage > 0) {
        int iPercentToDefenses = 0;
        bool bWholeGamePromotionClass = false;
        bool bWholeGameSameReligion = false;
        if (pkAttacker->GetOwner() != PlayerTypes::NO_PLAYER) {
            const Player::Instance& kAttackingPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
            const auto& unitDefs = Definitions::GetUnitDefinitions();
            const auto* classRef = unitDefs.Find(static_cast<uint32>(pkAttacker->GetType()))
                ->GetPromotionClassReference();
            if (classRef) {
                const auto ePromotionClass = static_cast<UnitPromotionClassTypes>(classRef->GetCollectionIndex());
                bWholeGamePromotionClass =
                    kAttackingPlayer.GetUnits().GetEnableWallAttackWholeGamePromotionClass(ePromotionClass);
            }

            const City::Instance* pkCity = pkDefender->GetCity();
            if (pkCity) {
                if (kAttackingPlayer.GetReligion().GetEnableWallAttackWholeGameSameReligion() ||
                    kAttackingPlayer.GetReligion().GetEnableWallAttackWholeGameSameReligionPromotionClass(
                        static_cast<UnitPromotionClassTypes>(pkAttacker->GetDefinition()->GetPromotionClassHash()))) {
                    bWholeGameSameReligion = kAttackingPlayer.GetReligion().GetReligionTypeCreated() ==
                        pkCity->GetReligion().GetMajorityReligion();
                }
            }
        }

        switch (eCombatType) {
        case CombatTypes::COMBAT_MELEE:
            if ((iUrbanDefenses == 0 && !bPreventMeleeAttackOuterDefenses &&
                 CanMeleeAttackOuterDefenses(pkDefender, pkAttacker)) ||
                bWholeGamePromotionClass || bWholeGameSameReligion) {
                iPercentToDefenses =
                    Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD();
            } else {
                iPercentToDefenses =
                    Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE();
            }
            break;
        case CombatTypes::COMBAT_RANGED:
            iPercentToDefenses = Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED();
            if (pkAttacker->GetCombatModifiers().GetIgnoreRangedVsDistrictPenalty()) {
                iPercentToDefenses =
                    Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD();
            }
            break;
        case CombatTypes::COMBAT_BOMBARD:
            iPercentToDefenses = Context::Globals::GetParameters()->COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD();
            break;
        default:
            break;
        }
        iDamage = iDamage * iPercentToDefenses / 100;
    }
    return iDamage;
}

// Linux XP2 RVA 0x2bd93b0
int Instance::CalculateExperienceEarned(bool bComputeForAttacker,
                                        const Unit::Instance* pkAttacker,
                                        const Unit::Instance* pkDefender,
                                        CombatTypes eCombatType,
                                        CombatVersusTypes eVersusType,
                                        bool bDefeated,
                                        PlayerTypes eDefendingPlayer) {
    if (bComputeForAttacker && (!pkAttacker || !pkAttacker->GetExperience().CanEarnExperience(pkDefender)))
        return 0;
    if (!bComputeForAttacker &&
        (!pkDefender || !pkDefender->GetExperience().CanEarnExperience(pkAttacker) || !pkDefender->IsCombat()))
        return 0;

    if (pkAttacker) {
        if (pkDefender) {
            if (pkDefender->GetOwner() != PlayerTypes::NO_PLAYER) {
                const Player::Instance& kAttackingPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
                const Player::Instance& kDefendingPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
                const int iMaxBarbLevel = Context::Globals::GetParameters()->EXPERIENCE_MAX_BARB_LEVEL();
                const int iMaxPromotedExperienceFromBarbs =
                    Context::Globals::GetParameters()->EXPERIENCE_BARB_SOFT_CAP();
                if (bComputeForAttacker && (kDefendingPlayer.IsBarbarian() || kDefendingPlayer.IsFreeCities())) {
                    if (
#ifdef _WIN32
                        !pkAttacker->GetCombatModifiers().m_bNoBarbXPLimit &&
#endif
                        pkAttacker->GetExperience().GetLevel() >= iMaxBarbLevel)
                        return iMaxPromotedExperienceFromBarbs;
                } else if (!bComputeForAttacker && (kAttackingPlayer.IsBarbarian() || kAttackingPlayer.IsFreeCities())) {
                    if (
#ifdef _WIN32
                        !pkDefender->GetCombatModifiers().m_bNoBarbXPLimit &&
#endif
                        pkDefender->GetExperience().GetLevel() >= iMaxBarbLevel)
                        return iMaxPromotedExperienceFromBarbs;
                }
            }
        }
    }

    const FixedPoint xAttackerModifier = pkAttacker
        ? pkAttacker->GetExperience().GetExperienceModifier(true)
        : FixedPoint(1);
    if (eVersusType == CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT) {
        return Context::Globals::GetParameters()->EXPERIENCE_DISTRICT_VS_UNIT();
    } else if (eVersusType == CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT) {
        bool bAttackingFreeCity = false;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER) {
            const Player::Instance& kDefendingPlayer = Context::Globals::GetPlayer(eDefendingPlayer);
            if (kDefendingPlayer.IsFreeCities()) bAttackingFreeCity = true;
        }
        int iVsDistrictXP = 0;
        if (bDefeated) {
            if (bAttackingFreeCity) {
                const int iMaxBarbLevel =
                    Context::Globals::GetParameters()->EXPERIENCE_MAX_BARB_LEVEL();
#ifndef _MSC_VER
                if (pkAttacker && pkAttacker->GetExperience().GetLevel() >= iMaxBarbLevel) {
#else
                if (pkAttacker->GetExperience().GetLevel() >= iMaxBarbLevel) {
#endif
                    iVsDistrictXP =
                        Context::Globals::GetParameters()->EXPERIENCE_BARB_SOFT_CAP();
                } else {
                    iVsDistrictXP =
                        Context::Globals::GetParameters()->EXPERIENCE_CITY_CAPTURED();
                }
            } else {
                iVsDistrictXP =
                    Context::Globals::GetParameters()->EXPERIENCE_CITY_CAPTURED();
            }
        } else {
            if (bAttackingFreeCity) {
                const int iMaxBarbLevel =
                    Context::Globals::GetParameters()->EXPERIENCE_MAX_BARB_LEVEL();
#ifndef _MSC_VER
                if (pkAttacker && pkAttacker->GetExperience().GetLevel() >= iMaxBarbLevel) {
#else
                if (pkAttacker->GetExperience().GetLevel() >= iMaxBarbLevel) {
#endif
                    iVsDistrictXP =
                        Context::Globals::GetParameters()->EXPERIENCE_BARB_SOFT_CAP();
                } else {
                    iVsDistrictXP = Context::Globals::GetParameters()
                        ->EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED();
                }
            } else {
                iVsDistrictXP = Context::Globals::GetParameters()
                    ->EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED();
            }
        }
        if (bComputeForAttacker) {
            return (FixedPoint(iVsDistrictXP) * xAttackerModifier).Ceil();
        }
    }

    if (pkAttacker == nullptr || pkDefender == nullptr) return 0;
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
        iExperience = (xAttackerBonus + xRanged + xDefeated * xDefenderStrength / xAttackerStrength).Ceil();
        iExperience = (FixedPoint(iExperience) * xAttackerModifier).Ceil();
    } else {
        iExperience = (xRanged + xDefeated * xAttackerStrength / xDefenderStrength).Ceil();
        iExperience = (FixedPoint(iExperience) * xDefenderModifier).Ceil();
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
    int iMovement = INT_MAX;
    const int iAdvancedCostalRaidMovement = Context::Globals::GetParameters()->COASTAL_RAID_ADVANCED_MOVEMENT_COST();
    const int iAdvancedPillageMovement = Context::Globals::GetParameters()->PILLAGE_ADVANCED_MOVEMENT_COST();
    const int iPillageMovement = Context::Globals::GetParameters()->PILLAGE_MOVEMENT_COST();
    if (unit->GetCombatModifiers().GetAdvancedCoastalRaid() && iAdvancedCostalRaidMovement < iMovement) {
        iMovement = iAdvancedCostalRaidMovement;
    }
    if (unit->GetCombatModifiers().GetAdvancedPillaging() && iAdvancedPillageMovement < iMovement) {
        iMovement = iAdvancedPillageMovement;
    }
    if (iPillageMovement < iMovement) {
        iMovement = iPillageMovement;
    }
    if (iMovement == INT_MAX) {
        iMovement = unit->GetMaxMoves();
    }
    return iMovement;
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
        iProgress = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                             pkPlayer->GetCulture().GetPercentCompleteAllCivics());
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
        iProgress = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                             pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        iPlunder = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iPlunder,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, pkPlayer);
    }
    return Rules::Economic::Get().AdjustForGameSpeed(iPlunder);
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
        iProgress = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                             pkPlayer->GetCulture().GetPercentCompleteAllCivics());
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
    if (pkAttacker != nullptr && pNewUnit != nullptr) {
        if (pkAttacker->GetReligion().GetReligionType() == pNewUnit->GetReligion().GetReligionType())
            return false;
    }
    if (pExistingUnit == nullptr) return true;
    if (pNewUnit == nullptr) return false;
    FixedPoint xNewUnitStrength;
    FixedPoint xExistingUnitStrength;
    if (pkAttacker != nullptr) {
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
    int iOuterDamage = pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
    if (iOuterDamage != pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER)) {
        if (!CanBypassOuterDefenses(pkDefender, pkAttacker))
            return DefenseTypes::DISTRICT_DEFENSE_OUTER;
    }
    return DefenseTypes::DISTRICT_DEFENSE_GARRISON;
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
#ifdef _MSC_VER
    if (!pkAttacker) return false;
    if (!pkDefender) return false;
#endif
    bool bCanAttack = false;
    if (!pkAttacker->GetCanAttackAfterMoving() && pkAttacker->HasMoved()) return false;
    if (pkAttacker->GetReligion().GetReligiousStrength() > 0) {
        if (eCombatType == CombatTypes::COMBAT_RELIGIOUS)
            return pkDefender->GetReligion().GetReligiousStrength() > 0;
    }
    if (pkAttacker->IsCombat()) {
        if (!pkAttacker->GetDefinition()->IsCanTargetAir() &&
            pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) return false;
        if (eCombatType == CombatTypes::COMBAT_MELEE) {
            if (pkAttacker->GetRangedCombat() < pkAttacker->GetCombat(false) &&
                pkAttacker->GetBombardCombat() < pkAttacker->GetCombat(false)) {
                if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_LAND && pkDefender->IsEmbarked())
                    return false;
                if (pkAttacker->GetDomain() == pkDefender->GetDomain()) {
                    bCanAttack = true;
                } else {
                    if (pkDefender->IsEmbarked()) bCanAttack = true;
                }
            }
        } else if (eCombatType == CombatTypes::COMBAT_RANGED || eCombatType == CombatTypes::COMBAT_BOMBARD) {
            if (pkAttacker->GetRangedCombat() > 0 || pkAttacker->GetBombardCombat() > 0) {
                if (pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN &&
                    pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_SUPPORT) {
                    bCanAttack = true;
                }
                if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT ||
                    pkDefender->IsEmbarked()) {
                    if (pkAttacker->GetCombatModifiers().CanBypassCombatUnits()) bCanAttack = true;
                }
                if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT &&
                    pkDefender->GetCombat(true) != 0 && pkDefender->GetFormationUnitCount() == 1) {
                    bCanAttack = true;
                }
            }
        } else if (eCombatType == CombatTypes::COMBAT_AIR) {
            if (pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) {
                bCanAttack = true;
            } else if (pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
                if (pkAttacker->GetBombardCombat() > 0 || pkAttacker->GetRangedCombat() > 0)
                    bCanAttack = true;
            }
        }
    }
    if (bCanAttack) return CanAttackPlayer(pkAttacker->GetOwner(), pkDefender->GetOwner(), eCombatType);
    return false;
}

// Linux XP2 RVA 0x2be11f0
bool Instance::CanFightWhileEmbarked(const Unit::Instance* pkUnit, CombatTypes eCombat) {
    if ((eCombat == CombatTypes::COMBAT_RANGED || eCombat == CombatTypes::COMBAT_BOMBARD) &&
        pkUnit->GetDomain() == DomainTypes::DOMAIN_LAND && pkUnit->IsEmbarked() && pkUnit->IsEmbarked()) {
        if (!pkUnit->GetCombatModifiers().CanFightWhileEmbarked()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2be1250
bool Instance::AreRivalUnits(const Unit::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    if (pkAttacker->GetOwner() != pkDefender->GetOwner()) {
        if (pkAttacker->GetReligion().GetReligiousStrength() > 0) {
            if (pkDefender->GetReligion().GetReligiousStrength() > 0) {
                if (pkAttacker->GetReligion().GetReligionType() != pkDefender->GetReligion().GetReligionType()) {
                    if (pkAttacker->GetOwner() != pkDefender->GetOwner()) {
                        if (!Rules::Players::Get().AreOnSameTeam(pkAttacker->GetOwner(), pkDefender->GetOwner()))
                            return true;
                    }
                }
            }
        }
    }
    return false;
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

// Linux XP2 RVA 0x2be1410
bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
                            const Unit::ConstInstanceArray& kCompareList) {
    Unit::ConstInstanceArray kFormationUnits;
    if (pkFormation->GetUnits(&kFormationUnits)) {
        for (const Unit::Instance* pkFormationUnit : kFormationUnits) {
            for (const Unit::Instance* pkCompareUnit : kCompareList) {
                if (AreRivalUnits(pkFormationUnit, pkCompareUnit)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be14e0
bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
                            const Unit::ConstInstanceArray& kCompareList,
                            bool* pbIsCombat) {
    bool bResult = false;
    if (pbIsCombat) *pbIsCombat = false;
    Unit::ConstInstanceArray kFormationUnits;
    if (pkFormation->GetUnits(&kFormationUnits)) {
        for (const Unit::Instance* pkFormationUnit : kFormationUnits) {
            for (const Unit::Instance* pkCompareUnit : kCompareList) {
                if (AreRivalUnits(pkFormationUnit, pkCompareUnit)) {
                    bResult = true;
                    if (pbIsCombat) *pbIsCombat |= true;
                }
            }
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2be16c0
bool Instance::HasEnemyUnit(PlayerTypes ePlayer, const Unit::ConstInstanceArray& kCompareList) {
    const Player::Instance* pkPlayer = Player::Manager::Get().GetValidPlayer(ePlayer);
    if (pkPlayer) {
        const Player::Diplomacy& kDiplomacy = pkPlayer->GetDiplomacy();
        for (const Unit::Instance* pkUnit : kCompareList) {
            for (const Unit::Instance* pkCompareUnit : kCompareList) {
                if (kDiplomacy.IsAtWarWith(pkCompareUnit->GetOwner())) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be1780
bool Instance::HasEnemyUnit(PlayerTypes ePlayer,
                            const Unit::ConstInstanceArray& kCompareList,
                            bool* pbIsCombat) {
    bool bResult = false;
    if (pbIsCombat) *pbIsCombat = false;
    const Player::Instance* pkPlayer = Player::Manager::Get().GetValidPlayer(ePlayer);
    if (pkPlayer) {
        const Player::Diplomacy& kDiplomacy = pkPlayer->GetDiplomacy();
        for (const Unit::Instance* pkUnit : kCompareList) {
            for (const Unit::Instance* pkCompareUnit : kCompareList) {
                if (kDiplomacy.IsAtWarWith(pkCompareUnit->GetOwner())) {
                    bResult = true;
                    if (pbIsCombat) *pbIsCombat |= pkCompareUnit->IsCombat();
                }
            }
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2be0290
bool Instance::CanAttackPlayer(PlayerTypes eAttackingPlayer,
                               PlayerTypes eDefendingPlayer,
                               CombatTypes) {
    if (eAttackingPlayer != PlayerTypes::NO_PLAYER && eDefendingPlayer != PlayerTypes::NO_PLAYER) {
        const Player::Instance& kPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
        if (!kPlayer.IsAtWarWith(eDefendingPlayer)) {
            const Player::Diplomacy& kPlayerDiplomacy = kPlayer.GetDiplomacy();
            if (!kPlayerDiplomacy.CanDeclareWarOn(eDefendingPlayer, WarTypes::NO_WAR, false, false, -1, nullptr)) {
                return false;
            }
            const auto eDeclareWar = AI::DiplomaticActions::DIPLOACTION_DECLARE_SURPRISE_WAR;
            if (kPlayerDiplomacy.GetBannedDiploActions(eDeclareWar) ||
                Context::Globals::GetPlayer(eDefendingPlayer).GetDiplomacy().GetBannedDiploActions(eDeclareWar)) {
                return false;
            }
            return true;
        }
        return true;
    }
    return false;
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
                if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                              ::GameCore::Combat::Member::MODIFIER,
                                              szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                              ::GameCore::Combat::Member::MODIFIER,
                                              szString);
                }
            }
            xBonus = FixedPoint(iBonus);
        }
    }
    return xBonus;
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
    if (iFriendlyTerritoryCombatMod != 0 &&
        eCombatType != CombatTypes::COMBAT_AIR &&
        pkDefensePlot->GetOwner() == pkUnit->GetOwner()) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_FRIENDLY_TERRITORY_BONUS");
            szString << iFriendlyTerritoryCombatMod;
            if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::TERRAIN, szString);
            } else {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::TERRAIN, szString);
            }
        }
        xReturnValue = iFriendlyTerritoryCombatMod;
    }

    if (pkDefensePlot) {
        int iReligiousCombatBonus = 0;
        Localization::String szString;
        if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
            const City::Instance* pkCity = City::CManager::GetCity(
                pkDefensePlot->GetCityAttributes().GetOwningCity());
            if (pkCity && pkUnit && pkUnit->GetReligion().GetReligionType() ==
                              pkCity->GetReligion().GetMajorityReligion()) {
                iReligiousCombatBonus = pkCity->GetReligion().GetReligiousCombatBonus();
                if (pkResults && iReligiousCombatBonus > 0) {
                    szString = Localization::Lookup("LOC_COMBAT_PREVIEW_RELIGIOUS_CITY_BONUS");
                    szString << iReligiousCombatBonus;
                    if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::PROMOTION, szString);
                    } else {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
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
                        xReturnValue += (FixedPoint(1) - xDamagePercent) * FixedPoint(
                            Context::Globals::GetParameters()
                                ->COMBAT_AIR_SUPPORT_BONUS_MODIFIER());
                        ++iSupportCount;
                    }
                }
            }
        }

        if (iSupportCount > 0 && pkResults) {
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

            const Map::UnitContainer& kUnitContainer = Context::Globals::GetMap()->GetUnits();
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
                        xReturnValue += (FixedPoint(1) - xDamagePercent) * FixedPoint(
                            Context::Globals::GetParameters()
                                ->COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER());
                        ++iSupportCount;
                    }
                }
            }
        }

        if (iSupportCount > 0 && pkResults) {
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
    if (pkDefender && pkDefender->GetAntiAirCombat() > 0 && pkTargetPlot) {
        const Player::CityID kCityID = pkTargetPlot->GetCityAttributes().GetOwningCity();
        if (kCityID.GetOwner() == pkDefender->GetOwner()) {
            const City::Instance* pkCity = City::CManager::GetCity(kCityID);
            if (pkCity) {
                xReturnValue = pkCity->GetCombat().GetAntiAirDefenseBonus();
            }
            if (pkResults && xReturnValue.AsInt() > 0) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_ANTI_AIR_DEFENSE_BONUS_DESC");
                szString << xReturnValue.AsInt();
                if (pkDefender->GetPlot() == pkTargetPlot) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::DEFENSES, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ANTI_AIR,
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
    if (pkDefender && bHasCombatAdjacency && eCombatType == CombatTypes::COMBAT_MELEE) {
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
            xReturnValue = iSupportCount *
                Context::Globals::GetParameters()->COMBAT_SUPPORT_BONUS_MODIFIER();
            const FixedPoint xPercentBonus = xReturnValue *
                (FixedPoint(pkDefender->GetCombatModifiers().GetSupportBonusModifier()) /
                 FixedPoint(100));
            xReturnValue += xPercentBonus;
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

            const auto& kUnitContainer = Context::Globals::GetMap()->GetUnits();
            const auto& kUnitIDs = kUnitContainer.GetUnits(
                pkAdjacentPlot->GetLocation(), 3);
            if (kUnitIDs.size() > 0) {
                for (const Player::ComponentID& unitID : kUnitIDs) {
                    const Unit::Instance* pkUnit = Unit::CManager::GetUnit(unitID);
                    if (pkUnit && pkUnit->GetReligion().GetReligionType() ==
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
            const FixedPoint xPercentBonus = xReturnValue *
                (FixedPoint(pkDefender->GetCombatModifiers().GetSupportBonusModifier()) / FixedPoint(100));
            xReturnValue += xPercentBonus;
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
            if (iEachDiploVizCombatModifier != 0 || iHigherDiploVizCombatModifier != 0) {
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
    if (!pkCombatant) return FixedPoint(0);
    if (!pkDefensePlot) return FixedPoint(0);

    const City::Instance* pkCity = Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(
        pkDefensePlot->GetLocation());
    if (pkCity && pkCity->GetOwner() == pkCombatant->GetOwner()) {
        const int iCityCombatBonus = pkCity->GetCombat().GetCityCombatBonus();
        if (iCityCombatBonus > 0 && pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_CITY_COMBAT_BONUS");
            szString << iCityCombatBonus;
            if (pkCombatant->GetPlot() == pkDefensePlot) {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::MODIFIER, szString);
            } else {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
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
            FixedPoint xPercentBonus(iBonus);
            xReturnValue += xPercentBonus;
            if (pkResults && xReturnValue > FixedPoint(0)) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_ADJACENT_LEVIED_BONUS_DESC");
                szString << xReturnValue.AsInt();
                if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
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
            FixedPoint xPercentBonus(iBonus);
            xReturnValue += xPercentBonus;
            if (pkResults && xReturnValue > FixedPoint(0)) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_NUMBER_ALLIES_BONUS_DESC");
                szString << xReturnValue.AsInt();
                if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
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
            if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::MODIFIER, szString);
            } else {
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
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
    if (pkCombatant && pkDefensePlot) {
        const City::Instance* pkCity = Context::Globals::GetMap()->GetCityPlots()
            .GetWorkingCity(pkDefensePlot->GetLocation());
        if (pkCity) {

            const Player::Instance& kCityOwner =
                Context::Globals::GetPlayer(pkCity->GetOwner());
            const PlayerTypes eSuzerain = kCityOwner.GetInfluence().GetSuzerain();
            if (pkCity->GetOwner() == pkCombatant->GetOwner() ||
                kCityOwner.GetDiplomacy().AreTeamsFriendly(pkCombatant->GetOwner()) == true ||
                pkCombatant->GetOwner() == eSuzerain) {
                const int iCityFriendlyCombatBonus =
                    pkCity->GetCombat().GetCityFriendlyCombatBonus();
                if (iCityFriendlyCombatBonus > 0 && pkResults) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_CITY_FRIENDLY_COMBAT_BONUS");
                    szString << iCityFriendlyCombatBonus;
                    if (pkCombatant->GetPlot() == pkDefensePlot) {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    } else {
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
                return iCityFriendlyCombatBonus;
            }
        }
    }
    return FixedPoint(0);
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
                if (pkUnit == pkResults->GetUnit(::GameCore::Combat::MEMBER_ATTACKER)) {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                        ::GameCore::Combat::Member::MODIFIER, szString);
                } else {
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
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
    if (bHasCombatAdjacency && eCombatType == CombatTypes::COMBAT_MELEE &&
        pkAttacker->GetDomain() != DomainTypes::DOMAIN_AIR && pkAttacker && pkDefensePlot) {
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
                    if (pkUnit) {
                        if (pkUnit->GetOwner() == pkAttacker->GetOwner() &&
                            pkUnit->GetComponentID() != pkAttacker->GetComponentID()) {
                            if (pkUnit->IsCombat() && pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR &&
                                !pkUnit->IsEmbarked()) {
                                ++iFlankingCount;
                            }
                        }
                    }
                }
            }
        }

        if (iFlankingCount > 0) {
            const int iBaseFlankingBonus =
                Context::Globals::GetParameters()->COMBAT_FLANKING_BONUS_MODIFIER();
            xReturnValue = iFlankingCount * iBaseFlankingBonus;
            const FixedPoint xPercentBonus = xReturnValue *
                (FixedPoint(pkAttacker->GetCombatModifiers().GetFlankingBonusModifier()) / FixedPoint(100));
            xReturnValue += xPercentBonus;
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

            const auto& kUnitContainer = Context::Globals::GetMap()->GetUnits();
            const auto& kUnitIDs = kUnitContainer.GetUnits(
                pkAdjacentPlot->GetLocation(), 3);
            if (kUnitIDs.size() > 0) {
                for (const Player::ComponentID& unitID : kUnitIDs) {
                    const Unit::Instance* pkUnit = Unit::CManager::GetUnit(unitID);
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
            const FixedPoint xPercentBonus = xReturnValue *
                (FixedPoint(pkAttacker->GetCombatModifiers().GetFlankingBonusModifier()) / FixedPoint(100));
            xReturnValue += xPercentBonus;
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
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT &&
        pkDefender->GetCombat(false) == 0 && pkDefender->GetAntiAirCombat() == 0) {
        return FixedPoint(0);
    }

    const PlotCoord location = pkLocation ? pkLocation->GetLocation() : PlotCoord();
    FixedPoint xPenalty(0);
    const auto& kCombatModifiers = pkDefender->GetCombatModifiers();
    if (!kCombatModifiers.IsNoReductionForDamage()) {
        const int iMaxHitPoints =
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        if (iMaxHitPoints > 0) {
            const int iPercentDamaged = pkDefender->GetDamage() * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xPenalty = xPenalty - GetStrengthReductionForDamage(
                iPercentDamaged, pkDefender->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1, pkResults);
        }
    }
    if (xPenalty.Round() <= -1 && pkResults) {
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
                const Definition::Resource* strategic = nullptr;
                if (pUnitXP2Info) strategic = pUnitXP2Info->GetResourceReference();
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
        !pkDefender->GetCombatModifiers().CanFightWhileEmbarked() && pkResults) {
        {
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
        xBonus += GetTerrainBonus(pkLocation, pkAttacker->GetPlot(), pkAttacker,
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
        const int iModifier = combatReference->DefenderStrengthModifier;
        xBonus += FixedPoint(iModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (std::shared_ptr<GameEffects::IModifier>& mod : modifiers) {
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->TryQueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface) {
                        if (defenderID == playerInterface->GetPlayer()->GetID()) {
                            Localization::String szString =
                                gameEffects->GetTextProvider().GetTextByContext(
                                    mod, "Preview", {});
                            pkResults->AddPreviewText(eMemberType,
                                ::GameCore::Combat::Member::MODIFIER, szString);
                        }
                    } else {
                        GameEffects::IAllianceInterface* allianceInterface =
                            owner->TryQueryInterface<GameEffects::IAllianceInterface>();
                        if (allianceInterface) {
                            const auto  c6b3 =
                                allianceInterface->GetAlliance(); auto& firstPlayer = std::get<0>(c6b3); (void)firstPlayer; auto& secondPlayer = std::get<1>(c6b3); (void)secondPlayer; auto& allianceType = std::get<2>(c6b3); (void)allianceType;
                            (void)allianceType;
                            if (defenderID == firstPlayer || defenderID == secondPlayer) {
                                Localization::String szString =
                                    gameEffects->GetTextProvider().GetTextByContext(
                                        mod, "Preview", {});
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
    FixedPoint xPenalty = FixedPoint(0) - GetDistrictStrengthReductionForDamage(
        iPercentDamaged, pkDefender->GetCombatModifiers().GetStrengthReductionForDamageModifier(), pkResults);
    if (xPenalty.Round() <= -1 && pkResults) {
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
                if (pUnitXP2Info) {
                    const auto* strategic = pUnitXP2Info->GetResourceReference();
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
    xBonus += GetTerrainBonus(pkLocation, pkAttacker->GetPlot(), nullptr,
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
                        defenderID == playerInterface->GetPlayer()->GetID()) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", {});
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
    const int iStrengthReductionForDamageMod = pkDefendingUnit
        ? pkDefendingUnit->GetCombatModifiers().GetStrengthReductionForDamageModifier()
        : 0;
    FixedPoint xPenalty = FixedPoint(0) - GetDistrictStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionForDamageMod, pkResults);
    if (xPenalty.Round() <= -1 && pkResults) {
        Localization::String szString = Localization::Lookup(
            "LOC_COMBAT_PREVIEW_DAMAGED_DISTRICT_DESC");
        szString << xPenalty.Round();
        pkResults->AddPreviewText(eMemberType,
                                  ::GameCore::Combat::Member::HEALTH, szString);
    }

    xBonus += GetTerrainBonus(pkDefender->GetPlot(), pkAttacker->GetPlot(), pkAttacker,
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
                        defenderID == playerInterface->GetPlayer()->GetID()) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", {});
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

// Linux XP2 RVA 0x2bde530
FixedPoint Instance::GetAttackStrengthModifier(
    const Unit::Instance* pkAttacker,
    const PlotCoord&,
    const Unit::Instance* pkDefender,
    CombatTypes eCombatType,
    GameEffects::CombatProposals::Handle handle,
    ::GameCore::Combat::Results* pkResults,
    bool bShowDamage) {
    if (!pkDefender || pkDefender->IsDelayedDeath()) return FixedPoint(0);
    if (!pkAttacker || pkAttacker->IsDelayedDeath()) {
        return FixedPoint(0);
    }

    FixedPoint xPenalty(0);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        const int iPercentDamaged = pkAttacker->GetDamage() * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xPenalty = xPenalty - GetStrengthReductionForDamage(
            iPercentDamaged, pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1, pkResults);
    }
    if (xPenalty.Round() <= -1 && pkResults && bShowDamage) {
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
                const Definition::Resource* strategic = nullptr;
                if (pUnitXP2Info) strategic = pUnitXP2Info->GetResourceReference();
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
    xBonus += GetTerritoryBonus(pkAttacker, pkDefender->GetPlot(), eCombatType, pkResults);
    if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
        xBonus += GetReligiousFlankingBonus(
            pkAttacker, pkDefender->GetPlot(), pkResults);
    } else {
        xBonus += GetFlankingBonus(pkAttacker, pkDefender->GetPlot(), eCombatType, pkResults);
    }
    xBonus += GetMiscellaneousAttackBonus(pkAttacker, pkDefender->GetOwner(), pkResults);
    xBonus += GetNumberHolyCitiesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNeighborCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNumberMilitaryPoliciesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetDiplomaticCombatBonus(pkAttacker, eCombatType, true, pkResults);
    xBonus += GetEspionageCombatBonus(
        pkAttacker, eCombatType, pkDefender->GetOwner(), true, pkResults);
    xBonus += GetCityCombatBonus(pkAttacker, pkDefender->GetPlot(), pkResults);
    xBonus += GetAdjacentLevyBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetNumberAlliesCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetUnusedMovementCombatBonus(pkAttacker, eCombatType, pkResults);
    xBonus += GetCityFriendlyCombatBonus(pkAttacker, pkDefender->GetPlot(), pkResults);
    xBonus += GetPlayerReligionSpecificReligionCombatBonus(
        pkAttacker, eCombatType, pkResults);

    if (eCombatType == CombatTypes::COMBAT_BOMBARD &&
        pkDefender->GetDomain() == DomainTypes::DOMAIN_LAND) {
        const int iModifier =
            Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
        if (iModifier != 0) {
            xPenalty -= FixedPoint(iModifier);
            if (pkResults) {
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
            if (pkResults) {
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
        const int iModifier = combatReference->AttackerStrengthModifier;
        xBonus += FixedPoint(iModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (std::shared_ptr<GameEffects::IModifier>& mod : modifiers) {
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface) {
                        if (attackerID == playerInterface->GetPlayer()->GetID()) {
                            Localization::String szString =
                                gameEffects->GetTextProvider().GetTextByContext(
                                    mod, "Preview", {});
                            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                ::GameCore::Combat::Member::MODIFIER, szString);
                        }
                    } else {
                        GameEffects::IAllianceInterface* allianceInterface =
                            owner->QueryInterface<GameEffects::IAllianceInterface>();
                        if (allianceInterface) {
                            const auto  c6b4 =
                                allianceInterface->GetAlliance(); auto& firstPlayer = std::get<0>(c6b4); (void)firstPlayer; auto& secondPlayer = std::get<1>(c6b4); (void)secondPlayer; auto& allianceType = std::get<2>(c6b4); (void)allianceType;
                            (void)allianceType;
                            if (attackerID == firstPlayer || attackerID == secondPlayer) {
                                Localization::String szString =
                                    gameEffects->GetTextProvider().GetTextByContext(
                                        mod, "Preview", {});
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
    int iPercentDamaged = 0;
    if (pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0) {
        iPercentDamaged = pkAttacker->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) * 100 /
            pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
    } else {
        iPercentDamaged = pkAttacker->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) * 100 /
            pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    }
    const Unit::Instance* pkAttackingUnit = pkAttacker->GetGarrisonedUnit();
    const int iStrengthReductionForDamageMod = pkAttackingUnit
        ? pkAttackingUnit->GetCombatModifiers().GetStrengthReductionForDamageModifier() : 0;
    FixedPoint xPenalty = FixedPoint(0) - GetDistrictStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionForDamageMod, pkResults);
    if (xPenalty.Round() <= -1 && pkResults && bShowDamage) {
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
        if (xBonus > FixedPoint(0) && pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_DISTRICT_ATTACK_BONUS");
            szString << xBonus.AsInt();
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                                      ::GameCore::Combat::Member::MODIFIER, szString);
        }
    }

    const PlayerTypes attackerID = pkAttacker->GetOwner();
    const Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->AttackerStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (std::shared_ptr<GameEffects::IModifier>& mod : modifiers) {
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface && attackerID == playerInterface->GetPlayerId()) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", {});
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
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
        xPenalty = xPenalty - GetStrengthReductionForDamage(
            iPercentDamaged, pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1, pkResults);
    }
    if (xPenalty.Round() <= -1 && pkResults && bShowDamage) {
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
                const Definition::Resource* strategic = nullptr;
                if (pUnitXP2Info) strategic = pUnitXP2Info->GetResourceReference();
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
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_SIEGE_CANNON_UPGRADE");
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::OPPONENT, szString);
            }
        } else {
            const int iModifier = Context::Globals::GetParameters()
                ->COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER();
            xPenalty -= FixedPoint(iModifier);
            if (pkResults) {
                Localization::String szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_LESS_EFFECTIVE_VS_WALLS_DESC");
                szString << iModifier;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                    ::GameCore::Combat::Member::OPPONENT, szString);
            }
        }
    }

    FixedPoint xBonus(0);
    xBonus += GetBonusesVsOpponent(pkAttacker, pkDefender->GetOwner(), nullptr);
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
    const Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Game::Instance* pInstance = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
    GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
    const GameEffects::ProposedCombat* combatReference =
        combatProposals.GetCombatInfo(handle);
    if (combatReference) {
        xBonus += FixedPoint(combatReference->AttackerStrengthModifier);
        if (pkResults) {
            GameEffects::ModifierReferenceList modifiers = combatProposals.GetModifiers(handle);
            for (std::shared_ptr<GameEffects::IModifier>& mod : modifiers) {
                GameEffects::ModifierObjectReference owner = mod->GetOwner();
                if (owner) {
                    GameEffects::IPlayerInterface* playerInterface =
                        owner->QueryInterface<GameEffects::IPlayerInterface>();
                    if (playerInterface && attackerID == playerInterface->GetPlayerId()) {
                        Localization::String szString =
                            gameEffects->GetTextProvider().GetTextByContext(
                                mod, "Preview", {});
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER,
                            ::GameCore::Combat::Member::MODIFIER, szString);
                    }
                }
            }
        }
    }
    return xBonus + xPenalty;
}

// Linux XP2 RVA 0x2bde220
FixedPoint Instance::GetAmphibiousAttackPenalty(
    const Unit::Instance* pkAttacker,
    const Map::Plot::Instance* pkDefensePlot,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);

    const DomainTypes eAttackerDomain = pkAttacker->GetDomain();
#ifndef _MSC_VER
    if (!pkAttacker) {
        return xReturnValue;
    }
#endif
    if (eAttackerDomain == DomainTypes::DOMAIN_AIR) {
        return xReturnValue;
    }
    if (pkAttacker->IsEmbarked() && !pkAttacker->GetCombatModifiers().CanFightWhileEmbarked() && eCombatType == CombatTypes::COMBAT_MELEE) {
        const bool bCanIgnoreShores = pkAttacker->GetMovementModifiers().CanIgnoreShores();
        if (!bCanIgnoreShores && pkDefensePlot && pkDefensePlot->IsCoastalLand(-1)) {
            xReturnValue = FixedPoint(Context::Globals::GetParameters()->COMBAT_AMPHIBIOUS_ATTACK_PENALTY());
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_AMPHIBIOUS_ATTACK_PENALTY");
                szString << xReturnValue.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_ATTACKER, ::GameCore::Combat::Member::TERRAIN, szString);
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
    FixedPoint xWoundedDamageMultiplier = iReduction < 0
        ? Context::Globals::GetParameters()->COMBAT_WOUNDED_DAMAGE_MULTIPLIER()
        : iReduction;
    xWoundedDamageMultiplier -= xWoundedDamageMultiplier * FixedPoint(iStrengthReductionModifier * 0.01f);
    FixedPoint xPercentDamaged(iPercentDamaged * 0.01f);
    FixedPoint xReduction = xPercentDamaged * xWoundedDamageMultiplier;
    return xReduction;
}

// Linux XP2 RVA 0x2bd9100
bool Instance::CanBypassOuterDefenses(const District::Instance* pkDistrict,
                                      const Unit::Instance* pkUnit) {
    UnitPromotionClassTypes ePromotionClass = UnitPromotionClassTypes::NO_PROMOTION_CLASS;
    const auto & unitDefs = Definitions::GetUnitDefinitions();
    const auto * classRef = unitDefs.Find(static_cast<uint32_t>(pkUnit->GetType()))->GetPromotionClassReference();
    if (classRef) {
        ePromotionClass = static_cast<UnitPromotionClassTypes>(classRef->GetTypeHash());
    }
    const auto hasBypassWalls = [ePromotionClass](const Unit::Instance* pkCandidate) {
        if (!pkCandidate) return false;
        if (pkCandidate->GetCombatModifiers().IsBypassWalls()) return true;
        if (pkCandidate->HasBypassWallsPromotionClass(ePromotionClass)) return true;
        return false;
    };
    return TestAdjacentEnemyUnits(pkDistrict, pkUnit->GetOwner(), hasBypassWalls);
}

// Linux XP2 RVA 0x2bd91a0
bool Instance::CanAttackTarget(const Unit::Instance* pkAttacker,
                               const District::Instance* pkDefender,
                               CombatTypes eCombatType) {
#if defined(_WIN32)
    if (!pkAttacker) return false;
    if (!pkDefender) return false;
#endif
    if (!pkAttacker->IsCombat()) return false;
    if (pkAttacker->GetOwner() == pkDefender->GetOwner()) return false;
    if (pkAttacker->IsEmbarked() && !pkAttacker->GetCombatModifiers().CanFightWhileEmbarked()) {
        const DomainTypes eAttackerDomain = pkAttacker->GetDomain();
        if (eAttackerDomain != DomainTypes::DOMAIN_AIR && eCombatType != CombatTypes::COMBAT_MELEE) {
            return false;
        }
    }
    if (!pkAttacker->GetCanAttackAfterMoving() && pkAttacker->HasMoved()) return false;
    return CanAttackTarget(pkAttacker->GetOwner(), pkDefender, eCombatType);
}

// Linux XP2 RVA 0x2be05b0
bool Instance::CanAttackTarget(const District::Instance* pkAttacker,
                               const Unit::Instance* pkDefender,
                               CombatTypes eCombatType) {
    if (!pkAttacker || !pkDefender || !pkAttacker->CanAttack()) return false;
    if (pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) return false;
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_CIVILIAN) return false;
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) return false;
    return CanAttackPlayer(pkAttacker->GetOwner(), pkDefender->GetOwner(), eCombatType);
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
    if (pkAttacker->GetRangedCombat() > pkAttacker->GetCombat(false) ||
        pkAttacker->GetBombardCombat() > pkAttacker->GetCombat(false)) {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2be0720
bool Instance::CanAttackDomain(const Unit::Instance* pkAttacker, DomainTypes eDomain, uint) {
    if (eDomain == DomainTypes::DOMAIN_AIR) {
        const bool bAttackerIsBomber = pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR;
        if (bAttackerIsBomber)
            return pkAttacker->GetBombardCombat() <= pkAttacker->GetRangedCombat();
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2bd9260
bool Instance::CanMeleeAttackOuterDefenses(const District::Instance* pkDistrict,
                                           const Unit::Instance* pkUnit) {
    UnitPromotionClassTypes ePromotionClass = UnitPromotionClassTypes::NO_PROMOTION_CLASS;
    const auto & unitDefs = Definitions::GetUnitDefinitions();
    const auto * classRef = unitDefs.Find(static_cast<uint32_t>(pkUnit->GetType()))->GetPromotionClassReference();
    if (classRef) {
        ePromotionClass = static_cast<UnitPromotionClassTypes>(classRef->GetTypeHash());
    }
    const auto canAttackWalls = [ePromotionClass](const Unit::Instance* pkCandidate) {
        if (!pkCandidate) return false;
        if (pkCandidate->GetCombatModifiers().IsEnableWallAttack()) return true;
        if (pkCandidate->HasEnableWallAttackPromotionClass(ePromotionClass)) return true;
        return false;
    };
    return TestAdjacentEnemyUnits(pkDistrict, pkUnit->GetOwner(), canAttackWalls);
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
    const int iUnitMaxHealth = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    if (iUnitMaxHealth > 0) {
        const int iPercentDamaged = (pkAttacker->GetDamage() + iInitialDamage) * 100 / iUnitMaxHealth;
        if (100 - iPercentDamaged < iMinHealthPercent) return false;
    }
    const PlayerTypes eAttackingPlayer = pkAttacker->GetOwner();
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
    const Player::Diplomacy& kPlayerDiplomacy = kPlayer.GetDiplomacy();
    (void)kPlayerDiplomacy;
    const Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(kLocation);
    if (targetPlot && targetPlot->GetOwner() != eAttackingPlayer) {
        const auto* pkDistrict = City::CManager::GetDistrictAt(kLocation);
        if (pkDistrict && pkDistrict->IsComplete() && !pkDistrict->GetDefinition()->IsInternalOnly()) {
            if (CanAttackPlayer(eAttackingPlayer, pkDistrict->GetOwner(), CombatTypes::NO_COMBAT)) return true;
        }
        const ImprovementTypes eImprovement = targetPlot->GetImprovementType();
        if (eImprovement != ImprovementTypes::NO_IMPROVEMENT && !targetPlot->IsImprovementPillaged() &&
            targetPlot->GetImprovementOwner() != pkAttacker->GetOwner()) {
            if (!targetPlot->IsImpassable()) {
                if (CanAttackPlayer(eAttackingPlayer, targetPlot->GetImprovementOwner(), CombatTypes::NO_COMBAT))
                    return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2be0d80
bool Instance::CanUseWMD(const Unit::Instance* pkUnit, ::GameCore::Combat::Results* pkResults) {
    const bool bCanUse = pkUnit->GetDefinition()->IsWMDCapable() || pkUnit->HasAbility(UnitAbilityTypes::ABILITY_WMD_STRIKE);
    if (!bCanUse && pkResults) pkResults->SetWMDStatus(WMD_FAIL_NOT_CAPABLE);
    return bCanUse;
}

// Linux XP2 RVA 0x2be0dd0
bool Instance::CanDeployWMD(const District::Instance* pkAttacker,
                            int iInitialDamage,
                            ::GameCore::Combat::Results* pkResults) {
    if (!pkAttacker) {
        if (pkResults) pkResults->SetWMDStatus(WMD_FAIL_NO_ATTACKER);
        return false;
    }
    {
        const int iMinHealthPercent = Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE();
        const int iMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        if (iMaxHitPoints > 0 && 100 - iInitialDamage < iMinHealthPercent) {
            if (pkResults) pkResults->SetWMDStatus(WMD_FAIL_ATTACKER_LOW_HEALTH);
            return false;
        }
        if (pkResults) pkResults->SetWMDStatus(WMD_OK);
        return true;
    }
}

// Linux XP2 RVA 0x2be0cb0
bool Instance::CanDeployWMD(const Unit::Instance* pkAttacker,
                            int iInitialDamage,
                            ::GameCore::Combat::Results* pkResults) {
    if (!pkAttacker) {
        if (pkResults) pkResults->SetWMDStatus(WMD_FAIL_NO_ATTACKER);
        return false;
    }
    if (!CanUseWMD(pkAttacker, nullptr)) {
        if (pkResults) pkResults->SetWMDStatus(WMD_FAIL_NOT_CAPABLE);
        return false;
    }
    const bool bAdvancedPillaging = pkAttacker->GetCombatModifiers().GetAdvancedPillaging();
    const int iMinHealthPercent = bAdvancedPillaging
        ? Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE()
        : Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE();
    const int iMaxHitPoints = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    if (iMaxHitPoints > 0) {
        const int iHealthPercent = 100 - ((pkAttacker->GetDamage() + iInitialDamage) * 100 / iMaxHitPoints);
        if (iHealthPercent < iMinHealthPercent) {
            if (pkResults) pkResults->SetWMDStatus(WMD_FAIL_ATTACKER_LOW_HEALTH);
            return false;
        }
    }
    if (pkResults) pkResults->SetWMDStatus(WMD_OK);
    return true;
}

// Linux XP2 RVA 0x2be0e60
bool Instance::CanWMDStrikePlot(PlayerTypes eAttacker,
                                WMDTypes eWMD,
                                const Map::Plot::Instance* pkPlot) {
    if (eAttacker == PlayerTypes::NO_PLAYER || !pkPlot) return false;
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(eAttacker);
    const Player::Diplomacy& kPlayerDiplomacy = kPlayer.GetDiplomacy();
    (void)kPlayerDiplomacy;
    bool bCanStrike = true;
    const auto canStrikeFcn = [this, eAttacker, &bCanStrike](const Map::Plot::Instance* pkTarget) {
        const PlayerTypes eOwner = pkTarget->GetOwner();
        if (eOwner != PlayerTypes::NO_PLAYER && eOwner != eAttacker &&
            !CanWMDStrikePlayer(eAttacker, eOwner)) {
            bCanStrike = false;
            return;
        }
        if (pkTarget->GetUnitCount() <= 0) return;
        const auto& kUnitIDs = ::GameCore::Map::GetInstance().GetUnits().GetUnits(pkTarget->GetLocation());
        auto unitIt = kUnitIDs.begin();
        const auto unitEnd = kUnitIDs.end();
        for (; unitIt != unitEnd; ++unitIt) {
            Player::ComponentID kUnitID(*unitIt);
            const Unit::Instance* pkUnit = Unit::CManager::GetUnit(kUnitID);
            if (pkUnit && pkUnit->GetOwner() != eAttacker &&
                !CanWMDStrikePlayer(eAttacker, pkUnit->GetOwner())) {
                bCanStrike = false;
            }
        }
    };
    canStrikeFcn(pkPlot);
    if (!bCanStrike) return false;
    const auto* pICBMDefinition = Definitions::GetWMDDefinitions().At(static_cast<uint32>(eWMD));
    if (pICBMDefinition) {
        const int iBlastRadius = pICBMDefinition->GetBlastRadius();
        ::GameCore::Map::GetInstance().IterateRing(
            pkPlot->GetLocation(), iBlastRadius, canStrikeFcn);
    }
    return bCanStrike;
}

// Linux XP2 RVA 0x2be1ab0
void Instance::CheckForSiegeNear(PlotCoord kLocation, PlayerTypes eBesiegingPlayer) {
    Map::IInstance* pkMap = Context::Globals::EditMap();
    // Linux XP2 RVA 0x2be1ff0
    const auto checkPlot = [eBesiegingPlayer, pkMap, iRange = 3, &kLocation](
        const Map::Plot::Instance* pkPlot) {
        if (pkPlot->GetLocation() != kLocation) {
            if (pkMap->GetPlotDistance(kLocation, pkPlot->GetLocation()) > iRange) return;
            if (pkPlot->GetOwner() == PlayerTypes::NO_PLAYER) return;
            if (!pkPlot->IsCity()) return;
            if (pkPlot->GetOwner() == eBesiegingPlayer) return;
            const Player::DistrictID kID = pkPlot->GetCityAttributes().GetDistrict();
            if (!kID.IsValid()) return;
            District::Instance* pkDistrict = City::CManager::EditDistrict(kID);
            pkDistrict->SetSiegeStatus(pkDistrict->IsBesieged());
        }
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
    const FixedPoint xCombatStrengthDifference = FixedPoint(iAttackingStrength) - FixedPoint(pUnit->GetCombat(false));
    const FixedPoint xCaptureModifier = Context::Globals::GetParameters()->COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE();
    if (xCaptureModifier > 0) {
        const FixedPoint xBonusChance = FixedPoint(50) * (xCombatStrengthDifference / xCaptureModifier);
        iCaptureChance = 50 + xBonusChance.AsInt();
        iCaptureChance = iCaptureChance > 100 ? 100 : (iCaptureChance < 0 ? 0 : iCaptureChance);
    }
    return iCaptureChance;
}

} // namespace GameCore::Rules::Combat

namespace GameCore { extern YieldTypes YIELD_FAITH; }

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bdd6b0
int Instance::GetReligiousTerrainBonus(const Map::Plot::Instance* pkDefensePlot) {
    int iReturnValue = 0;
    if (pkDefensePlot) {

        ReligionTypes eReligion = ReligionTypes::NO_RELIGION;
        const Map::UnitContainer& kMapUnits = Map::GetInstance().GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
            const auto& plotUnits = kMapUnits.GetUnitsByIndex(
                pkDefensePlot->GetLocation(), iLayerIndex);
            for (const Player::ComponentID unit : plotUnits) {
                const Unit::Instance* plotUnit = Unit::CManager::GetUnit(unit);
#ifdef _MSC_VER
                // The 2024 game skips units that no longer exist.
                if (plotUnit && plotUnit->GetReligion().GetReligiousStrength() > 0) {
#else
                    if (plotUnit->GetReligion().GetReligiousStrength() > 0) {
#endif
                        eReligion = plotUnit->GetReligion().GetReligionType();
                        break;
                    }
                }
                if (eReligion != ReligionTypes::NO_RELIGION) break;
            }
            if (eReligion != ReligionTypes::NO_RELIGION) {

                const PlayerTypes eCityOwner =
                    pkDefensePlot->GetCityAttributes().GetOwningCity().GetOwner();
                if (eCityOwner != PlayerTypes::NO_PLAYER) {
                    const uint uiCityID = pkDefensePlot->GetCityAttributes().GetOwningCity().GetID();
                    const City::Instance* pkCity =
                        Context::Globals::GetPlayer(eCityOwner).GetCities().Find(uiCityID);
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
                    if ((*districtIt)->IsAllowsHolyCity()) {
                        eHolyDistrict = static_cast<DistrictTypes>((*districtIt)->GetCollectionIndex());
                    }
                }

                if (eHolyDistrict != DistrictTypes::NO_DISTRICT) {
                    int iHolyCityYield = 0;
                    if (pkDefensePlot->GetCityAttributes().GetDistrictType() == eHolyDistrict) {
                        const Player::DistrictID kDistrictID = pkDefensePlot->GetCityAttributes().GetDistrict();
                        if (kDistrictID.IsValid()) {
                            const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
                            if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() == eReligion) {
                                iHolyCityYield = pkDistrict->GetYieldIncludingBuildings(YIELD_FAITH);
                            }
                        }
                    }

                    for (int iDirection = 0; iDirection < 6; ++iDirection) {
                        const Map::Plot::Instance* neighbor = Context::Globals::GetMap()->GetAdjacentPlot(
                            pkDefensePlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
                        if (!neighbor || neighbor->GetCityAttributes().GetDistrictType() != eHolyDistrict) continue;
                        const Player::DistrictID kDistrictID = neighbor->GetCityAttributes().GetDistrict();
                        if (!kDistrictID.IsValid()) continue;
                        const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
                        if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() != eReligion) continue;
                        const int iYield = pkDistrict->GetYieldIncludingBuildings(YIELD_FAITH);
                        if (iYield > iHolyCityYield) iHolyCityYield = iYield;
                    }
                    iReturnValue += iHolyCityYield;
                }
            }
        }
        return iReturnValue;
    }

    // Linux XP2 RVA 0x2bdb060
    FixedPoint Instance::GetTerrainBonus(
        const Map::Plot::Instance* pkDefensePlot,
        const Map::Plot::Instance* pkAttackPlot,
        const Unit::Instance* pkAttacker,
        CombatTypes eCombatType,
        ::GameCore::Combat::Results* pkResults) {
        FixedPoint xReturnValue(0);
        if (pkDefensePlot) {
            int iDefenseModifier = 0;
            Localization::String szString;
            if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
                iDefenseModifier = GetReligiousTerrainBonus(pkDefensePlot);
                if (pkResults && iDefenseModifier > 0) {
                    szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_RELIGIOUS_TERRAIN_BONUS_DESC");
                    szString << iDefenseModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::TERRAIN, szString);
                }
            } else {
                iDefenseModifier = pkDefensePlot->GetDefenseModifier();
                if (pkResults && iDefenseModifier != 0) {
                    if (iDefenseModifier > 0) {
                        szString = Localization::Lookup(
                            "LOC_COMBAT_PREVIEW_TERRAIN_BONUS_DESC");
                    } else {
                        szString = Localization::Lookup(
                            "LOC_COMBAT_PREVIEW_TERRAIN_PENALTY");
                    }
                    szString << iDefenseModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::TERRAIN, szString);
                }

                if (pkDefensePlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                    const auto& improvementDef =
                        Definitions::GetImprovementDefinitions().At(
                            static_cast<uint32>(pkDefensePlot->GetImprovementType()));
                    if (improvementDef->GetDefenseModifier() > 0 &&
                        !pkDefensePlot->IsImprovementPillaged()) {
                        iDefenseModifier += improvementDef->GetDefenseModifier();
                        if (pkResults) {
                            szString = Localization::Lookup(
                                "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                            szString << improvementDef->GetDefenseModifier();
                            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                ::GameCore::Combat::Member::TERRAIN, szString);
                        }
                    }
                } else {
                    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1u, 0u>> kBuildingList;
                    const City::Instance* pkCity = City::CManager::GetCity(
                        pkDefensePlot->GetCityAttributes().GetOwningCity());
                    if (pkCity) {
                        pkCity->GetBuildings().GetBuildingsAtLocation(
                            pkDefensePlot->GetIndex(), kBuildingList);
                        for (const BuildingTypes it : kBuildingList) {
                            const BuildingTypes eBuilding = it;
                            const auto& buildingDef =
                                Definitions::GetBuildingDefinitions().At(
                                    static_cast<uint32>(eBuilding));
                            if (buildingDef->GetDefenseModifier() > 0) {
                                iDefenseModifier += buildingDef->GetDefenseModifier();
                                if (pkResults) {
                                    szString = Localization::Lookup(
                                        "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                                    szString << iDefenseModifier;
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
                    if (pkDefensePlot->IsRiverCrossing(eDirection)) {
                        int iRiverDefenseModifier;
                        if (pkAttacker && pkAttacker->GetMovementModifiers().CanIgnoreRivers()) {
                            iRiverDefenseModifier = 0;
                        } else {
                            iRiverDefenseModifier = Context::Globals::GetParameters()->COMBAT_RIVER_DEFENSE();
                        }
                        iDefenseModifier += iRiverDefenseModifier;
                        if (pkResults && iRiverDefenseModifier > 0) {
                            Localization::String szRiverText = Localization::Lookup(
                                "LOC_COMBAT_PREVIEW_RIVER_DEFENSE_DESC");
                            szRiverText << iRiverDefenseModifier;
                            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                ::GameCore::Combat::Member::TERRAIN, szRiverText);
                        }
                    }
                }
            }

            if (iDefenseModifier != 0) xReturnValue = iDefenseModifier;
        }
        return xReturnValue;
    }

} // namespace GameCore::Rules::Combat

#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2be18e0
bool TestAdjacentEnemyUnits(const GameCore::District::Instance* pkDistrict,
                            GameCore::PlayerTypes eEnemy,
                            std::function<bool(const GameCore::Unit::Instance*)> kFunc) {
    if (GameCore::Combat::Manager::IsEnemy(eEnemy, pkDistrict->GetOwner())) {

    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const GameCore::Map::UnitContainer& kMapUnits = kMap.GetUnits();
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Plot::Instance* pAdjacentPlot =
            kMap.GetAdjacentPlot(pkDistrict->GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        if (pAdjacentPlot) {
            for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
                const GameCore::Map::ComponentIDFixedVector& kPlotUnits =
                    kMapUnits.GetUnitsByIndex(pAdjacentPlot->GetLocation(), iLayerIndex);
                for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
                    GameCore::Unit::Instance* pkLoopUnit = GameCore::Unit::CManager::EditUnit(*itr);
                    if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath() &&
                        pkLoopUnit->GetOwner() == eEnemy && kFunc(pkLoopUnit)) {
                        return true;
                    }
                }
            }
        }
    }
    }
    return false;
}

// Linux XP2 RVA 0x2bd88e0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd8920
void Instance::Write(::Serialization::OStream &) {}

} // namespace GameCore::Rules::Combat

// Linux XP2 RVA 0x2bd8940
void GameCore::Rules::Combat::Instance::InitializePostLoad() {}

namespace GameCore::Rules::Combat {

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

// Linux XP2 RVA 0x2bdd140
FixedPoint Instance::GetDistrictStrengthReductionForDamage(
    int iPercentDamaged, int iStrengthReductionModifier, ::GameCore::Combat::Results* pkResults) {
    return GetStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionModifier,
        Context::Globals::GetParameters()->COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER(), pkResults);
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

// Linux XP2 RVA 0x2bde350
FixedPoint Instance::GetGovernorAgainstDistrictCombatBonus(
    const Unit::Instance* pkCombatant, CombatTypes, ::GameCore::Combat::Results* pkResults) {
    if (pkCombatant->GetReligion().GetReligiousStrength() > 0) return FixedPoint(0);
    if (!pkCombatant) return FixedPoint(0);
    if (pkCombatant->GetCombatModifiers().GetCombatBonusAgainstDistrict() > 0) {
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
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2be0e50
bool Instance::CanWMDStrikePlayer(PlayerTypes eAttackingPlayer, PlayerTypes eDefendingPlayer) {
    return CanAttackPlayer(eAttackingPlayer, eDefendingPlayer, CombatTypes::NO_COMBAT);
}

int Instance::CalculateAdditionalPlunder(const Unit::Instance* pkAttacker,
                                         DistrictTypes eDistrict,
                                         int iAmount) {
    if (!Definitions::GetDistrictDefinitions().Find(static_cast<uint32>(eDistrict))) return 0;
    const Player::Instance* pkPlayer = nullptr;
    int iProgress = 0;
    if (pkAttacker && pkAttacker->GetOwner() != PlayerTypes::NO_PLAYER) {
        pkPlayer = &Context::Globals::GetPlayer(pkAttacker->GetOwner());
        iProgress = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                             pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        iAmount = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iAmount,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, pkPlayer);
    }
    return Rules::Economic::Get().AdjustForGameSpeed(iAmount);
}

bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
                            const Map::ComponentIDFixedVector& kCompareList) {
    Unit::ConstInstanceArray kFormationUnits;
    if (!pkFormation->GetUnits(&kFormationUnits)) return false;
    for (const Unit::Instance* const pkFormationUnit : kFormationUnits) {
        for (const Player::ComponentID& compareID : kCompareList) {
            const Player::ComponentID kUnitID(compareID);
            const Unit::Instance* pkCompareUnit = Unit::CManager::GetUnit(kUnitID);
            if (pkCompareUnit && AreRivalUnits(pkFormationUnit, pkCompareUnit)) return true;
        }
    }
    return false;
}

bool Instance::HasRivalUnit(const Map::ComponentIDFixedVector& kList1,
                            const Map::ComponentIDFixedVector& kList2) {
    for (const Player::ComponentID& firstID : kList1) {
        const Player::ComponentID kFirstID(firstID);
        const Unit::Instance* pkFirstUnit = Unit::CManager::GetUnit(kFirstID);
        if (!pkFirstUnit) continue;
        for (const Player::ComponentID& secondID : kList2) {
            const Player::ComponentID kSecondID(secondID);
            const Unit::Instance* pkSecondUnit = Unit::CManager::GetUnit(kSecondID);
            if (pkSecondUnit && AreRivalUnits(pkFirstUnit, pkSecondUnit)) return true;
        }
    }
    return false;
}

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

} // namespace GameCore::Rules::Combat
