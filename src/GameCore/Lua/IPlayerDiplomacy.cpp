#include "GameCore/Lua/IPlayerDiplomacy.hpp"

namespace GameCore::Lua {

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

// XP2 pending 0x2cd8e80
int32_t IPlayerDiplomacy::lCanMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x2cd8e80: push   rbp
    0x2cd8e81: push   r14
    0x2cd8e83: push   rbx
    0x2cd8e84: mov    rbx,rdi
    0x2cd8e87: mov    esi,0x1
    0x2cd8e8c: mov    edx,0x1
    0x2cd8e91: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd8e96: mov    r14,rax
    0x2cd8e99: mov    esi,0x2
    0x2cd8e9e: mov    rdi,rbx
    0x2cd8ea1: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cd8ea6: test   eax,eax
    0x2cd8ea8: je     2cd8ebb
    0x2cd8eaa: mov    esi,0x2
    0x2cd8eaf: mov    rdi,rbx
    0x2cd8eb2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd8eb7: mov    ebp,eax
    0x2cd8eb9: jmp    2cd8ec0
    0x2cd8ebb: mov    ebp,0xffffffff
    0x2cd8ec0: mov    esi,0x3
    0x2cd8ec5: mov    rdi,rbx
    0x2cd8ec8: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cd8ecd: test   eax,eax
    0x2cd8ecf: je     2cd8ee0
    0x2cd8ed1: mov    esi,0x3
    0x2cd8ed6: mov    rdi,rbx
    0x2cd8ed9: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cd8ede: jmp    2cd8ee2
    0x2cd8ee0: xor    eax,eax
    0x2cd8ee2: movzx  edx,al
    0x2cd8ee5: xor    ecx,ecx
    0x2cd8ee7: mov    rdi,r14
    0x2cd8eea: mov    esi,ebp
    0x2cd8eec: call   1fab360 <GameCore::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes, bool, Data::TypedVariantMap*) const@plt>
    0x2cd8ef1: movzx  esi,al
    0x2cd8ef4: mov    rdi,rbx
    0x2cd8ef7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd8efc: mov    eax,0x1
    0x2cd8f01: pop    rbx
    0x2cd8f02: pop    r14
    0x2cd8f04: pop    rbp
    0x2cd8f05: ret
    */
    xp2::unimplemented(0x2cd8e80);
}

// XP2 pending 0x2cd8f10
int32_t IPlayerDiplomacy::lSetHasMet(lua_State * L) {
    /* XP2 assembly
    0x2cd8f10: push   rbp
    0x2cd8f11: push   r15
    0x2cd8f13: push   r14
    0x2cd8f15: push   rbx
    0x2cd8f16: push   rax
    0x2cd8f17: mov    rbp,rdi
    0x2cd8f1a: mov    esi,0x1
    0x2cd8f1f: mov    edx,0x1
    0x2cd8f24: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd8f29: mov    rbx,rax
    0x2cd8f2c: mov    esi,0x2
    0x2cd8f31: mov    rdi,rbp
    0x2cd8f34: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd8f39: mov    ebp,eax
    0x2cd8f3b: mov    rdi,rbx
    0x2cd8f3e: mov    esi,ebp
    0x2cd8f40: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2cd8f45: test   al,al
    0x2cd8f47: je     2cd8f55
    0x2cd8f49: mov    rdi,rbx
    0x2cd8f4c: mov    esi,ebp
    0x2cd8f4e: call   1e3d990 <GameCore::Player::Diplomacy::SetHasMet(GameCore::PlayerTypes)@plt>
    0x2cd8f53: jmp    2cd8f8b
    0x2cd8f55: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd8f5a: mov    r14,rax
    0x2cd8f5d: mov    rdi,rbx
    0x2cd8f60: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2cd8f65: mov    rdi,rax
    0x2cd8f68: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cd8f6d: mov    ebx,eax
    0x2cd8f6f: mov    r15,rsp
    0x2cd8f72: mov    rdi,r15
    0x2cd8f75: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cd8f7a: xor    ecx,ecx
    0x2cd8f7c: mov    rdi,r14
    0x2cd8f7f: mov    esi,ebx
    0x2cd8f81: mov    edx,ebp
    0x2cd8f83: mov    r8,r15
    0x2cd8f86: call   1fa8e30 <GameCore::Player::Manager::Meet(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*, GameCore::Player::ComponentID)@plt>
    0x2cd8f8b: mov    eax,0x1
    0x2cd8f90: add    rsp,0x8
    0x2cd8f94: pop    rbx
    0x2cd8f95: pop    r14
    0x2cd8f97: pop    r15
    0x2cd8f99: pop    rbp
    0x2cd8f9a: ret
    */
    xp2::unimplemented(0x2cd8f10);
}

