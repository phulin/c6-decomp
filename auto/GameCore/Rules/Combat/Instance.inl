#pragma once
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Combat/Results.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/UnitPromotion.inl"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/ReligionCombatBonus.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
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
#include "GameCore/PlotCoordOperations.inl"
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
