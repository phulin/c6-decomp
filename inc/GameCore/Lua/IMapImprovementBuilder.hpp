#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Improvement { class Builder; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IMapImprovementBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder> {
public:
    // XP2 declaration 0x2ce9160
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc6a00
    static GameCore::Map::Improvement::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc6a10
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc6a60
    static int32 lSetImprovementType(lua_State * L);
    // XP2 declaration 0x2cc6ad0
    static int32 lSetImprovementPillaged(lua_State * L);
    // XP2 declaration 0x2cc6b30
    static int32 lCanHaveImprovement(lua_State * L);
};

} // namespace GameCore::Lua
