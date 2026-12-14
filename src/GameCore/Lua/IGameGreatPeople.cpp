#include "GameCore/Lua/IGameGreatPeople.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd350
void IGameGreatPeople::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsClassAvailable", lIsClassAvailable);
    GameCore::Lua::detail::setMethod(L, t, "GetRecruitCost", lGetRecruitCost);
    GameCore::Lua::detail::setMethod(L, t, "CanRecruitPerson", lCanRecruitPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetRejectCost", lGetRejectCost);
    GameCore::Lua::detail::setMethod(L, t, "CanRejectPerson", lCanRejectPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetPatronizeCost", lGetPatronizeCost);
    GameCore::Lua::detail::setMethod(L, t, "CanPatronizePerson", lCanPatronizePerson);
    GameCore::Lua::detail::setMethod(L, t, "GetTimeline", lGetTimeline);
    GameCore::Lua::detail::setMethod(L, t, "RecruitPerson", lRecruitPerson);
    GameCore::Lua::detail::setMethod(L, t, "CreatePerson", lCreatePerson);
    GameCore::Lua::detail::setMethod(L, t, "GrantPerson", lGrantPerson);
}

// XP2 pending 0x2cbd540
int32_t IGameGreatPeople::lGetTimeline(lua_State * L) {
    /* XP2 assembly
    0x2cbd540: push   rbp
    0x2cbd541: push   r15
    0x2cbd543: push   r14
    0x2cbd545: push   r13
    0x2cbd547: push   r12
    0x2cbd549: push   rbx
    0x2cbd54a: push   rax
    0x2cbd54b: mov    r15,rdi
    0x2cbd54e: mov    r14d,0x1
    0x2cbd554: mov    esi,0x1
    0x2cbd559: mov    edx,0x1
    0x2cbd55e: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbd563: mov    rbp,rax
    0x2cbd566: add    rbp,0x108
    0x2cbd56d: mov    rdi,rbp
    0x2cbd570: call   1ed7780 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::size() const@plt>
    0x2cbd575: xor    edx,edx
    0x2cbd577: mov    rdi,r15
    0x2cbd57a: mov    esi,eax
    0x2cbd57c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbd581: mov    rdi,rbp
    0x2cbd584: call   1f259e0 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::begin() const@plt>
    0x2cbd589: mov    rbx,rax
    0x2cbd58c: mov    rdi,rbp
    0x2cbd58f: call   1ec16d0 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::end() const@plt>
    0x2cbd594: mov    r12,rax
    0x2cbd597: cmp    rbx,r12
    0x2cbd59a: je     2cbd679
    0x2cbd5a0: lea    r13,[rip+0x25108c]        # 2f0e633 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x173>
    0x2cbd5a7: nop    WORD PTR [rax+rax*1+0x0]
    0x2cbd5b0: xor    esi,esi
    0x2cbd5b2: mov    edx,0x5
    0x2cbd5b7: mov    rdi,r15
    0x2cbd5ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbd5bf: mov    esi,DWORD PTR [rbx]
    0x2cbd5c1: mov    rdi,r15
    0x2cbd5c4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbd5c9: mov    esi,0xfffffffe
    0x2cbd5ce: mov    rdi,r15
    0x2cbd5d1: lea    rdx,[rip+0x1e2ceb]        # 2ea02c3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab93>
    0x2cbd5d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd5dd: mov    esi,DWORD PTR [rbx+0x4]
    0x2cbd5e0: mov    rdi,r15
    0x2cbd5e3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbd5e8: mov    esi,0xfffffffe
    0x2cbd5ed: mov    rdi,r15
    0x2cbd5f0: lea    rdx,[rip+0x13d120]        # 2dfa717 <_fini+0x743>
    0x2cbd5f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd5fc: mov    esi,DWORD PTR [rbx+0x8]
    0x2cbd5ff: mov    rdi,r15
    0x2cbd602: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbd607: mov    esi,0xfffffffe
    0x2cbd60c: mov    rdi,r15
    0x2cbd60f: lea    rdx,[rip+0x2ceee5]        # 2f8c4fb <rapidjson::internal::Pow10(int)::e+0x9eb>
    0x2cbd616: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd61b: mov    esi,DWORD PTR [rbx+0xc]
    0x2cbd61e: mov    rdi,r15
    0x2cbd621: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbd626: mov    esi,0xfffffffe
    0x2cbd62b: mov    rdi,r15
    0x2cbd62e: lea    rdx,[rip+0x259d48]        # 2f1737d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x9d>
    0x2cbd635: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd63a: mov    esi,DWORD PTR [rbx+0x10]
    0x2cbd63d: mov    rdi,r15
    0x2cbd640: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbd645: mov    esi,0xfffffffe
    0x2cbd64a: mov    rdi,r15
    0x2cbd64d: mov    rdx,r13
    0x2cbd650: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd655: lea    ebp,[r14+0x1]
    0x2cbd659: mov    esi,0xfffffffe
    0x2cbd65e: mov    rdi,r15
    0x2cbd661: mov    edx,r14d
    0x2cbd664: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbd669: add    rbx,0x18
    0x2cbd66d: mov    r14d,ebp
    0x2cbd670: cmp    rbx,r12
    0x2cbd673: jne    2cbd5b0
    0x2cbd679: mov    eax,0x1
    0x2cbd67e: add    rsp,0x8
    0x2cbd682: pop    rbx
    0x2cbd683: pop    r12
    0x2cbd685: pop    r13
    0x2cbd687: pop    r14
    0x2cbd689: pop    r15
    0x2cbd68b: pop    rbp
    0x2cbd68c: ret
    */
    xp2::unimplemented(0x2cbd540);
}

// XP2 pending 0x2cbd690
int32_t IGameGreatPeople::lRecruitPerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd690: push   rbp
    0x2cbd691: push   r14
    0x2cbd693: push   rbx
    0x2cbd694: mov    rbx,rdi
    0x2cbd697: mov    esi,0x1
    0x2cbd69c: mov    edx,0x1
    0x2cbd6a1: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbd6a6: mov    r14,rax
    0x2cbd6a9: mov    esi,0x2
    0x2cbd6ae: mov    rdi,rbx
    0x2cbd6b1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbd6b6: mov    ebp,eax
    0x2cbd6b8: mov    esi,0x3
    0x2cbd6bd: mov    rdi,rbx
    0x2cbd6c0: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbd6c5: mov    rdi,r14
    0x2cbd6c8: mov    esi,ebp
    0x2cbd6ca: mov    edx,eax
    0x2cbd6cc: call   1e0b170 <GameCore::Game::GreatPeople::RecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)@plt>
    0x2cbd6d1: xor    eax,eax
    0x2cbd6d3: pop    rbx
    0x2cbd6d4: pop    r14
    0x2cbd6d6: pop    rbp
    0x2cbd6d7: ret
    */
    xp2::unimplemented(0x2cbd690);
}

