#include "GameCore/City/Combat.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28720e0
GameCore::City::Instance & Combat::EditCity() {
    return *m_pkCity;
}

// Linux XP2 RVA 0x28720f0
const GameCore::City::Instance & Combat::GetCity() const {
    return *m_pkCity;
}

} // namespace GameCore::City

#include "GameCore/District/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"

// Linux XP2 RVA 0x2872100
int GameCore::City::Combat::GetHitPointsModifier() const {
    return m_iHitPointsModifier;
}

// Linux XP2 RVA 0x2921ab0
int GameCore::City::Combat::GetRangedStrikeStrengthModifier() const {
    return m_iRangedStrikeStrengthModifier;
}

// Linux XP2 RVA 0x2921ac0
bool GameCore::City::Combat::HasSiegeProtection() const {
    return m_bSiegeProtection;
}

namespace GameCore::City {

// Linux XP2 RVA 0x2871b60
void Combat::Initialize(GameCore::City::Instance * pkCity) {
    m_pkCity = pkCity;
    m_iOuterDefenseStrengthModifier = 0;
    m_iInnerDefenseStrengthModifier = 0;
    m_iRangedStrikeStrengthModifier = 0;
    m_iHitPointsModifier = 0;
    m_bSiegeProtection = false;
    m_iAntiAirDefenseBonus = 0;
    m_iCityCombatBonus = 0;
    m_iCityFriendlyCombatBonus = 0;
    m_iAttackRangeModifier = 0;
}

// Linux XP2 RVA 0x2871ba0
void Combat::Restore() {
    auto & districts = EditCity().EditDistricts();
    auto & player = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    for (auto district = districts.Begin(); district != districts.End(); ++district) {
        auto * pDistrict = player.GetDistricts().Find(*district);
        if (pDistrict) pDistrict->GetCombat().Restore();
    }
}

// Linux XP2 RVA 0x2871c20
int Combat::GetOuterDefenseHitPoints() const {
    auto & player = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    int hitPoints = 0;
    if (player.IsFreeCities()) {
        auto * freeCity = GameCore::FreeCities::Manager::Get().GetFreeCityAt(m_pkCity->GetLocation());
        if (freeCity && freeCity->GetUrbanDefenses() > 0) {
            hitPoints = freeCity->GetUrbanDefenses();
        }
    } else {
        if (player.GetCities().GetCityUrbanDefenses() > 0) {
            hitPoints = player.GetCities().GetCityUrbanDefenses();
        }
    }
    if (hitPoints == 0) {
        const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
        const int count = static_cast<int>(buildings.GetCount());
        if (count > 0) {
            hitPoints = 0;
            int i = 0;
            do {
                const auto type = static_cast<GameCore::BuildingTypes>(i);
                if (GetCity().GetBuildings().HasBuilding(type)) {
                    auto outerDefenseHitPoints = buildings.At(static_cast<uint32_t>(i))->GetOuterDefenseHitPoints();
                    if (outerDefenseHitPoints.IsValid()) {
                        hitPoints += outerDefenseHitPoints.Get();
                    }
                }
                ++i;
            } while (i < static_cast<int>(buildings.GetCount()));
        } else {
            hitPoints = 0;
        }
    }
    hitPoints += GetHitPointsModifier();
    return hitPoints > 0 ? hitPoints : 0;
}

// Linux XP2 RVA 0x2871d60
int Combat::GetHighestOuterDefenseDamage() const {
    int highest = 0;
    for (auto district = GetCity().GetDistricts().Begin(); district != GetCity().GetDistricts().End(); ++district) {
        auto * pDistrict = GetCity().GetDistricts().Find(*district);
        if (pDistrict && pDistrict->IsComplete()) {
            const int damage = pDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER);
            if (damage > highest) highest = damage;
        }
    }
    return highest;
}

