#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/AreaInstance.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Manager.auto.inl"
#include <utility>

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcf400
bool Route::Portal::Instance::HasExitAt(int iExitPlotIndex) const {
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return true;
    return false;
}

// Linux XP2 RVA 0x2bcf480
bool Route::Portal::Instance::HasExitAt(const GameCore::PlotCoord & kLocation) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2bcf4b0
GameCore::PlotCoord Route::Portal::Instance::GetExitPlotLocation(uint uiIndex) const {
    if (uiIndex < m_aExitPlots.size()) return Map::GetInstance().GetPlotXY(m_aExitPlots[uiIndex]);
    return PlotCoord();
}

// Linux XP2 RVA 0x2bcf600
void Route::Portal::Instance::AddExitAt(const GameCore::PlotCoord & kLocation) {
    AddExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2bcf6e0
bool Route::Portal::Instance::AddSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it != m_aSourcePlots.end()) return false;
    Route::Portal::Instance::SourcePlotVector::base_type & sourcePlots = m_aSourcePlots;
    sourcePlots.push_back(iSourcePlot);
    return true;
}

// Linux XP2 RVA 0x2bcf7d0
bool Route::Portal::Instance::RemoveSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it == m_aSourcePlots.end()) return false;
    m_aSourcePlots.erase(it);
    return true;
}

} // namespace GameCore::Map

