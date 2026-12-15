#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/IGame.hpp"

namespace GameCore::Lua::XP1 {

class IGame : public GameCore::Lua::IGame {
public:
    static void Register(lua_State * L);
    virtual void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetEras(lua_State * L);
public:
    IGame();
};

} // namespace GameCore::Lua::XP1
