#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager">> {
public:
    // XP2 declaration 0x2ce9a50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d40a80
    // DWARF: static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    static GameCore::WorldBuilder::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2d40a90
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2d40c80
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40d50
    // DWARF: static int32 lSetID(lua_State * L);
    static int32_t lSetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40e10
    // DWARF: static int32 lGenerateID(lua_State * L);
    static int32_t lGenerateID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40ed0
    // DWARF: static int32 lPlayerManager(lua_State * L);
    static int32_t lPlayerManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40f00
    // DWARF: static int32 lUnitManager(lua_State * L);
    static int32_t lUnitManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40f30
    // DWARF: static int32 lCityManager(lua_State * L);
    static int32_t lCityManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40f60
    // DWARF: static int32 lMapManager(lua_State * L);
    static int32_t lMapManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40f90
    // DWARF: static int32 lModManager(lua_State * L);
    static int32_t lModManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40fc0
    // DWARF: static int32 lConfigurationManager(lua_State * L);
    static int32_t lConfigurationManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40ff0
    // DWARF: static int32 lUndo(lua_State * L);
    static int32_t lUndo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41020
    // DWARF: static int32 lCanUndo(lua_State * L);
    static int32_t lCanUndo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41050
    // DWARF: static int32 lRedo(lua_State * L);
    static int32_t lRedo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41080
    // DWARF: static int32 lCanRedo(lua_State * L);
    static int32_t lCanRedo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d410b0
    // DWARF: static int32 lStartUndoBlock(lua_State * L);
    static int32_t lStartUndoBlock(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d410d0
    // DWARF: static int32 lEndUndoBlock(lua_State * L);
    static int32_t lEndUndoBlock(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d410f0
    // DWARF: static int32 lSetVisibilityPreviewPlayer(lua_State * L);
    static int32_t lSetVisibilityPreviewPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41120
    // DWARF: static int32 lClearVisibilityPreviewPlayer(lua_State * L);
    static int32_t lClearVisibilityPreviewPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41140
    // DWARF: static int32 lGetWBAdvancedMode(lua_State * L);
    static int32_t lGetWBAdvancedMode(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41170
    // DWARF: static int32 lSetWBAdvancedMode(lua_State * L);
    static int32_t lSetWBAdvancedMode(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41230
    // DWARF: static int32 lIsActive(lua_State * L);
    static int32_t lIsActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41240
    // DWARF: static int32 lIsMod(lua_State * L);
    static int32_t lIsMod(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d41250
    // DWARF: static int32 lSetMod(lua_State * L);
    static int32_t lSetMod(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
