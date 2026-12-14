#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy> {
public:
    // Linux XP2 RVA 0x2cd6270
    static const char* GetTypeName() { return "PlayerDiplomacy"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cd88e0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd8d80
    static int32_t lCanDeclareWarOn(lua_State * L);
    static int32_t lCanMakePeaceWith(lua_State * L);
    static int32_t lSetHasMet(lua_State * L);
public:
    IPlayerDiplomacy();
protected:
    static int32_t lIsAtWarWith(lua_State * L);
    static int32_t lIsAtWarWithHumans(lua_State * L);
    // XP2 declaration 0x2cd8fe0
    static int32_t lDeclareWarOn(lua_State * L);
    static int32_t lMakePeaceWith(lua_State * L);
    static int32_t lHasMet(lua_State * L);
    static int32_t lGetMetTurn(lua_State * L);
    static int32_t lHasAllied(lua_State * L);
    static int32_t lSetHasAllied(lua_State * L);
    static int32_t lHasDeclaredFriendship(lua_State * L);
    static int32_t lSetHasDeclaredFriendship(lua_State * L);
    static int32_t lSetPermanentAlliance(lua_State * L);
    static int32_t lGetVisibilityOn(lua_State * L);
    static int32_t lSetVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd9090
    static int32_t lIsVisibilitySourceActive(lua_State * L);
    static int32_t lRecheckVisibilityOnAll(lua_State * L);
    static int32_t lRecheckVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd90c0
    static int32_t lNeverMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd90d0
    static int32_t lSendKudoTo(lua_State * L);
    // XP2 declaration 0x2cd90e0
    static int32_t lSendWarningTo(lua_State * L);
    static int32_t lHasDelegationAt(lua_State * L);
    static int32_t lSetHasDelegationAt(lua_State * L);
    static int32_t lHasEmbassyAt(lua_State * L);
    static int32_t lSetHasEmbassyAt(lua_State * L);
};

} // namespace GameCore::Lua
