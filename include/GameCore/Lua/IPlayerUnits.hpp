#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace Simulation::Initialization { struct GrantPlayer; }

namespace GameCore::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, Simulation::Initialization::GrantPlayer> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lMembersAux(lua_State * L);
    static int32_t lMembers(lua_State * L);
    static int32_t lGetCount(lua_State * L);
    static int32_t lFindID(lua_State * L);
    static int32_t lCreate(lua_State * L);
    static int32_t lDestroy(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lIsBuildDisabled(lua_State * L);
    static int32_t lSetBuildDisabled(lua_State * L);
    static int32_t lRecomputeCost(lua_State * L);
    static int32_t lRecomputeAllCosts(lua_State * L);
};

} // namespace GameCore::Lua
