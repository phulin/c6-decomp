#pragma once
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/City/BuildQueueNode.hpp"
namespace GameCore::City {
inline const bool BuildQueue::IsEmpty() const {
    return GetQueue().IsEmpty();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueueNode * BuildQueue::Front() const {
    return GetQueue().Front();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueueNode * BuildQueue::Front() {
    return GetQueue().Front();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueueNode * BuildQueue::GetAt(uint uiIndex) const {
    return uiIndex < GetSize() ? GetQueue().GetAt(uiIndex) : nullptr;
}
}
namespace GameCore::City {
inline uint BuildQueue::GetSize() const {
    return GetQueue().GetSize();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetBuildingProductionModifier() const {
    return m_xBuildingProductionModifier;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetDistrictProductionModifier() const {
    return m_xDistrictProductionModifier;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetCityUnitProductionModifier() const {
    return m_xCityUnitProductionModifier;
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeWonderProductionModifier(int iDelta) {
    m_xWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeRiverWonderProductionModifier(int iDelta) {
    m_xRiverWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeRiverDistrictProductionModifier(int iDelta) {
    m_xRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeBuildingProductionModifier(int iDelta) {
    m_xBuildingProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeBuildingNonWonderProductionModifier(int iDelta) {
    m_xBuildingNonWonderProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeCityUnitProductionModifier(int iDelta) {
    m_xCityUnitProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeDistrictProductionModifier(int iDelta) {
    m_xDistrictProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeAdjacentCityRiverBuildingProductionModifier(int iDelta) {
    m_xAdjacentCityRiverBuildingProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeAdjacentCityRiverDistrictProductionModifier(int iDelta) {
    m_xAdjacentCityRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::SetIgnoreStrategicResourceRequirements(bool bIgnore) {
    m_bIgnoreStrategicResourceRequirements = bIgnore;
}
}
namespace GameCore::City {
inline const bool BuildQueue::CanIgnoreStrategicResourceRequirements() const {
    return m_bIgnoreStrategicResourceRequirements;
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeStrategicResourceRequirementModifier(int iDelta) {
    m_xStrategicResourceRequirementModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeWonderAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axWonderAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeDistrictAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axDistrictAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit, int iDelta) {
    m_axCorpsArmyDiscount[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::SetModifierValidFeatureWonders(GameCore::FeatureTypes eFeature, bool valid) {
    m_abFeaturesValidWonders[int(eFeature)] = valid;
}
}
inline void GameCore::City::BuildQueue::DoTurnDeactivate() {}
namespace GameCore::City {
inline bool BuildQueue::IsBuildingQueued(GameCore::BuildingTypes eBuilding) const {
    for (auto it = Begin(); it != End(); ++it)
        if (it->GetOrderType() == OrderTypes::ORDER_CONSTRUCT && it->GetBuildingType() == eBuilding) return true;
    return false;
}
}
