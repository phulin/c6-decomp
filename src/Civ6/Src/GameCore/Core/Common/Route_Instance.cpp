#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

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

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include <utility>

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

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

// Linux XP2 RVA 0x2bcf510
const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetExitPlot(uint uiExitIndex) const {
    if (uiExitIndex >= m_aExitPlots.size()) return nullptr;
    return Map::GetInstance().GetPlot(m_aExitPlots[uiExitIndex]);
}

// Linux XP2 RVA 0x2bcf600
void Route::Portal::Instance::AddExitAt(const GameCore::PlotCoord & kLocation) {
    AddExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2bcf6e0
bool Route::Portal::Instance::AddSourceAt(int iSourcePlot) {
    if (iSourcePlot != -1) {
        const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
        if (it == m_aSourcePlots.end()) {
            Route::Portal::Instance::SourcePlotVector::base_type & sourcePlots = m_aSourcePlots;
            sourcePlots.push_back(iSourcePlot);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bcf7d0
bool Route::Portal::Instance::RemoveSourceAt(int iSourcePlot) {
    if (iSourcePlot != -1) {
        const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
        if (it != m_aSourcePlots.end()) {
            m_aSourcePlots.erase(it);
            return true;
        }
    }
    return false;
}

} // namespace GameCore::Map

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf960
bool AreaInstance::AddSourceAt(int index) {
    if (Instance::AddSourceAt(index)) {
        AttachAreas();
        return true;
    }
    return false;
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

// Linux XP2 RVA 0x2bcfa60
bool AreaInstance::LinksArea(const GameCore::Map::Area::Instance* area) const {
    for (const auto* linked : m_kAreas) {
        if (linked == area) return true;
    }
    return false;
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

// Linux XP2 RVA 0x2bcfab0
void AreaInstance::AddArea(const GameCore::Map::Area::Instance* area) {
    AreaArray::base_type& areas = m_kAreas;
    areas.push_back(area);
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
    stream << m_aExitPlots.size();
    for (uint i = 0; i < m_aExitPlots.size(); ++i) stream << m_aExitPlots[i];
    stream << m_aSourcePlots.size();
    for (uint i = 0; i < m_aSourcePlots.size(); ++i) stream << m_aSourcePlots[i];
    return true;
}

} // namespace GameCore::Map::Route::Portal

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
        C6_GAME_FILE(R"(Core\Common\Route_Instance.cpp)", "Core/Common/Route_Instance.cpp"),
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

} // namespace GameCore::Map

// Linux XP2 RVA 0x2bd00d0
void GameCore::Map::Route::Manager::Uninitialize() {
}

// Linux XP2 RVA 0x2bd00e0
void GameCore::Map::Route::Manager::Reset() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd00f0
bool Route::Manager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    if (uiBlockSize) {
        uint uiVersion;
        loadFrom >> uiVersion;
        ReadPortals(loadFrom);
    }
    return true;
}

} // namespace GameCore::Map

namespace GameCore::Map::Route {

const uint RouteManager_CurrentVersion = 1;

} // namespace GameCore::Map::Route

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd0230
bool Route::Manager::Write(Serialization::OStream & saveTo) const {
    saveTo << RouteManager_CurrentVersion;
    WritePortals(saveTo);
    return true;
}

// Linux XP2 RVA 0x2bd0120
bool Route::Manager::ReadPortals(Serialization::IStream & loadFrom) {
    bool bSuccess = true;

    uint uiVersion;
    loadFrom >> uiVersion;

    if (uiVersion >= 1) {
        uint uiWidth, uiHeight, uiInstanceCount;
        loadFrom >> uiWidth;
        loadFrom >> uiHeight;
        loadFrom >> uiInstanceCount;

        m_kMapAreaPortals.Initialize(uiWidth, uiHeight);

        if (uiInstanceCount > 0) {
            m_kMapAreaPortals.Reserve(uiInstanceCount);

            uint uiPortalInstanceVersion;
            loadFrom >> uiPortalInstanceVersion;

            for (uint uiIndex = 0; uiIndex < uiInstanceCount; ++uiIndex) {
                GameCore::Map::Route::Portal::AreaInstance kTempPortal;
                kTempPortal.Read(loadFrom, uiPortalInstanceVersion);

                auto * pkPortal = m_kMapAreaPortals.AddAt(kTempPortal.GetEntrancePlotIndex());
                *pkPortal = std::move(kTempPortal);
            }
        }
    }
    return bSuccess;
}

} // namespace GameCore::Map

namespace GameCore::Map::Route {

const uint PortalManager_CurrentVersion = 1;

const uint AreaPortal_CurrentVersion = 2;

} // namespace GameCore::Map::Route

namespace GameCore::Map {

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

// Linux XP2 RVA 0x2bd0070
Data::TypedVariantManager * Route::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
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
    if (pkPortal) {
        if (static_cast<GameCore::Map::Route::Portal::Instance *>(pkPortal)->RemoveSourceAt(kSourceLocation))
            RemovePortalLinks(pkPortal);
        if (pkPortal->GetSourcePlots().empty()) m_kMapAreaPortals.RemoveAt(kLocation);
    }
}

// Linux XP2 RVA 0x2bd07b0
void Route::Manager::RemoveAllPortalsAtPlot(const GameCore::PlotCoord & kLocation) {
    auto * pkPortal = m_kMapAreaPortals.EditAt(kLocation);
    if (pkPortal) {
        bool bRemoved = false;
        GameCore::Map::Route::Portal::Instance::SourcePlotVector aSourcePlots =
            pkPortal->GetSourcePlots();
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

void Route::Portal::Instance::RemoveExitAt(int iExitPlotIndex) {
    for (auto it = m_aExitPlots.begin(); it != m_aExitPlots.end(); ++it) {
        if (*it != iExitPlotIndex) continue;
        m_aExitPlots.erase(it);
        return;
    }
}

void Route::Portal::Instance::RemoveExitAt(int iX, int iY) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

void Route::Portal::Instance::RemoveExitAt(const GameCore::PlotCoord & kLocation) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}

bool Route::Portal::Instance::HasSourceAt(int iSourcePlot) const {
    return std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot) != m_aSourcePlots.end();
}

bool Route::Portal::Instance::HasSourceAt(int iX, int iY) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

bool Route::Portal::Instance::HasSourceAt(const GameCore::PlotCoord & kLocation) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}

bool Route::Portal::Instance::HasExitAt(int iX, int iY) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

void Route::Portal::Instance::AddExitAt(int iExitPlotIndex) {
    if (iExitPlotIndex < 0) return;
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return;
    Route::Portal::Instance::ExitPlotVector::base_type & exitPlots = m_aExitPlots;
    exitPlots.push_back(iExitPlotIndex);
}

void Route::Portal::Instance::AddExitAt(int iX, int iY) {
    AddExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

bool Route::Portal::Instance::AddSourceAt(int iX, int iY) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

bool Route::Portal::Instance::AddSourceAt(const GameCore::PlotCoord & kLocation) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}

bool Route::Portal::Instance::RemoveSourceAt(int iX, int iY) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

bool Route::Portal::Instance::RemoveSourceAt(const GameCore::PlotCoord & kLocation) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}

GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Route::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Route::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Route::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Map
