#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapFeature : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetType(lua_State * L);
    static int32_t lGetDirection(lua_State * L);
    static int32_t lGetPlots(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
