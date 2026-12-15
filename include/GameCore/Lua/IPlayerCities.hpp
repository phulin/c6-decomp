#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace Simulation::FoundCity { struct Player; }

namespace GameCore::Lua {

class IPlayerCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, Simulation::FoundCity::Player> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lMembersAux(lua_State * L);
    static int32_t lMembers(lua_State * L);
    static int32_t lGetCount(lua_State * L);
    static int32_t lFindID(lua_State * L);
    static int32_t lGetCapitalCity(lua_State * L);
    static int32_t lGetOriginalCapitalCity(lua_State * L);
    static int32_t lFindClosest(lua_State * L);
    static int32_t lCreate(lua_State * L);
    static int32_t lDestroy(lua_State * L);
    static int32_t lIsValidFoundLocation(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
};

} // namespace GameCore::Lua
