#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDiplomacy.h"
namespace GameCore::Lua {
inline const char * IPlayerDiplomacy::GetTypeName() { return "PlayerDiplomacy"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::Lua {
inline void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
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
