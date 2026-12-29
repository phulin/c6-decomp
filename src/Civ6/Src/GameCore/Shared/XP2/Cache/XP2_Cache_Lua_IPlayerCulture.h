#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCulture.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerCulture : public GameCore::Cache::Lua::XP1::IPlayerCulture {
public:
    // XP2 declaration 0x28134d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813540
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813660
    static int32 lGetTurnsUntilDominant(lua_State * L);
    // XP2 declaration 0x28136b0
    static int32 lGetTurnsUntilVictory(lua_State * L);
    // XP2 declaration 0x28136e0
    static int32 lCanPolicyBeSlotted(lua_State * L);
    // XP2 declaration 0x2813740
    static int32 lIsPolicyBanned(lua_State * L);
    // XP2 declaration 0x2813810
    static int32 lIsEverAutoThemable(lua_State * L);
    // XP2 declaration 0x28137a0
    static int32 lIsAutoThemedEligible(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerCulture::lIsEverAutoThemable(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::IsEverAutoThemable);
}
}
