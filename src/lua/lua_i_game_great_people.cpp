
#if 0 // XP2 scaffold
// GameCore::Lua::IGameGreatPeople
// XP2 pending 0x2cbd350
void GameCore::Lua::IGameGreatPeople::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cbd350: push   rbp
    0x2cbd351: push   rbx
    0x2cbd352: push   rax
    0x2cbd353: mov    ebp,esi
    0x2cbd355: mov    rbx,rdi
    0x2cbd358: mov    rsi,QWORD PTR [rip+0xe4e211]        # 3b0b570 <GameCore::Lua::IGameGreatPeople::lIsClassAvailable(lua_State*)+0xe4dce0>
    0x2cbd35f: lea    rcx,[rip+0x2c2ca8]        # 2f8000e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x3e>
    0x2cbd366: xor    edx,edx
    0x2cbd368: xor    r8d,r8d
    0x2cbd36b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd370: lea    rdx,[rip+0x2c2c98]        # 2f8000f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x3f>
    0x2cbd377: mov    rdi,rbx
    0x2cbd37a: mov    esi,ebp
    0x2cbd37c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd381: mov    rsi,QWORD PTR [rip+0xe5d368]        # 3b1a6f0 <GameCore::Lua::IGameGreatPeople::lGetRecruitCost(lua_State*)+0xe5ce50>
    0x2cbd388: lea    rcx,[rip+0x2511ea]        # 2f0e579 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xb9>
    0x2cbd38f: xor    edx,edx
    0x2cbd391: xor    r8d,r8d
    0x2cbd394: mov    rdi,rbx
    0x2cbd397: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd39c: lea    rdx,[rip+0x2511d7]        # 2f0e57a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xba>
    0x2cbd3a3: mov    rdi,rbx
    0x2cbd3a6: mov    esi,ebp
    0x2cbd3a8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd3ad: mov    rsi,QWORD PTR [rip+0xe4ee64]        # 3b0c218 <GameCore::Lua::IGameGreatPeople::lCanRecruitPerson(lua_State*)+0xe4e968>
    0x2cbd3b4: lea    rcx,[rip+0x2511ce]        # 2f0e589 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xc9>
    0x2cbd3bb: xor    edx,edx
    0x2cbd3bd: xor    r8d,r8d
    0x2cbd3c0: mov    rdi,rbx
    0x2cbd3c3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd3c8: lea    rdx,[rip+0x2511bb]        # 2f0e58a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xca>
    0x2cbd3cf: mov    rdi,rbx
    0x2cbd3d2: mov    esi,ebp
    0x2cbd3d4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd3d9: mov    rsi,QWORD PTR [rip+0xe4f9f0]        # 3b0cdd0 <GameCore::Lua::IGameGreatPeople::lGetRejectCost(lua_State*)+0xe4f510>
    0x2cbd3e0: lea    rcx,[rip+0x2511b4]        # 2f0e59b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xdb>
    0x2cbd3e7: xor    edx,edx
    0x2cbd3e9: xor    r8d,r8d
    0x2cbd3ec: mov    rdi,rbx
    0x2cbd3ef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd3f4: lea    rdx,[rip+0x2511a1]        # 2f0e59c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xdc>
    0x2cbd3fb: mov    rdi,rbx
    0x2cbd3fe: mov    esi,ebp
    0x2cbd400: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd405: mov    rsi,QWORD PTR [rip+0xe5cf14]        # 3b1a320 <GameCore::Lua::IGameGreatPeople::lCanRejectPerson(lua_State*)+0xe5ca50>
    0x2cbd40c: lea    rcx,[rip+0x251197]        # 2f0e5aa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xea>
    0x2cbd413: xor    edx,edx
    0x2cbd415: xor    r8d,r8d
    0x2cbd418: mov    rdi,rbx
    0x2cbd41b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd420: lea    rdx,[rip+0x251184]        # 2f0e5ab <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xeb>
    0x2cbd427: mov    rdi,rbx
    0x2cbd42a: mov    esi,ebp
    0x2cbd42c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd431: mov    rsi,QWORD PTR [rip+0xe4ed30]        # 3b0c168 <GameCore::Lua::IGameGreatPeople::lGetPatronizeCost(lua_State*)+0xe4e888>
    0x2cbd438: lea    rcx,[rip+0x25117c]        # 2f0e5bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xfb>
    0x2cbd43f: xor    edx,edx
    0x2cbd441: xor    r8d,r8d
    0x2cbd444: mov    rdi,rbx
    0x2cbd447: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd44c: lea    rdx,[rip+0x251169]        # 2f0e5bc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0xfc>
    0x2cbd453: mov    rdi,rbx
    0x2cbd456: mov    esi,ebp
    0x2cbd458: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd45d: mov    rsi,QWORD PTR [rip+0xe4bb1c]        # 3b08f80 <GameCore::Lua::IGameGreatPeople::lCanPatronizePerson(lua_State*)+0xe4b690>
    0x2cbd464: lea    rcx,[rip+0x251162]        # 2f0e5cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x10d>
    0x2cbd46b: xor    edx,edx
    0x2cbd46d: xor    r8d,r8d
    0x2cbd470: mov    rdi,rbx
    0x2cbd473: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd478: lea    rdx,[rip+0x25114f]        # 2f0e5ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x10e>
    0x2cbd47f: mov    rdi,rbx
    0x2cbd482: mov    esi,ebp
    0x2cbd484: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd489: mov    rsi,QWORD PTR [rip+0xe63bc8]        # 3b21058 <GameCore::Lua::IGameGreatPeople::lGetTimeline(lua_State*)+0xe63b18>
    0x2cbd490: lea    rcx,[rip+0x25117e]        # 2f0e615 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x155>
    0x2cbd497: xor    edx,edx
    0x2cbd499: xor    r8d,r8d
    0x2cbd49c: mov    rdi,rbx
    0x2cbd49f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd4a4: lea    rdx,[rip+0x25116b]        # 2f0e616 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x156>
    0x2cbd4ab: mov    rdi,rbx
    0x2cbd4ae: mov    esi,ebp
    0x2cbd4b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd4b5: mov    rsi,QWORD PTR [rip+0xe50bd4]        # 3b0e090 <GameCore::Lua::IGameGreatPeople::lRecruitPerson(lua_State*)+0xe50a00>
    0x2cbd4bc: lea    rcx,[rip+0x2c2b5d]        # 2f80020 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x50>
    0x2cbd4c3: xor    edx,edx
    0x2cbd4c5: xor    r8d,r8d
    0x2cbd4c8: mov    rdi,rbx
    0x2cbd4cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd4d0: lea    rdx,[rip+0x2c2b4a]        # 2f80021 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x51>
    0x2cbd4d7: mov    rdi,rbx
    0x2cbd4da: mov    esi,ebp
    0x2cbd4dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd4e1: mov    rsi,QWORD PTR [rip+0xe4ef90]        # 3b0c478 <GameCore::Lua::IGameGreatPeople::lCreatePerson(lua_State*)+0xe4ed98>
    0x2cbd4e8: lea    rcx,[rip+0x2c2b40]        # 2f8002f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x5f>
    0x2cbd4ef: xor    edx,edx
    0x2cbd4f1: xor    r8d,r8d
    0x2cbd4f4: mov    rdi,rbx
    0x2cbd4f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd4fc: lea    rdx,[rip+0x2c2b2d]        # 2f80030 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x60>
    0x2cbd503: mov    rdi,rbx
    0x2cbd506: mov    esi,ebp
    0x2cbd508: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd50d: mov    rsi,QWORD PTR [rip+0xe58c1c]        # 3b16130 <GameCore::Lua::IGameGreatPeople::lGrantPerson(lua_State*)+0xe589c0>
    0x2cbd514: lea    rcx,[rip+0x2c2b22]        # 2f8003d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x6d>
    0x2cbd51b: xor    edx,edx
    0x2cbd51d: xor    r8d,r8d
    0x2cbd520: mov    rdi,rbx
    0x2cbd523: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd528: lea    rdx,[rip+0x2c2b0f]        # 2f8003e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x6e>
    0x2cbd52f: mov    rdi,rbx
    0x2cbd532: mov    esi,ebp
    0x2cbd534: add    rsp,0x8
    0x2cbd538: pop    rbx
    0x2cbd539: pop    rbp
    0x2cbd53a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cbd350";
}
// XP2 pending 0x2cbd880
void GameCore::Lua::IGameGreatPeople::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbd880: jmp    1f1a500 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cbd880";
}
// XP2 pending 0x2cb55c0
const char * GameCore::Lua::IGameGreatPeople::GetTypeName() {
    /* XP2 assembly
    0x2cb55c0: lea    rax,[rip+0x257d15]        # 2f0d2dc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x48c>
    0x2cb55c7: ret
    */
    throw "TODO: reconstruct 0x2cb55c0";
}
// XP2 pending 0x2cbd890
int32 GameCore::Lua::IGameGreatPeople::lIsClassAvailable(lua_State * L) {
    /* XP2 assembly
    0x2cbd890: mov    rsi,QWORD PTR [rip+0xe58b29]        # 3b163c0 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const+0x1147840>
    0x2cbd897: xor    edx,edx
    0x2cbd899: jmp    1e2a620 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::GreatPersonClassTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd890";
}
// XP2 pending 0x2cbd8a0
int32 GameCore::Lua::IGameGreatPeople::lGetRecruitCost(lua_State * L) {
    /* XP2 assembly
    0x2cbd8a0: mov    rsi,QWORD PTR [rip+0xe58631]        # 3b15ed8 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x11470a8>
    0x2cbd8a7: xor    edx,edx
    0x2cbd8a9: jmp    1ea40f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd8a0";
}
// XP2 pending 0x2cbd8b0
int32 GameCore::Lua::IGameGreatPeople::lCanRecruitPerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd8b0: mov    rsi,QWORD PTR [rip+0xe4cea1]        # 3b0a758 <GameCore::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x113b9a8>
    0x2cbd8b7: xor    edx,edx
    0x2cbd8b9: jmp    1f783d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd8b0";
}
// XP2 pending 0x2cbd8c0
int32 GameCore::Lua::IGameGreatPeople::lGetRejectCost(lua_State * L) {
    /* XP2 assembly
    0x2cbd8c0: mov    rsi,QWORD PTR [rip+0xe5a011]        # 3b178d8 <GameCore::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x1148858>
    0x2cbd8c7: xor    edx,edx
    0x2cbd8c9: jmp    1ea40f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd8c0";
}
// XP2 pending 0x2cbd8d0
int32 GameCore::Lua::IGameGreatPeople::lCanRejectPerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd8d0: mov    rsi,QWORD PTR [rip+0xe5ae31]        # 3b18708 <GameCore::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x1149628>
    0x2cbd8d7: xor    edx,edx
    0x2cbd8d9: jmp    1f783d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd8d0";
}
// XP2 pending 0x2cbd8e0
int32 GameCore::Lua::IGameGreatPeople::lGetPatronizeCost(lua_State * L) {
    /* XP2 assembly
    0x2cbd8e0: mov    rsi,QWORD PTR [rip+0xe4da79]        # 3b0b360 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const+0x113c1d0>
    0x2cbd8e7: xor    edx,edx
    0x2cbd8e9: jmp    1fa61d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State*, int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd8e0";
}
// XP2 pending 0x2cbd8f0
int32 GameCore::Lua::IGameGreatPeople::lCanPatronizePerson(lua_State * L) {
    /* XP2 assembly
    0x2cbd8f0: mov    rsi,QWORD PTR [rip+0xe62609]        # 3b1ff00 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const+0x1150bf0>
    0x2cbd8f7: xor    edx,edx
    0x2cbd8f9: jmp    1e70520 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State*, bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd8f0";
}
// XP2 pending 0x2cbd540
int32 GameCore::Lua::IGameGreatPeople::lGetTimeline(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cbd540";
}
// XP2 pending 0x2cbd690
int32 GameCore::Lua::IGameGreatPeople::lRecruitPerson(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cbd690";
}
// XP2 pending 0x2cbd6e0
int32 GameCore::Lua::IGameGreatPeople::lCreatePerson(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cbd6e0";
}
// XP2 pending 0x2cbd770
int32 GameCore::Lua::IGameGreatPeople::lGrantPerson(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cbd770";
}
#endif // XP2 scaffold
