#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/IPlayerDiplomacy.hpp"

namespace GameCore::Lua {

namespace {
Simulation::Diplomacy::DiplomacyState& diplomacyState(lua_State* L, Player::Diplomacy& self) {
    if (!self.state) luaL_error(L, "Player diplomacy is not initialized.");
    return *self.state;
}
} // namespace

// Linux XP2 RVA 0x2cd8870
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x2cd88f0
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsAtWarWith", lIsAtWarWith);
    GameCore::Lua::detail::setMethod(L, t, "IsAtWarWithHumans", lIsAtWarWithHumans);
    GameCore::Lua::detail::setMethod(L, t, "CanDeclareWarOn", lCanDeclareWarOn);
    GameCore::Lua::detail::setMethod(L, t, "DeclareWarOn", lDeclareWarOn);
    GameCore::Lua::detail::setMethod(L, t, "CanMakePeaceWith", lCanMakePeaceWith);
    GameCore::Lua::detail::setMethod(L, t, "MakePeaceWith", lMakePeaceWith);
    GameCore::Lua::detail::setMethod(L, t, "HasMet", lHasMet);
    GameCore::Lua::detail::setMethod(L, t, "GetMetTurn", lGetMetTurn);
    GameCore::Lua::detail::setMethod(L, t, "SetHasMet", lSetHasMet);
    GameCore::Lua::detail::setMethod(L, t, "HasAllied", lHasAllied);
    GameCore::Lua::detail::setMethod(L, t, "SetHasAllied", lSetHasAllied);
    GameCore::Lua::detail::setMethod(L, t, "HasDeclaredFriendship", lHasDeclaredFriendship);
    GameCore::Lua::detail::setMethod(L, t, "SetHasDeclaredFriendship", lSetHasDeclaredFriendship);
    GameCore::Lua::detail::setMethod(L, t, "SetPermanentAlliance", lSetPermanentAlliance);
    GameCore::Lua::detail::setMethod(L, t, "GetVisibilityOn", lGetVisibilityOn);
    GameCore::Lua::detail::setMethod(L, t, "SetVisibilityOn", lSetVisibilityOn);
    GameCore::Lua::detail::setMethod(L, t, "IsVisibilitySourceActive", lIsVisibilitySourceActive);
    GameCore::Lua::detail::setMethod(L, t, "RecheckVisibilityOnAll", lRecheckVisibilityOnAll);
    GameCore::Lua::detail::setMethod(L, t, "RecheckVisibilityOn", lRecheckVisibilityOn);
    GameCore::Lua::detail::setMethod(L, t, "NeverMakePeaceWith", lNeverMakePeaceWith);
    GameCore::Lua::detail::setMethod(L, t, "SendKudoTo", lSendKudoTo);
    GameCore::Lua::detail::setMethod(L, t, "SendWarningTo", lSendWarningTo);
    GameCore::Lua::detail::setMethod(L, t, "HasDelegationAt", lHasDelegationAt);
    GameCore::Lua::detail::setMethod(L, t, "SetHasDelegationAt", lSetHasDelegationAt);
    GameCore::Lua::detail::setMethod(L, t, "HasEmbassyAt", lHasEmbassyAt);
    GameCore::Lua::detail::setMethod(L, t, "SetHasEmbassyAt", lSetHasEmbassyAt);
}

