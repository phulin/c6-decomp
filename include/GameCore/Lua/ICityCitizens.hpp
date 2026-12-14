#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityCitizens : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens> {
public:
    // Linux XP2 RVA 0x2ca3090
    static const char* GetTypeName() { return "CityCitizens"; }
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2ca44f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lIsYieldFavored(lua_State * L);
    static int32_t lIsYieldDisfavored(lua_State * L);
    static int32_t lSetFavoredYield(lua_State * L);
    static int32_t lSetDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Lua
