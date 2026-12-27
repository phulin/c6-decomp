#include "GameCore/Map/Route/Portal/Instance.inl"
#include "GameCore/Map/Route/Manager.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/Map/SparseAttributeTable.inl"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Map/Route/Manager.cpp.h"
#include <utility>

namespace GameCore::Map::Route {
const uint RouteManager_CurrentVersion = 1;
const uint PortalManager_CurrentVersion = 1;
const uint AreaPortal_CurrentVersion = 2;
}

// Linux XP2 RVA 0x2bd00d0
void GameCore::Map::Route::Manager::Uninitialize() {
}

// Linux XP2 RVA 0x2bd00e0
void GameCore::Map::Route::Manager::Reset() {
}

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcfde0
const GameCore::Map::Route::Manager & Route::Manager::Get() {
    return *static_cast<const Route::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe00
const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Route::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe20
const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Route::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe40
GameCore::Map::Route::Manager & Route::Manager::Edit() {
    return *static_cast<Route::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe60
GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Route::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe80
GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Route::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfea0
void Route::Manager::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2bcff10
Route::Manager * Route::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Route_Instance.cpp",
        0x17c, 0x33, 0) Route::Manager(pkParent);
}

// Linux XP2 RVA 0x2bcff90
Route::Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent) {}

// Linux XP2 RVA 0x2bd0020
void Route::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    GetPropertyValueManager()->RegisterKey("Route");
    m_kMapAreaPortals.Initialize(pkParent->GetGridWidth(), pkParent->GetGridHeight());
}

// Linux XP2 RVA 0x2bd0070
Data::TypedVariantManager * Route::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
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

    uint uiWidth = m_kMapAreaPortals.GetWidth();
    saveTo << uiWidth;
    uint uiHeight = m_kMapAreaPortals.GetHeight();
    saveTo << uiHeight;
    saveTo << m_kMapAreaPortals.GetInstanceCount();
    if (m_kMapAreaPortals.GetInstanceCount()) {
        saveTo << AreaPortal_CurrentVersion;
        for (const auto & kPortal : m_kMapAreaPortals)
            kPortal.Write(saveTo);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0420
const GameCore::Map::Route::Portal::Instance * Route::Manager::GetPortalAtPlot(int iPlotIndex) const {
    return m_kMapAreaPortals.GetAt(iPlotIndex);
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
    if (!pkPortal) return;

    GameCore::Map::Route::Portal::Instance::SourcePlotVector aSourcePlots =
        pkPortal->GetSourcePlots();
    bool bRemoved = false;
    for (int iSourcePlot : aSourcePlots) {
        if (pkPortal->RemoveSourceAt(iSourcePlot)) bRemoved = true;
    }
    if (bRemoved) RemovePortalLinks(pkPortal);
    if (pkPortal->GetSourcePlots().empty()) m_kMapAreaPortals.RemoveAt(kLocation);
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