// XP2 pending 0x2cd8d80
int32_t IPlayerDiplomacy::lCanDeclareWarOn(lua_State * L) {
    /* XP2 assembly
    0x2cd8d80: push   rbp
    0x2cd8d81: push   r15
    0x2cd8d83: push   r14
    0x2cd8d85: push   r12
    0x2cd8d87: push   rbx
    0x2cd8d88: sub    rsp,0x10
    0x2cd8d8c: mov    rbx,rdi
    0x2cd8d8f: mov    esi,0x1
    0x2cd8d94: mov    edx,0x1
    0x2cd8d99: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd8d9e: mov    r14,rax
    0x2cd8da1: mov    esi,0x2
    0x2cd8da6: mov    rdi,rbx
    0x2cd8da9: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cd8dae: test   eax,eax
    0x2cd8db0: je     2cd8dc4
    0x2cd8db2: mov    esi,0x2
    0x2cd8db7: mov    rdi,rbx
    0x2cd8dba: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd8dbf: mov    r15d,eax
    0x2cd8dc2: jmp    2cd8dca
    0x2cd8dc4: mov    r15d,0xffffffff
    0x2cd8dca: mov    esi,0x3
    0x2cd8dcf: mov    rdi,rbx
    0x2cd8dd2: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cd8dd7: test   eax,eax
    0x2cd8dd9: je     2cd8ded
    0x2cd8ddb: mov    esi,0x3
    0x2cd8de0: mov    rdi,rbx
    0x2cd8de3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd8de8: mov    r12d,eax
    0x2cd8deb: jmp    2cd8df3
    0x2cd8ded: mov    r12d,0x4396d725
    0x2cd8df3: mov    esi,0x4
    0x2cd8df8: mov    rdi,rbx
    0x2cd8dfb: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cd8e00: test   eax,eax
    0x2cd8e02: je     2cd8e15
    0x2cd8e04: mov    esi,0x4
    0x2cd8e09: mov    rdi,rbx
    0x2cd8e0c: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cd8e11: mov    ebp,eax
    0x2cd8e13: jmp    2cd8e17
    0x2cd8e15: xor    ebp,ebp
    0x2cd8e17: mov    esi,0x5
    0x2cd8e1c: mov    rdi,rbx
    0x2cd8e1f: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cd8e24: test   eax,eax
    0x2cd8e26: je     2cd8e3c
    0x2cd8e28: mov    esi,0x5
    0x2cd8e2d: mov    rdi,rbx
    0x2cd8e30: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd8e35: test   eax,eax
    0x2cd8e37: setne  al
    0x2cd8e3a: jmp    2cd8e3e
    0x2cd8e3c: mov    al,0x1
    0x2cd8e3e: mov    QWORD PTR [rsp],0x0
    0x2cd8e46: movzx  ecx,bpl
    0x2cd8e4a: movzx  r8d,al
    0x2cd8e4e: mov    r9d,0xffffffff
    0x2cd8e54: mov    rdi,r14
    0x2cd8e57: mov    esi,r15d
    0x2cd8e5a: mov    edx,r12d
    0x2cd8e5d: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2cd8e62: movzx  esi,al
    0x2cd8e65: mov    rdi,rbx
    0x2cd8e68: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd8e6d: mov    eax,0x1
    0x2cd8e72: add    rsp,0x10
    0x2cd8e76: pop    rbx
    0x2cd8e77: pop    r12
    0x2cd8e79: pop    r14
    0x2cd8e7b: pop    r15
    0x2cd8e7d: pop    rbp
    0x2cd8e7e: ret
    */
    xp2::unimplemented(0x2cd8d80);
}

// Linux XP2 RVA 0x2cd8e80
int32_t IPlayerDiplomacy::lCanMakePeaceWith(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = lua_isnumber(L, 2) ? int(lua_tointeger(L, 2)) : -1;
    const bool ignore = lua_type(L, 3) == 1 && lua_toboolean(L, 3);
    auto& world = diplomacyState(L, *self).proposals.world;
    lua_pushboolean(L, world.game.players.contains(other) &&
        world.treaties().CanMakePeaceWith(world.game, self->player, other, ignore));
    return 1;
}

// Linux XP2 RVA 0x2cd8f10
int32_t IPlayerDiplomacy::lSetHasMet(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& contacts = diplomacyState(L, *self).contacts;
    if (self->HasMet(other, contacts.relations))
        self->SetHasMet(other, contacts);
    else
        contacts.Meet(Simulation::Diplomacy::GetPlayer(*self).GetID(), other, nullptr, {});
    // XP2 returns one result without pushing, leaving the last argument on top.
    return 1;
}

