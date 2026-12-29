#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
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
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetMiscellaneousAttackBonus(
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
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetDiplomaticCombatBonus(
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
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetGovernorAgainstDistrictCombatBonus(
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
}
namespace GameCore::Rules::Combat {
inline void Instance::Write(::Serialization::OStream &) {}
}
inline void GameCore::Rules::Combat::Instance::InitializePostLoad() {}
namespace GameCore::Rules::Combat {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
namespace GameCore::Rules::Combat {
inline uint Instance::GetID() const { return 0x8256dbe1; }
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetDistrictStrengthReductionForDamage(
    int iPercentDamaged, int iStrengthReductionModifier, ::GameCore::Combat::Results* pkResults) {
    return GetStrengthReductionForDamage(
        iPercentDamaged, iStrengthReductionModifier,
        Context::Globals::GetParameters()->COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER(), pkResults);
}
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetPopulationDefenseBoost(int iPopulation) {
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
}
namespace GameCore::Rules::Combat {
inline bool Instance::CanWMDStrikePlayer(PlayerTypes eAttackingPlayer, PlayerTypes eDefendingPlayer) {
    return CanAttackPlayer(eAttackingPlayer, eDefendingPlayer, CombatTypes::NO_COMBAT);
}
}
namespace GameCore::Rules::Combat {
inline int Instance::CalculateAdditionalPlunder(const Unit::Instance* pkAttacker,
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
}
namespace GameCore::Rules::Combat {
inline bool Instance::HasRivalUnit(const Formation::Instance* pkFormation,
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
}
namespace GameCore::Rules::Combat {
inline bool Instance::HasRivalUnit(const Map::ComponentIDFixedVector& kList1,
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
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetDefenseStrengthModifier(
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
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetAttackStrengthModifier(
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
}
namespace GameCore::Rules::Combat {
inline FixedPoint Instance::GetAttackStrengthModifier(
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
}
