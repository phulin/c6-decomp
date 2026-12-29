#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager> {
public:
    // XP2 declaration 0x2ce9a50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d40a80
    static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d40a90
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d41230
    static int32 lIsActive(lua_State * L);
    // XP2 declaration 0x2d41240
    static int32 lIsMod(lua_State * L);
    // XP2 declaration 0x2d41250
    static int32 lSetMod(lua_State * L);
    // XP2 declaration 0x2d40c80
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2d40d50
    static int32 lSetID(lua_State * L);
    // XP2 declaration 0x2d40e10
    static int32 lGenerateID(lua_State * L);
    // XP2 declaration 0x2d40ed0
    static int32 lPlayerManager(lua_State * L);
    // XP2 declaration 0x2d40f00
    static int32 lUnitManager(lua_State * L);
    // XP2 declaration 0x2d40f30
    static int32 lCityManager(lua_State * L);
    // XP2 declaration 0x2d40f60
    static int32 lMapManager(lua_State * L);
    // XP2 declaration 0x2d40f90
    static int32 lModManager(lua_State * L);
    // XP2 declaration 0x2d40fc0
    static int32 lConfigurationManager(lua_State * L);
    // XP2 declaration 0x2d40ff0
    static int32 lUndo(lua_State * L);
    // XP2 declaration 0x2d41020
    static int32 lCanUndo(lua_State * L);
    // XP2 declaration 0x2d41050
    static int32 lRedo(lua_State * L);
    // XP2 declaration 0x2d41080
    static int32 lCanRedo(lua_State * L);
    // XP2 declaration 0x2d410b0
    static int32 lStartUndoBlock(lua_State * L);
    // XP2 declaration 0x2d410d0
    static int32 lEndUndoBlock(lua_State * L);
    // XP2 declaration 0x2d410f0
    static int32 lSetVisibilityPreviewPlayer(lua_State * L);
    // XP2 declaration 0x2d41120
    static int32 lClearVisibilityPreviewPlayer(lua_State * L);
    // XP2 declaration 0x2d41140
    static int32 lGetWBAdvancedMode(lua_State * L);
    // XP2 declaration 0x2d41170
    static int32 lSetWBAdvancedMode(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::WorldBuilder { class Manager; }
struct lua_State;

namespace GameCore::Lua {

class IWorldBuilderManager_Inactive : public GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager> {
public:
    // XP2 declaration 0x2ce9f50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d411b0
    static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d411c0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d42100
    static int32 lIsActive(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline WorldBuilder::Manager* IWorldBuilderManager::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}
}
namespace GameCore::Lua {
inline const char * IWorldBuilderManager::GetInstanceName() { return "WorldBuilder"; }
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager::lIsActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsActive);
}
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager::lIsMod(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsMod);
}
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager::lSetMod(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::SetMod);
}
}

namespace GameCore::Lua {
inline WorldBuilder::Manager* IWorldBuilderManager_Inactive::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}
}
namespace GameCore::Lua {
inline const char * IWorldBuilderManager_Inactive::GetInstanceName() { return "WorldBuilder"; }
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager_Inactive::lIsActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsActive);
}
}
