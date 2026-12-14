#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy> {
public:
    // Linux XP2 RVA 0x2cd6270
    static const char* GetTypeName() { return "PlayerDiplomacy"; }
    // XP2 declaration 0x2cd8870
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cd88e0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cd88f0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd8d80
    static int32_t lCanDeclareWarOn(lua_State * L);
    // XP2 declaration 0x2cd8e80
    static int32_t lCanMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd8f10
    static int32_t lSetHasMet(lua_State * L);
public:
    // XP2 declaration 0x2cd8fa0
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x2cd8fc0
    static int32_t lIsAtWarWith(lua_State * L);
    // XP2 declaration 0x2cd8fd0
    static int32_t lIsAtWarWithHumans(lua_State * L);
    // XP2 declaration 0x2cd8fe0
    static int32_t lDeclareWarOn(lua_State * L);
    // XP2 declaration 0x2cd8ff0
    static int32_t lMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd9000
    static int32_t lHasMet(lua_State * L);
    // XP2 declaration 0x2cd9010
    static int32_t lGetMetTurn(lua_State * L);
    // XP2 declaration 0x2cd9020
    static int32_t lHasAllied(lua_State * L);
    // XP2 declaration 0x2cd9030
    static int32_t lSetHasAllied(lua_State * L);
    // XP2 declaration 0x2cd9040
    static int32_t lHasDeclaredFriendship(lua_State * L);
    // XP2 declaration 0x2cd9050
    static int32_t lSetHasDeclaredFriendship(lua_State * L);
    // XP2 declaration 0x2cd9060
    static int32_t lSetPermanentAlliance(lua_State * L);
    // XP2 declaration 0x2cd9070
    static int32_t lGetVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd9080
    static int32_t lSetVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd9090
    static int32_t lIsVisibilitySourceActive(lua_State * L);
    // XP2 declaration 0x2cd90a0
    static int32_t lRecheckVisibilityOnAll(lua_State * L);
    // XP2 declaration 0x2cd90b0
    static int32_t lRecheckVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd90c0
    static int32_t lNeverMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd90d0
    static int32_t lSendKudoTo(lua_State * L);
    // XP2 declaration 0x2cd90e0
    static int32_t lSendWarningTo(lua_State * L);
    // XP2 declaration 0x2cd90f0
    static int32_t lHasDelegationAt(lua_State * L);
    // XP2 declaration 0x2cd9100
    static int32_t lSetHasDelegationAt(lua_State * L);
    // XP2 declaration 0x2cd9110
    static int32_t lHasEmbassyAt(lua_State * L);
    // XP2 declaration 0x2cd9120
    static int32_t lSetHasEmbassyAt(lua_State * L);
};

} // namespace GameCore::Lua
