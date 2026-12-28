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
#include "GameCore/Map/Plot/ImprovementOwner.inl"
#include "GameCore/Map/Plot/GeographyAccess.inl"
#include "GameCore/Map/Plot/LandmassAccess.inl"
#include "GameCore/Map/Plot/RouteType.inl"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Reflection/RiverInfo1.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/Bitfield.inl"
#include "Serialization/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Functions.hpp"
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
inline GameCore::DistrictTypes Plot::Instance::GetDistrictType() const {
    return GetCityAttributes().GetDistrictType();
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
inline bool Plot::Instance::IsDistrict() const {
    return GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1);
}
}
namespace GameCore::Map {
inline GameCore::PlayerTypes Plot::Instance::GetOwner() const {
    return GetCityAttributes().GetOwningCity().GetOwner();
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsOwned() const {
    return GetCityAttributes().GetOwningCity().GetOwner() != static_cast<PlayerTypes>(-1);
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
inline bool Plot::Instance::IsCity() const {
    return GetCityAttributes().IsCity();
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
namespace GameCore::Map::Plot {
inline const GameCore::Map::Route::Instance Instance::GetRoute() const {
    return Route::Instance(const_cast<Instance*>(this));
}
}
namespace GameCore::Map::Plot {
inline GameCore::Map::Route::Instance Instance::EditRoute() {
    return Route::Instance(this);
}
}
namespace GameCore::Map {
inline GameCore::EraTypes Plot::Instance::GetRouteEra() const {
    return static_cast<GameCore::EraTypes>(m_kVariants.m_eRouteEra);
}
}
namespace GameCore::Map {
inline void Plot::Instance::ChangeRiverCrossingCount(int iChange) {
    m_kConstants.m_iRiverCrossingCount += iChange;
}
}
namespace GameCore::Map {
inline bool Plot::Instance::IsAllowImpassableMovement() const {
    return false;
}
}
namespace GameCore::Map {
inline void Plot::Instance::ChangeResourceCount(int iChange) {
    SetResourceCount(GetResourceCount() + iChange);
}
}
namespace GameCore::Map::Plot {
inline void Instance::UpdateRiverCrossing(GameCore::DirectionTypes eIndex) {
    const auto* pPlot = Context::Globals::GetMap()->GetAdjacentPlot(
        m_kConstants.m_iX, m_kConstants.m_iY, eIndex);
    bool bValid = false;
    if (!pPlot || (!pPlot->IsWater() && !IsWater())) {
        switch (eIndex) {
        case static_cast<DirectionTypes>(0):
            if (pPlot) bValid = pPlot->IsNEOfRiver();
            break;
        case static_cast<DirectionTypes>(1): bValid = IsWOfRiver(); break;
        case static_cast<DirectionTypes>(2): bValid = IsNWOfRiver(); break;
        case static_cast<DirectionTypes>(3): bValid = IsNEOfRiver(); break;
        case static_cast<DirectionTypes>(4):
            if (pPlot) bValid = pPlot->IsWOfRiver();
            break;
        case static_cast<DirectionTypes>(5):
            if (pPlot) bValid = pPlot->IsNWOfRiver();
            break;
        default: break;
        }
    }
    if (bValid != IsRiverCrossing(eIndex)) {
        const char iFlowMask = static_cast<char>(1u << static_cast<uint>(eIndex));
        if (bValid) {
            m_kConstants.m_cRiverCrossing |= iFlowMask;
            ChangeRiverCrossingCount(1);
        } else {
            m_kConstants.m_cRiverCrossing &= ~iFlowMask;
            ChangeRiverCrossingCount(-1);
        }
    }
}
}
namespace GameCore::Map::Plot {
inline void Instance::UpdateCliffCrossing(GameCore::DirectionTypes eIndex) {
    bool bValid = false;
    const auto* pPlot = Context::Globals::GetMap()->GetAdjacentPlot(
        m_kConstants.m_iX, m_kConstants.m_iY, eIndex);
    if (pPlot) {
        if (pPlot->IsWater() != IsWater()) {
            switch (eIndex) {
            case static_cast<DirectionTypes>(0): bValid = pPlot->IsNEOfCliff(); break;
            case static_cast<DirectionTypes>(1): bValid = IsWOfCliff(); break;
            case static_cast<DirectionTypes>(2): bValid = IsNWOfCliff(); break;
            case static_cast<DirectionTypes>(3): bValid = IsNEOfCliff(); break;
            case static_cast<DirectionTypes>(4): bValid = pPlot->IsWOfCliff(); break;
            case static_cast<DirectionTypes>(5): bValid = pPlot->IsNWOfCliff(); break;
            default: break;
            }
        }
        if (IsCliffCrossing(eIndex) != bValid) {
            const char iCliffMask = static_cast<char>(1u << static_cast<uint>(eIndex));
            if (bValid) m_kConstants.m_cCliffCrossing |= iCliffMask;
            else m_kConstants.m_cCliffCrossing &= static_cast<char>(~iCliffMask);
        }
    }
}
}
namespace GameCore::Map::Plot {
inline bool Instance::IsAdjacentOwnedByOtherPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot && pAdjacentPlot->GetOwner() != static_cast<PlayerTypes>(-1) &&
            pAdjacentPlot->GetOwner() != ePlayer) return true;
    }
    return false;
}
}
namespace GameCore::Map::Plot {
inline AutoVariableString Instance::toString() const {
    AutoVariableString text;
    return text;
}
}
