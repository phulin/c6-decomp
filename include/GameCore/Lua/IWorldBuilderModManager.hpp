#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderModManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager> {
public:
    // Linux XP2 RVA 0x2d42230
    static const char* GetTypeName() { return "WorldBuilderModManager"; }
    // XP2 declaration 0x2d45ef0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d46010
    static int32_t lGetLanguageByIndex(lua_State * L);
    // XP2 declaration 0x2d460b0
    static int32_t lGetKeyStringPairByIndex(lua_State * L);
    // XP2 declaration 0x2d461d0
    static int32_t lSetKeyStringPairByIndex(lua_State * L);
    // XP2 declaration 0x2d462a0
    static int32_t lGetString(lua_State * L);
    // XP2 declaration 0x2d46350
    static int32_t lSetString(lua_State * L);
    // XP2 declaration 0x2d46400
    static int32_t lRemoveString(lua_State * L);
public:
    // Linux XP2 RVA 0x2d464a0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