// XP2 pending 0x2cbd6e0
int32_t IGameGreatPeople::lCreatePerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd6e0: push   rbp
    0x2cbd6e1: push   r15
    0x2cbd6e3: push   r14
    0x2cbd6e5: push   r12
    0x2cbd6e7: push   rbx
    0x2cbd6e8: sub    rsp,0x10
    0x2cbd6ec: mov    rbx,rdi
    0x2cbd6ef: mov    esi,0x1
    0x2cbd6f4: mov    edx,0x1
    0x2cbd6f9: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbd6fe: mov    r14,rax
    0x2cbd701: mov    esi,0x2
    0x2cbd706: mov    rdi,rbx
    0x2cbd709: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbd70e: mov    r15d,eax
    0x2cbd711: mov    esi,0x3
    0x2cbd716: mov    rdi,rbx
    0x2cbd719: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbd71e: mov    r12d,eax
    0x2cbd721: lea    rbp,[rsp+0x8]
    0x2cbd726: mov    rdi,rbp
    0x2cbd729: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cbd72e: mov    edx,0x4
    0x2cbd733: xor    ecx,ecx
    0x2cbd735: xor    r8d,r8d
    0x2cbd738: mov    rdi,rbx
    0x2cbd73b: mov    rsi,rbp
    0x2cbd73e: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cbd743: test   al,al
    0x2cbd745: je     2cbd75a
    0x2cbd747: lea    rcx,[rsp+0x8]
    0x2cbd74c: mov    rdi,r14
    0x2cbd74f: mov    esi,r15d
    0x2cbd752: mov    edx,r12d
    0x2cbd755: call   1ee7b10 <GameCore::Game::GreatPeople::CreatePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::PlotCoord const&)@plt>
    0x2cbd75a: xor    eax,eax
    0x2cbd75c: add    rsp,0x10
    0x2cbd760: pop    rbx
    0x2cbd761: pop    r12
    0x2cbd763: pop    r14
    0x2cbd765: pop    r15
    0x2cbd767: pop    rbp
    0x2cbd768: ret
    */
    xp2::unimplemented(0x2cbd6e0);
}

