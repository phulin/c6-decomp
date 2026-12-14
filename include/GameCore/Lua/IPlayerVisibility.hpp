#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerVisibility : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x2cde770
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2cde780
    static int pRegister(lua_State * L);
public:
    // XP2 declaration 0x2cde820
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cde9c0
    static int32_t lIsRevealed(lua_State * L);
    // XP2 declaration 0x2cdea50
    static int32_t lIsVisible(lua_State * L);
    // XP2 declaration 0x2cdeae0
    static int32_t lGetState(lua_State * L);
    // XP2 declaration 0x2cdeb80
    static int32_t lChangeVisibilityCount(lua_State * L);
    // XP2 declaration 0x2cdec40
    static int32_t lGetVisibilityCount(lua_State * L);
    // XP2 declaration 0x2cdecd0
    static int32_t lRevealAllPlots(lua_State * L);
    // XP2 declaration 0x2cded30
    static int32_t lAddOutgoingVisibility(lua_State * L);
    // XP2 declaration 0x2cdedc0
    static int32_t lRemoveOutgoingVisibility(lua_State * L);
    // XP2 declaration 0x2cdee50
    static int32_t lGetNumRevealedHexes(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdeed0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2cdf260
    static const char* GetTypeName() { return "PlayerVisibility"; }
};

} // namespace GameCore::Lua
