#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapImprovementBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder> {
public:
    // XP2 declaration 0x2cc6a00
    static GameCore::Map::Improvement::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc6a10
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc6a60
    static int32_t lSetImprovementType(lua_State * L);
    // XP2 declaration 0x2cc6ad0
    static int32_t lSetImprovementPillaged(lua_State * L);
    // XP2 declaration 0x2cc6b30
    static int32_t lCanHaveImprovement(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9160
    static const char* GetInstanceName() { return "ImprovementBuilder"; }
};

} // namespace GameCore::Lua
