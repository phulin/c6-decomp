#pragma once
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/PlotCoord.hpp"
#include "Data/TypedVariant.hpp"
namespace GameCore::Map::Plot {
inline const GameCore::Map::Improvement::Instance Instance::GetImprovement() const {
    return Improvement::Instance(const_cast<Instance*>(this));
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::ComponentID Instance::GetImprovementID() const {
    return GameCore::Player::ComponentID(GetImprovementOwner(), GetIndex(),
        static_cast<GameCore::Player::ComponentID::Type>(0x46));
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsAt(int x, int y) const {
    return m_kConstants.m_iX == x && m_kConstants.m_iY == y;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsStartingPlot() const {
    return m_kVariants.m_bStartingPlot;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsUnit() const {
    return m_kVariants.m_cUnitCount > 0;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsNEOfRiver() const {
    return m_kConstants.m_bNEOfRiver;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsWOfRiver() const {
    return m_kConstants.m_bWOfRiver;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsNWOfRiver() const {
    return m_kConstants.m_bNWOfRiver;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsNEOfCliff() const {
    return m_kConstants.m_bNEOfCliff;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsWOfCliff() const {
    return m_kConstants.m_bWOfCliff;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsNWOfCliff() const {
    return m_kConstants.m_bNWOfCliff;
}
}
namespace GameCore::Map {
inline int Plot::Instance::GetRiverCrossingCount() const {
    return m_kConstants.m_iRiverCrossingCount;
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Instance * Plot::Instance::GetRegion() {
    return m_pkRegion;
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::PlotID Plot::Instance::GetComponentID() const {
    return PlotID(static_cast<PlayerTypes>(-1), GetIndex(), GameCore::Player::ComponentID::MAP_PLOT);
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord Plot::Instance::GetLocation() const {
    return PlotCoord(m_kConstants.m_iX, m_kConstants.m_iY);
}
}
namespace GameCore::Map {
inline void Plot::Instance::SetFeatureHasBeenAdded(bool bNewValue) {
    m_kVariants.m_bFeatureAdded = bNewValue;
}
}
namespace GameCore::Map {
inline void Plot::Instance::SetFeatureAsVolatile(bool bNewValue) {
    m_kVariants.m_bIsFeatureVolatile = bNewValue;
}
}
namespace GameCore::Map {
inline void Plot::Instance::SetStartingPlot(bool bNewValue) {
    m_kVariants.m_bStartingPlot = bNewValue;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsBeingWorked() const {
    return GetWorkerCount() > 0;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsRoute() const {
    return m_kVariants.m_eRouteType != -1;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsRoutePillaged() const {
    return m_kVariants.m_bRoutePillaged;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsRouteBridged() const {
    return m_kVariants.m_bRouteIsBridgey;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsCliffCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cCliffCrossing & (1u << static_cast<uint>(eIndex)));
}
}
namespace GameCore::Map {
inline uint16 Plot::Instance::GetFeatureLayoutIndex() const {
    return m_kVariants.m_uiFeatureLayoutIndex;
}
}
namespace GameCore::Map {
inline void Plot::Instance::SetFeatureLayoutIndex(int iIndex) {
    m_kVariants.m_uiFeatureLayoutIndex = iIndex;
}
}
namespace GameCore::Map::Plot {
inline bool Instance::IsForcedWorkedState() const {
    if (GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const auto& properties = GetImprovement().GetProperties();
    const Data::TypedVariant* pProp = properties.FindVariant(0xd4c291d2u);
    return pProp && static_cast<int>(*pProp) != 0;
}
}
namespace GameCore::Map::Plot {
inline bool Instance::IsFlatlands() const {
    return !IsWater() && !IsHills() && !IsMountain();
}
}
