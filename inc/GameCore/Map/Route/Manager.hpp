#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantManager; }
namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Route::Portal { class AreaInstance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/CreateComponentFunc.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Map/SparseAttributeTable.hpp"
#include "uint.hpp"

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