// Linux XP2 RVA 0x2871e30
int Combat::GetLastTurnAnyDistrictDamaged() const {
    int latest = -100;
    for (auto district = GetCity().GetDistricts().Begin(); district != GetCity().GetDistricts().End(); ++district) {
        auto * pDistrict = GetCity().GetDistricts().Find(*district);
        if (pDistrict && pDistrict->IsComplete()) {
            const int lastTurn = pDistrict->GetLastTurnDamaged();
            if (lastTurn > latest) latest = lastTurn;
        }
    }
    return latest;
}

// Linux XP2 RVA 0x2871ef0
bool Combat::ApplyOuterDefenseHealing(GameCore::FixedPoint iHPHealed) {
    bool finished = true;
    for (auto district = GetCity().GetDistricts().Begin(); district != GetCity().GetDistricts().End(); ++district) {
        auto * pDistrict = GetCity().GetDistricts().Find(*district);
        if (pDistrict && pDistrict->IsComplete()) {
            pDistrict->ChangeDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER,
                -iHPHealed.AsInt(), static_cast<GameCore::PlayerTypes>(-1));
            if (pDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0) finished = false;
        }
    }
    return finished;
}

// Linux XP2 RVA 0x2420290
void Combat::ChangeOuterDefenseStrengthModifier(int iDelta) {
    m_iOuterDefenseStrengthModifier += iDelta;
}

// Linux XP2 RVA 0x2921a70
int Combat::GetOuterDefenseStrengthModifier() const {
    return m_iOuterDefenseStrengthModifier;
}

// Linux XP2 RVA 0x2420270
void Combat::ChangeInnerDefenseStrengthModifier(int iDelta) {
    m_iInnerDefenseStrengthModifier += iDelta;
}

// Linux XP2 RVA 0x2921aa0
int Combat::GetInnerDefenseStrengthModifier() const {
    return m_iInnerDefenseStrengthModifier;
}

// Linux XP2 RVA 0x2420410
void Combat::ChangeRangedStrikeStrengthModifier(int iDelta) {
    m_iRangedStrikeStrengthModifier += iDelta;
}

// Linux XP2 RVA 0x241f760
void Combat::ChangeHitPointsModifier(int iDelta) {
    m_iHitPointsModifier += iDelta;
}

// Linux XP2 RVA 0x242b690
void Combat::ChangeAttackRangeModifier(int iDelta) {
    m_iAttackRangeModifier += iDelta;
}

// Linux XP2 RVA 0x2921b00
int Combat::GetAttackRangeModifier() const {
    return m_iAttackRangeModifier;
}

// Linux XP2 RVA 0x2871fe0
void Combat::SetSiegeProtection(bool bProtected) {
    m_bSiegeProtection = bProtected;
    m_pkCity->EditDistrict().SetSiegeStatus(m_pkCity->GetDistrict().IsBesieged());
}

// Linux XP2 RVA 0x2428440
void Combat::ChangeAntiAirDefenseBonus(int iDelta) {
    m_iAntiAirDefenseBonus += iDelta;
}

// Linux XP2 RVA 0x2be23a0
int Combat::GetAntiAirDefenseBonus() const {
    return m_iAntiAirDefenseBonus;
}

// Linux XP2 RVA 0x2428520
void Combat::ChangeCityCombatBonus(int iDelta) {
    m_iCityCombatBonus += iDelta;
}

// Linux XP2 RVA 0x2be23f0
int Combat::GetCityCombatBonus() const {
    return m_iCityCombatBonus;
}

// Linux XP2 RVA 0x242b330
void Combat::ChangeCityFriendlyCombatBonus(int iDelta) {
    m_iCityFriendlyCombatBonus += iDelta;
}

// Linux XP2 RVA 0x2be2430
int Combat::GetCityFriendlyCombatBonus() const {
    return m_iCityFriendlyCombatBonus;
}

// Linux XP2 RVA 0x2872030
AutoVariableString Combat::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iOuterDefenseStrengthModifier=%i, m_iInnerDefenseStrengthModifier=%i, m_iRangedStrikeStrengthModifier=%i, m_bSiegeProtection=%i",
        m_iOuterDefenseStrengthModifier, m_iInnerDefenseStrengthModifier,
        m_iRangedStrikeStrengthModifier, m_bSiegeProtection);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2872090
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Combat & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
