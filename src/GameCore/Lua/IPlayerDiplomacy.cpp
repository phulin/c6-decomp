#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IPlayerDiplomacy.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd88e0
void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd8870
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDiplomacy.cpp",
            28, 51, 0) IPlayerDiplomacy());
    }
}

// Linux XP2 RVA 0x2cd88f0
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsAtWarWith, 0, "lIsAtWarWith", 0);
    lua_setfield(L, t, "IsAtWarWith");
    hks_pushnamedcclosure(L, lIsAtWarWithHumans, 0, "lIsAtWarWithHumans", 0);
    lua_setfield(L, t, "IsAtWarWithHumans");
    hks_pushnamedcclosure(L, lCanDeclareWarOn, 0, "lCanDeclareWarOn", 0);
    lua_setfield(L, t, "CanDeclareWarOn");
    hks_pushnamedcclosure(L, lDeclareWarOn, 0, "lDeclareWarOn", 0);
    lua_setfield(L, t, "DeclareWarOn");
    hks_pushnamedcclosure(L, lCanMakePeaceWith, 0, "lCanMakePeaceWith", 0);
    lua_setfield(L, t, "CanMakePeaceWith");
    hks_pushnamedcclosure(L, lMakePeaceWith, 0, "lMakePeaceWith", 0);
    lua_setfield(L, t, "MakePeaceWith");
    hks_pushnamedcclosure(L, lHasMet, 0, "lHasMet", 0);
    lua_setfield(L, t, "HasMet");
    hks_pushnamedcclosure(L, lGetMetTurn, 0, "lGetMetTurn", 0);
    lua_setfield(L, t, "GetMetTurn");
    hks_pushnamedcclosure(L, lSetHasMet, 0, "lSetHasMet", 0);
    lua_setfield(L, t, "SetHasMet");
    hks_pushnamedcclosure(L, lHasAllied, 0, "lHasAllied", 0);
    lua_setfield(L, t, "HasAllied");
    hks_pushnamedcclosure(L, lSetHasAllied, 0, "lSetHasAllied", 0);
    lua_setfield(L, t, "SetHasAllied");
    hks_pushnamedcclosure(L, lHasDeclaredFriendship, 0, "lHasDeclaredFriendship", 0);
    lua_setfield(L, t, "HasDeclaredFriendship");
    hks_pushnamedcclosure(L, lSetHasDeclaredFriendship, 0, "lSetHasDeclaredFriendship", 0);
    lua_setfield(L, t, "SetHasDeclaredFriendship");
    hks_pushnamedcclosure(L, lSetPermanentAlliance, 0, "lSetPermanentAlliance", 0);
    lua_setfield(L, t, "SetPermanentAlliance");
    hks_pushnamedcclosure(L, lGetVisibilityOn, 0, "lGetVisibilityOn", 0);
    lua_setfield(L, t, "GetVisibilityOn");
    hks_pushnamedcclosure(L, lSetVisibilityOn, 0, "lSetVisibilityOn", 0);
    lua_setfield(L, t, "SetVisibilityOn");
    hks_pushnamedcclosure(L, lIsVisibilitySourceActive, 0, "lIsVisibilitySourceActive", 0);
    lua_setfield(L, t, "IsVisibilitySourceActive");
    hks_pushnamedcclosure(L, lRecheckVisibilityOnAll, 0, "lRecheckVisibilityOnAll", 0);
    lua_setfield(L, t, "RecheckVisibilityOnAll");
    hks_pushnamedcclosure(L, lRecheckVisibilityOn, 0, "lRecheckVisibilityOn", 0);
    lua_setfield(L, t, "RecheckVisibilityOn");
    hks_pushnamedcclosure(L, lNeverMakePeaceWith, 0, "lNeverMakePeaceWith", 0);
    lua_setfield(L, t, "NeverMakePeaceWith");
    hks_pushnamedcclosure(L, lSendKudoTo, 0, "lSendKudoTo", 0);
    lua_setfield(L, t, "SendKudoTo");
    hks_pushnamedcclosure(L, lSendWarningTo, 0, "lSendWarningTo", 0);
    lua_setfield(L, t, "SendWarningTo");
    hks_pushnamedcclosure(L, lHasDelegationAt, 0, "lHasDelegationAt", 0);
    lua_setfield(L, t, "HasDelegationAt");
    hks_pushnamedcclosure(L, lSetHasDelegationAt, 0, "lSetHasDelegationAt", 0);
    lua_setfield(L, t, "SetHasDelegationAt");
    hks_pushnamedcclosure(L, lHasEmbassyAt, 0, "lHasEmbassyAt", 0);
    lua_setfield(L, t, "HasEmbassyAt");
    hks_pushnamedcclosure(L, lSetHasEmbassyAt, 0, "lSetHasEmbassyAt", 0);
    lua_setfield(L, t, "SetHasEmbassyAt");
}

