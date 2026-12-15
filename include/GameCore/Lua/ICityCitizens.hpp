#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityCitizens : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lIsYieldFavored(lua_State * L);
    static int32_t lIsYieldDisfavored(lua_State * L);
    static int32_t lSetFavoredYield(lua_State * L);
    static int32_t lSetDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Lua