// XP2 pending 0x2cbd770
int32_t IGameGreatPeople::lGrantPerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd770: push   rbp
    0x2cbd771: push   r15
    0x2cbd773: push   r14
    0x2cbd775: push   r13
    0x2cbd777: push   r12
    0x2cbd779: push   rbx
    0x2cbd77a: sub    rsp,0x28
    0x2cbd77e: mov    rbx,rdi
    0x2cbd781: mov    esi,0x1
    0x2cbd786: mov    edx,0x1
    0x2cbd78b: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbd790: mov    r14,rax
    0x2cbd793: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2cbd798: mov    rbp,rax
    0x2cbd79b: mov    esi,0x2
    0x2cbd7a0: mov    rdi,rbx
    0x2cbd7a3: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbd7a8: mov    rdi,rbp
    0x2cbd7ab: mov    esi,eax
    0x2cbd7ad: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x2cbd7b2: mov    rdi,rax
    0x2cbd7b5: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x2cbd7ba: mov    r15d,eax
    0x2cbd7bd: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2cbd7c2: mov    rbp,rax
    0x2cbd7c5: mov    esi,0x3
    0x2cbd7ca: mov    rdi,rbx
    0x2cbd7cd: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbd7d2: mov    rdi,rbp
    0x2cbd7d5: mov    esi,eax
    0x2cbd7d7: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x2cbd7dc: mov    rdi,rax
    0x2cbd7df: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x2cbd7e4: mov    r12d,eax
    0x2cbd7e7: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2cbd7ec: mov    rbp,rax
    0x2cbd7ef: mov    esi,0x4
    0x2cbd7f4: mov    rdi,rbx
    0x2cbd7f7: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbd7fc: mov    rdi,rbp
    0x2cbd7ff: mov    esi,eax
    0x2cbd801: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x2cbd806: mov    rdi,rax
    0x2cbd809: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x2cbd80e: mov    ebp,eax
    0x2cbd810: mov    esi,0x5
    0x2cbd815: mov    rdi,rbx
    0x2cbd818: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbd81d: lea    r13,[rsp+0x10]
    0x2cbd822: mov    rdi,r13
    0x2cbd825: mov    esi,r15d
    0x2cbd828: mov    edx,r12d
    0x2cbd82b: mov    ecx,ebp
    0x2cbd82d: mov    r8d,eax
    0x2cbd830: call   1eaab30 <GameCore::Game::GreatPeople::TimelineEntry::TimelineEntry(GameCore::GreatPersonIndividualTypes, GameCore::GreatPersonClassTypes, GameCore::EraTypes, int)@plt>
    0x2cbd835: mov    esi,0x6
    0x2cbd83a: mov    rdi,rbx
    0x2cbd83d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbd842: mov    ebp,eax
    0x2cbd844: mov    esi,0x7
    0x2cbd849: mov    rdi,rbx
    0x2cbd84c: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cbd851: mov    rdi,rsp
    0x2cbd854: call   1ee85a0 <GameCore::Game::GreatPeople::NewPersonInitializationParameters::NewPersonInitializationParameters()@plt>
    0x2cbd859: mov    rcx,QWORD PTR [rsp]
    0x2cbd85d: mov    r8d,DWORD PTR [rsp+0x8]
    0x2cbd862: mov    rdi,r14
    0x2cbd865: mov    rsi,r13
    0x2cbd868: mov    edx,ebp
    0x2cbd86a: call   1ecc810 <GameCore::Game::GreatPeople::GrantPerson(GameCore::Game::GreatPeople::TimelineEntry&, GameCore::PlayerTypes, GameCore::Game::GreatPeople::NewPersonInitializationParameters)@plt>
    0x2cbd86f: xor    eax,eax
    0x2cbd871: add    rsp,0x28
    0x2cbd875: pop    rbx
    0x2cbd876: pop    r12
    0x2cbd878: pop    r13
    0x2cbd87a: pop    r14
    0x2cbd87c: pop    r15
    0x2cbd87e: pop    rbp
    0x2cbd87f: ret
    */
    xp2::unimplemented(0x2cbd770);
}

