#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerEras : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd9bb0
    static int32_t lSetEra(lua_State * L);
    // XP2 declaration 0x2cd9bf0
    static int32_t lSetStartingEra(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    // XP2 declaration 0x2cd9c40
    static int32_t lGetEra(lua_State * L);
};

} // namespace GameCore::Lua
