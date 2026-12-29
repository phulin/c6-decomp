#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Diplomacy; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy> {
public:
    // XP2 declaration 0x2cd8870
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd88f0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd88e0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6270
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd8fc0
    static int32 lIsAtWarWith(lua_State * L);
    // XP2 declaration 0x2cd8fd0
    static int32 lIsAtWarWithHumans(lua_State * L);
    // XP2 declaration 0x2cd8d80
    static int32 lCanDeclareWarOn(lua_State * L);
    // XP2 declaration 0x2cd8fe0
    static int32 lDeclareWarOn(lua_State * L);
    // XP2 declaration 0x2cd8e80
    static int32 lCanMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd8ff0
    static int32 lMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd9000
    static int32 lHasMet(lua_State * L);
    // XP2 declaration 0x2cd9010
    static int32 lGetMetTurn(lua_State * L);
    // XP2 declaration 0x2cd8f10
    static int32 lSetHasMet(lua_State * L);
    // XP2 declaration 0x2cd9020
    static int32 lHasAllied(lua_State * L);
    // XP2 declaration 0x2cd9030
    static int32 lSetHasAllied(lua_State * L);
    // XP2 declaration 0x2cd9040
    static int32 lHasDeclaredFriendship(lua_State * L);
    // XP2 declaration 0x2cd9050
    static int32 lSetHasDeclaredFriendship(lua_State * L);
    // XP2 declaration 0x2cd9060
    static int32 lSetPermanentAlliance(lua_State * L);
    // XP2 declaration 0x2cd9070
    static int32 lGetVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd9080
    static int32 lSetVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd9090
    static int32 lIsVisibilitySourceActive(lua_State * L);
    // XP2 declaration 0x2cd90a0
    static int32 lRecheckVisibilityOnAll(lua_State * L);
    // XP2 declaration 0x2cd90b0
    static int32 lRecheckVisibilityOn(lua_State * L);
    // XP2 declaration 0x2cd90c0
    static int32 lNeverMakePeaceWith(lua_State * L);
    // XP2 declaration 0x2cd90d0
    static int32 lSendKudoTo(lua_State * L);
    // XP2 declaration 0x2cd90e0
    static int32 lSendWarningTo(lua_State * L);
    // XP2 declaration 0x2cd90f0
    static int32 lHasDelegationAt(lua_State * L);
    // XP2 declaration 0x2cd9100
    static int32 lSetHasDelegationAt(lua_State * L);
    // XP2 declaration 0x2cd9110
    static int32 lHasEmbassyAt(lua_State * L);
    // XP2 declaration 0x2cd9120
    static int32 lSetHasEmbassyAt(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IPlayerDiplomacy::GetTypeName() { return "PlayerDiplomacy"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lIsAtWarWith(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::IsAtWarWith);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lIsAtWarWithHumans(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::IsAtWarWithHumans);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lMakePeaceWith(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::MakePeaceWith);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lHasMet(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasMet);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lGetMetTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::GetMetTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lHasAllied(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasAllied);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSetHasAllied(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasAllied);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lHasDeclaredFriendship(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasDeclaredFriendship);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSetHasDeclaredFriendship(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasDeclaredFriendship);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSetPermanentAlliance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetPermanentAlliance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lGetVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::GetVisibilityOn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSetVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetVisibilityOn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lRecheckVisibilityOnAll(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::RecheckVisibilityOnAll);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lRecheckVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::RecheckVisibilityOn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lHasDelegationAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasDelegationAt);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSetHasDelegationAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasDelegationAt);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lHasEmbassyAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasEmbassyAt);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSetHasEmbassyAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasEmbassyAt);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lDeclareWarOn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::DeclareWarOn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::IsVisibilitySourceActive);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSendKudoTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::SendKudoTo);
}
}
namespace GameCore::Lua {
inline int32 IPlayerDiplomacy::lSendWarningTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::SendWarningTo);
}
}

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd90c0
inline int32 IPlayerDiplomacy::lNeverMakePeaceWith(lua_State * L) {
    return BasicLuaMethod<GameCore::PlayerTypes>(L, &GameCore::Player::Diplomacy::NeverMakePeaceWith);
}

} // namespace GameCore::Lua
