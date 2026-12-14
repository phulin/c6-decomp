#include "GameCore/Lua/IPlayerUnits.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cde050
void IPlayerUnits::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
    GameCore::Lua::detail::setMethod(L, t, "Create", lCreate);
    GameCore::Lua::detail::setMethod(L, t, "Destroy", lDestroy);
    GameCore::Lua::detail::setMethod(L, t, "IsBuildDisabled", lIsBuildDisabled);
    GameCore::Lua::detail::setMethod(L, t, "SetBuildDisabled", lSetBuildDisabled);
    GameCore::Lua::detail::setMethod(L, t, "RecomputeCost", lRecomputeCost);
    GameCore::Lua::detail::setMethod(L, t, "RecomputeAllCosts", lRecomputeAllCosts);
}

// XP2 pending 0x2cde210
int32_t IPlayerUnits::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cde210: push   rbp
    0x2cde211: push   r14
    0x2cde213: push   rbx
    0x2cde214: sub    rsp,0x10
    0x2cde218: mov    r14,rdi
    0x2cde21b: mov    esi,0x1
    0x2cde220: mov    edx,0x1
    0x2cde225: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde22a: mov    rbx,rax
    0x2cde22d: mov    esi,0x2
    0x2cde232: mov    rdi,r14
    0x2cde235: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cde23a: mov    ebp,eax
    0x2cde23c: mov    DWORD PTR [rsp+0xc],ebp
    0x2cde240: mov    rdi,rbx
    0x2cde243: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2cde248: lea    rsi,[rsp+0xc]
    0x2cde24d: mov    rdi,rax
    0x2cde250: test   ebp,ebp
    0x2cde252: je     2cde25b
    0x2cde254: call   1f541c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x2cde259: jmp    2cde260
    0x2cde25b: call   1e79340 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x2cde260: mov    rbx,rax
    0x2cde263: test   rbx,rbx
    0x2cde266: je     2cde286
    0x2cde268: mov    esi,DWORD PTR [rsp+0xc]
    0x2cde26c: mov    rdi,r14
    0x2cde26f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cde274: mov    rdi,r14
    0x2cde277: mov    rsi,rbx
    0x2cde27a: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cde27f: mov    eax,0x2
    0x2cde284: jmp    2cde288
    0x2cde286: xor    eax,eax
    0x2cde288: add    rsp,0x10
    0x2cde28c: pop    rbx
    0x2cde28d: pop    r14
    0x2cde28f: pop    rbp
    0x2cde290: ret
    */
    xp2::unimplemented(0x2cde210);
}

// XP2 pending 0x2cde2a0
int32_t IPlayerUnits::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cde2a0: push   rbx
    0x2cde2a1: mov    rbx,rdi
    0x2cde2a4: mov    esi,0xffffd8ed
    0x2cde2a9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cde2ae: mov    esi,0x1
    0x2cde2b3: mov    rdi,rbx
    0x2cde2b6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cde2bb: xor    esi,esi
    0x2cde2bd: mov    rdi,rbx
    0x2cde2c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cde2c5: mov    eax,0x3
    0x2cde2ca: pop    rbx
    0x2cde2cb: ret
    */
    xp2::unimplemented(0x2cde2a0);
}

// XP2 pending 0x2cde2d0
int32_t IPlayerUnits::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cde2d0: push   rbx
    0x2cde2d1: mov    rbx,rdi
    0x2cde2d4: mov    esi,0x1
    0x2cde2d9: mov    edx,0x1
    0x2cde2de: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde2e3: mov    rdi,rax
    0x2cde2e6: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2cde2eb: mov    rdi,rax
    0x2cde2ee: call   1e72c70 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x2cde2f3: mov    rdi,rbx
    0x2cde2f6: mov    esi,eax
    0x2cde2f8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cde2fd: mov    eax,0x1
    0x2cde302: pop    rbx
    0x2cde303: ret
    */
    xp2::unimplemented(0x2cde2d0);
}

// XP2 pending 0x2cde310
int32_t IPlayerUnits::lFindID(lua_State * L) {
    /* XP2 assembly
    0x2cde310: push   r14
    0x2cde312: push   rbx
    0x2cde313: push   rax
    0x2cde314: mov    rbx,rdi
    0x2cde317: mov    esi,0x1
    0x2cde31c: mov    edx,0x1
    0x2cde321: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde326: mov    r14,rax
    0x2cde329: mov    esi,0x2
    0x2cde32e: mov    rdi,rbx
    0x2cde331: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cde336: mov    rdi,r14
    0x2cde339: mov    esi,eax
    0x2cde33b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2cde340: mov    rdi,rbx
    0x2cde343: mov    rsi,rax
    0x2cde346: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cde34b: mov    eax,0x1
    0x2cde350: add    rsp,0x8
    0x2cde354: pop    rbx
    0x2cde355: pop    r14
    0x2cde357: ret
    */
    xp2::unimplemented(0x2cde310);
}

