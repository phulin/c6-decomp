#pragma once
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Yields/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Bitfield.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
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
