#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Territory { class Container; }
namespace GameCore::Map::Territory { class Instance; }
namespace GameCore::Map::Territory { class OceanSplitter; }
namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Territory {

class Builder : public GameCore::Map::Component::IInstance {
    friend class OceanSplitter;
protected:
    static uint ms_uiComponentIndex;
    GameCore::Map::Territory::Instance * m_pkBuildTerritory;
    GameCore::Pathfinder::Instance * m_pkTerritoryFinder;
    GameCore::Message::Handle m_MapGenerationCompleteSignal;
public:
    // XP2 declaration 0x2d1a280
    static const GameCore::Map::Territory::Builder & Get();
    // XP2 declaration 0x2d1a2a0
    static const GameCore::Map::Territory::Builder & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a2c0
    static const GameCore::Map::Territory::Builder & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1a2e0
    static GameCore::Map::Territory::Builder & Edit();
    // XP2 declaration 0x2d1a300
    static GameCore::Map::Territory::Builder & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a320
    static GameCore::Map::Territory::Builder & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1a340
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1a3b0
    static GameCore::Map::Territory::Builder * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1bf00
    const GameCore::Map::Instance & GetParent() const;
    // XP2 declaration 0x2d1bf30
    GameCore::Map::Instance & EditParent();
    // XP2 declaration 0x2d1a430
    Builder(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a480
    // XP2 declaration 0x2d1a4c0
    virtual ~Builder();
    // XP2 declaration 0x2d1a4e0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a8f0
    virtual void Uninitialize();
    // XP2 declaration 0x2d1a900
    virtual void Reset();
    // XP2 declaration 0x2d1a910
    void Recalculate();
    // XP2 declaration 0x2d1a940
    void Calculate();
    GameCore::Pathfinder::Instance * GetPathfinder();
    // XP2 declaration 0x2d1abc0
    void BuildBodiesOfWater();
protected:
    // XP2 declaration 0x2d1b300
    void AddPlotToTerritory(GameCore::Map::Territory::Container * pContainer, GameCore::Map::Territory::Instance * pTerritory, GameCore::PlotCoord kPlotCoord) const;
    // XP2 declaration 0x2d1a770
    int TerritoryValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * finder);
    // XP2 declaration 0x2d1a830
    int JoinTerritory(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2d1a730
    int PathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2d1a8b0
    void OnMapGenerationComplete(GameCore::Configuration::MapSourceTypes eSourceType);
};

} // namespace GameCore::Map::Territory

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1bf30
inline GameCore::Map::Instance & Builder::EditParent() {
    return *static_cast<Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map::Territory

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "EASTL/sort.h"
#include "Reconstruction/src/Platform/Memory.hpp"

namespace GameCore::Map::Territory {
inline Builder::~Builder() {
    delete m_pkTerritoryFinder;
}
}

namespace GameCore::Map {
inline const GameCore::Map::Territory::Builder & Territory::Builder::Get() {
    return *static_cast<const Territory::Builder*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Builder*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Territory::Builder*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Territory::Builder & Territory::Builder::Edit() {
    return *static_cast<Territory::Builder*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Territory::Builder*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Territory::Builder*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Instance & Territory::Builder::GetParent() const {
    return *static_cast<Map::Instance*>(m_pkParent);
}
}