// Linux XP2 RVA 0x2cd8fa0
IPlayerDiplomacy::IPlayerDiplomacy() = default;

// XP2 pending 0x2cd8fc0
int32_t IPlayerDiplomacy::lIsAtWarWith(lua_State * L) {
    /* XP2 assembly
    0x2cd8fc0: mov    rsi,QWORD PTR [rip+0xe335e9]        # 3b0c5b0 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const+0x1067a00>
    0x2cd8fc7: xor    edx,edx
    0x2cd8fc9: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd8fc0);
}

// XP2 pending 0x2cd8fd0
int32_t IPlayerDiplomacy::lIsAtWarWithHumans(lua_State * L) {
    /* XP2 assembly
    0x2cd8fd0: mov    rsi,QWORD PTR [rip+0xe446d1]        # 3b1d6a8 <GameCore::Player::Diplomacy::IsAtWarWithHumans() const+0x1078a98>
    0x2cd8fd7: xor    edx,edx
    0x2cd8fd9: jmp    1e16b70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd8fd0);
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

// XP2 pending 0x2cd8ff0
int32_t IPlayerDiplomacy::lMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x2cd8ff0: mov    rsi,QWORD PTR [rip+0xe3fb01]        # 3b18af8 <GameCore::Player::Diplomacy::MakePeaceWith(GameCore::PlayerTypes, bool)+0x10724e8>
    0x2cd8ff7: xor    edx,edx
    0x2cd8ff9: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cd8ff0);
}

// XP2 pending 0x2cd9000
int32_t IPlayerDiplomacy::lHasMet(lua_State * L) {
    /* XP2 assembly
    0x2cd9000: mov    rsi,QWORD PTR [rip+0xe42681]        # 3b1b688 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const+0x10750e8>
    0x2cd9007: xor    edx,edx
    0x2cd9009: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd9000);
}

// XP2 pending 0x2cd9010
int32_t IPlayerDiplomacy::lGetMetTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd9010: mov    rsi,QWORD PTR [rip+0xe398d9]        # 3b128f0 <GameCore::Player::Diplomacy::GetMetTurn(GameCore::PlayerTypes) const+0x10688b0>
    0x2cd9017: xor    edx,edx
    0x2cd9019: jmp    1eac990 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd9010);
}

// XP2 pending 0x2cd9020
int32_t IPlayerDiplomacy::lHasAllied(lua_State * L) {
    /* XP2 assembly
    0x2cd9020: mov    rsi,QWORD PTR [rip+0xe3f2e1]        # 3b18308 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const+0x1070a68>
    0x2cd9027: xor    edx,edx
    0x2cd9029: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd9020);
}

// XP2 pending 0x2cd9030
int32_t IPlayerDiplomacy::lSetHasAllied(lua_State * L) {
    /* XP2 assembly
    0x2cd9030: mov    rsi,QWORD PTR [rip+0xe48ec1]        # 3b21ef8 <GameCore::Player::Diplomacy::SetHasAllied(GameCore::PlayerTypes, GameCore::AllianceTypes)+0x1077078>
    0x2cd9037: xor    edx,edx
    0x2cd9039: jmp    1f37d90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::AllianceTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::AllianceTypes))@plt>
    */
    xp2::unimplemented(0x2cd9030);
}