// XP2 pending 0x2cbd890
int32_t IGameGreatPeople::lIsClassAvailable(lua_State * L) {
    /* XP2 assembly
    0x2cbd890: mov    rsi,QWORD PTR [rip+0xe58b29]        # 3b163c0 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const+0x1147840>
    0x2cbd897: xor    edx,edx
    0x2cbd899: jmp    1e2a620 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::GreatPersonClassTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd890);
}

// XP2 pending 0x2cbd8a0
int32_t IGameGreatPeople::lGetRecruitCost(lua_State * L) {
    /* XP2 assembly
    0x2cbd8a0: mov    rsi,QWORD PTR [rip+0xe58631]        # 3b15ed8 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x11470a8>
    0x2cbd8a7: xor    edx,edx
    0x2cbd8a9: jmp    1ea40f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd8a0);
}

// XP2 pending 0x2cbd8b0
int32_t IGameGreatPeople::lCanRecruitPerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd8b0: mov    rsi,QWORD PTR [rip+0xe4cea1]        # 3b0a758 <GameCore::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x113b9a8>
    0x2cbd8b7: xor    edx,edx
    0x2cbd8b9: jmp    1f783d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd8b0);
}

// XP2 pending 0x2cbd8c0
int32_t IGameGreatPeople::lGetRejectCost(lua_State * L) {
    /* XP2 assembly
    0x2cbd8c0: mov    rsi,QWORD PTR [rip+0xe5a011]        # 3b178d8 <GameCore::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x1148858>
    0x2cbd8c7: xor    edx,edx
    0x2cbd8c9: jmp    1ea40f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd8c0);
}

// XP2 pending 0x2cbd8d0
int32_t IGameGreatPeople::lCanRejectPerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd8d0: mov    rsi,QWORD PTR [rip+0xe5ae31]        # 3b18708 <GameCore::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x1149628>
    0x2cbd8d7: xor    edx,edx
    0x2cbd8d9: jmp    1f783d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd8d0);
}

// XP2 pending 0x2cbd8e0
int32_t IGameGreatPeople::lGetPatronizeCost(lua_State * L) {
    /* XP2 assembly
    0x2cbd8e0: mov    rsi,QWORD PTR [rip+0xe4da79]        # 3b0b360 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const+0x113c1d0>
    0x2cbd8e7: xor    edx,edx
    0x2cbd8e9: jmp    1fa61d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State*, int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd8e0);
}

// XP2 pending 0x2cbd8f0
int32_t IGameGreatPeople::lCanPatronizePerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd8f0: mov    rsi,QWORD PTR [rip+0xe62609]        # 3b1ff00 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const+0x1150bf0>
    0x2cbd8f7: xor    edx,edx
    0x2cbd8f9: jmp    1e70520 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbd8f0);
}

} // namespace GameCore::Lua
