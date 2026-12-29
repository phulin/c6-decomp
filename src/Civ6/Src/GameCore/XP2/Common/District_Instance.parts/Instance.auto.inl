#pragma once
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
namespace GameCore::District {
inline FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}
}
inline void GameCore::District::Instance::MarkForDelete() { m_MarkedForDelete = true; }
inline bool GameCore::District::Instance::IsComplete() const { return m_bIsComplete.get(); }
inline GameCore::DistrictTypes GameCore::District::Instance::GetType() const { return m_eDistrictType.get(); }
inline int GameCore::District::Instance::GetGreatPersonPointMultiplier() const { return m_iGreatPersonPointMultiplier.get(); }
inline int GameCore::District::Instance::GetGreatPersonPointAdjuster() const { return m_iGreatPersonPointAdder.get(); }
inline int GameCore::District::Instance::GetTourismChange() const { return m_iTourismChange.get(); }
inline int GameCore::District::Instance::GetExtraRegionalRange() const { return m_iExtraRegionalRange.get(); }
inline int GameCore::District::Instance::GetExtraRegionalEntertainment() const { return m_iExtraRegionalEntertainment.get(); }
inline int GameCore::District::Instance::GetExtraEntertainment() const { return m_iExtraEntertainment.get(); }
inline int GameCore::District::Instance::GetWithinOneHexEspionageDefenseBonus() const { return m_iWithinOneHexEspionageDefenseBonus.get(); }
inline int GameCore::District::Instance::GetLastTurnDamaged() const { return m_iLastTurnDamaged.get(); }
inline GameCore::District::Combat & GameCore::District::Instance::GetCombat() { return m_kCombat; }
inline int GameCore::District::Instance::GetCost() const { return m_iCost.get(); }
inline const ::Data::TypedVariantMap & GameCore::District::Instance::GetDynamicProperties() const { return m_kProperties.get(); }
namespace GameCore::District {
inline void Instance::ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}
}
namespace GameCore::District {
inline int Instance::GetYieldChange(GameCore::YieldTypes eYield) const {
    return m_aYieldChanges.get()[int(eYield)];
}
}
namespace GameCore::District {
inline void Instance::ChangeBaseYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aBaseYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}
}
namespace GameCore::District {
inline int Instance::GetBaseYieldChange(GameCore::YieldTypes eYield) const {
    return m_aBaseYieldChanges.get()[int(eYield)];
}
}
namespace GameCore::District {
inline void Instance::ChangeAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldAdjacencyModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeGreatPersonPointMultiplier(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointMultiplier += delta;
}
}
namespace GameCore::District {
inline void Instance::ChangeGreatPersonPointAdjuster(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointAdder += delta;
}
}
namespace GameCore::District {
inline void Instance::ChangeTourismChange(int iDelta) {
    m_iTourismChange += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraRegionalRange(int iDelta) {
    m_iExtraRegionalRange += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraRegionalEntertainment(int iDelta) {
    m_iExtraRegionalEntertainment += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraEntertainment(int iDelta) {
    m_iExtraEntertainment += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeWithinOneHexEspionageDefenseBonus(int iDelta) {
    m_iWithinOneHexEspionageDefenseBonus += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeAirSlotsModifier(int iDelta) {
    m_iAirSlotsModifier += iDelta;
}
}
namespace GameCore::District {
inline uint Instance::GetID() const {
    return m_id.get();
}
}
namespace GameCore::District {
inline bool Instance::CanAttack() const {
    return GetAttackStrength(false) > FixedPoint(0);
}
}
namespace GameCore::District {
inline bool Instance::HasRemainingAttacks() const {
    return m_iRemainingAttacks.get() > 0;
}
}
namespace GameCore::District {
inline void Instance::SetCost(int iNewValue) {
    m_iCost = iNewValue;
}
}
namespace GameCore::District {
inline void Instance::SetPillaged(bool bPillaged) {
    m_bPillaged = bPillaged;
}
}
namespace GameCore::District {
inline int Instance::GetAirUnitCount() const {
    const auto & kChildren = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    int iUnitCount = 0;
    for (auto it = kChildren.begin(); it != kChildren.end(); ++it) {
        if (it->GetType() != Player::ComponentID::UNIT) continue;
        const auto & pkPlayer = Context::Globals::GetPlayer(GetOwner());
        const auto & pkPlayerUnits = pkPlayer.GetUnits();
        Unit::Instance * pkUnit = pkPlayerUnits.Find(it->GetID());
        if (pkUnit && pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR) ++iUnitCount;
    }
    return iUnitCount;
}
}
namespace GameCore::District {
inline void Instance::SetLocation(int iX, int iY) {
    m_kLocation.edit().x = iX;
    m_kLocation.edit().y = iY;
}
}
namespace GameCore::District {
inline void Instance::SetType(GameCore::DistrictTypes eType) {
    m_eDistrictType = eType;
}
}
namespace GameCore::District {
inline int Instance::GetX() const {
    return m_kLocation.get().x;
}
}
namespace GameCore::District {
inline int Instance::GetY() const {
    return m_kLocation.get().y;
}
}
namespace GameCore::District {
inline int Instance::GetAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldAdjacencyModifiers.get()[int(eYield)];
}
}
namespace GameCore::District {
inline void Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return;
    m_aGreatPersonPointChanges.edit()[index] = xValue;
}
}
namespace GameCore::District {
inline bool Instance::HasWalls() const {
    return GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) < GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
}
}
namespace GameCore::District {
inline bool Instance::IsBarbarian() const {
    return Context::Globals::GetPlayer(GetOwner()).IsBarbarian();
}
}
namespace GameCore::District {
inline void Instance::AddAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange) {
    const AppealYieldChange row{eYield, iRequiredAppeal, iYieldChange};
    m_aAppealYieldChanges.edit().push_back(row);
}
}
namespace GameCore::District {
inline void Instance::SetCityID(GameCore::IDType idCity) {
    m_iCityID = idCity;
}
}
namespace GameCore::District {
inline void Instance::SetLastTurnDamaged(int iTurn) {
    m_iLastTurnDamaged = iTurn;
}
}
namespace GameCore::District {
inline void Instance::RemoveAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange) {
    auto it = eastl::find_if(m_aAppealYieldChanges.edit().begin(), m_aAppealYieldChanges.edit().end(),
        [eYield, iRequiredAppeal, iYieldChange](const AppealYieldChange& row) {
            return row.m_eYield == eYield && row.m_iRequiredAppeal == iRequiredAppeal &&
                row.m_iYieldChange == iYieldChange;
        });
    if (it != m_aAppealYieldChanges.edit().end())
        if (it != m_aAppealYieldChanges.edit().end())
            m_aAppealYieldChanges.edit().erase(it);
}
}
