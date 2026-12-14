
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerDiplomacy
// XP2 pending 0x2cd8fa0
GameCore::Lua::IPlayerDiplomacy::IPlayerDiplomacy() {
    /* XP2 assembly
    0x2cd8fa0: mov    rax,QWORD PTR [rip+0xe458e9]        # 3b1e890 <vtable for GameCore::Lua::IPlayerDiplomacy+0x2b4e0>
    0x2cd8fa7: add    rax,0x10
    0x2cd8fab: mov    QWORD PTR [rdi],rax
    0x2cd8fae: ret
    */
    throw "TODO: reconstruct 0x2cd8fa0";
}
// XP2 pending 0x2cd8870
void GameCore::Lua::IPlayerDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x2cd8870: push   r14
    0x2cd8872: push   rbx
    0x2cd8873: push   rax
    0x2cd8874: mov    r14,QWORD PTR [rip+0xe339fd]        # 3b0c278 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::ms_pkInitializer-0xfaf40>
    0x2cd887b: cmp    QWORD PTR [r14],0x0
    0x2cd887f: je     2cd8889
    0x2cd8881: add    rsp,0x8
    0x2cd8885: pop    rbx
    0x2cd8886: pop    r14
    0x2cd8888: ret
    0x2cd8889: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cd888e: lea    rdx,[rip+0x2a94a4]        # 2f81d39 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x49>
    0x2cd8895: mov    edi,0x8
    0x2cd889a: mov    ecx,0x1c
    0x2cd889f: mov    r8d,0x33
    0x2cd88a5: xor    r9d,r9d
    0x2cd88a8: mov    esi,eax
    0x2cd88aa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cd88af: mov    rbx,rax
    0x2cd88b2: mov    QWORD PTR [rbx],0x0
    0x2cd88b9: mov    rdi,rbx
    0x2cd88bc: call   1f77d90 <GameCore::Lua::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x2cd88c1: mov    rdi,QWORD PTR [r14]
    0x2cd88c4: mov    QWORD PTR [r14],rbx
    0x2cd88c7: test   rdi,rdi
    0x2cd88ca: je     2cd8881
    0x2cd88cc: add    rsp,0x8
    0x2cd88d0: pop    rbx
    0x2cd88d1: pop    r14
    0x2cd88d3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cd8870";
}
// XP2 pending 0x2cd88f0
void GameCore::Lua::IPlayerDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd88f0: push   rbp
    0x2cd88f1: push   rbx
    0x2cd88f2: push   rax
    0x2cd88f3: mov    ebp,edx
    0x2cd88f5: mov    rbx,rsi
    0x2cd88f8: mov    rsi,QWORD PTR [rip+0xe3d809]        # 3b16108 <GameCore::Lua::IPlayerDiplomacy::lIsAtWarWith(lua_State*)+0xe3d148>
    0x2cd88ff: lea    rcx,[rip+0x23832d]        # 2f10c33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xc3>
    0x2cd8906: xor    edx,edx
    0x2cd8908: xor    r8d,r8d
    0x2cd890b: mov    rdi,rbx
    0x2cd890e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8913: lea    rdx,[rip+0x23831a]        # 2f10c34 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xc4>
    0x2cd891a: mov    rdi,rbx
    0x2cd891d: mov    esi,ebp
    0x2cd891f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8924: mov    rsi,QWORD PTR [rip+0xe46c05]        # 3b1f530 <GameCore::Lua::IPlayerDiplomacy::lIsAtWarWithHumans(lua_State*)+0xe46560>
    0x2cd892b: lea    rcx,[rip+0x2382ee]        # 2f10c20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xb0>
    0x2cd8932: xor    edx,edx
    0x2cd8934: xor    r8d,r8d
    0x2cd8937: mov    rdi,rbx
    0x2cd893a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd893f: lea    rdx,[rip+0x2382db]        # 2f10c21 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xb1>
    0x2cd8946: mov    rdi,rbx
    0x2cd8949: mov    esi,ebp
    0x2cd894b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8950: mov    rsi,QWORD PTR [rip+0xe31cf9]        # 3b0a650 <GameCore::Lua::IPlayerDiplomacy::lCanDeclareWarOn(lua_State*)+0xe318d0>
    0x2cd8957: lea    rcx,[rip+0x2382e2]        # 2f10c40 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xd0>
    0x2cd895e: xor    edx,edx
    0x2cd8960: xor    r8d,r8d
    0x2cd8963: mov    rdi,rbx
    0x2cd8966: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd896b: lea    rdx,[rip+0x2382cf]        # 2f10c41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xd1>
    0x2cd8972: mov    rdi,rbx
    0x2cd8975: mov    esi,ebp
    0x2cd8977: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd897c: mov    rsi,QWORD PTR [rip+0xe47fbd]        # 3b20940 <GameCore::Lua::IPlayerDiplomacy::lDeclareWarOn(lua_State*)+0xe47960>
    0x2cd8983: lea    rcx,[rip+0x2a9404]        # 2f81d8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x9e>
    0x2cd898a: xor    edx,edx
    0x2cd898c: xor    r8d,r8d
    0x2cd898f: mov    rdi,rbx
    0x2cd8992: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8997: lea    rdx,[rip+0x2a93f1]        # 2f81d8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x9f>
    0x2cd899e: mov    rdi,rbx
    0x2cd89a1: mov    esi,ebp
    0x2cd89a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd89a8: mov    rsi,QWORD PTR [rip+0xe46849]        # 3b1f1f8 <GameCore::Lua::IPlayerDiplomacy::lCanMakePeaceWith(lua_State*)+0xe46378>
    0x2cd89af: lea    rcx,[rip+0x2382ae]        # 2f10c64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xf4>
    0x2cd89b6: xor    edx,edx
    0x2cd89b8: xor    r8d,r8d
    0x2cd89bb: mov    rdi,rbx
    0x2cd89be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd89c3: lea    rdx,[rip+0x23829b]        # 2f10c65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xf5>
    0x2cd89ca: mov    rdi,rbx
    0x2cd89cd: mov    esi,ebp
    0x2cd89cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd89d4: mov    rsi,QWORD PTR [rip+0xe30565]        # 3b08f40 <GameCore::Lua::IPlayerDiplomacy::lMakePeaceWith(lua_State*)+0xe2ff50>
    0x2cd89db: lea    rcx,[rip+0x2a93ba]        # 2f81d9c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xac>
    0x2cd89e2: xor    edx,edx
    0x2cd89e4: xor    r8d,r8d
    0x2cd89e7: mov    rdi,rbx
    0x2cd89ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd89ef: lea    rdx,[rip+0x2a93a7]        # 2f81d9d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xad>
    0x2cd89f6: mov    rdi,rbx
    0x2cd89f9: mov    esi,ebp
    0x2cd89fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8a00: mov    rsi,QWORD PTR [rip+0xe2ef31]        # 3b07938 <GameCore::Lua::IPlayerDiplomacy::lHasMet(lua_State*)+0xe2e938>
    0x2cd8a07: lea    rcx,[rip+0x2382a8]        # 2f10cb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x146>
    0x2cd8a0e: xor    edx,edx
    0x2cd8a10: xor    r8d,r8d
    0x2cd8a13: mov    rdi,rbx
    0x2cd8a16: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8a1b: lea    rdx,[rip+0x238295]        # 2f10cb7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x147>
    0x2cd8a22: mov    rdi,rbx
    0x2cd8a25: mov    esi,ebp
    0x2cd8a27: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8a2c: mov    rsi,QWORD PTR [rip+0xe38ef5]        # 3b11928 <GameCore::Lua::IPlayerDiplomacy::lGetMetTurn(lua_State*)+0xe38918>
    0x2cd8a33: lea    rcx,[rip+0x238284]        # 2f10cbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x14e>
    0x2cd8a3a: xor    edx,edx
    0x2cd8a3c: xor    r8d,r8d
    0x2cd8a3f: mov    rdi,rbx
    0x2cd8a42: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8a47: lea    rdx,[rip+0x238271]        # 2f10cbf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x14f>
    0x2cd8a4e: mov    rdi,rbx
    0x2cd8a51: mov    esi,ebp
    0x2cd8a53: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8a58: mov    rsi,QWORD PTR [rip+0xe36681]        # 3b0f0e0 <GameCore::Lua::IPlayerDiplomacy::lSetHasMet(lua_State*)+0xe361d0>
    0x2cd8a5f: lea    rcx,[rip+0x2a9345]        # 2f81dab <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xbb>
    0x2cd8a66: xor    edx,edx
    0x2cd8a68: xor    r8d,r8d
    0x2cd8a6b: mov    rdi,rbx
    0x2cd8a6e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8a73: lea    rdx,[rip+0x2a9332]        # 2f81dac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xbc>
    0x2cd8a7a: mov    rdi,rbx
    0x2cd8a7d: mov    esi,ebp
    0x2cd8a7f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8a84: mov    rsi,QWORD PTR [rip+0xe48e95]        # 3b21920 <GameCore::Lua::IPlayerDiplomacy::lHasAllied(lua_State*)+0xe48900>
    0x2cd8a8b: lea    rcx,[rip+0x2a9324]        # 2f81db6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xc6>
    0x2cd8a92: xor    edx,edx
    0x2cd8a94: xor    r8d,r8d
    0x2cd8a97: mov    rdi,rbx
    0x2cd8a9a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8a9f: lea    rdx,[rip+0x2a9311]        # 2f81db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xc7>
    0x2cd8aa6: mov    rdi,rbx
    0x2cd8aa9: mov    esi,ebp
    0x2cd8aab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8ab0: mov    rsi,QWORD PTR [rip+0xe47d41]        # 3b207f8 <GameCore::Lua::IPlayerDiplomacy::lSetHasAllied(lua_State*)+0xe477c8>
    0x2cd8ab7: lea    rcx,[rip+0x2a9303]        # 2f81dc1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xd1>
    0x2cd8abe: xor    edx,edx
    0x2cd8ac0: xor    r8d,r8d
    0x2cd8ac3: mov    rdi,rbx
    0x2cd8ac6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8acb: lea    rdx,[rip+0x2a92f0]        # 2f81dc2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xd2>
    0x2cd8ad2: mov    rdi,rbx
    0x2cd8ad5: mov    esi,ebp
    0x2cd8ad7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8adc: mov    rsi,QWORD PTR [rip+0xe3235d]        # 3b0ae40 <GameCore::Lua::IPlayerDiplomacy::lHasDeclaredFriendship(lua_State*)+0xe31e00>
    0x2cd8ae3: lea    rcx,[rip+0x2a92e5]        # 2f81dcf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xdf>
    0x2cd8aea: xor    edx,edx
    0x2cd8aec: xor    r8d,r8d
    0x2cd8aef: mov    rdi,rbx
    0x2cd8af2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8af7: lea    rdx,[rip+0x2a92d2]        # 2f81dd0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xe0>
    0x2cd8afe: mov    rdi,rbx
    0x2cd8b01: mov    esi,ebp
    0x2cd8b03: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8b08: mov    rsi,QWORD PTR [rip+0xe39049]        # 3b11b58 <GameCore::Lua::IPlayerDiplomacy::lSetHasDeclaredFriendship(lua_State*)+0xe38b08>
    0x2cd8b0f: lea    rcx,[rip+0x2a92d0]        # 2f81de6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xf6>
    0x2cd8b16: xor    edx,edx
    0x2cd8b18: xor    r8d,r8d
    0x2cd8b1b: mov    rdi,rbx
    0x2cd8b1e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8b23: lea    rdx,[rip+0x2a92bd]        # 2f81de7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0xf7>
    0x2cd8b2a: mov    rdi,rbx
    0x2cd8b2d: mov    esi,ebp
    0x2cd8b2f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8b34: mov    rsi,QWORD PTR [rip+0xe4605d]        # 3b1eb98 <GameCore::Lua::IPlayerDiplomacy::lSetPermanentAlliance(lua_State*)+0xe45b38>
    0x2cd8b3b: lea    rcx,[rip+0x2a92be]        # 2f81e00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x110>
    0x2cd8b42: xor    edx,edx
    0x2cd8b44: xor    r8d,r8d
    0x2cd8b47: mov    rdi,rbx
    0x2cd8b4a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8b4f: lea    rdx,[rip+0x2a92ab]        # 2f81e01 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x111>
    0x2cd8b56: mov    rdi,rbx
    0x2cd8b59: mov    esi,ebp
    0x2cd8b5b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8b60: mov    rsi,QWORD PTR [rip+0xe31129]        # 3b09c90 <GameCore::Lua::IPlayerDiplomacy::lGetVisibilityOn(lua_State*)+0xe30c20>
    0x2cd8b67: lea    rcx,[rip+0x23818f]        # 2f10cfd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x18d>
    0x2cd8b6e: xor    edx,edx
    0x2cd8b70: xor    r8d,r8d
    0x2cd8b73: mov    rdi,rbx
    0x2cd8b76: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8b7b: lea    rdx,[rip+0x23817c]        # 2f10cfe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x18e>
    0x2cd8b82: mov    rdi,rbx
    0x2cd8b85: mov    esi,ebp
    0x2cd8b87: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8b8c: mov    rsi,QWORD PTR [rip+0xe37de5]        # 3b10978 <GameCore::Lua::IPlayerDiplomacy::lSetVisibilityOn(lua_State*)+0xe378f8>
    0x2cd8b93: lea    rcx,[rip+0x2a927c]        # 2f81e16 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x126>
    0x2cd8b9a: xor    edx,edx
    0x2cd8b9c: xor    r8d,r8d
    0x2cd8b9f: mov    rdi,rbx
    0x2cd8ba2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8ba7: lea    rdx,[rip+0x2a9269]        # 2f81e17 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x127>
    0x2cd8bae: mov    rdi,rbx
    0x2cd8bb1: mov    esi,ebp
    0x2cd8bb3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8bb8: mov    rsi,QWORD PTR [rip+0xe3dd31]        # 3b168f0 <GameCore::Lua::IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State*)+0xe3d860>
    0x2cd8bbf: lea    rcx,[rip+0x238148]        # 2f10d0e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x19e>
    0x2cd8bc6: xor    edx,edx
    0x2cd8bc8: xor    r8d,r8d
    0x2cd8bcb: mov    rdi,rbx
    0x2cd8bce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8bd3: lea    rdx,[rip+0x238135]        # 2f10d0f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x19f>
    0x2cd8bda: mov    rdi,rbx
    0x2cd8bdd: mov    esi,ebp
    0x2cd8bdf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8be4: mov    rsi,QWORD PTR [rip+0xe37835]        # 3b10420 <GameCore::Lua::IPlayerDiplomacy::lRecheckVisibilityOnAll(lua_State*)+0xe37380>
    0x2cd8beb: lea    rcx,[rip+0x2a9235]        # 2f81e27 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x137>
    0x2cd8bf2: xor    edx,edx
    0x2cd8bf4: xor    r8d,r8d
    0x2cd8bf7: mov    rdi,rbx
    0x2cd8bfa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8bff: lea    rdx,[rip+0x2a9222]        # 2f81e28 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x138>
    0x2cd8c06: mov    rdi,rbx
    0x2cd8c09: mov    esi,ebp
    0x2cd8c0b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8c10: mov    rsi,QWORD PTR [rip+0xe45701]        # 3b1e318 <GameCore::Lua::IPlayerDiplomacy::lRecheckVisibilityOn(lua_State*)+0xe45268>
    0x2cd8c17: lea    rcx,[rip+0x2a9221]        # 2f81e3f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x14f>
    0x2cd8c1e: xor    edx,edx
    0x2cd8c20: xor    r8d,r8d
    0x2cd8c23: mov    rdi,rbx
    0x2cd8c26: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8c2b: lea    rdx,[rip+0x2a920e]        # 2f81e40 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x150>
    0x2cd8c32: mov    rdi,rbx
    0x2cd8c35: mov    esi,ebp
    0x2cd8c37: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8c3c: mov    rsi,QWORD PTR [rip+0xe2d59d]        # 3b061e0 <GameCore::Lua::IPlayerDiplomacy::lNeverMakePeaceWith(lua_State*)+0xe2d120>
    0x2cd8c43: lea    rcx,[rip+0x2a920a]        # 2f81e54 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x164>
    0x2cd8c4a: xor    edx,edx
    0x2cd8c4c: xor    r8d,r8d
    0x2cd8c4f: mov    rdi,rbx
    0x2cd8c52: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8c57: lea    rdx,[rip+0x2a91f7]        # 2f81e55 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x165>
    0x2cd8c5e: mov    rdi,rbx
    0x2cd8c61: mov    esi,ebp
    0x2cd8c63: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8c68: mov    rsi,QWORD PTR [rip+0xe3e1f9]        # 3b16e68 <GameCore::Lua::IPlayerDiplomacy::lSendKudoTo(lua_State*)+0xe3dd98>
    0x2cd8c6f: lea    rcx,[rip+0x2a91f2]        # 2f81e68 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x178>
    0x2cd8c76: xor    edx,edx
    0x2cd8c78: xor    r8d,r8d
    0x2cd8c7b: mov    rdi,rbx
    0x2cd8c7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8c83: lea    rdx,[rip+0x2a91df]        # 2f81e69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x179>
    0x2cd8c8a: mov    rdi,rbx
    0x2cd8c8d: mov    esi,ebp
    0x2cd8c8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8c94: mov    rsi,QWORD PTR [rip+0xe32d4d]        # 3b0b9e8 <GameCore::Lua::IPlayerDiplomacy::lSendWarningTo(lua_State*)+0xe32908>
    0x2cd8c9b: lea    rcx,[rip+0x2a91d2]        # 2f81e74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x184>
    0x2cd8ca2: xor    edx,edx
    0x2cd8ca4: xor    r8d,r8d
    0x2cd8ca7: mov    rdi,rbx
    0x2cd8caa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8caf: lea    rdx,[rip+0x2a91bf]        # 2f81e75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x185>
    0x2cd8cb6: mov    rdi,rbx
    0x2cd8cb9: mov    esi,ebp
    0x2cd8cbb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8cc0: mov    rsi,QWORD PTR [rip+0xe2f249]        # 3b07f10 <GameCore::Lua::IPlayerDiplomacy::lHasDelegationAt(lua_State*)+0xe2ee20>
    0x2cd8cc7: lea    rcx,[rip+0x238073]        # 2f10d41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1d1>
    0x2cd8cce: xor    edx,edx
    0x2cd8cd0: xor    r8d,r8d
    0x2cd8cd3: mov    rdi,rbx
    0x2cd8cd6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8cdb: lea    rdx,[rip+0x238060]        # 2f10d42 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1d2>
    0x2cd8ce2: mov    rdi,rbx
    0x2cd8ce5: mov    esi,ebp
    0x2cd8ce7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8cec: mov    rsi,QWORD PTR [rip+0xe46c7d]        # 3b1f970 <GameCore::Lua::IPlayerDiplomacy::lSetHasDelegationAt(lua_State*)+0xe46870>
    0x2cd8cf3: lea    rcx,[rip+0x2a9189]        # 2f81e83 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x193>
    0x2cd8cfa: xor    edx,edx
    0x2cd8cfc: xor    r8d,r8d
    0x2cd8cff: mov    rdi,rbx
    0x2cd8d02: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8d07: lea    rdx,[rip+0x2a9176]        # 2f81e84 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x194>
    0x2cd8d0e: mov    rdi,rbx
    0x2cd8d11: mov    esi,ebp
    0x2cd8d13: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8d18: mov    rsi,QWORD PTR [rip+0xe43881]        # 3b1c5a0 <GameCore::Lua::IPlayerDiplomacy::lHasEmbassyAt(lua_State*)+0xe43490>
    0x2cd8d1f: lea    rcx,[rip+0x23802c]        # 2f10d52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1e2>
    0x2cd8d26: xor    edx,edx
    0x2cd8d28: xor    r8d,r8d
    0x2cd8d2b: mov    rdi,rbx
    0x2cd8d2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8d33: lea    rdx,[rip+0x238019]        # 2f10d53 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1e3>
    0x2cd8d3a: mov    rdi,rbx
    0x2cd8d3d: mov    esi,ebp
    0x2cd8d3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd8d44: mov    rsi,QWORD PTR [rip+0xe37455]        # 3b101a0 <GameCore::Lua::IPlayerDiplomacy::lSetHasEmbassyAt(lua_State*)+0xe37080>
    0x2cd8d4b: lea    rcx,[rip+0x2a9145]        # 2f81e97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x1a7>
    0x2cd8d52: xor    edx,edx
    0x2cd8d54: xor    r8d,r8d
    0x2cd8d57: mov    rdi,rbx
    0x2cd8d5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd8d5f: lea    rdx,[rip+0x2a9132]        # 2f81e98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>+0x1a8>
    0x2cd8d66: mov    rdi,rbx
    0x2cd8d69: mov    esi,ebp
    0x2cd8d6b: add    rsp,0x8
    0x2cd8d6f: pop    rbx
    0x2cd8d70: pop    rbp
    0x2cd8d71: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd88f0";
}
// XP2 pending 0x2cd88e0
void GameCore::Lua::IPlayerDiplomacy::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd88e0: jmp    1f7f8c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd88e0";
}
// XP2 pending 0x2cd6270
const char * GameCore::Lua::IPlayerDiplomacy::GetTypeName() {
    /* XP2 assembly
    0x2cd6270: lea    rax,[rip+0x23ec6d]        # 2f14ee4 <typeinfo name for GameCore::Cache::PlayerCulture::EventStream::Manager+0xa4>
    0x2cd6277: ret
    */
    throw "TODO: reconstruct 0x2cd6270";
}
// XP2 pending 0x2cd8fc0
int32 GameCore::Lua::IPlayerDiplomacy::lIsAtWarWith(lua_State * L) {
    /* XP2 assembly
    0x2cd8fc0: mov    rsi,QWORD PTR [rip+0xe335e9]        # 3b0c5b0 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const+0x1067a00>
    0x2cd8fc7: xor    edx,edx
    0x2cd8fc9: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd8fc0";
}
// XP2 pending 0x2cd8fd0
int32 GameCore::Lua::IPlayerDiplomacy::lIsAtWarWithHumans(lua_State * L) {
    /* XP2 assembly
    0x2cd8fd0: mov    rsi,QWORD PTR [rip+0xe446d1]        # 3b1d6a8 <GameCore::Player::Diplomacy::IsAtWarWithHumans() const+0x1078a98>
    0x2cd8fd7: xor    edx,edx
    0x2cd8fd9: jmp    1e16b70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd8fd0";
}
// XP2 pending 0x2cd8d80
int32 GameCore::Lua::IPlayerDiplomacy::lCanDeclareWarOn(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cd8d80";
}
// XP2 pending 0x2cd8fe0
int32 GameCore::Lua::IPlayerDiplomacy::lDeclareWarOn(lua_State * L) {
    /* XP2 assembly
    0x2cd8fe0: mov    rsi,QWORD PTR [rip+0xe3b229]        # 3b14210 <GameCore::Player::Diplomacy::DeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool)+0x106f430>
    0x2cd8fe7: xor    edx,edx
    0x2cd8fe9: jmp    1f608a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd8fe0";
}
// XP2 pending 0x2cd8e80
int32 GameCore::Lua::IPlayerDiplomacy::lCanMakePeaceWith(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cd8e80";
}
// XP2 pending 0x2cd8ff0
int32 GameCore::Lua::IPlayerDiplomacy::lMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x2cd8ff0: mov    rsi,QWORD PTR [rip+0xe3fb01]        # 3b18af8 <GameCore::Player::Diplomacy::MakePeaceWith(GameCore::PlayerTypes, bool)+0x10724e8>
    0x2cd8ff7: xor    edx,edx
    0x2cd8ff9: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd8ff0";
}
// XP2 pending 0x2cd9000
int32 GameCore::Lua::IPlayerDiplomacy::lHasMet(lua_State * L) {
    /* XP2 assembly
    0x2cd9000: mov    rsi,QWORD PTR [rip+0xe42681]        # 3b1b688 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const+0x10750e8>
    0x2cd9007: xor    edx,edx
    0x2cd9009: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9000";
}
// XP2 pending 0x2cd9010
int32 GameCore::Lua::IPlayerDiplomacy::lGetMetTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd9010: mov    rsi,QWORD PTR [rip+0xe398d9]        # 3b128f0 <GameCore::Player::Diplomacy::GetMetTurn(GameCore::PlayerTypes) const+0x10688b0>
    0x2cd9017: xor    edx,edx
    0x2cd9019: jmp    1eac990 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9010";
}
// XP2 pending 0x2cd8f10
int32 GameCore::Lua::IPlayerDiplomacy::lSetHasMet(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cd8f10";
}
// XP2 pending 0x2cd9020
int32 GameCore::Lua::IPlayerDiplomacy::lHasAllied(lua_State * L) {
    /* XP2 assembly
    0x2cd9020: mov    rsi,QWORD PTR [rip+0xe3f2e1]        # 3b18308 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const+0x1070a68>
    0x2cd9027: xor    edx,edx
    0x2cd9029: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9020";
}
// XP2 pending 0x2cd9030
int32 GameCore::Lua::IPlayerDiplomacy::lSetHasAllied(lua_State * L) {
    /* XP2 assembly
    0x2cd9030: mov    rsi,QWORD PTR [rip+0xe48ec1]        # 3b21ef8 <GameCore::Player::Diplomacy::SetHasAllied(GameCore::PlayerTypes, GameCore::AllianceTypes)+0x1077078>
    0x2cd9037: xor    edx,edx
    0x2cd9039: jmp    1f37d90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::AllianceTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::AllianceTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd9030";
}
// XP2 pending 0x2cd9040
int32 GameCore::Lua::IPlayerDiplomacy::lHasDeclaredFriendship(lua_State * L) {
    /* XP2 assembly
    0x2cd9040: mov    rsi,QWORD PTR [rip+0xe473f9]        # 3b20440 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const+0x1078be0>
    0x2cd9047: xor    edx,edx
    0x2cd9049: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9040";
}
// XP2 pending 0x2cd9050
int32 GameCore::Lua::IPlayerDiplomacy::lSetHasDeclaredFriendship(lua_State * L) {
    /* XP2 assembly
    0x2cd9050: mov    rsi,QWORD PTR [rip+0xe32c89]        # 3b0bce0 <GameCore::Player::Diplomacy::SetHasDeclaredFriendship(GameCore::PlayerTypes, bool)+0x105ef20>
    0x2cd9057: xor    edx,edx
    0x2cd9059: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd9050";
}
// XP2 pending 0x2cd9060
int32 GameCore::Lua::IPlayerDiplomacy::lSetPermanentAlliance(lua_State * L) {
    /* XP2 assembly
    0x2cd9060: mov    rsi,QWORD PTR [rip+0xe30401]        # 3b09468 <GameCore::Player::Diplomacy::SetPermanentAlliance(GameCore::PlayerTypes)+0x105e2e8>
    0x2cd9067: xor    edx,edx
    0x2cd9069: jmp    1f39fa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd9060";
}
// XP2 pending 0x2cd9070
int32 GameCore::Lua::IPlayerDiplomacy::lGetVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x2cd9070: mov    rsi,QWORD PTR [rip+0xe30309]        # 3b09380 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const+0x1a9b4c0>
    0x2cd9077: xor    edx,edx
    0x2cd9079: jmp    1dfeee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State*, GameCore::DiplomaticVisibilityTypes (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9070";
}
// XP2 pending 0x2cd9080
int32 GameCore::Lua::IPlayerDiplomacy::lSetVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x2cd9080: mov    rsi,QWORD PTR [rip+0xe42d11]        # 3b1bd98 <GameCore::Player::Diplomacy::SetVisibilityOn(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)+0x106ea68>
    0x2cd9087: xor    edx,edx
    0x2cd9089: jmp    1faf540 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd9080";
}
// XP2 pending 0x2cd9090
int32 GameCore::Lua::IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    /* XP2 assembly
    0x2cd9090: mov    rsi,QWORD PTR [rip+0xe2f2c1]        # 3b08358 <GameCore::Player::Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const+0x105adf8>
    0x2cd9097: xor    edx,edx
    0x2cd9099: jmp    1ed7890 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9090";
}
// XP2 pending 0x2cd90a0
int32 GameCore::Lua::IPlayerDiplomacy::lRecheckVisibilityOnAll(lua_State * L) {
    /* XP2 assembly
    0x2cd90a0: mov    rsi,QWORD PTR [rip+0xe32829]        # 3b0b8d0 <GameCore::Player::Diplomacy::RecheckVisibilityOnAll()+0x105e0b0>
    0x2cd90a7: xor    edx,edx
    0x2cd90a9: jmp    1e9b540 <GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod(lua_State*, void (GameCore::Player::Diplomacy::*)())@plt>
    */
    throw "TODO: reconstruct 0x2cd90a0";
}
// XP2 pending 0x2cd90b0
int32 GameCore::Lua::IPlayerDiplomacy::lRecheckVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x2cd90b0: mov    rsi,QWORD PTR [rip+0xe31149]        # 3b0a200 <GameCore::Player::Diplomacy::RecheckVisibilityOn(GameCore::PlayerTypes)+0x1063e20>
    0x2cd90b7: xor    edx,edx
    0x2cd90b9: jmp    1f39fa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd90b0";
}
// XP2 pending 0x2cd90c0
int32 GameCore::Lua::IPlayerDiplomacy::lNeverMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x2cd90c0: mov    rsi,QWORD PTR [rip+0xe47551]        # 3b20618 <GameCore::Player::Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes)+0x1078cf8>
    0x2cd90c7: xor    edx,edx
    0x2cd90c9: jmp    1f39fa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd90c0";
}
// XP2 pending 0x2cd90d0
int32 GameCore::Lua::IPlayerDiplomacy::lSendKudoTo(lua_State * L) {
    /* XP2 assembly
    0x2cd90d0: mov    rsi,QWORD PTR [rip+0xe39ff1]        # 3b130c8 <GameCore::Player::Diplomacy::SendKudoTo(GameCore::PlayerTypes, unsigned int, bool)+0x106f6d8>
    0x2cd90d7: xor    edx,edx
    0x2cd90d9: jmp    1f76570 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, unsigned int, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd90d0";
}
// XP2 pending 0x2cd90e0
int32 GameCore::Lua::IPlayerDiplomacy::lSendWarningTo(lua_State * L) {
    /* XP2 assembly
    0x2cd90e0: mov    rsi,QWORD PTR [rip+0xe2eb99]        # 3b07c80 <GameCore::Player::Diplomacy::SendWarningTo(GameCore::PlayerTypes, unsigned int, bool)+0x10641a0>
    0x2cd90e7: xor    edx,edx
    0x2cd90e9: jmp    1f76570 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, unsigned int, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd90e0";
}
// XP2 pending 0x2cd90f0
int32 GameCore::Lua::IPlayerDiplomacy::lHasDelegationAt(lua_State * L) {
    /* XP2 assembly
    0x2cd90f0: mov    rsi,QWORD PTR [rip+0xe2d2f9]        # 3b063f0 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const+0x105dd00>
    0x2cd90f7: xor    edx,edx
    0x2cd90f9: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd90f0";
}
// XP2 pending 0x2cd9100
int32 GameCore::Lua::IPlayerDiplomacy::lSetHasDelegationAt(lua_State * L) {
    /* XP2 assembly
    0x2cd9100: mov    rsi,QWORD PTR [rip+0xe38e69]        # 3b11f70 <GameCore::Player::Diplomacy::SetHasDelegationAt(GameCore::PlayerTypes, bool)+0x106bda0>
    0x2cd9107: xor    edx,edx
    0x2cd9109: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd9100";
}
// XP2 pending 0x2cd9110
int32 GameCore::Lua::IPlayerDiplomacy::lHasEmbassyAt(lua_State * L) {
    /* XP2 assembly
    0x2cd9110: mov    rsi,QWORD PTR [rip+0xe3dce9]        # 3b16e00 <GameCore::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const+0x106e6f0>
    0x2cd9117: xor    edx,edx
    0x2cd9119: jmp    1e5e070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9110";
}
// XP2 pending 0x2cd9120
int32 GameCore::Lua::IPlayerDiplomacy::lSetHasEmbassyAt(lua_State * L) {
    /* XP2 assembly
    0x2cd9120: mov    rsi,QWORD PTR [rip+0xe2d3a1]        # 3b064c8 <GameCore::Player::Diplomacy::SetHasEmbassyAt(GameCore::PlayerTypes, bool)+0x1060258>
    0x2cd9127: xor    edx,edx
    0x2cd9129: jmp    1ea7450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd9120";
}
#endif // XP2 scaffold
