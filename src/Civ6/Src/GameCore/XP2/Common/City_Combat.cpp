#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2871980
OStream& operator<<(OStream& stream, const GameCore::City::Combat& value) {
    stream << CurrentVersion;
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

namespace GameCore::City {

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