#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf960
bool AreaInstance::AddSourceAt(int index) {
    if (Instance::AddSourceAt(index)) {
        AttachAreas();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcf980
void AreaInstance::AttachAreas() {
    const auto& map = Map::GetInstance();
    for (int index : m_aSourcePlots) {
        const auto* plot = map.GetPlot(index);
        if (!plot) continue;
        const auto* area = plot->GetArea();
        if (area->IsMountains() && !LinksArea(area)) AddArea(area);
    }
}

// Linux XP2 RVA 0x2bcfa30
bool AreaInstance::RemoveSourceAt(int index) {
    if (Instance::RemoveSourceAt(index)) {
        m_kAreas.clear();
        AttachAreas();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcfb60
bool AreaInstance::Read(Serialization::IStream& stream, uint version) {
    if (version - 1 <= 1) {
        stream >> m_iEntrancePlotIndex;
        uint exitCount;
        stream >> exitCount;
        using ExitVectorBase = typename decltype(m_aExitPlots)::base_type;
        ExitVectorBase& exits = m_aExitPlots;
        for (uint i = 0; i < exitCount; ++i) {
            uint serializedIndex;
            stream >> serializedIndex;
            int index = serializedIndex;
            exits.push_back(std::move(index));
        }

        if (version >= 2) {
            uint sourceCount;
            stream >> sourceCount;
            SourcePlotVector::base_type& sources = m_aSourcePlots;
            for (uint i = 0; i < sourceCount; ++i) {
                uint serializedIndex;
                stream >> serializedIndex;
                int index = serializedIndex;
                sources.push_back(std::move(index));
            }
        } else {
            m_aSourcePlots.clear();
            auto& map = Map::EditInstance();
            const auto improvement = GameCore::Types::GetIndex(
                GameCore::ImprovementTypes(0xb94f099c));
            // Linux XP2 RVA 0x2bd0b20
            map.IterateNeighbors(map.GetPlotXY(m_iEntrancePlotIndex), 1,
                [this, improvement](const GameCore::Map::Plot::Instance* plot) {
                    if (plot->GetImprovementType() == improvement) {
                        SourcePlotVector::base_type& sources = m_aSourcePlots;
                        sources.push_back(plot->GetIndex());
                    }
                });
        }

        AttachAreas();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcfd00
bool AreaInstance::Write(Serialization::OStream& stream) const {
    stream << m_iEntrancePlotIndex;
    uint exitCount = m_aExitPlots.size();
    stream << exitCount;
    for (uint i = 0; i < m_aExitPlots.size(); ++i) stream << m_aExitPlots[i];
    uint sourceCount = m_aSourcePlots.size();
    stream << sourceCount;
    for (uint i = 0; i < m_aSourcePlots.size(); ++i) stream << m_aSourcePlots[i];
    return true;
}

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map::Route {
const uint RouteManager_CurrentVersion = 1;
const uint PortalManager_CurrentVersion = 1;
const uint AreaPortal_CurrentVersion = 2;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcfde0
const GameCore::Map::Route::Manager & Route::Manager::Get() {
    return *static_cast<const Route::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe20
const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Route::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe40
GameCore::Map::Route::Manager & Route::Manager::Edit() {
    return *static_cast<Route::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfea0
void Route::Manager::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2bcff10
Route::Manager * Route::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Route_Instance.cpp"),
        0x17c, 0x33, 0) Route::Manager(pkParent);
}

// Linux XP2 RVA 0x2bd0020
void Route::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    GetPropertyValueManager()->RegisterKey("Route");
    m_kMapAreaPortals.Initialize(pkParent->GetGridWidth(), pkParent->GetGridHeight());
}

// Linux XP2 RVA 0x2bd00f0
bool Route::Manager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    if (uiBlockSize) {
        uint uiVersion;
        loadFrom >> uiVersion;
        ReadPortals(loadFrom);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0120
bool Route::Manager::ReadPortals(Serialization::IStream & loadFrom) {
    uint uiVersion;
    loadFrom >> uiVersion;
    if (!uiVersion) return true;

    uint uiWidth;
    uint uiHeight;
    uint uiCount;
    loadFrom >> uiWidth;
    loadFrom >> uiHeight;
    loadFrom >> uiCount;
    m_kMapAreaPortals.Initialize(uiWidth, uiHeight);
    if (!uiCount) return true;

    m_kMapAreaPortals.Reserve(uiCount);
    uint uiRecordVersion;
    loadFrom >> uiRecordVersion;
    for (uint i = 0; i < uiCount; ++i) {
        GameCore::Map::Route::Portal::AreaInstance kPortal;
        kPortal.Read(loadFrom, uiRecordVersion);
        auto * pkPortal = m_kMapAreaPortals.AddAt(kPortal.GetEntrancePlotIndex());
        *pkPortal = std::move(kPortal);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0230
bool Route::Manager::Write(Serialization::OStream & saveTo) const {
    saveTo << RouteManager_CurrentVersion;
    WritePortals(saveTo);
    return true;
}

// Linux XP2 RVA 0x2bd0260
bool Route::Manager::WritePortals(Serialization::OStream & saveTo) const {
    saveTo << PortalManager_CurrentVersion;

    saveTo << m_kMapAreaPortals.GetWidth();
    saveTo << m_kMapAreaPortals.GetHeight();
    saveTo << m_kMapAreaPortals.GetInstanceCount();
    if (m_kMapAreaPortals.GetInstanceCount()) {
        saveTo << AreaPortal_CurrentVersion;
        for (const auto & kPortal : m_kMapAreaPortals)
            kPortal.Write(saveTo);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0480
const GameCore::Map::Route::Portal::Instance * Route::Manager::GetPortalAtPlot(int iX, int iY) const {
    return m_kMapAreaPortals.GetAt(iX, iY);
}

// Linux XP2 RVA 0x2bd04a0
const GameCore::Map::Route::Portal::Instance * Route::Manager::GetPortalAtPlot(
    const GameCore::PlotCoord & kLocation) const {
    return m_kMapAreaPortals.GetAt(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x2bd04b0
const GameCore::Map::Route::Portal::Instance * Route::Manager::GetPortalAtPlot(
    const GameCore::Map::Plot::Instance * pkPlot) const {
    if (!pkPlot) return nullptr;
    return m_kMapAreaPortals.GetAt(pkPlot->GetX(), pkPlot->GetY());
}

// Linux XP2 RVA 0x2bd04f0
GameCore::Map::Route::Portal::AreaInstance * Route::Manager::AddPortalAtPlot(
    const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kSourceLocation) {
    auto * pkPortal = m_kMapAreaPortals.EditAt(kLocation);
    if (!pkPortal) {
        pkPortal = m_kMapAreaPortals.AddAt(kLocation);
        pkPortal->Initialize(GameCore::Map::GetInstance().GetPlotIndex(kLocation));
    }
    static_cast<GameCore::Map::Route::Portal::Instance *>(pkPortal)->AddSourceAt(kSourceLocation);
    AddPortalLinks(kLocation, pkPortal);
    return pkPortal;
}

// Linux XP2 RVA 0x2bd06c0
void Route::Manager::RemovePortalAtPlot(
    const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kSourceLocation) {
    auto * pkPortal = m_kMapAreaPortals.EditAt(kLocation);
    if (!pkPortal) return;
    if (static_cast<GameCore::Map::Route::Portal::Instance *>(pkPortal)->RemoveSourceAt(kSourceLocation))
        RemovePortalLinks(pkPortal);
    if (pkPortal->GetSourcePlots().empty()) m_kMapAreaPortals.RemoveAt(kLocation);
}

// Linux XP2 RVA 0x2bd07b0
void Route::Manager::RemoveAllPortalsAtPlot(const GameCore::PlotCoord & kLocation) {
    auto * pkPortal = m_kMapAreaPortals.EditAt(kLocation);
    if (pkPortal) {
        GameCore::Map::Route::Portal::Instance::SourcePlotVector aSourcePlots =
            pkPortal->GetSourcePlots();
        bool bRemoved = false;
        for (int iSourcePlot : aSourcePlots) {
            if (pkPortal->RemoveSourceAt(iSourcePlot)) bRemoved = true;
        }
        if (bRemoved) RemovePortalLinks(pkPortal);
        if (pkPortal->GetSourcePlots().empty()) m_kMapAreaPortals.RemoveAt(kLocation);
    }
}

// Linux XP2 RVA 0x2bd0590
void Route::Manager::AddPortalLinks(
    const GameCore::PlotCoord & kNewPortalLocation,
    GameCore::Map::Route::Portal::AreaInstance * pkNewPortal) {
    if (!pkNewPortal) return;

    const GameCore::Map::IInstance & kMap = GameCore::Map::GetInstance();
    for (auto & kOtherPortal : m_kMapAreaPortals) {
        if (&kOtherPortal == pkNewPortal || !kOtherPortal.LinksAnyArea(pkNewPortal->GetAreas()))
            continue;

        if (!GameCore::Map::IsAdjacentPlotCoord(
                kOtherPortal.GetEntrancePlotLocation(), kNewPortalLocation,
                kMap.GetGridWidth(), kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY())) {
            kOtherPortal.AddExitAt(kNewPortalLocation);
            pkNewPortal->AddExitAt(kOtherPortal.GetEntrancePlotLocation());
        }
    }
}

// Linux XP2 RVA 0x2bd0730
void Route::Manager::RemovePortalLinks(
    const GameCore::Map::Route::Portal::AreaInstance * pkPortal) {
    for (auto & kOtherPortal : m_kMapAreaPortals) {
        if (&kOtherPortal != pkPortal && !kOtherPortal.LinksAnyArea(pkPortal->GetAreas()))
            kOtherPortal.RemoveExitAt(pkPortal->GetEntrancePlotIndex());
    }
}

// Linux XP2 RVA 0x2bd08d0
const GameCore::Map::Route::Portal::AreaInstance * Route::Manager::GetIndexedPortal(uint uiIndex) const {
    return m_kMapAreaPortals.GetAtInstanceIndex(uiIndex);
}

// Linux XP2 RVA 0x2bd0910
const GameCore::Map::Area::Instance * Route::Manager::GetSharedArea(
    const GameCore::PlotCoord & kLocation1, const GameCore::PlotCoord & kLocation2) const {
    const auto * pkPortal1 = static_cast<const GameCore::Map::Route::Portal::AreaInstance *>(
        GetPortalAtPlot(kLocation1));
    const auto * pkPortal2 = static_cast<const GameCore::Map::Route::Portal::AreaInstance *>(
        GetPortalAtPlot(kLocation2));
    if (!pkPortal1 || !pkPortal2) return nullptr;

    for (const auto * pkArea : pkPortal1->GetAreas())
        if (pkArea && pkPortal2->LinksArea(pkArea)) return pkArea;
    return nullptr;
}

// Linux XP2 RVA 0x2bd09b0
int Route::Manager::GetSourcePlotInArea(
    const GameCore::Map::Area::Instance * pkArea,
    const GameCore::Map::Route::Portal::Instance::SourcePlotVector & aPlots) const {
    const GameCore::Map::IInstance & kMap = GameCore::Map::GetInstance();
    for (int iPlotIndex : aPlots) {
        const auto * pkPlot = kMap.GetPlot(iPlotIndex);
        if (pkPlot && pkPlot->GetArea() == pkArea) return iPlotIndex;
    }
    return -1;
}

} // namespace GameCore::Map

namespace GameCore::Map::Route {

uint Manager::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Route

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcf310
Route::Connections Route::Instance::GetExplicitConnections() const {
    const auto* value = GetProperties().FindVariant(0x4aacad17u);
    if (value) return Route::Connections(static_cast<std::uint64_t>(*value));
    return Route::Connections();
}

// Linux XP2 RVA 0x2bcf360
const GameCore::Map::Route::Instance::PropertyMap & Route::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(GameCore::Map::Properties::Route);
}

// Linux XP2 RVA 0x2bcf380
GameCore::Map::Route::Instance::PropertyMap & Route::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(GameCore::Map::Properties::Route);
}

// Linux XP2 RVA 0x2bcf3a0
void Route::Portal::Instance::Initialize(int iEntrancePlotIndex) {
    m_iEntrancePlotIndex = iEntrancePlotIndex;
    m_aSourcePlots.clear();
}

// Linux XP2 RVA 0x2bcf3b0
GameCore::PlotCoord Route::Portal::Instance::GetEntrancePlotLocation() const {
    return Map::GetInstance().GetPlotXY(m_iEntrancePlotIndex);
}

// Linux XP2 RVA 0x2bcf3e0
const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetEntrancePlot() const {
    return Map::GetInstance().GetPlot(m_iEntrancePlotIndex);
}

// Linux XP2 RVA 0x2bcf510
const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetExitPlot(uint uiExitIndex) const {
    if (uiExitIndex >= m_aExitPlots.size()) return nullptr;
    return Map::GetInstance().GetPlot(m_aExitPlots[uiExitIndex]);
}

} // namespace GameCore::Map

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcfa60
bool AreaInstance::LinksArea(const GameCore::Map::Area::Instance* area) const {
    for (const auto* linked : m_kAreas) {
        if (linked == area) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcfab0
void AreaInstance::AddArea(const GameCore::Map::Area::Instance* area) {
    AreaArray::base_type& areas = m_kAreas;
    areas.push_back(area);
}

// Linux XP2 RVA 0x2bcfad0
bool AreaInstance::LinksAnyArea(const AreaArray& other) const {
    for (const auto* area : m_kAreas) {
        for (const auto* candidate : other) {
            if (area == candidate) return true;
        }
    }
    return false;
}

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcff90
Route::Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent) {}

// Linux XP2 RVA 0x2bd0070
Data::TypedVariantManager * Route::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2bd00d0
void GameCore::Map::Route::Manager::Uninitialize() {
}

// Linux XP2 RVA 0x2bd00e0
void GameCore::Map::Route::Manager::Reset() {
}