// Linux XP2 RVA 0x2cd8fc0
int32 IPlayerDiplomacy::lIsAtWarWith(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::IsAtWarWith);
}

// Linux XP2 RVA 0x2cd8fd0
int32 IPlayerDiplomacy::lIsAtWarWithHumans(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::IsAtWarWithHumans);
}

// Linux XP2 RVA 0x2cd8ff0
int32 IPlayerDiplomacy::lMakePeaceWith(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::MakePeaceWith);
}

// Linux XP2 RVA 0x2cd9000
int32 IPlayerDiplomacy::lHasMet(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasMet);
}

// Linux XP2 RVA 0x2cd9010
int32 IPlayerDiplomacy::lGetMetTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::GetMetTurn);
}

// Linux XP2 RVA 0x2cd9020
int32 IPlayerDiplomacy::lHasAllied(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasAllied);
}

// Linux XP2 RVA 0x2cd9030
int32 IPlayerDiplomacy::lSetHasAllied(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasAllied);
}

// Linux XP2 RVA 0x2cd9040
int32 IPlayerDiplomacy::lHasDeclaredFriendship(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasDeclaredFriendship);
}

// Linux XP2 RVA 0x2cd9050
int32 IPlayerDiplomacy::lSetHasDeclaredFriendship(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasDeclaredFriendship);
}

// Linux XP2 RVA 0x2cd9060
int32 IPlayerDiplomacy::lSetPermanentAlliance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetPermanentAlliance);
}

// Linux XP2 RVA 0x2cd9070
int32 IPlayerDiplomacy::lGetVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::GetVisibilityOn);
}

// Linux XP2 RVA 0x2cd9080
int32 IPlayerDiplomacy::lSetVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetVisibilityOn);
}

// Linux XP2 RVA 0x2cd90a0
int32 IPlayerDiplomacy::lRecheckVisibilityOnAll(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::RecheckVisibilityOnAll);
}

// Linux XP2 RVA 0x2cd90b0
int32 IPlayerDiplomacy::lRecheckVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::RecheckVisibilityOn);
}

// Linux XP2 RVA 0x2cd90f0
int32 IPlayerDiplomacy::lHasDelegationAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasDelegationAt);
}

// Linux XP2 RVA 0x2cd9100
int32 IPlayerDiplomacy::lSetHasDelegationAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasDelegationAt);
}

// Linux XP2 RVA 0x2cd9110
int32 IPlayerDiplomacy::lHasEmbassyAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasEmbassyAt);
}

// Linux XP2 RVA 0x2cd9120
int32 IPlayerDiplomacy::lSetHasEmbassyAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::SetHasEmbassyAt);
}

// Linux XP2 RVA 0x2cd8e80
int32 IPlayerDiplomacy::lCanMakePeaceWith(lua_State* L) {
    const auto other = lua_isnumber(L, 2) ? PlayerTypes(lua_tointeger(L, 2)) : PlayerTypes::NO_PLAYER;
    const bool ignore = lua_isboolean(L, 3) && lua_toboolean(L, 3);
    lua_pushboolean(L, GetInstance(L, 1, true)->CanMakePeaceWith(other, ignore, nullptr));
    return 1;
}

// Linux XP2 RVA 0x2cd8f10
int32 IPlayerDiplomacy::lSetHasMet(lua_State* L) {
    auto* self = GetInstance(L, 1, true);
    const auto other = PlayerTypes(lua_tointeger(L, 2));
    if (self->HasMet(other))
        self->SetHasMet(other);
    else
        Player::Manager::GetInstance().Meet(self->GetPlayer().GetID(), other, nullptr, {});
    return 1; // XP2 leaves the existing stack top as the result.
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd8fe0
int32 IPlayerDiplomacy::lDeclareWarOn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::DeclareWarOn);
}

// Linux XP2 RVA 0x2cd9090
int32 IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::IsVisibilitySourceActive);
}

// Linux XP2 RVA 0x2cd90d0
int32 IPlayerDiplomacy::lSendKudoTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::SendKudoTo);
}

// Linux XP2 RVA 0x2cd90e0
int32 IPlayerDiplomacy::lSendWarningTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::SendWarningTo);
}

} // namespace GameCore::Lua
