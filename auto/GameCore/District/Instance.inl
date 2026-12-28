#pragma once
#include "GameCore/District/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "FAutoArchivePriority.inl"
#include "c6elems.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/ParentPtr.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/District/InstanceLocation.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildingTypeArray.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/Functions.hpp"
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
    m_iGreatPersonPointMultiplier = static_cast<int>(unsigned(m_iGreatPersonPointMultiplier.get()) + delta);
}
}
namespace GameCore::District {
inline void Instance::ChangeGreatPersonPointAdjuster(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointAdder = static_cast<int>(unsigned(m_iGreatPersonPointAdder.get()) + delta);
}
}
namespace GameCore::District {
inline void Instance::ChangeTourismChange(int iDelta) {
    m_iTourismChange = static_cast<int>(unsigned(m_iTourismChange.get()) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraRegionalRange(int iDelta) {
    m_iExtraRegionalRange = static_cast<int>(unsigned(m_iExtraRegionalRange.get()) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraRegionalEntertainment(int iDelta) {
    m_iExtraRegionalEntertainment = static_cast<int>(unsigned(m_iExtraRegionalEntertainment.get()) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraEntertainment(int iDelta) {
    m_iExtraEntertainment = static_cast<int>(unsigned(m_iExtraEntertainment.get()) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeWithinOneHexEspionageDefenseBonus(int iDelta) {
    m_iWithinOneHexEspionageDefenseBonus = static_cast<int>(unsigned(m_iWithinOneHexEspionageDefenseBonus.get()) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeAirSlotsModifier(int iDelta) {
    m_iAirSlotsModifier = static_cast<int>(unsigned(m_iAirSlotsModifier.get()) + iDelta);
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
