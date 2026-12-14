#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderModManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager">> {
public:
    // XP2 declaration 0x2d42230
    static const char * GetTypeName();
    // XP2 declaration 0x2d45ef0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2d46010
    // DWARF: static int32 lGetLanguageByIndex(lua_State * L);
    static int32_t lGetLanguageByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d460b0
    // DWARF: static int32 lGetKeyStringPairByIndex(lua_State * L);
    static int32_t lGetKeyStringPairByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d461d0
    // DWARF: static int32 lSetKeyStringPairByIndex(lua_State * L);
    static int32_t lSetKeyStringPairByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d462a0
    // DWARF: static int32 lGetString(lua_State * L);
    static int32_t lGetString(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46350
    // DWARF: static int32 lSetString(lua_State * L);
    static int32_t lSetString(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d46400
    // DWARF: static int32 lRemoveString(lua_State * L);
    static int32_t lRemoveString(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d464a0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
