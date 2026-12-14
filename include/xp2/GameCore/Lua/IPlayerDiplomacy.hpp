#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">> {
public:
    // XP2 declaration 0x2cd6270
    static const char * GetTypeName();
    // XP2 declaration 0x2cd8870
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd88e0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd88f0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd8d80
    // DWARF: static int32 lCanDeclareWarOn(lua_State * L);
    static int32_t lCanDeclareWarOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd8e80
    // DWARF: static int32 lCanMakePeaceWith(lua_State * L);
    static int32_t lCanMakePeaceWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd8f10
    // DWARF: static int32 lSetHasMet(lua_State * L);
    static int32_t lSetHasMet(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd8fa0
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x2cd8fc0
    // DWARF: static int32 lIsAtWarWith(lua_State * L);
    static int32_t lIsAtWarWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd8fd0
    // DWARF: static int32 lIsAtWarWithHumans(lua_State * L);
    static int32_t lIsAtWarWithHumans(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd8fe0
    // DWARF: static int32 lDeclareWarOn(lua_State * L);
    static int32_t lDeclareWarOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd8ff0
    // DWARF: static int32 lMakePeaceWith(lua_State * L);
    static int32_t lMakePeaceWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9000
    // DWARF: static int32 lHasMet(lua_State * L);
    static int32_t lHasMet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9010
    // DWARF: static int32 lGetMetTurn(lua_State * L);
    static int32_t lGetMetTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9020
    // DWARF: static int32 lHasAllied(lua_State * L);
    static int32_t lHasAllied(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9030
    // DWARF: static int32 lSetHasAllied(lua_State * L);
    static int32_t lSetHasAllied(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9040
    // DWARF: static int32 lHasDeclaredFriendship(lua_State * L);
    static int32_t lHasDeclaredFriendship(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9050
    // DWARF: static int32 lSetHasDeclaredFriendship(lua_State * L);
    static int32_t lSetHasDeclaredFriendship(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9060
    // DWARF: static int32 lSetPermanentAlliance(lua_State * L);
    static int32_t lSetPermanentAlliance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9070
    // DWARF: static int32 lGetVisibilityOn(lua_State * L);
    static int32_t lGetVisibilityOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9080
    // DWARF: static int32 lSetVisibilityOn(lua_State * L);
    static int32_t lSetVisibilityOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9090
    // DWARF: static int32 lIsVisibilitySourceActive(lua_State * L);
    static int32_t lIsVisibilitySourceActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd90a0
    // DWARF: static int32 lRecheckVisibilityOnAll(lua_State * L);
    static int32_t lRecheckVisibilityOnAll(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd90b0
    // DWARF: static int32 lRecheckVisibilityOn(lua_State * L);
    static int32_t lRecheckVisibilityOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd90c0
    // DWARF: static int32 lNeverMakePeaceWith(lua_State * L);
    static int32_t lNeverMakePeaceWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd90d0
    // DWARF: static int32 lSendKudoTo(lua_State * L);
    static int32_t lSendKudoTo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd90e0
    // DWARF: static int32 lSendWarningTo(lua_State * L);
    static int32_t lSendWarningTo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd90f0
    // DWARF: static int32 lHasDelegationAt(lua_State * L);
    static int32_t lHasDelegationAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9100
    // DWARF: static int32 lSetHasDelegationAt(lua_State * L);
    static int32_t lSetHasDelegationAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9110
    // DWARF: static int32 lHasEmbassyAt(lua_State * L);
    static int32_t lHasEmbassyAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9120
    // DWARF: static int32 lSetHasEmbassyAt(lua_State * L);
    static int32_t lSetHasEmbassyAt(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
