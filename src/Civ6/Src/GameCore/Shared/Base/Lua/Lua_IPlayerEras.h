#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Eras; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerEras : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras> {
public:
    // XP2 declaration 0x2cd9b20
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd9c30
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd9c40
    static int32 lGetEra(lua_State * L);
    // XP2 declaration 0x2cd9bb0
    static int32 lSetEra(lua_State * L);
    // XP2 declaration 0x2cd9bf0
    static int32 lSetStartingEra(lua_State * L);
};

} // namespace GameCore::Lua
