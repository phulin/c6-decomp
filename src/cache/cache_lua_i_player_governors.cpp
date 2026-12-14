
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerGovernors
// XP2 pending 0x27a4410
GameCore::Cache::Lua::IPlayerGovernors::IPlayerGovernors() {
    /* XP2 assembly
    0x27a4410: mov    rax,QWORD PTR [rip+0x1365389]        # 3b097a0 <vtable for GameCore::Cache::Lua::IPlayerGovernors+0x526b0>
    0x27a4417: add    rax,0x10
    0x27a441b: mov    QWORD PTR [rdi],rax
    0x27a441e: ret
    */
    throw "TODO: reconstruct 0x27a4410";
}
// XP2 pending 0x27a39a0
void GameCore::Cache::Lua::IPlayerGovernors::Register(lua_State * L) {
    /* XP2 assembly
    0x27a39a0: push   r14
    0x27a39a2: push   rbx
    0x27a39a3: push   rax
    0x27a39a4: mov    r14,QWORD PTR [rip+0x13623ed]        # 3b05d98 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::ms_pkInitializer-0xfcf38>
    0x27a39ab: cmp    QWORD PTR [r14],0x0
    0x27a39af: je     27a39b9
    0x27a39b1: add    rsp,0x8
    0x27a39b5: pop    rbx
    0x27a39b6: pop    r14
    0x27a39b8: ret
    0x27a39b9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a39be: lea    rdx,[rip+0x76d822]        # 2f111e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x57>
    0x27a39c5: mov    edi,0x8
    0x27a39ca: mov    ecx,0x20
    0x27a39cf: mov    r8d,0x33
    0x27a39d5: xor    r9d,r9d
    0x27a39d8: mov    esi,eax
    0x27a39da: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a39df: mov    rbx,rax
    0x27a39e2: mov    QWORD PTR [rbx],0x0
    0x27a39e9: mov    rdi,rbx
    0x27a39ec: call   1efe950 <GameCore::Cache::Lua::IPlayerGovernors::IPlayerGovernors()@plt>
    0x27a39f1: mov    rdi,QWORD PTR [r14]
    0x27a39f4: mov    QWORD PTR [r14],rbx
    0x27a39f7: test   rdi,rdi
    0x27a39fa: je     27a39b1
    0x27a39fc: add    rsp,0x8
    0x27a3a00: pop    rbx
    0x27a3a01: pop    r14
    0x27a3a03: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a39a0";
}
// XP2 pending 0x27a3a20
void GameCore::Cache::Lua::IPlayerGovernors::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a3a20: push   rbp
    0x27a3a21: push   rbx
    0x27a3a22: push   rax
    0x27a3a23: mov    ebp,edx
    0x27a3a25: mov    rbx,rsi
    0x27a3a28: mov    rsi,QWORD PTR [rip+0x1370a19]        # 3b14448 <GameCore::Cache::Lua::IPlayerGovernors::lGetGovernorPoints(lua_State*)+0x1370018>
    0x27a3a2f: lea    rcx,[rip+0x76d80d]        # 2f11243 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xb3>
    0x27a3a36: xor    edx,edx
    0x27a3a38: xor    r8d,r8d
    0x27a3a3b: mov    rdi,rbx
    0x27a3a3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3a43: lea    rdx,[rip+0x76d7fa]        # 2f11244 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xb4>
    0x27a3a4a: mov    rdi,rbx
    0x27a3a4d: mov    esi,ebp
    0x27a3a4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3a54: mov    rsi,QWORD PTR [rip+0x1369d9d]        # 3b0d7f8 <GameCore::Cache::Lua::IPlayerGovernors::lCanAppoint(lua_State*)+0x13693b8>
    0x27a3a5b: lea    rcx,[rip+0x76d7f4]        # 2f11256 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xc6>
    0x27a3a62: xor    edx,edx
    0x27a3a64: xor    r8d,r8d
    0x27a3a67: mov    rdi,rbx
    0x27a3a6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3a6f: lea    rdx,[rip+0x76d7e1]        # 2f11257 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xc7>
    0x27a3a76: mov    rdi,rbx
    0x27a3a79: mov    esi,ebp
    0x27a3a7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3a80: mov    rsi,QWORD PTR [rip+0x137ab61]        # 3b1e5e8 <GameCore::Cache::Lua::IPlayerGovernors::lCanAppointGovernor(lua_State*)+0x137a818>
    0x27a3a87: lea    rcx,[rip+0x76d7d4]        # 2f11262 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xd2>
    0x27a3a8e: xor    edx,edx
    0x27a3a90: xor    r8d,r8d
    0x27a3a93: mov    rdi,rbx
    0x27a3a96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3a9b: lea    rdx,[rip+0x76d7c1]        # 2f11263 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xd3>
    0x27a3aa2: mov    rdi,rbx
    0x27a3aa5: mov    esi,ebp
    0x27a3aa7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3aac: mov    rsi,QWORD PTR [rip+0x136eb75]        # 3b12628 <GameCore::Cache::Lua::IPlayerGovernors::lCanEverAppointGovernor(lua_State*)+0x136e7f8>
    0x27a3ab3: lea    rcx,[rip+0x76d7bc]        # 2f11276 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xe6>
    0x27a3aba: xor    edx,edx
    0x27a3abc: xor    r8d,r8d
    0x27a3abf: mov    rdi,rbx
    0x27a3ac2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3ac7: lea    rdx,[rip+0x76d7a9]        # 2f11277 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xe7>
    0x27a3ace: mov    rdi,rbx
    0x27a3ad1: mov    esi,ebp
    0x27a3ad3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3ad8: mov    rsi,QWORD PTR [rip+0x137b0a9]        # 3b1eb88 <GameCore::Cache::Lua::IPlayerGovernors::lCanPromote(lua_State*)+0x137a738>
    0x27a3adf: lea    rcx,[rip+0x76d7a8]        # 2f1128e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xfe>
    0x27a3ae6: xor    edx,edx
    0x27a3ae8: xor    r8d,r8d
    0x27a3aeb: mov    rdi,rbx
    0x27a3aee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3af3: lea    rdx,[rip+0x76d795]        # 2f1128f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xff>
    0x27a3afa: mov    rdi,rbx
    0x27a3afd: mov    esi,ebp
    0x27a3aff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3b04: mov    rsi,QWORD PTR [rip+0x1369e35]        # 3b0d940 <GameCore::Cache::Lua::IPlayerGovernors::lGetGovernorPointsSpent(lua_State*)+0x13694e0>
    0x27a3b0b: lea    rcx,[rip+0x76d788]        # 2f1129a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x10a>
    0x27a3b12: xor    edx,edx
    0x27a3b14: xor    r8d,r8d
    0x27a3b17: mov    rdi,rbx
    0x27a3b1a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3b1f: lea    rdx,[rip+0x76d775]        # 2f1129b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x10b>
    0x27a3b26: mov    rdi,rbx
    0x27a3b29: mov    esi,ebp
    0x27a3b2b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3b30: mov    rsi,QWORD PTR [rip+0x1364c21]        # 3b08758 <GameCore::Cache::Lua::IPlayerGovernors::lHasGovernor(lua_State*)+0x13648c8>
    0x27a3b37: lea    rcx,[rip+0x76d774]        # 2f112b2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x122>
    0x27a3b3e: xor    edx,edx
    0x27a3b40: xor    r8d,r8d
    0x27a3b43: mov    rdi,rbx
    0x27a3b46: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3b4b: lea    rdx,[rip+0x76d761]        # 2f112b3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x123>
    0x27a3b52: mov    rdi,rbx
    0x27a3b55: mov    esi,ebp
    0x27a3b57: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3b5c: mov    rsi,QWORD PTR [rip+0x1376ca5]        # 3b1a808 <GameCore::Cache::Lua::IPlayerGovernors::lIsGovernorEstablished(lua_State*)+0x1376918>
    0x27a3b63: lea    rcx,[rip+0x76d755]        # 2f112bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x12f>
    0x27a3b6a: xor    edx,edx
    0x27a3b6c: xor    r8d,r8d
    0x27a3b6f: mov    rdi,rbx
    0x27a3b72: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3b77: lea    rdx,[rip+0x76d742]        # 2f112c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x130>
    0x27a3b7e: mov    rdi,rbx
    0x27a3b81: mov    esi,ebp
    0x27a3b83: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3b88: mov    rsi,QWORD PTR [rip+0x13782f1]        # 3b1be80 <GameCore::Cache::Lua::IPlayerGovernors::lGetAssignedGovernor(lua_State*)+0x1377f40>
    0x27a3b8f: lea    rcx,[rip+0x76d740]        # 2f112d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x146>
    0x27a3b96: xor    edx,edx
    0x27a3b98: xor    r8d,r8d
    0x27a3b9b: mov    rdi,rbx
    0x27a3b9e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3ba3: lea    rdx,[rip+0x76d72d]        # 2f112d7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x147>
    0x27a3baa: mov    rdi,rbx
    0x27a3bad: mov    esi,ebp
    0x27a3baf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3bb4: mov    rsi,QWORD PTR [rip+0x136aa25]        # 3b0e5e0 <GameCore::Cache::Lua::IPlayerGovernors::lGetAssignedCity(lua_State*)+0x136a640>
    0x27a3bbb: lea    rcx,[rip+0x76baf8]        # 2f0f6ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xca>
    0x27a3bc2: xor    edx,edx
    0x27a3bc4: xor    r8d,r8d
    0x27a3bc7: mov    rdi,rbx
    0x27a3bca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3bcf: lea    rdx,[rip+0x76bae5]        # 2f0f6bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xcb>
    0x27a3bd6: mov    rdi,rbx
    0x27a3bd9: mov    esi,ebp
    0x27a3bdb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3be0: mov    rsi,QWORD PTR [rip+0x137c559]        # 3b20140 <GameCore::Cache::Lua::IPlayerGovernors::lGetGovernor(lua_State*)+0x137c140>
    0x27a3be7: lea    rcx,[rip+0x76d6fd]        # 2f112eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x15b>
    0x27a3bee: xor    edx,edx
    0x27a3bf0: xor    r8d,r8d
    0x27a3bf3: mov    rdi,rbx
    0x27a3bf6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3bfb: lea    rdx,[rip+0x76d6ea]        # 2f112ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x15c>
    0x27a3c02: mov    rdi,rbx
    0x27a3c05: mov    esi,ebp
    0x27a3c07: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3c0c: mov    rsi,QWORD PTR [rip+0x1371565]        # 3b15178 <GameCore::Cache::Lua::IPlayerGovernors::lGetGovernorList(lua_State*)+0x1371118>
    0x27a3c13: lea    rcx,[rip+0x76d6de]        # 2f112f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x168>
    0x27a3c1a: xor    edx,edx
    0x27a3c1c: xor    r8d,r8d
    0x27a3c1f: mov    rdi,rbx
    0x27a3c22: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3c27: lea    rdx,[rip+0x76d6cb]        # 2f112f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x169>
    0x27a3c2e: mov    rdi,rbx
    0x27a3c31: mov    esi,ebp
    0x27a3c33: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3c38: mov    rsi,QWORD PTR [rip+0x136d2c1]        # 3b10f00 <GameCore::Cache::Lua::IPlayerGovernors::lGetTurnsToEstablish(lua_State*)+0x136cdc0>
    0x27a3c3f: lea    rcx,[rip+0x76bada]        # 2f0f720 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x130>
    0x27a3c46: xor    edx,edx
    0x27a3c48: xor    r8d,r8d
    0x27a3c4b: mov    rdi,rbx
    0x27a3c4e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3c53: lea    rdx,[rip+0x76bac7]        # 2f0f721 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x131>
    0x27a3c5a: mov    rdi,rbx
    0x27a3c5d: mov    esi,ebp
    0x27a3c5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3c64: mov    rsi,QWORD PTR [rip+0x136381d]        # 3b07488 <GameCore::Cache::Lua::IPlayerGovernors::lGetBaseTurnsUntilEstablished(lua_State*)+0x1363018>
    0x27a3c6b: lea    rcx,[rip+0x76d697]        # 2f11309 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x179>
    0x27a3c72: xor    edx,edx
    0x27a3c74: xor    r8d,r8d
    0x27a3c77: mov    rdi,rbx
    0x27a3c7a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3c7f: lea    rdx,[rip+0x76d684]        # 2f1130a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x17a>
    0x27a3c86: mov    rdi,rbx
    0x27a3c89: mov    esi,ebp
    0x27a3c8b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3c90: mov    rsi,QWORD PTR [rip+0x13726a1]        # 3b16338 <GameCore::Cache::Lua::IPlayerGovernors::lCanAssignGovernor(lua_State*)+0x1372198>
    0x27a3c97: lea    rcx,[rip+0x76d689]        # 2f11327 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x197>
    0x27a3c9e: xor    edx,edx
    0x27a3ca0: xor    r8d,r8d
    0x27a3ca3: mov    rdi,rbx
    0x27a3ca6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3cab: lea    rdx,[rip+0x76d676]        # 2f11328 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x198>
    0x27a3cb2: mov    rdi,rbx
    0x27a3cb5: mov    esi,ebp
    0x27a3cb7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3cbc: mov    rsi,QWORD PTR [rip+0x137c99d]        # 3b20660 <GameCore::Cache::Lua::IPlayerGovernors::lCanPromoteGovernor(lua_State*)+0x137c360>
    0x27a3cc3: lea    rcx,[rip+0x76d670]        # 2f1133a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1aa>
    0x27a3cca: xor    edx,edx
    0x27a3ccc: xor    r8d,r8d
    0x27a3ccf: mov    rdi,rbx
    0x27a3cd2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3cd7: lea    rdx,[rip+0x76d65d]        # 2f1133b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1ab>
    0x27a3cde: mov    rdi,rbx
    0x27a3ce1: mov    esi,ebp
    0x27a3ce3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3ce8: mov    rsi,QWORD PTR [rip+0x1372ee1]        # 3b16bd0 <GameCore::Cache::Lua::IPlayerGovernors::lCanEarnPromotion(lua_State*)+0x1372870>
    0x27a3cef: lea    rcx,[rip+0x76d658]        # 2f1134e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1be>
    0x27a3cf6: xor    edx,edx
    0x27a3cf8: xor    r8d,r8d
    0x27a3cfb: mov    rdi,rbx
    0x27a3cfe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3d03: lea    rdx,[rip+0x76d645]        # 2f1134f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1bf>
    0x27a3d0a: mov    rdi,rbx
    0x27a3d0d: mov    esi,ebp
    0x27a3d0f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3d14: mov    rsi,QWORD PTR [rip+0x1365315]        # 3b09030 <GameCore::Cache::Lua::IPlayerGovernors::lHasTitleBeenConsidered(lua_State*)+0x1364bb0>
    0x27a3d1b: lea    rcx,[rip+0x76d63e]        # 2f11360 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1d0>
    0x27a3d22: xor    edx,edx
    0x27a3d24: xor    r8d,r8d
    0x27a3d27: mov    rdi,rbx
    0x27a3d2a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3d2f: lea    rdx,[rip+0x76d62b]        # 2f11361 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1d1>
    0x27a3d36: mov    rdi,rbx
    0x27a3d39: mov    esi,ebp
    0x27a3d3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3d40: mov    rsi,QWORD PTR [rip+0x1378021]        # 3b1bd68 <GameCore::Cache::Lua::IPlayerGovernors::lSetTitleConsidered(lua_State*)+0x13778d8>
    0x27a3d47: lea    rcx,[rip+0x76d62a]        # 2f11378 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1e8>
    0x27a3d4e: xor    edx,edx
    0x27a3d50: xor    r8d,r8d
    0x27a3d53: mov    rdi,rbx
    0x27a3d56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3d5b: lea    rdx,[rip+0x76d617]        # 2f11379 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1e9>
    0x27a3d62: mov    rdi,rbx
    0x27a3d65: mov    esi,ebp
    0x27a3d67: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3d6c: mov    rsi,QWORD PTR [rip+0x137d3a5]        # 3b21118 <GameCore::Cache::Lua::IPlayerGovernors::lGetSecretSociety(lua_State*)+0x137cc78>
    0x27a3d73: lea    rcx,[rip+0x76d612]        # 2f1138c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1fc>
    0x27a3d7a: xor    edx,edx
    0x27a3d7c: xor    r8d,r8d
    0x27a3d7f: mov    rdi,rbx
    0x27a3d82: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3d87: lea    rdx,[rip+0x76d5ff]        # 2f1138d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x1fd>
    0x27a3d8e: mov    rdi,rbx
    0x27a3d91: mov    esi,ebp
    0x27a3d93: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a3d98: mov    rsi,QWORD PTR [rip+0x136c801]        # 3b105a0 <GameCore::Cache::Lua::IPlayerGovernors::lIsAwareOfSecretSociety(lua_State*)+0x136c0f0>
    0x27a3d9f: lea    rcx,[rip+0x76d5f8]        # 2f1139e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x20e>
    0x27a3da6: xor    edx,edx
    0x27a3da8: xor    r8d,r8d
    0x27a3dab: mov    rdi,rbx
    0x27a3dae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3db3: lea    rdx,[rip+0x76d5e5]        # 2f1139f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x20f>
    0x27a3dba: mov    rdi,rbx
    0x27a3dbd: mov    esi,ebp
    0x27a3dbf: add    rsp,0x8
    0x27a3dc3: pop    rbx
    0x27a3dc4: pop    rbp
    0x27a3dc5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a3a20";
}
// XP2 pending 0x27a3a10
void GameCore::Cache::Lua::IPlayerGovernors::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a3a10: jmp    1e8c950 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a3a10";
}
// XP2 pending 0x27a4b50
const char * GameCore::Cache::Lua::IPlayerGovernors::GetTypeName() {
    /* XP2 assembly
    0x27a4b50: lea    rax,[rip+0x76c85f]        # 2f113b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x226>
    0x27a4b57: ret
    */
    throw "TODO: reconstruct 0x27a4b50";
}
// XP2 pending 0x27a4440
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanAppoint(lua_State * L) {
    /* XP2 assembly
    0x27a4440: mov    rsi,QWORD PTR [rip+0x137bf31]        # 3b20378 <GameCore::Cache::Player::Governors::CanAppoint() const+0x137ba38>
    0x27a4447: xor    edx,edx
    0x27a4449: jmp    1f42ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a4440";
}
// XP2 pending 0x27a3dd0
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanAppointGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3dd0: push   r14
    0x27a3dd2: push   rbx
    0x27a3dd3: push   rax
    0x27a3dd4: mov    rbx,rdi
    0x27a3dd7: mov    esi,0x1
    0x27a3ddc: mov    edx,0x1
    0x27a3de1: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3de6: mov    r14,rax
    0x27a3de9: mov    esi,0x2
    0x27a3dee: mov    rdi,rbx
    0x27a3df1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a3df6: mov    rdi,rsp
    0x27a3df9: mov    esi,eax
    0x27a3dfb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a3e00: mov    esi,DWORD PTR [rsp]
    0x27a3e03: mov    rdi,r14
    0x27a3e06: call   1ec79c0 <GameCore::Cache::Player::Governors::CanAppointGovernor(GameCore::HashID) const@plt>
    0x27a3e0b: movzx  esi,al
    0x27a3e0e: mov    rdi,rbx
    0x27a3e11: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3e16: mov    eax,0x1
    0x27a3e1b: add    rsp,0x8
    0x27a3e1f: pop    rbx
    0x27a3e20: pop    r14
    0x27a3e22: ret
    */
    throw "TODO: reconstruct 0x27a3dd0";
}
// XP2 pending 0x27a3e30
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanEverAppointGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3e30: push   r14
    0x27a3e32: push   rbx
    0x27a3e33: push   rax
    0x27a3e34: mov    rbx,rdi
    0x27a3e37: mov    esi,0x1
    0x27a3e3c: mov    edx,0x1
    0x27a3e41: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3e46: mov    r14,rax
    0x27a3e49: mov    esi,0x2
    0x27a3e4e: mov    rdi,rbx
    0x27a3e51: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a3e56: mov    rdi,rsp
    0x27a3e59: mov    esi,eax
    0x27a3e5b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a3e60: mov    esi,DWORD PTR [rsp]
    0x27a3e63: mov    rdi,r14
    0x27a3e66: call   1e9f3b0 <GameCore::Cache::Player::Governors::CanEverAppointGovernor(GameCore::HashID) const@plt>
    0x27a3e6b: movzx  esi,al
    0x27a3e6e: mov    rdi,rbx
    0x27a3e71: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3e76: mov    eax,0x1
    0x27a3e7b: add    rsp,0x8
    0x27a3e7f: pop    rbx
    0x27a3e80: pop    r14
    0x27a3e82: ret
    */
    throw "TODO: reconstruct 0x27a3e30";
}
// XP2 pending 0x27a4450
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanPromote(lua_State * L) {
    /* XP2 assembly
    0x27a4450: mov    rsi,QWORD PTR [rip+0x1378c99]        # 3b1d0f0 <GameCore::Cache::Player::Governors::CanPromote() const+0x13787a0>
    0x27a4457: xor    edx,edx
    0x27a4459: jmp    1f42ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a4450";
}
// XP2 pending 0x27a4430
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    /* XP2 assembly
    0x27a4430: mov    rsi,QWORD PTR [rip+0x1362151]        # 3b06588 <GameCore::Cache::Player::Governors::GetGovernorPoints() const+0x1361ca8>
    0x27a4437: xor    edx,edx
    0x27a4439: jmp    1e8e0c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a4430";
}
// XP2 pending 0x27a4460
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    /* XP2 assembly
    0x27a4460: mov    rsi,QWORD PTR [rip+0x1372069]        # 3b164d0 <GameCore::Cache::Player::Governors::GetGovernorPointsSpent() const+0x1371b70>
    0x27a4467: xor    edx,edx
    0x27a4469: jmp    1e8e0c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a4460";
}
// XP2 pending 0x27a3e90
int32 GameCore::Cache::Lua::IPlayerGovernors::lHasGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3e90: push   r14
    0x27a3e92: push   rbx
    0x27a3e93: push   rax
    0x27a3e94: mov    rbx,rdi
    0x27a3e97: mov    esi,0x1
    0x27a3e9c: mov    edx,0x1
    0x27a3ea1: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3ea6: mov    r14,rax
    0x27a3ea9: mov    esi,0x2
    0x27a3eae: mov    rdi,rbx
    0x27a3eb1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a3eb6: mov    rdi,rsp
    0x27a3eb9: mov    esi,eax
    0x27a3ebb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a3ec0: mov    esi,DWORD PTR [rsp]
    0x27a3ec3: mov    rdi,r14
    0x27a3ec6: call   1e68ec0 <GameCore::Cache::Player::Governors::HasGovernor(GameCore::HashID) const@plt>
    0x27a3ecb: movzx  esi,al
    0x27a3ece: mov    rdi,rbx
    0x27a3ed1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3ed6: mov    eax,0x1
    0x27a3edb: add    rsp,0x8
    0x27a3edf: pop    rbx
    0x27a3ee0: pop    r14
    0x27a3ee2: ret
    */
    throw "TODO: reconstruct 0x27a3e90";
}
// XP2 pending 0x27a3ef0
int32 GameCore::Cache::Lua::IPlayerGovernors::lIsGovernorEstablished(lua_State * L) {
    /* XP2 assembly
    0x27a3ef0: push   rbx
    0x27a3ef1: mov    rbx,rdi
    0x27a3ef4: mov    esi,0x1
    0x27a3ef9: mov    edx,0x1
    0x27a3efe: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f03: mov    esi,0x2
    0x27a3f08: mov    edx,0x1
    0x27a3f0d: mov    rdi,rbx
    0x27a3f10: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f15: test   rax,rax
    0x27a3f18: je     27a3f27
    0x27a3f1a: mov    rdi,rax
    0x27a3f1d: call   1fb9368 <GameCore::Cache::Governor::Instance::IsEstablished() const@plt>
    0x27a3f22: movzx  esi,al
    0x27a3f25: jmp    27a3f29
    0x27a3f27: xor    esi,esi
    0x27a3f29: mov    rdi,rbx
    0x27a3f2c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a3f31: mov    eax,0x1
    0x27a3f36: pop    rbx
    0x27a3f37: ret
    */
    throw "TODO: reconstruct 0x27a3ef0";
}
// XP2 pending 0x27a3f40
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetAssignedGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a3f40: push   r14
    0x27a3f42: push   rbx
    0x27a3f43: push   rax
    0x27a3f44: mov    rbx,rdi
    0x27a3f47: mov    esi,0x1
    0x27a3f4c: mov    edx,0x1
    0x27a3f51: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f56: mov    r14,rax
    0x27a3f59: mov    esi,0x2
    0x27a3f5e: mov    edx,0x1
    0x27a3f63: mov    rdi,rbx
    0x27a3f66: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3f6b: test   rax,rax
    0x27a3f6e: je     27a3f80
    0x27a3f70: mov    rdi,r14
    0x27a3f73: mov    rsi,rax
    0x27a3f76: call   1f68910 <GameCore::Cache::Player::Governors::GetAssignedGovernor(GameCore::Cache::City::Instance*) const@plt>
    0x27a3f7b: mov    rsi,rax
    0x27a3f7e: jmp    27a3f82
    0x27a3f80: xor    esi,esi
    0x27a3f82: mov    rdi,rbx
    0x27a3f85: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x27a3f8a: mov    eax,0x1
    0x27a3f8f: add    rsp,0x8
    0x27a3f93: pop    rbx
    0x27a3f94: pop    r14
    0x27a3f96: ret
    */
    throw "TODO: reconstruct 0x27a3f40";
}
// XP2 pending 0x27a3fa0
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetAssignedCity(lua_State * L) {
    /* XP2 assembly
    0x27a3fa0: push   r14
    0x27a3fa2: push   rbx
    0x27a3fa3: push   rax
    0x27a3fa4: mov    rbx,rdi
    0x27a3fa7: mov    esi,0x1
    0x27a3fac: mov    edx,0x1
    0x27a3fb1: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3fb6: mov    r14,rax
    0x27a3fb9: mov    esi,0x2
    0x27a3fbe: mov    edx,0x1
    0x27a3fc3: mov    rdi,rbx
    0x27a3fc6: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3fcb: test   rax,rax
    0x27a3fce: je     27a3fe0
    0x27a3fd0: mov    rdi,r14
    0x27a3fd3: mov    rsi,rax
    0x27a3fd6: call   1ef7ad0 <GameCore::Cache::Player::Governors::GetAssignedCity(GameCore::Cache::Governor::Instance*) const@plt>
    0x27a3fdb: mov    rsi,rax
    0x27a3fde: jmp    27a3fe2
    0x27a3fe0: xor    esi,esi
    0x27a3fe2: mov    rdi,rbx
    0x27a3fe5: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x27a3fea: mov    eax,0x1
    0x27a3fef: add    rsp,0x8
    0x27a3ff3: pop    rbx
    0x27a3ff4: pop    r14
    0x27a3ff6: ret
    */
    throw "TODO: reconstruct 0x27a3fa0";
}
// XP2 pending 0x27a4000
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a4000: push   r14
    0x27a4002: push   rbx
    0x27a4003: push   rax
    0x27a4004: mov    rbx,rdi
    0x27a4007: mov    esi,0x1
    0x27a400c: mov    edx,0x1
    0x27a4011: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4016: mov    r14,rax
    0x27a4019: mov    esi,0x2
    0x27a401e: mov    rdi,rbx
    0x27a4021: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4026: mov    rdi,rsp
    0x27a4029: mov    esi,eax
    0x27a402b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a4030: mov    esi,DWORD PTR [rsp]
    0x27a4033: mov    rdi,r14
    0x27a4036: call   1faeee0 <GameCore::Cache::Player::Governors::GetGovernor(GameCore::HashID) const@plt>
    0x27a403b: mov    rdi,rbx
    0x27a403e: mov    rsi,rax
    0x27a4041: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x27a4046: mov    eax,0x1
    0x27a404b: add    rsp,0x8
    0x27a404f: pop    rbx
    0x27a4050: pop    r14
    0x27a4052: ret
    */
    throw "TODO: reconstruct 0x27a4000";
}
// XP2 pending 0x27a4060
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetGovernorList(lua_State * L) {
    /* XP2 assembly
    0x27a4060: push   rbp
    0x27a4061: push   r15
    0x27a4063: push   r14
    0x27a4065: push   rbx
    0x27a4066: sub    rsp,0x28
    0x27a406a: mov    r14,rdi
    0x27a406d: mov    esi,0x1
    0x27a4072: mov    edx,0x1
    0x27a4077: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a407c: mov    rbx,rax
    0x27a407f: lea    rbp,[rsp+0x8]
    0x27a4084: mov    rdi,rbp
    0x27a4087: call   1f90440 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::vector()@plt>
    0x27a408c: mov    rdi,rbx
    0x27a408f: mov    rsi,rbp
    0x27a4092: call   1f966d0 <GameCore::Cache::Player::Governors::GetGovernorList(eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>*) const@plt>
    0x27a4097: movzx  esi,al
    0x27a409a: mov    rdi,r14
    0x27a409d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a40a2: lea    rdi,[rsp+0x8]
    0x27a40a7: call   1e293c0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::size() const@plt>
    0x27a40ac: xor    edx,edx
    0x27a40ae: mov    rdi,r14
    0x27a40b1: mov    esi,eax
    0x27a40b3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a40b8: lea    rbp,[rsp+0x8]
    0x27a40bd: mov    rdi,rbp
    0x27a40c0: call   1f48ee0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::begin()@plt>
    0x27a40c5: mov    rbx,rax
    0x27a40c8: mov    rdi,rbp
    0x27a40cb: call   1f792a0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::end()@plt>
    0x27a40d0: cmp    rbx,rax
    0x27a40d3: je     27a410e
    0x27a40d5: mov    ebp,0x1
    0x27a40da: lea    r15,[rsp+0x8]
    0x27a40df: nop
    0x27a40e0: mov    rsi,QWORD PTR [rbx]
    0x27a40e3: mov    rdi,r14
    0x27a40e6: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x27a40eb: mov    esi,0xfffffffe
    0x27a40f0: mov    rdi,r14
    0x27a40f3: mov    edx,ebp
    0x27a40f5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a40fa: add    ebp,0x1
    0x27a40fd: add    rbx,0x8
    0x27a4101: mov    rdi,r15
    0x27a4104: call   1f792a0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::end()@plt>
    0x27a4109: cmp    rbx,rax
    0x27a410c: jne    27a40e0
    0x27a410e: lea    rdi,[rsp+0x8]
    0x27a4113: call   1e47680 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::~vector()@plt>
    0x27a4118: mov    eax,0x2
    0x27a411d: add    rsp,0x28
    0x27a4121: pop    rbx
    0x27a4122: pop    r14
    0x27a4124: pop    r15
    0x27a4126: pop    rbp
    0x27a4127: ret
    0x27a4128: jmp    27a412a
    0x27a412a: mov    rbx,rax
    0x27a412d: lea    rdi,[rsp+0x8]
    0x27a4132: call   1e47680 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::~vector()@plt>
    0x27a4137: mov    rdi,rbx
    0x27a413a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a4060";
}
// XP2 pending 0x27a4300
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanPromoteGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a4300: push   r14
    0x27a4302: push   rbx
    0x27a4303: push   rax
    0x27a4304: mov    rbx,rdi
    0x27a4307: mov    esi,0x1
    0x27a430c: mov    edx,0x1
    0x27a4311: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4316: mov    r14,rax
    0x27a4319: mov    esi,0x2
    0x27a431e: mov    rdi,rbx
    0x27a4321: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4326: mov    rdi,rsp
    0x27a4329: mov    esi,eax
    0x27a432b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a4330: mov    esi,DWORD PTR [rsp]
    0x27a4333: mov    rdi,r14
    0x27a4336: call   1f06070 <GameCore::Cache::Player::Governors::CanPromoteGovernor(GameCore::HashID) const@plt>
    0x27a433b: movzx  esi,al
    0x27a433e: mov    rdi,rbx
    0x27a4341: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a4346: mov    eax,0x1
    0x27a434b: add    rsp,0x8
    0x27a434f: pop    rbx
    0x27a4350: pop    r14
    0x27a4352: ret
    */
    throw "TODO: reconstruct 0x27a4300";
}
// XP2 pending 0x27a4360
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanEarnPromotion(lua_State * L) {
    /* XP2 assembly
    0x27a4360: push   rbp
    0x27a4361: push   r15
    0x27a4363: push   r14
    0x27a4365: push   r12
    0x27a4367: push   rbx
    0x27a4368: sub    rsp,0x20
    0x27a436c: mov    rbx,rdi
    0x27a436f: mov    esi,0x1
    0x27a4374: mov    edx,0x1
    0x27a4379: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a437e: mov    r14,rax
    0x27a4381: mov    esi,0x2
    0x27a4386: mov    rdi,rbx
    0x27a4389: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a438e: mov    r12d,eax
    0x27a4391: lea    rdi,[rsp+0x18]
    0x27a4396: mov    esi,r12d
    0x27a4399: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a439e: mov    esi,DWORD PTR [rsp+0x18]
    0x27a43a2: mov    rdi,r14
    0x27a43a5: call   1faeee0 <GameCore::Cache::Player::Governors::GetGovernor(GameCore::HashID) const@plt>
    0x27a43aa: mov    rbp,rax
    0x27a43ad: mov    esi,0x3
    0x27a43b2: mov    rdi,rbx
    0x27a43b5: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a43ba: mov    r15d,eax
    0x27a43bd: test   rbp,rbp
    0x27a43c0: je     27a43f1
    0x27a43c2: lea    rdi,[rsp+0x10]
    0x27a43c7: mov    esi,r12d
    0x27a43ca: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a43cf: lea    rdi,[rsp+0x8]
    0x27a43d4: mov    esi,r15d
    0x27a43d7: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a43dc: mov    esi,DWORD PTR [rsp+0x10]
    0x27a43e0: mov    edx,DWORD PTR [rsp+0x8]
    0x27a43e4: mov    rdi,r14
    0x27a43e7: call   1f91360 <GameCore::Cache::Player::Governors::CanEarnPromotion(GameCore::HashID, GameCore::HashID) const@plt>
    0x27a43ec: movzx  esi,al
    0x27a43ef: jmp    27a43f3
    0x27a43f1: xor    esi,esi
    0x27a43f3: mov    rdi,rbx
    0x27a43f6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a43fb: mov    eax,0x1
    0x27a4400: add    rsp,0x20
    0x27a4404: pop    rbx
    0x27a4405: pop    r12
    0x27a4407: pop    r14
    0x27a4409: pop    r15
    0x27a440b: pop    rbp
    0x27a440c: ret
    */
    throw "TODO: reconstruct 0x27a4360";
}
// XP2 pending 0x27a4140
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetTurnsToEstablish(lua_State * L) {
    /* XP2 assembly
    0x27a4140: push   r14
    0x27a4142: push   rbx
    0x27a4143: push   rax
    0x27a4144: mov    rbx,rdi
    0x27a4147: mov    esi,0x1
    0x27a414c: mov    edx,0x1
    0x27a4151: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4156: mov    r14,rax
    0x27a4159: mov    esi,0x2
    0x27a415e: mov    rdi,rbx
    0x27a4161: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4166: test   eax,eax
    0x27a4168: je     27a4183
    0x27a416a: mov    rdi,rsp
    0x27a416d: mov    esi,eax
    0x27a416f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a4174: mov    esi,DWORD PTR [rsp]
    0x27a4177: mov    rdi,r14
    0x27a417a: call   1e1c0c0 <GameCore::Cache::Player::Governors::GetTurnsToEstablish(GameCore::HashID) const@plt>
    0x27a417f: mov    esi,eax
    0x27a4181: jmp    27a4188
    0x27a4183: mov    esi,0xffffffff
    0x27a4188: mov    rdi,rbx
    0x27a418b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a4190: mov    eax,0x1
    0x27a4195: add    rsp,0x8
    0x27a4199: pop    rbx
    0x27a419a: pop    r14
    0x27a419c: ret
    */
    throw "TODO: reconstruct 0x27a4140";
}
// XP2 pending 0x27a4470
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetBaseTurnsUntilEstablished(lua_State * L) {
    /* XP2 assembly
    0x27a4470: mov    rsi,QWORD PTR [rip+0x13748b9]        # 3b18d30 <GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished() const+0x1374370>
    0x27a4477: xor    edx,edx
    0x27a4479: jmp    1f34450 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a4470";
}
// XP2 pending 0x27a41a0
int32 GameCore::Cache::Lua::IPlayerGovernors::lCanAssignGovernor(lua_State * L) {
    /* XP2 assembly
    0x27a41a0: push   rbp
    0x27a41a1: push   r15
    0x27a41a3: push   r14
    0x27a41a5: push   r13
    0x27a41a7: push   r12
    0x27a41a9: push   rbx
    0x27a41aa: sub    rsp,0x68
    0x27a41ae: mov    rbx,rdi
    0x27a41b1: mov    ebp,0x1
    0x27a41b6: mov    esi,0x1
    0x27a41bb: mov    edx,0x1
    0x27a41c0: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a41c5: mov    r14,rax
    0x27a41c8: mov    rdi,rbx
    0x27a41cb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a41d0: cmp    eax,0x3
    0x27a41d3: jl     27a4296
    0x27a41d9: cmp    eax,0x3
    0x27a41dc: je     27a4201
    0x27a41de: mov    esi,0x4
    0x27a41e3: mov    rdi,rbx
    0x27a41e6: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27a41eb: test   eax,eax
    0x27a41ed: je     27a4201
    0x27a41ef: mov    esi,0x4
    0x27a41f4: mov    rdi,rbx
    0x27a41f7: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27a41fc: mov    r12d,eax
    0x27a41ff: jmp    27a4204
    0x27a4201: xor    r12d,r12d
    0x27a4204: mov    esi,0x2
    0x27a4209: mov    rdi,rbx
    0x27a420c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a4211: mov    r13d,eax
    0x27a4214: mov    esi,0x3
    0x27a4219: mov    edx,0x1
    0x27a421e: mov    rdi,rbx
    0x27a4221: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4226: mov    r15,rax
    0x27a4229: test   r15,r15
    0x27a422c: je     27a4296
    0x27a422e: test   r12b,r12b
    0x27a4231: je     27a42b1
    0x27a4233: lea    rbp,[rsp+0x10]
    0x27a4238: mov    rdi,rbp
    0x27a423b: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27a4240: lea    rdi,[rsp+0x8]
    0x27a4245: mov    esi,r13d
    0x27a4248: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a424d: mov    esi,DWORD PTR [rsp+0x8]
    0x27a4251: mov    rdi,r14
    0x27a4254: mov    rdx,r15
    0x27a4257: mov    rcx,rbp
    0x27a425a: call   1e91b20 <GameCore::Cache::Player::Governors::CanAssignGovernor(GameCore::HashID, GameCore::Cache::City::Instance*, Data::TypedVariantMap*) const@plt>
    0x27a425f: movzx  esi,al
    0x27a4262: mov    rdi,rbx
    0x27a4265: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a426a: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27a426f: mov    rbp,QWORD PTR [rax]
    0x27a4272: lea    rdx,[rsp+0x10]
    0x27a4277: xor    ecx,ecx
    0x27a4279: mov    rdi,rax
    0x27a427c: mov    rsi,rbx
    0x27a427f: call   QWORD PTR [rbp+0xb0]
    0x27a4285: lea    rdi,[rsp+0x10]
    0x27a428a: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a428f: mov    ebp,0x2
    0x27a4294: jmp    27a42a0
    0x27a4296: xor    esi,esi
    0x27a4298: mov    rdi,rbx
    0x27a429b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a42a0: mov    eax,ebp
    0x27a42a2: add    rsp,0x68
    0x27a42a6: pop    rbx
    0x27a42a7: pop    r12
    0x27a42a9: pop    r13
    0x27a42ab: pop    r14
    0x27a42ad: pop    r15
    0x27a42af: pop    rbp
    0x27a42b0: ret
    0x27a42b1: mov    rdi,rsp
    0x27a42b4: mov    esi,r13d
    0x27a42b7: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a42bc: mov    esi,DWORD PTR [rsp]
    0x27a42bf: xor    ecx,ecx
    0x27a42c1: mov    rdi,r14
    0x27a42c4: mov    rdx,r15
    0x27a42c7: call   1e91b20 <GameCore::Cache::Player::Governors::CanAssignGovernor(GameCore::HashID, GameCore::Cache::City::Instance*, Data::TypedVariantMap*) const@plt>
    0x27a42cc: movzx  esi,al
    0x27a42cf: mov    rdi,rbx
    0x27a42d2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a42d7: mov    ebp,0x1
    0x27a42dc: jmp    27a42a0
    0x27a42de: mov    rbx,rax
    0x27a42e1: lea    rdi,[rsp+0x10]
    0x27a42e6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a42eb: mov    rdi,rbx
    0x27a42ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a41a0";
}
// XP2 pending 0x27a4480
int32 GameCore::Cache::Lua::IPlayerGovernors::lHasTitleBeenConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a4480: mov    rsi,QWORD PTR [rip+0x13706a9]        # 3b14b30 <GameCore::Cache::Player::Governors::HasTitleBeenConsidered() const+0x133cc30>
    0x27a4487: xor    edx,edx
    0x27a4489: jmp    1f42ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a4480";
}
// XP2 pending 0x27a4490
int32 GameCore::Cache::Lua::IPlayerGovernors::lSetTitleConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a4490: mov    rsi,QWORD PTR [rip+0x136f6a9]        # 3b13b40 <GameCore::Cache::Player::Governors::SetTitleConsidered(bool)+0x133bc20>
    0x27a4497: xor    edx,edx
    0x27a4499: jmp    1e0f090 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Cache::Player::Governors::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x27a4490";
}
// XP2 pending 0x27a44a0
int32 GameCore::Cache::Lua::IPlayerGovernors::lGetSecretSociety(lua_State * L) {
    /* XP2 assembly
    0x27a44a0: mov    rsi,QWORD PTR [rip+0x1371879]        # 3b15d20 <GameCore::Cache::Player::Governors::GetSecretSociety() const+0x133dde0>
    0x27a44a7: xor    edx,edx
    0x27a44a9: jmp    1e764b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<GameCore::HashID>(lua_State*, GameCore::HashID (GameCore::Cache::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a44a0";
}
// XP2 pending 0x27a44b0
int32 GameCore::Cache::Lua::IPlayerGovernors::lIsAwareOfSecretSociety(lua_State * L) {
    /* XP2 assembly
    0x27a44b0: mov    rsi,QWORD PTR [rip+0x1372639]        # 3b16af0 <GameCore::Cache::Player::Governors::IsAwareOfSecretSociety(GameCore::HashID) const+0x133eb40>
    0x27a44b7: xor    edx,edx
    0x27a44b9: jmp    1e91050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::BasicLuaMethod<bool, GameCore::HashID>(lua_State*, bool (GameCore::Cache::Player::Governors::*)(GameCore::HashID) const)@plt>
    */
    throw "TODO: reconstruct 0x27a44b0";
}
#endif // XP2 scaffold
