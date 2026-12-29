#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class WMDs; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs> {
public:
    // XP2 declaration 0x2cdf370
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdf500
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6290
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdf400
    static int32 lGetWeaponCount(lua_State * L);
    // XP2 declaration 0x2cdf450
    static int32 lCanDeployWMD(lua_State * L);
    // XP2 declaration 0x2cdf4b0
    static int32 lChangeWeaponCount(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IPlayerWMDs::GetTypeName() { return "PlayerWMDs"; }
}
namespace GameCore::Lua {
inline void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
