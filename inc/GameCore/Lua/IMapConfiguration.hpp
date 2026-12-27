#pragma once

#include "Libraries.hpp"

namespace GameCore::Configuration::Map { class Instance; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IMapConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance> {
public:
    // XP2 declaration 0x2cc5b40
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5b50
    static const GameCore::Configuration::Map::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5b70
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc5b90
    static int32 lGetValue(lua_State * L);
};

} // namespace GameCore::Lua
