#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapFeature : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance> {
public:
    // XP2 declaration 0x2cc5c80
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cc5d10
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x2cc5d60
    static int32_t lGetDirection(lua_State * L);
    // XP2 declaration 0x2cc5db0
    static int32_t lGetPlots(lua_State * L);
public:
    // Linux XP2 RVA 0x2cc5ec0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2cc5fc0
    static const char* GetTypeName() { return "MapFeature"; }
};

} // namespace GameCore::Lua
