#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance> {
public:
    // Linux XP2 RVA 0x2cc5b40
    static const char* GetInstanceName() { return "MapConfiguration"; }
    static const GameCore::Configuration::Map::Instance * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetValue(lua_State * L);
};

} // namespace GameCore::Lua