// XP2 pending 0x2cde360
int32_t IPlayerUnits::lCreate(lua_State * L) {
    /* XP2 assembly
    0x2cde360: push   rbp
    0x2cde361: push   r15
    0x2cde363: push   r14
    0x2cde365: push   r12
    0x2cde367: push   rbx
    0x2cde368: sub    rsp,0x20
    0x2cde36c: mov    rbx,rdi
    0x2cde36f: mov    esi,0x1
    0x2cde374: mov    edx,0x1
    0x2cde379: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde37e: mov    r14,rax
    0x2cde381: mov    esi,0x2
    0x2cde386: mov    rdi,rbx
    0x2cde389: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cde38e: mov    ebp,eax
    0x2cde390: mov    esi,0x3
    0x2cde395: mov    edx,0xffffffff
    0x2cde39a: mov    rdi,rbx
    0x2cde39d: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cde3a2: mov    r15d,eax
    0x2cde3a5: mov    esi,0x4
    0x2cde3aa: mov    edx,0xffffffff
    0x2cde3af: mov    rdi,rbx
    0x2cde3b2: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cde3b7: mov    r12d,eax
    0x2cde3ba: cmp    ebp,0xffffffff
    0x2cde3bd: je     2cde411
    0x2cde3bf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2cde3c4: mov    rdi,rax
    0x2cde3c7: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2cde3cc: cmp    ebp,eax
    0x2cde3ce: jae    2cde411
    0x2cde3d0: mov    rdi,rsp
    0x2cde3d3: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2cde3d8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2cde3dd: mov    rdi,rax
    0x2cde3e0: mov    esi,ebp
    0x2cde3e2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2cde3e7: mov    rdi,rax
    0x2cde3ea: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2cde3ef: mov    DWORD PTR [rsp+0x4],eax
    0x2cde3f3: mov    eax,r12d
    0x2cde3f6: mov    rsi,rsp
    0x2cde3f9: or     eax,r15d
    0x2cde3fc: js     2cde418
    0x2cde3fe: xor    r8d,r8d
    0x2cde401: mov    rdi,r14
    0x2cde404: mov    edx,r15d
    0x2cde407: mov    ecx,r12d
    0x2cde40a: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2cde40f: jmp    2cde420
    0x2cde411: xor    esi,esi
    0x2cde413: mov    rdi,rbx
    0x2cde416: jmp    2cde426
    0x2cde418: mov    rdi,r14
    0x2cde41b: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2cde420: mov    rdi,rbx
    0x2cde423: mov    rsi,rax
    0x2cde426: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cde42b: mov    eax,0x1
    0x2cde430: add    rsp,0x20
    0x2cde434: pop    rbx
    0x2cde435: pop    r12
    0x2cde437: pop    r14
    0x2cde439: pop    r15
    0x2cde43b: pop    rbp
    0x2cde43c: ret
    */
    xp2::unimplemented(0x2cde360);
}

// XP2 pending 0x2cde440
int32_t IPlayerUnits::lDestroy(lua_State * L) {
    /* XP2 assembly
    0x2cde440: push   r14
    0x2cde442: push   rbx
    0x2cde443: push   rax
    0x2cde444: mov    rbx,rdi
    0x2cde447: mov    esi,0x1
    0x2cde44c: mov    edx,0x1
    0x2cde451: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde456: mov    r14,rax
    0x2cde459: mov    esi,0x2
    0x2cde45e: mov    edx,0x1
    0x2cde463: mov    rdi,rbx
    0x2cde466: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde46b: test   rax,rax
    0x2cde46e: je     2cde47b
    0x2cde470: mov    rdi,r14
    0x2cde473: mov    rsi,rax
    0x2cde476: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x2cde47b: xor    eax,eax
    0x2cde47d: add    rsp,0x8
    0x2cde481: pop    rbx
    0x2cde482: pop    r14
    0x2cde484: ret
    */
    xp2::unimplemented(0x2cde440);
}

// XP2 pending 0x2cde4a0
int32_t IPlayerUnits::lIsBuildDisabled(lua_State * L) {
    /* XP2 assembly
    0x2cde4a0: mov    rsi,QWORD PTR [rip+0xe32f41]        # 3b113e8 <GameCore::Player::Units::IsBuildDisabled(GameCore::UnitTypes) const+0x12b19e8>
    0x2cde4a7: xor    edx,edx
    0x2cde4a9: jmp    1f420c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State*, bool (GameCore::Player::Units::*)(GameCore::UnitTypes) const)@plt>
    */
    xp2::unimplemented(0x2cde4a0);
}

// XP2 pending 0x2cde4b0
int32_t IPlayerUnits::lSetBuildDisabled(lua_State * L) {
    /* XP2 assembly
    0x2cde4b0: mov    rsi,QWORD PTR [rip+0xe301e1]        # 3b0e698 <GameCore::Player::Units::SetBuildDisabled(GameCore::UnitTypes, bool)+0x16e5058>
    0x2cde4b7: xor    edx,edx
    0x2cde4b9: jmp    1e59010 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<GameCore::UnitTypes, bool>(lua_State*, void (GameCore::Player::Units::*)(GameCore::UnitTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cde4b0);
}

// XP2 pending 0x2cde4c0
int32_t IPlayerUnits::lRecomputeCost(lua_State * L) {
    /* XP2 assembly
    0x2cde4c0: mov    rsi,QWORD PTR [rip+0xe3c139]        # 3b1a600 <GameCore::Player::Units::RecomputeCost(GameCore::UnitTypes)+0xf74c80>
    0x2cde4c7: xor    edx,edx
    0x2cde4c9: jmp    1f37f60 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<int, GameCore::UnitTypes>(lua_State*, int (GameCore::Player::Units::*)(GameCore::UnitTypes))@plt>
    */
    xp2::unimplemented(0x2cde4c0);
}

// XP2 pending 0x2cde4d0
int32_t IPlayerUnits::lRecomputeAllCosts(lua_State * L) {
    /* XP2 assembly
    0x2cde4d0: mov    rsi,QWORD PTR [rip+0xe3d871]        # 3b1bd48 <GameCore::Player::Units::RecomputeAllCosts()+0xf76148>
    0x2cde4d7: xor    edx,edx
    0x2cde4d9: jmp    1f0db10 <GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod(lua_State*, void (GameCore::Player::Units::*)())@plt>
    */
    xp2::unimplemented(0x2cde4d0);
}

} // namespace GameCore::Lua