// Linux XP2 RVA 0x2cd8fa0
IPlayerDiplomacy::IPlayerDiplomacy() = default;

// Linux XP2 RVA 0x2cd8fc0
int32_t IPlayerDiplomacy::lIsAtWarWith(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    const auto& contacts = state.contacts;
    lua_pushboolean(L, contacts.relations.valid(other) && contacts.game.processor.players.at(other).IsAlive() &&
                       contacts.relations.IsAtWar(self->player, other));
    return 1;
}

// Linux XP2 RVA 0x2cd8fd0
int32_t IPlayerDiplomacy::lIsAtWarWithHumans(lua_State* L) {
    auto* self = GetInstance(L, 1);
    auto& contacts = diplomacyState(L, *self).contacts;
    lua_pushboolean(L, self->IsAtWarWithHumans(contacts.game.lists.alive, contacts.sessions));
    return 1;
}

// XP2 pending 0x2cd8fe0
int32_t IPlayerDiplomacy::lDeclareWarOn(lua_State * L) {
    /* XP2 assembly
    0x2cd8fe0: mov    rsi,QWORD PTR [rip+0xe3b229]        # 3b14210 <GameCore::Player::Diplomacy::DeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool)+0x106f430>
    0x2cd8fe7: xor    edx,edx
    0x2cd8fe9: jmp    1f608a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool))@plt>
    */
    xp2::unimplemented(0x2cd8fe0);
}

// Linux XP2 RVA 0x2cd8ff0
int32_t IPlayerDiplomacy::lMakePeaceWith(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& world = diplomacyState(L, *self).proposals.world;
    world.treaties().MakePeaceWith(world.game, self->player, other, Args::toValue<bool>(L, 3));
    return 0;
}

// Linux XP2 RVA 0x2cd9000
int32_t IPlayerDiplomacy::lHasMet(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    Args::pushValue(L, self->HasMet(other, state.contacts.relations));
    return 1;
}

// Linux XP2 RVA 0x2cd9010
int32_t IPlayerDiplomacy::lGetMetTurn(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    Args::pushValue(L, self->GetMetTurn(other, state.contacts.relations));
    return 1;
}

// Linux XP2 RVA 0x2cd9020
int32_t IPlayerDiplomacy::lHasAllied(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    Args::pushValue(L, self->HasAllied(other, state.contacts.relations));
    return 1;
}

// Linux XP2 RVA 0x2cd9030
int32_t IPlayerDiplomacy::lSetHasAllied(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    self->SetHasAllied(other, int(Args::toValue<AllianceTypes>(L, 3)), state.contacts.relations, state.turn());
    return 0;
}

// Linux XP2 RVA 0x2cd9040
int32_t IPlayerDiplomacy::lHasDeclaredFriendship(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    Args::pushValue(L, self->HasDeclaredFriendship(other, state.contacts.relations));
    return 1;
}

// Linux XP2 RVA 0x2cd9050
int32_t IPlayerDiplomacy::lSetHasDeclaredFriendship(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    self->SetHasDeclaredFriendship(other, Args::toValue<bool>(L, 3), state.contacts.relations, state.turn());
    return 0;
}

// Linux XP2 RVA 0x2cd9060
int32_t IPlayerDiplomacy::lSetPermanentAlliance(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    self->SetPermanentAlliance(other, state.contacts.relations, state.turn());
    return 0;
}

// Linux XP2 RVA 0x2cd9070
int32_t IPlayerDiplomacy::lGetVisibilityOn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::GetVisibilityOn);
}

// Linux XP2 RVA 0x2cd9080
int32_t IPlayerDiplomacy::lSetVisibilityOn(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& state = diplomacyState(L, *self);
    self->SetVisibilityOn(other, int(Args::toValue<DiplomaticVisibilityTypes>(L, 3)), state.contacts.relations);
    return 0;
}

