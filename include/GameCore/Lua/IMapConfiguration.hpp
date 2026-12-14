#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance> {
public:
    // Linux XP2 RVA 0x2cc5b40
    static const char* GetInstanceName() { return "MapConfiguration"; }
    // XP2 declaration 0x2cc5b50
    static const GameCore::Configuration::Map::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5b70
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc5b90
    static int32_t lGetValue(lua_State * L);
};

} // namespace GameCore::Lua
