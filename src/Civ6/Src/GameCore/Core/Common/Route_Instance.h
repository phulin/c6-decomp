#pragma once

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Route { class Connections; }

namespace GameCore::Map::Route {

class Instance {
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
protected:
    GameCore::Map::Plot::Instance * m_pkOwner;
public:
    Instance();
    // XP2 declaration 0x2bcae80
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    bool IsValid() const;
    // XP2 declaration 0x2bcf310
    GameCore::Map::Route::Connections GetExplicitConnections() const;
    // XP2 declaration 0x2bcf360
    const GameCore::Map::Route::Instance::PropertyMap & GetProperties() const;
    // XP2 declaration 0x2bcf380
    GameCore::Map::Route::Instance::PropertyMap & EditProperties();
};

} // namespace GameCore::Map::Route

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Route::Portal {

class Instance {
public:
    using SourcePlotVector = eastl::fixed_vector<int, 6, true, eastl::allocator>;
private:
    using ExitPlotVector = eastl::fixed_vector<int, 8, true, eastl::allocator>;
protected:
    int m_iEntrancePlotIndex;
    GameCore::Map::Route::Portal::Instance::SourcePlotVector m_aSourcePlots;
    GameCore::Map::Route::Portal::Instance::ExitPlotVector m_aExitPlots;
public:
    // XP2 declaration 0x2bd11d0
    Instance();
    // XP2 declaration 0x2bd1110
    // XP2 declaration 0x2bd1140
    virtual ~Instance() = default;
    // XP2 declaration 0x2bcf3a0
    void Initialize(int iEntrancePlotIndex);
    // XP2 declaration 0x2bd0fe0
    int GetEntrancePlotIndex() const;
    // XP2 declaration 0x2bcf3b0
    GameCore::PlotCoord GetEntrancePlotLocation() const;
    // XP2 declaration 0x2bcf3e0
    const GameCore::Map::Plot::Instance * GetEntrancePlot() const;
    // XP2 declaration 0x294af30
    uint GetExitCount() const;
    // XP2 declaration 0x2bcf400
    bool HasExitAt(int iExitPlotIndex) const;
    // XP2 declaration 0x2bcf450
    bool HasExitAt(int iX, int iY) const;
    // XP2 declaration 0x2bcf480
    bool HasExitAt(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2ccab90
    int GetExitPlotIndex(uint uiExitIndex) const;
    // XP2 declaration 0x2bcf4b0
    GameCore::PlotCoord GetExitPlotLocation(uint uiIndex) const;
    // XP2 declaration 0x2bcf510
    const GameCore::Map::Plot::Instance * GetExitPlot(uint uiExitIndex) const;
    const GameCore::Map::Route::Portal::Instance::ExitPlotVector & GetExitPlots() const;
    // XP2 declaration 0x2bcf570
    void AddExitAt(int iExitPlotIndex);
    // XP2 declaration 0x2bcf5d0
    void AddExitAt(int iX, int iY);
    // XP2 declaration 0x2bcf600
    void AddExitAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf630
    void RemoveExitAt(int iExitPlotIndex);
    // XP2 declaration 0x2bcf680
    void RemoveExitAt(int iX, int iY);
    // XP2 declaration 0x2bcf6b0
    void RemoveExitAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf6e0
    virtual bool AddSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcf750
    bool AddSourceAt(int iX, int iY);
    // XP2 declaration 0x2bcf790
    bool AddSourceAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf7d0
    virtual bool RemoveSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcf830
    bool RemoveSourceAt(int iX, int iY);
    // XP2 declaration 0x2bcf870
    bool RemoveSourceAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf8b0
    bool HasSourceAt(int iSourcePlot) const;
    // XP2 declaration 0x2bcf900
    bool HasSourceAt(int iX, int iY) const;
    // XP2 declaration 0x2bcf930
    bool HasSourceAt(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x26b1140
    const GameCore::Map::Route::Portal::Instance::SourcePlotVector & GetSourcePlots() const;
};

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map::Area { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Map::Route::Portal {

class AreaInstance : public GameCore::Map::Route::Portal::Instance {
    using AreaArray = eastl::fixed_vector<const GameCore::Map::Area::Instance *, 3, true, eastl::allocator>;
protected:
    GameCore::Map::Route::Portal::AreaInstance::AreaArray m_kAreas;
public:
    // XP2 declaration 0x2bcf960
    virtual bool AddSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcfa30
    virtual bool RemoveSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcfa60
    bool LinksArea(const GameCore::Map::Area::Instance * pkArea) const;
    // XP2 declaration 0x2bcfad0
    bool LinksAnyArea(const GameCore::Map::Route::Portal::AreaInstance::AreaArray & kCompare) const;
    // XP2 declaration 0x2bd1100
    const GameCore::Map::Route::Portal::AreaInstance::AreaArray & GetAreas() const;
    // XP2 declaration 0x2bcfb60
    bool Read(::Serialization::IStream & loadFrom, uint uiVersion);
    // XP2 declaration 0x2bcfd00
    bool Write(::Serialization::OStream & saveTo) const;
protected:
    // XP2 declaration 0x2bcfab0
    void AddArea(const GameCore::Map::Area::Instance * pkArea);
    // XP2 declaration 0x2bcf980
    void AttachAreas();
};

} // namespace GameCore::Map::Route::Portal

namespace Data { class TypedVariantManager; }
namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Route::Portal { class AreaInstance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"

namespace GameCore::Map::Route {

class Manager : public GameCore::Map::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    GameCore::Map::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance> m_kMapAreaPortals;
public:
    // XP2 declaration 0x2bcfde0
    static const GameCore::Map::Route::Manager & Get();
    // XP2 declaration 0x2bcfe00
    static const GameCore::Map::Route::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2bcfe20
    static const GameCore::Map::Route::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2bcfe40
    static GameCore::Map::Route::Manager & Edit();
    // XP2 declaration 0x2bcfe60
    static GameCore::Map::Route::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2bcfe80
    static GameCore::Map::Route::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2bcfea0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2bcff10
    static GameCore::Map::Route::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    const GameCore::Map::Instance & GetParent() const;
    GameCore::Map::Instance & EditParent();
    // XP2 declaration 0x2bcff90
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2bd0020
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2bd00d0
    virtual void Uninitialize();
    // XP2 declaration 0x2bd00e0
    virtual void Reset();
    // XP2 declaration 0x2bd00f0
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2bd0230
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bd0070
    ::Data::TypedVariantManager * GetPropertyValueManager();
    // XP2 declaration 0x2bd0420
    const GameCore::Map::Route::Portal::Instance * GetPortalAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2bd0480
    const GameCore::Map::Route::Portal::Instance * GetPortalAtPlot(int iX, int iY) const;
    // XP2 declaration 0x2bd04a0
    const GameCore::Map::Route::Portal::Instance * GetPortalAtPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2bd04b0
    const GameCore::Map::Route::Portal::Instance * GetPortalAtPlot(const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2bd04f0
    GameCore::Map::Route::Portal::AreaInstance * AddPortalAtPlot(const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kSourceLocation);
    // XP2 declaration 0x2bd06c0
    void RemovePortalAtPlot(const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kSourceLocation);
    // XP2 declaration 0x2bd07b0
    void RemoveAllPortalsAtPlot(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2ccc7e0
    uint GetPortalCount() const;
    // XP2 declaration 0x2bd08d0
    const GameCore::Map::Route::Portal::AreaInstance * GetIndexedPortal(uint uiIndex) const;
    // XP2 declaration 0x2bd0910
    const GameCore::Map::Area::Instance * GetSharedArea(const GameCore::PlotCoord & kLocation1, const GameCore::PlotCoord & kLocation2) const;
    // XP2 declaration 0x2bd09b0
    int GetSourcePlotInArea(const GameCore::Map::Area::Instance * pkArea, const GameCore::Map::Route::Portal::Instance::SourcePlotVector & aPlots) const;
protected:
    // XP2 declaration 0x2bd0590
    void AddPortalLinks(const GameCore::PlotCoord & kNewPortalLocation, GameCore::Map::Route::Portal::AreaInstance * pkNewPortal);
    // XP2 declaration 0x2bd0730
    void RemovePortalLinks(const GameCore::Map::Route::Portal::AreaInstance * pkPortal);
    // XP2 declaration 0x2bd0120
    bool ReadPortals(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bd0260
    bool WritePortals(::Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Route

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Map::Route {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd0fe0
inline int Route::Portal::Instance::GetEntrancePlotIndex() const {
    return m_iEntrancePlotIndex;
}

// Linux XP2 RVA 0x26b1140
inline const GameCore::Map::Route::Portal::Instance::SourcePlotVector & Route::Portal::Instance::GetSourcePlots() const {
    return m_aSourcePlots;
}

inline uint Route::Portal::Instance::GetExitCount() const {
    return m_aExitPlots.size();
}
}
namespace GameCore::Map {
inline Route::Portal::Instance::Instance() : m_iEntrancePlotIndex(0) {}
}

namespace GameCore::Map {
inline int Route::Portal::Instance::GetExitPlotIndex(uint uiExitIndex) const {
    return m_aExitPlots[uiExitIndex];
}
}

namespace GameCore::Map {
inline void Route::Portal::Instance::RemoveExitAt(int iExitPlotIndex) {
    for (auto it = m_aExitPlots.begin(); it != m_aExitPlots.end(); ++it) {
        if (*it != iExitPlotIndex) continue;
        m_aExitPlots.erase(it);
        return;
    }
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::RemoveExitAt(int iX, int iY) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::RemoveExitAt(const GameCore::PlotCoord & kLocation) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasSourceAt(int iSourcePlot) const {
    return std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot) != m_aSourcePlots.end();
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasSourceAt(int iX, int iY) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasSourceAt(const GameCore::PlotCoord & kLocation) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasExitAt(int iX, int iY) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::AddExitAt(int iExitPlotIndex) {
    if (iExitPlotIndex < 0) return;
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return;
    Route::Portal::Instance::ExitPlotVector::base_type & exitPlots = m_aExitPlots;
    exitPlots.push_back(iExitPlotIndex);
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::AddExitAt(int iX, int iY) {
    AddExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::AddSourceAt(int iX, int iY) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::AddSourceAt(const GameCore::PlotCoord & kLocation) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::RemoveSourceAt(int iX, int iY) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::RemoveSourceAt(const GameCore::PlotCoord & kLocation) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}

namespace GameCore::Map {
inline const GameCore::Map::Route::Portal::AreaInstance::AreaArray & Route::Portal::AreaInstance::GetAreas() const {
    return m_kAreas;
}
}

inline uint GameCore::Map::Route::Manager::GetPortalCount() const {
    return m_kMapAreaPortals.GetInstanceCount();
}

namespace GameCore::Map {
inline GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Route::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Route::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}

namespace GameCore::Map {
inline const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Route::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Route::Portal::Instance * Route::Manager::GetPortalAtPlot(int iPlotIndex) const {
    return m_kMapAreaPortals.GetAt(iPlotIndex);
}
}