// XP2 pending 0x2cd9090
int32_t IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    /* XP2 assembly
    0x2cd9090: mov    rsi,QWORD PTR [rip+0xe2f2c1]        # 3b08358 <GameCore::Player::Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const+0x105adf8>
    0x2cd9097: xor    edx,edx
    0x2cd9099: jmp    1ed7890 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const)@plt>
    */
    xp2::unimplemented(0x2cd9090);
}

// Linux XP2 RVA 0x2cd90a0
int32_t IPlayerDiplomacy::lRecheckVisibilityOnAll(lua_State* L) {
    auto* self = GetInstance(L, 1);
    self->RecheckVisibilityOnAll(diplomacyState(L, *self).contacts);
    return 0;
}

// Linux XP2 RVA 0x2cd90b0
int32_t IPlayerDiplomacy::lRecheckVisibilityOn(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    self->RecheckVisibilityOn(other, diplomacyState(L, *self).contacts);
    return 0;
}

// XP2 pending 0x2cd90c0
int32_t IPlayerDiplomacy::lNeverMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x2cd90c0: mov    rsi,QWORD PTR [rip+0xe47551]        # 3b20618 <GameCore::Player::Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes)+0x1078cf8>
    0x2cd90c7: xor    edx,edx
    0x2cd90c9: jmp    1f39fa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x2cd90c0);
}

// XP2 pending 0x2cd90d0
int32_t IPlayerDiplomacy::lSendKudoTo(lua_State * L) {
    /* XP2 assembly
    0x2cd90d0: mov    rsi,QWORD PTR [rip+0xe39ff1]        # 3b130c8 <GameCore::Player::Diplomacy::SendKudoTo(GameCore::PlayerTypes, unsigned int, bool)+0x106f6d8>
    0x2cd90d7: xor    edx,edx
    0x2cd90d9: jmp    1f76570 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, unsigned int, bool))@plt>
    */
    xp2::unimplemented(0x2cd90d0);
}

// XP2 pending 0x2cd90e0
int32_t IPlayerDiplomacy::lSendWarningTo(lua_State * L) {
    /* XP2 assembly
    0x2cd90e0: mov    rsi,QWORD PTR [rip+0xe2eb99]        # 3b07c80 <GameCore::Player::Diplomacy::SendWarningTo(GameCore::PlayerTypes, unsigned int, bool)+0x10641a0>
    0x2cd90e7: xor    edx,edx
    0x2cd90e9: jmp    1f76570 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, unsigned int, bool))@plt>
    */
    xp2::unimplemented(0x2cd90e0);
}

// Linux XP2 RVA 0x2cd90f0
int32_t IPlayerDiplomacy::lHasDelegationAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasDelegationAt);
}

// Linux XP2 RVA 0x2cd9100
int32_t IPlayerDiplomacy::lSetHasDelegationAt(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& world = diplomacyState(L, *self).proposals.world;
    self->SetHasDelegationAt(other, Args::toValue<bool>(L, 3), world);
    return 0;
}

// Linux XP2 RVA 0x2cd9110
int32_t IPlayerDiplomacy::lHasEmbassyAt(lua_State* L) {
    return BasicLuaMethod(L, &Player::Diplomacy::HasEmbassyAt);
}

// Linux XP2 RVA 0x2cd9120
int32_t IPlayerDiplomacy::lSetHasEmbassyAt(lua_State* L) {
    auto* self = GetInstance(L, 1);
    const int other = int(Args::toValue<PlayerTypes>(L, 2));
    auto& world = diplomacyState(L, *self).proposals.world;
    self->SetHasEmbassyAt(other, Args::toValue<bool>(L, 3), world);
    return 0;
}

// Linux XP2 RVA 0x2cd6270
const char* IPlayerDiplomacy::GetTypeName() { return "PlayerDiplomacy"; }

// Linux XP2 RVA 0x2cd88e0
void IPlayerDiplomacy::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
