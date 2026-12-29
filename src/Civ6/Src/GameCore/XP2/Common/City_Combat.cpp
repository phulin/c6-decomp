#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/City/Combat.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Combat = 7;

// Linux XP2 RVA 0x2871980
OStream& operator<<(OStream& stream, const GameCore::City::Combat& value) {
    stream << CurrentVersion_City_Combat;
    stream << value.m_iOuterDefenseStrengthModifier;
    stream << value.m_iInnerDefenseStrengthModifier;
    stream << value.m_iRangedStrikeStrengthModifier;
    stream << value.m_bSiegeProtection;
    stream << value.m_iAntiAirDefenseBonus;
    stream << value.m_iCityCombatBonus;
    stream << value.m_iCityFriendlyCombatBonus;
    stream << value.m_iAttackRangeModifier;
    stream << value.m_iHitPointsModifier;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2871a10
IStream& operator>>(IStream& stream, GameCore::City::Combat& value) {
    int version;
    stream >> version;
    stream >> value.m_iOuterDefenseStrengthModifier;
    stream >> value.m_iInnerDefenseStrengthModifier;
    stream >> value.m_iRangedStrikeStrengthModifier;
    ReadVersioned(stream, value.m_bSiegeProtection, version, 2, false);
    ReadVersioned(stream, value.m_iAntiAirDefenseBonus, version, 3, 0);
    ReadVersioned(stream, value.m_iCityCombatBonus, version, 4, 0);
    ReadVersioned(stream, value.m_iCityFriendlyCombatBonus, version, 5, 0);
    ReadVersioned(stream, value.m_iAttackRangeModifier, version, 6, 0);
    ReadVersioned(stream, value.m_iHitPointsModifier, version, 7, 0);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "au/GameCore/City/Combat.cpp.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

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

// Linux XP2 RVA 0x2871fe0
void Combat::SetSiegeProtection(bool bProtected) {
    m_bSiegeProtection = bProtected;
    m_pkCity->EditDistrict().SetSiegeStatus(m_pkCity->GetDistrict().IsBesieged());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2872090
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Combat & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
