#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapTerritories : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container> {
public:
    // XP2 declaration 0x2cceac0
    static GameCore::Map::Territory::Container * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccead0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cceb40
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x2cceb60
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x2ccebf0
    static int32_t lGetTerritory(lua_State * L);
    // XP2 declaration 0x2ccec40
    static int32_t lGetTerritoryAt(lua_State * L);
    // XP2 declaration 0x2cceca0
    static int32_t lGetCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9e50
    static const char* GetInstanceName() { return "Territories"; }
};

} // namespace GameCore::Lua