// XP2 pending 0x2cd9040
int32_t IPlayerDiplomacy::lHasDeclaredFriendship(lua_State * L) {
    /* XP2 assembly
    0x2cd9040: mov    rsi,QWORD PTR [rip+0xe473f9]        # 3b20440 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const+0x1078be0>
    0x2cd9047: xor    edx,edx
    0x2cd9049: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd9040);
}

// XP2 pending 0x2cd9050
int32_t IPlayerDiplomacy::lSetHasDeclaredFriendship(lua_State * L) {
    /* XP2 assembly
    0x2cd9050: mov    rsi,QWORD PTR [rip+0xe32c89]        # 3b0bce0 <GameCore::Player::Diplomacy::SetHasDeclaredFriendship(GameCore::PlayerTypes, bool)+0x105ef20>
    0x2cd9057: xor    edx,edx
    0x2cd9059: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cd9050);
}

// XP2 pending 0x2cd9060
int32_t IPlayerDiplomacy::lSetPermanentAlliance(lua_State * L) {
    /* XP2 assembly
    0x2cd9060: mov    rsi,QWORD PTR [rip+0xe30401]        # 3b09468 <GameCore::Player::Diplomacy::SetPermanentAlliance(GameCore::PlayerTypes)+0x105e2e8>
    0x2cd9067: xor    edx,edx
    0x2cd9069: jmp    1f39fa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x2cd9060);
}

// XP2 pending 0x2cd9070
int32_t IPlayerDiplomacy::lGetVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x2cd9070: mov    rsi,QWORD PTR [rip+0xe30309]        # 3b09380 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const+0x1a9b4c0>
    0x2cd9077: xor    edx,edx
    0x2cd9079: jmp    1dfeee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State*, GameCore::DiplomaticVisibilityTypes (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd9070);
}

// XP2 pending 0x2cd9080
int32_t IPlayerDiplomacy::lSetVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x2cd9080: mov    rsi,QWORD PTR [rip+0xe42d11]        # 3b1bd98 <GameCore::Player::Diplomacy::SetVisibilityOn(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)+0x106ea68>
    0x2cd9087: xor    edx,edx
    0x2cd9089: jmp    1faf540 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes))@plt>
    */
    xp2::unimplemented(0x2cd9080);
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

// XP2 pending 0x2cd90a0
int32_t IPlayerDiplomacy::lRecheckVisibilityOnAll(lua_State * L) {
    /* XP2 assembly
    0x2cd90a0: mov    rsi,QWORD PTR [rip+0xe32829]        # 3b0b8d0 <GameCore::Player::Diplomacy::RecheckVisibilityOnAll()+0x105e0b0>
    0x2cd90a7: xor    edx,edx
    0x2cd90a9: jmp    1e9b540 <GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod(lua_State*, void (GameCore::Player::Diplomacy::*)())@plt>
    */
    xp2::unimplemented(0x2cd90a0);
}

// XP2 pending 0x2cd90b0
int32_t IPlayerDiplomacy::lRecheckVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x2cd90b0: mov    rsi,QWORD PTR [rip+0xe31149]        # 3b0a200 <GameCore::Player::Diplomacy::RecheckVisibilityOn(GameCore::PlayerTypes)+0x1063e20>
    0x2cd90b7: xor    edx,edx
    0x2cd90b9: jmp    1f39fa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x2cd90b0);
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

// XP2 pending 0x2cd90f0
int32_t IPlayerDiplomacy::lHasDelegationAt(lua_State * L) {
    /* XP2 assembly
    0x2cd90f0: mov    rsi,QWORD PTR [rip+0xe2d2f9]        # 3b063f0 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const+0x105dd00>
    0x2cd90f7: xor    edx,edx
    0x2cd90f9: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd90f0);
}

// XP2 pending 0x2cd9100
int32_t IPlayerDiplomacy::lSetHasDelegationAt(lua_State * L) {
    /* XP2 assembly
    0x2cd9100: mov    rsi,QWORD PTR [rip+0xe38e69]        # 3b11f70 <GameCore::Player::Diplomacy::SetHasDelegationAt(GameCore::PlayerTypes, bool)+0x106bda0>
    0x2cd9107: xor    edx,edx
    0x2cd9109: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cd9100);
}

// XP2 pending 0x2cd9110
int32_t IPlayerDiplomacy::lHasEmbassyAt(lua_State * L) {
    /* XP2 assembly
    0x2cd9110: mov    rsi,QWORD PTR [rip+0xe3dce9]        # 3b16e00 <GameCore::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const+0x106e6f0>
    0x2cd9117: xor    edx,edx
    0x2cd9119: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd9110);
}

// XP2 pending 0x2cd9120
int32_t IPlayerDiplomacy::lSetHasEmbassyAt(lua_State * L) {
    /* XP2 assembly
    0x2cd9120: mov    rsi,QWORD PTR [rip+0xe2d3a1]        # 3b064c8 <GameCore::Player::Diplomacy::SetHasEmbassyAt(GameCore::PlayerTypes, bool)+0x1060258>
    0x2cd9127: xor    edx,edx
    0x2cd9129: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cd9120);
}

} // namespace GameCore::Lua
