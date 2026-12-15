#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand> {
public:
    static void PushMethods(lua_State * L, int t);
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lGetLevel(lua_State * L);
    static int32_t lGetAlbumSales(lua_State * L);
    static int32_t lIsMaxLevel(lua_State * L);
    static int32_t lIsMaxPromotions(lua_State * L);
public:
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
