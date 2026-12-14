#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapAreas : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container> {
public:
    // XP2 declaration 0x2cc5600
    static GameCore::Map::Area::Container * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5620
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc56b0
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x2cc56d0
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x2cc5770
    static int32_t lGetArea(lua_State * L);
    // XP2 declaration 0x2cc57d0
    static int32_t lFindBiggestArea(lua_State * L);
    // XP2 declaration 0x2cc5830
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x2cc5860
    static int32_t lGetLandCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce90e0
    static const char* GetInstanceName() { return "Areas"; }
};

} // namespace GameCore::Lua
