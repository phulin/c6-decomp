#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapAreaBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder> {
public:
    // XP2 declaration 0x2cc5540
    // DWARF: static GameCore::Map::Area::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Area::Builder * GetInstance(lua_State *, int);
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(lua_State * L);
    // Linux XP2 RVA 0x2ce9360
    static const char* GetInstanceName() { return "AreaBuilder"; }
protected:
    static int32_t lRecalculate(lua_State* L);
    static int32_t lCalculate(lua_State* L);
};

} // namespace GameCore::Lua
