#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager> {
public:
    // Linux XP2 RVA 0x2ce9a50
    static const char* GetInstanceName() { return "WorldBuilder"; }
    // XP2 declaration 0x2d40a80
    static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d40a90
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d40c80
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2d40d50
    static int32_t lSetID(lua_State * L);
    // XP2 declaration 0x2d40e10
    static int32_t lGenerateID(lua_State * L);
    // XP2 declaration 0x2d40ed0
    static int32_t lPlayerManager(lua_State * L);
    // XP2 declaration 0x2d40f00
    static int32_t lUnitManager(lua_State * L);
    // XP2 declaration 0x2d40f30
    static int32_t lCityManager(lua_State * L);
    // XP2 declaration 0x2d40f60
    static int32_t lMapManager(lua_State * L);
    // XP2 declaration 0x2d40f90
    static int32_t lModManager(lua_State * L);
    // XP2 declaration 0x2d40fc0
    static int32_t lConfigurationManager(lua_State * L);
    // XP2 declaration 0x2d40ff0
    static int32_t lUndo(lua_State * L);
    // XP2 declaration 0x2d41020
    static int32_t lCanUndo(lua_State * L);
    // XP2 declaration 0x2d41050
    static int32_t lRedo(lua_State * L);
    // XP2 declaration 0x2d41080
    static int32_t lCanRedo(lua_State * L);
    // XP2 declaration 0x2d410b0
    static int32_t lStartUndoBlock(lua_State * L);
    // XP2 declaration 0x2d410d0
    static int32_t lEndUndoBlock(lua_State * L);
    // XP2 declaration 0x2d410f0
    static int32_t lSetVisibilityPreviewPlayer(lua_State * L);
    // XP2 declaration 0x2d41120
    static int32_t lClearVisibilityPreviewPlayer(lua_State * L);
    // XP2 declaration 0x2d41140
    static int32_t lGetWBAdvancedMode(lua_State * L);
    // XP2 declaration 0x2d41170
    static int32_t lSetWBAdvancedMode(lua_State * L);
    // XP2 declaration 0x2d41230
    static int32_t lIsActive(lua_State * L);
    // XP2 declaration 0x2d41240
    static int32_t lIsMod(lua_State * L);
    // XP2 declaration 0x2d41250
    static int32_t lSetMod(lua_State * L);
};

} // namespace GameCore::Lua
