
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityGrowth
// XP2 pending 0x277b7b0
GameCore::Cache::Lua::ICityGrowth::ICityGrowth() {
    /* XP2 assembly
    0x277b7b0: mov    rax,QWORD PTR [rip+0x13a3ee9]        # 3b1f6a0 <vtable for GameCore::Cache::Lua::ICityGrowth+0x69290>
    0x277b7b7: add    rax,0x10
    0x277b7bb: mov    QWORD PTR [rdi],rax
    0x277b7be: ret
    */
    throw "TODO: reconstruct 0x277b7b0";
}
// XP2 pending 0x277b060
void GameCore::Cache::Lua::ICityGrowth::Register(lua_State * L) {
    /* XP2 assembly
    0x277b060: push   r14
    0x277b062: push   rbx
    0x277b063: push   rax
    0x277b064: mov    r14,QWORD PTR [rip+0x13967b5]        # 3b11820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::ms_pkInitializer-0xf11a0>
    0x277b06b: cmp    QWORD PTR [r14],0x0
    0x277b06f: je     277b079
    0x277b071: add    rsp,0x8
    0x277b075: pop    rbx
    0x277b076: pop    r14
    0x277b078: ret
    0x277b079: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277b07e: lea    rdx,[rip+0x790513]        # 2f0b598 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x48>
    0x277b085: mov    edi,0x8
    0x277b08a: mov    ecx,0x1b
    0x277b08f: mov    r8d,0x33
    0x277b095: xor    r9d,r9d
    0x277b098: mov    esi,eax
    0x277b09a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277b09f: mov    rbx,rax
    0x277b0a2: mov    QWORD PTR [rbx],0x0
    0x277b0a9: mov    rdi,rbx
    0x277b0ac: call   1f845a0 <GameCore::Cache::Lua::ICityGrowth::ICityGrowth()@plt>
    0x277b0b1: mov    rdi,QWORD PTR [r14]
    0x277b0b4: mov    QWORD PTR [r14],rbx
    0x277b0b7: test   rdi,rdi
    0x277b0ba: je     277b071
    0x277b0bc: add    rsp,0x8
    0x277b0c0: pop    rbx
    0x277b0c1: pop    r14
    0x277b0c3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x277b060";
}
// XP2 pending 0x277b0e0
void GameCore::Cache::Lua::ICityGrowth::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x277b0e0: push   rbp
    0x277b0e1: push   rbx
    0x277b0e2: push   rax
    0x277b0e3: mov    ebp,edx
    0x277b0e5: mov    rbx,rsi
    0x277b0e8: mov    rsi,QWORD PTR [rip+0x138fd69]        # 3b0ae58 <GameCore::Cache::Lua::ICityGrowth::lGetCity(lua_State*)+0x138f6d8>
    0x277b0ef: lea    rcx,[rip+0x78f09d]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x277b0f6: xor    edx,edx
    0x277b0f8: xor    r8d,r8d
    0x277b0fb: mov    rdi,rbx
    0x277b0fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b103: lea    rdx,[rip+0x78f08a]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x277b10a: mov    rdi,rbx
    0x277b10d: mov    esi,ebp
    0x277b10f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b114: mov    rsi,QWORD PTR [rip+0x1395d55]        # 3b10e70 <GameCore::Cache::Lua::ICityGrowth::lGetTurnsUntilGrowth(lua_State*)+0x13956a0>
    0x277b11b: lea    rcx,[rip+0x7904ce]        # 2f0b5f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xa0>
    0x277b122: xor    edx,edx
    0x277b124: xor    r8d,r8d
    0x277b127: mov    rdi,rbx
    0x277b12a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b12f: lea    rdx,[rip+0x7904bb]        # 2f0b5f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xa1>
    0x277b136: mov    rdi,rbx
    0x277b139: mov    esi,ebp
    0x277b13b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b140: mov    rsi,QWORD PTR [rip+0x139bfd9]        # 3b17120 <GameCore::Cache::Lua::ICityGrowth::lGetTurnsUntilStarvation(lua_State*)+0x139b940>
    0x277b147: lea    rcx,[rip+0x7904b7]        # 2f0b605 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xb5>
    0x277b14e: xor    edx,edx
    0x277b150: xor    r8d,r8d
    0x277b153: mov    rdi,rbx
    0x277b156: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b15b: lea    rdx,[rip+0x7904a4]        # 2f0b606 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xb6>
    0x277b162: mov    rdi,rbx
    0x277b165: mov    esi,ebp
    0x277b167: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b16c: mov    rsi,QWORD PTR [rip+0x13910d5]        # 3b0c248 <GameCore::Cache::Lua::ICityGrowth::lGetFoodSurplus(lua_State*)+0x1390a58>
    0x277b173: lea    rcx,[rip+0x7904a4]        # 2f0b61e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xce>
    0x277b17a: xor    edx,edx
    0x277b17c: xor    r8d,r8d
    0x277b17f: mov    rdi,rbx
    0x277b182: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b187: lea    rdx,[rip+0x790491]        # 2f0b61f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xcf>
    0x277b18e: mov    rdi,rbx
    0x277b191: mov    esi,ebp
    0x277b193: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b198: mov    rsi,QWORD PTR [rip+0x1393a21]        # 3b0ebc0 <GameCore::Cache::Lua::ICityGrowth::lGetHousingGrowthModifier(lua_State*)+0x13933c0>
    0x277b19f: lea    rcx,[rip+0x790488]        # 2f0b62e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xde>
    0x277b1a6: xor    edx,edx
    0x277b1a8: xor    r8d,r8d
    0x277b1ab: mov    rdi,rbx
    0x277b1ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b1b3: lea    rdx,[rip+0x790475]        # 2f0b62f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xdf>
    0x277b1ba: mov    rdi,rbx
    0x277b1bd: mov    esi,ebp
    0x277b1bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b1c4: mov    rsi,QWORD PTR [rip+0x138ec25]        # 3b09df0 <GameCore::Cache::Lua::ICityGrowth::lGetHappinessGrowthModifier(lua_State*)+0x138e5e0>
    0x277b1cb: lea    rcx,[rip+0x790476]        # 2f0b648 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xf8>
    0x277b1d2: xor    edx,edx
    0x277b1d4: xor    r8d,r8d
    0x277b1d7: mov    rdi,rbx
    0x277b1da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b1df: lea    rdx,[rip+0x790463]        # 2f0b649 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xf9>
    0x277b1e6: mov    rdi,rbx
    0x277b1e9: mov    esi,ebp
    0x277b1eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b1f0: mov    rsi,QWORD PTR [rip+0x1398759]        # 3b13950 <GameCore::Cache::Lua::ICityGrowth::lGetOtherGrowthModifier(lua_State*)+0x1398130>
    0x277b1f7: lea    rcx,[rip+0x790466]        # 2f0b664 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x114>
    0x277b1fe: xor    edx,edx
    0x277b200: xor    r8d,r8d
    0x277b203: mov    rdi,rbx
    0x277b206: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b20b: lea    rdx,[rip+0x790453]        # 2f0b665 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x115>
    0x277b212: mov    rdi,rbx
    0x277b215: mov    esi,ebp
    0x277b217: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b21c: mov    rsi,QWORD PTR [rip+0x13a63f5]        # 3b21618 <GameCore::Cache::Lua::ICityGrowth::lGetOccupationGrowthModifier(lua_State*)+0x13a5de8>
    0x277b223: lea    rcx,[rip+0x790452]        # 2f0b67c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x12c>
    0x277b22a: xor    edx,edx
    0x277b22c: xor    r8d,r8d
    0x277b22f: mov    rdi,rbx
    0x277b232: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b237: lea    rdx,[rip+0x79043f]        # 2f0b67d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x12d>
    0x277b23e: mov    rdi,rbx
    0x277b241: mov    esi,ebp
    0x277b243: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b248: mov    rsi,QWORD PTR [rip+0x13a4899]        # 3b1fae8 <GameCore::Cache::Lua::ICityGrowth::lGetOverallGrowthModifier(lua_State*)+0x13a42a8>
    0x277b24f: lea    rcx,[rip+0x790443]        # 2f0b699 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x149>
    0x277b256: xor    edx,edx
    0x277b258: xor    r8d,r8d
    0x277b25b: mov    rdi,rbx
    0x277b25e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b263: lea    rdx,[rip+0x790430]        # 2f0b69a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x14a>
    0x277b26a: mov    rdi,rbx
    0x277b26d: mov    esi,ebp
    0x277b26f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b274: mov    rsi,QWORD PTR [rip+0x13a5785]        # 3b20a00 <GameCore::Cache::Lua::ICityGrowth::lGetHousing(lua_State*)+0x13a51b0>
    0x277b27b: lea    rcx,[rip+0x790431]        # 2f0b6b3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x163>
    0x277b282: xor    edx,edx
    0x277b284: xor    r8d,r8d
    0x277b287: mov    rdi,rbx
    0x277b28a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b28f: lea    rdx,[rip+0x79041e]        # 2f0b6b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x164>
    0x277b296: mov    rdi,rbx
    0x277b299: mov    esi,ebp
    0x277b29b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b2a0: mov    rsi,QWORD PTR [rip+0x139d4d1]        # 3b18778 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromWater(lua_State*)+0x139cf18>
    0x277b2a7: lea    rcx,[rip+0x790411]        # 2f0b6bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x16f>
    0x277b2ae: xor    edx,edx
    0x277b2b0: xor    r8d,r8d
    0x277b2b3: mov    rdi,rbx
    0x277b2b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b2bb: lea    rdx,[rip+0x7903fe]        # 2f0b6c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x170>
    0x277b2c2: mov    rdi,rbx
    0x277b2c5: mov    esi,ebp
    0x277b2c7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b2cc: mov    rsi,QWORD PTR [rip+0x1391d6d]        # 3b0d040 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromBuildings(lua_State*)+0x13917d0>
    0x277b2d3: lea    rcx,[rip+0x7903fa]        # 2f0b6d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x184>
    0x277b2da: xor    edx,edx
    0x277b2dc: xor    r8d,r8d
    0x277b2df: mov    rdi,rbx
    0x277b2e2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b2e7: lea    rdx,[rip+0x7903e7]        # 2f0b6d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x185>
    0x277b2ee: mov    rdi,rbx
    0x277b2f1: mov    esi,ebp
    0x277b2f3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b2f8: mov    rsi,QWORD PTR [rip+0x139d6e1]        # 3b189e0 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromImprovements(lua_State*)+0x139d160>
    0x277b2ff: lea    rcx,[rip+0x7903e7]        # 2f0b6ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x19d>
    0x277b306: xor    edx,edx
    0x277b308: xor    r8d,r8d
    0x277b30b: mov    rdi,rbx
    0x277b30e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b313: lea    rdx,[rip+0x7903d4]        # 2f0b6ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x19e>
    0x277b31a: mov    rdi,rbx
    0x277b31d: mov    esi,ebp
    0x277b31f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b324: mov    rsi,QWORD PTR [rip+0x1390a05]        # 3b0bd30 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromDistricts(lua_State*)+0x13904a0>
    0x277b32b: lea    rcx,[rip+0x7903d7]        # 2f0b709 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1b9>
    0x277b332: xor    edx,edx
    0x277b334: xor    r8d,r8d
    0x277b337: mov    rdi,rbx
    0x277b33a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b33f: lea    rdx,[rip+0x7903c4]        # 2f0b70a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1ba>
    0x277b346: mov    rdi,rbx
    0x277b349: mov    esi,ebp
    0x277b34b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b350: mov    rsi,QWORD PTR [rip+0x1392249]        # 3b0d5a0 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromCivics(lua_State*)+0x1391d00>
    0x277b357: lea    rcx,[rip+0x7903c4]        # 2f0b722 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1d2>
    0x277b35e: xor    edx,edx
    0x277b360: xor    r8d,r8d
    0x277b363: mov    rdi,rbx
    0x277b366: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b36b: lea    rdx,[rip+0x7903b1]        # 2f0b723 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1d3>
    0x277b372: mov    rdi,rbx
    0x277b375: mov    esi,ebp
    0x277b377: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b37c: mov    rsi,QWORD PTR [rip+0x139f895]        # 3b1ac18 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromGreatPeople(lua_State*)+0x139f368>
    0x277b383: lea    rcx,[rip+0x7903ae]        # 2f0b738 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1e8>
    0x277b38a: xor    edx,edx
    0x277b38c: xor    r8d,r8d
    0x277b38f: mov    rdi,rbx
    0x277b392: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b397: lea    rdx,[rip+0x79039b]        # 2f0b739 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1e9>
    0x277b39e: mov    rdi,rbx
    0x277b3a1: mov    esi,ebp
    0x277b3a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b3a8: mov    rsi,QWORD PTR [rip+0x13a3339]        # 3b1e6e8 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromStartingEra(lua_State*)+0x13a2e28>
    0x277b3af: lea    rcx,[rip+0x79039d]        # 2f0b753 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x203>
    0x277b3b6: xor    edx,edx
    0x277b3b8: xor    r8d,r8d
    0x277b3bb: mov    rdi,rbx
    0x277b3be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b3c3: lea    rdx,[rip+0x79038a]        # 2f0b754 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x204>
    0x277b3ca: mov    rdi,rbx
    0x277b3cd: mov    esi,ebp
    0x277b3cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b3d4: mov    rsi,QWORD PTR [rip+0x138fb0d]        # 3b0aee8 <GameCore::Cache::Lua::ICityGrowth::lGetHousingFromGreatWorks(lua_State*)+0x138f618>
    0x277b3db: lea    rcx,[rip+0x79038c]        # 2f0b76e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x21e>
    0x277b3e2: xor    edx,edx
    0x277b3e4: xor    r8d,r8d
    0x277b3e7: mov    rdi,rbx
    0x277b3ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b3ef: lea    rdx,[rip+0x790379]        # 2f0b76f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x21f>
    0x277b3f6: mov    rdi,rbx
    0x277b3f9: mov    esi,ebp
    0x277b3fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b400: mov    rsi,QWORD PTR [rip+0x1391681]        # 3b0ca88 <GameCore::Cache::Lua::ICityGrowth::lGetFood(lua_State*)+0x13911a8>
    0x277b407: lea    rcx,[rip+0x79037a]        # 2f0b788 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x238>
    0x277b40e: xor    edx,edx
    0x277b410: xor    r8d,r8d
    0x277b413: mov    rdi,rbx
    0x277b416: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b41b: lea    rdx,[rip+0x790367]        # 2f0b789 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x239>
    0x277b422: mov    rdi,rbx
    0x277b425: mov    esi,ebp
    0x277b427: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b42c: mov    rsi,QWORD PTR [rip+0x13a408d]        # 3b1f4c0 <GameCore::Cache::Lua::ICityGrowth::lGetGrowthThreshold(lua_State*)+0x13a3bd0>
    0x277b433: lea    rcx,[rip+0x790357]        # 2f0b791 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x241>
    0x277b43a: xor    edx,edx
    0x277b43c: xor    r8d,r8d
    0x277b43f: mov    rdi,rbx
    0x277b442: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b447: lea    rdx,[rip+0x790344]        # 2f0b792 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x242>
    0x277b44e: mov    rdi,rbx
    0x277b451: mov    esi,ebp
    0x277b453: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b458: mov    rsi,QWORD PTR [rip+0x13976e1]        # 3b12b40 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesNeeded(lua_State*)+0x1397240>
    0x277b45f: lea    rcx,[rip+0x79033f]        # 2f0b7a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x255>
    0x277b466: xor    edx,edx
    0x277b468: xor    r8d,r8d
    0x277b46b: mov    rdi,rbx
    0x277b46e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b473: lea    rdx,[rip+0x79032c]        # 2f0b7a6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x256>
    0x277b47a: mov    rdi,rbx
    0x277b47d: mov    esi,ebp
    0x277b47f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b484: mov    rsi,QWORD PTR [rip+0x139f6ed]        # 3b1ab78 <GameCore::Cache::Lua::ICityGrowth::lGetAmenities(lua_State*)+0x139f268>
    0x277b48b: lea    rcx,[rip+0x790327]        # 2f0b7b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x269>
    0x277b492: xor    edx,edx
    0x277b494: xor    r8d,r8d
    0x277b497: mov    rdi,rbx
    0x277b49a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b49f: lea    rdx,[rip+0x790314]        # 2f0b7ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x26a>
    0x277b4a6: mov    rdi,rbx
    0x277b4a9: mov    esi,ebp
    0x277b4ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b4b0: mov    rsi,QWORD PTR [rip+0x1398f11]        # 3b143c8 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromLuxuries(lua_State*)+0x1398aa8>
    0x277b4b7: lea    rcx,[rip+0x790309]        # 2f0b7c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x277>
    0x277b4be: xor    edx,edx
    0x277b4c0: xor    r8d,r8d
    0x277b4c3: mov    rdi,rbx
    0x277b4c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b4cb: lea    rdx,[rip+0x7902f6]        # 2f0b7c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x278>
    0x277b4d2: mov    rdi,rbx
    0x277b4d5: mov    esi,ebp
    0x277b4d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b4dc: mov    rsi,QWORD PTR [rip+0x1397c35]        # 3b13118 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromEntertainment(lua_State*)+0x13977e8>
    0x277b4e3: lea    rcx,[rip+0x7902f7]        # 2f0b7e1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x291>
    0x277b4ea: xor    edx,edx
    0x277b4ec: xor    r8d,r8d
    0x277b4ef: mov    rdi,rbx
    0x277b4f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b4f7: lea    rdx,[rip+0x7902e4]        # 2f0b7e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x292>
    0x277b4fe: mov    rdi,rbx
    0x277b501: mov    esi,ebp
    0x277b503: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b508: mov    rsi,QWORD PTR [rip+0x1394789]        # 3b0fc98 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromCivics(lua_State*)+0x1394358>
    0x277b50f: lea    rcx,[rip+0x7902ea]        # 2f0b800 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2b0>
    0x277b516: xor    edx,edx
    0x277b518: xor    r8d,r8d
    0x277b51b: mov    rdi,rbx
    0x277b51e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b523: lea    rdx,[rip+0x7902d7]        # 2f0b801 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2b1>
    0x277b52a: mov    rdi,rbx
    0x277b52d: mov    esi,ebp
    0x277b52f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b534: mov    rsi,QWORD PTR [rip+0x139793d]        # 3b12e78 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromGreatPeople(lua_State*)+0x1397528>
    0x277b53b: lea    rcx,[rip+0x7902d6]        # 2f0b818 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2c8>
    0x277b542: xor    edx,edx
    0x277b544: xor    r8d,r8d
    0x277b547: mov    rdi,rbx
    0x277b54a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b54f: lea    rdx,[rip+0x7902c3]        # 2f0b819 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2c9>
    0x277b556: mov    rdi,rbx
    0x277b559: mov    esi,ebp
    0x277b55b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b560: mov    rsi,QWORD PTR [rip+0x139fc81]        # 3b1b1e8 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromCityStates(lua_State*)+0x139f888>
    0x277b567: lea    rcx,[rip+0x7902c7]        # 2f0b835 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2e5>
    0x277b56e: xor    edx,edx
    0x277b570: xor    r8d,r8d
    0x277b573: mov    rdi,rbx
    0x277b576: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b57b: lea    rdx,[rip+0x7902b4]        # 2f0b836 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2e6>
    0x277b582: mov    rdi,rbx
    0x277b585: mov    esi,ebp
    0x277b587: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b58c: mov    rsi,QWORD PTR [rip+0x139b675]        # 3b16c08 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromReligion(lua_State*)+0x139b298>
    0x277b593: lea    rcx,[rip+0x7902b7]        # 2f0b851 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x301>
    0x277b59a: xor    edx,edx
    0x277b59c: xor    r8d,r8d
    0x277b59f: mov    rdi,rbx
    0x277b5a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b5a7: lea    rdx,[rip+0x7902a4]        # 2f0b852 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x302>
    0x277b5ae: mov    rdi,rbx
    0x277b5b1: mov    esi,ebp
    0x277b5b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b5b8: mov    rsi,QWORD PTR [rip+0x139aec9]        # 3b16488 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromNationalParks(lua_State*)+0x139ab08>
    0x277b5bf: lea    rcx,[rip+0x7902a5]        # 2f0b86b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x31b>
    0x277b5c6: xor    edx,edx
    0x277b5c8: xor    r8d,r8d
    0x277b5cb: mov    rdi,rbx
    0x277b5ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b5d3: lea    rdx,[rip+0x790292]        # 2f0b86c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x31c>
    0x277b5da: mov    rdi,rbx
    0x277b5dd: mov    esi,ebp
    0x277b5df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b5e4: mov    rsi,QWORD PTR [rip+0x1393ced]        # 3b0f2d8 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromStartingEra(lua_State*)+0x1393948>
    0x277b5eb: lea    rcx,[rip+0x790298]        # 2f0b88a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x33a>
    0x277b5f2: xor    edx,edx
    0x277b5f4: xor    r8d,r8d
    0x277b5f7: mov    rdi,rbx
    0x277b5fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b5ff: lea    rdx,[rip+0x790285]        # 2f0b88b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x33b>
    0x277b606: mov    rdi,rbx
    0x277b609: mov    esi,ebp
    0x277b60b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b610: mov    rsi,QWORD PTR [rip+0x1395019]        # 3b10630 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromImprovements(lua_State*)+0x1394c90>
    0x277b617: lea    rcx,[rip+0x790289]        # 2f0b8a7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x357>
    0x277b61e: xor    edx,edx
    0x277b620: xor    r8d,r8d
    0x277b623: mov    rdi,rbx
    0x277b626: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b62b: lea    rdx,[rip+0x790276]        # 2f0b8a8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x358>
    0x277b632: mov    rdi,rbx
    0x277b635: mov    esi,ebp
    0x277b637: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b63c: mov    rsi,QWORD PTR [rip+0x13a04bd]        # 3b1bb00 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesLostFromWarWeariness(lua_State*)+0x13a0150>
    0x277b643: lea    rcx,[rip+0x79027b]        # 2f0b8c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x375>
    0x277b64a: xor    edx,edx
    0x277b64c: xor    r8d,r8d
    0x277b64f: mov    rdi,rbx
    0x277b652: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b657: lea    rdx,[rip+0x790268]        # 2f0b8c6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x376>
    0x277b65e: mov    rdi,rbx
    0x277b661: mov    esi,ebp
    0x277b663: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b668: mov    rsi,QWORD PTR [rip+0x139bdc9]        # 3b17438 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesLostFromBankruptcy(lua_State*)+0x139ba78>
    0x277b66f: lea    rcx,[rip+0x790271]        # 2f0b8e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x397>
    0x277b676: xor    edx,edx
    0x277b678: xor    r8d,r8d
    0x277b67b: mov    rdi,rbx
    0x277b67e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b683: lea    rdx,[rip+0x79025e]        # 2f0b8e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x398>
    0x277b68a: mov    rdi,rbx
    0x277b68d: mov    esi,ebp
    0x277b68f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b694: mov    rsi,QWORD PTR [rip+0x1395ffd]        # 3b11698 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromDistricts(lua_State*)+0x1395cc8>
    0x277b69b: lea    rcx,[rip+0x790265]        # 2f0b907 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x3b7>
    0x277b6a2: xor    edx,edx
    0x277b6a4: xor    r8d,r8d
    0x277b6a7: mov    rdi,rbx
    0x277b6aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b6af: lea    rdx,[rip+0x790252]        # 2f0b908 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x3b8>
    0x277b6b6: mov    rdi,rbx
    0x277b6b9: mov    esi,ebp
    0x277b6bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b6c0: mov    rsi,QWORD PTR [rip+0x138bc81]        # 3b07348 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromNaturalWonders(lua_State*)+0x138b968>
    0x277b6c7: lea    rcx,[rip+0x790254]        # 2f0b922 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x3d2>
    0x277b6ce: xor    edx,edx
    0x277b6d0: xor    r8d,r8d
    0x277b6d3: mov    rdi,rbx
    0x277b6d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b6db: lea    rdx,[rip+0x790241]        # 2f0b923 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x3d3>
    0x277b6e2: mov    rdi,rbx
    0x277b6e5: mov    esi,ebp
    0x277b6e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b6ec: mov    rsi,QWORD PTR [rip+0x138b2a5]        # 3b06998 <GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromTraits(lua_State*)+0x138afa8>
    0x277b6f3: lea    rcx,[rip+0x790248]        # 2f0b942 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x3f2>
    0x277b6fa: xor    edx,edx
    0x277b6fc: xor    r8d,r8d
    0x277b6ff: mov    rdi,rbx
    0x277b702: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b707: lea    rdx,[rip+0x790235]        # 2f0b943 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x3f3>
    0x277b70e: mov    rdi,rbx
    0x277b711: mov    esi,ebp
    0x277b713: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b718: mov    rsi,QWORD PTR [rip+0x139e679]        # 3b19d98 <GameCore::Cache::Lua::ICityGrowth::lGetHappiness(lua_State*)+0x139e398>
    0x277b71f: lea    rcx,[rip+0x790234]        # 2f0b95a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x40a>
    0x277b726: xor    edx,edx
    0x277b728: xor    r8d,r8d
    0x277b72b: mov    rdi,rbx
    0x277b72e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b733: lea    rdx,[rip+0x790221]        # 2f0b95b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x40b>
    0x277b73a: mov    rdi,rbx
    0x277b73d: mov    esi,ebp
    0x277b73f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277b744: mov    rsi,QWORD PTR [rip+0x138f675]        # 3b0adc0 <GameCore::Cache::Lua::ICityGrowth::lGetHappinessNonFoodYieldModifier(lua_State*)+0x138f3b0>
    0x277b74b: lea    rcx,[rip+0x790216]        # 2f0b968 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x418>
    0x277b752: xor    edx,edx
    0x277b754: xor    r8d,r8d
    0x277b757: mov    rdi,rbx
    0x277b75a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277b75f: lea    rdx,[rip+0x790203]        # 2f0b969 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x419>
    0x277b766: mov    rdi,rbx
    0x277b769: mov    esi,ebp
    0x277b76b: add    rsp,0x8
    0x277b76f: pop    rbx
    0x277b770: pop    rbp
    0x277b771: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x277b0e0";
}
// XP2 pending 0x277b0d0
void GameCore::Cache::Lua::ICityGrowth::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277b0d0: jmp    1f5fb90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277b0d0";
}
// XP2 pending 0x2773e70
const char * GameCore::Cache::Lua::ICityGrowth::GetTypeName() {
    /* XP2 assembly
    0x2773e70: lea    rax,[rip+0x796181]        # 2f09ff8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2e8>
    0x2773e77: ret
    */
    throw "TODO: reconstruct 0x2773e70";
}
// XP2 pending 0x277b780
int32 GameCore::Cache::Lua::ICityGrowth::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x277b780: push   rbx
    0x277b781: mov    rbx,rdi
    0x277b784: mov    esi,0x1
    0x277b789: mov    edx,0x1
    0x277b78e: call   1e5f870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x277b793: mov    rdi,rax
    0x277b796: call   1f58000 <GameCore::Cache::City::Growth::GetCity() const@plt>
    0x277b79b: mov    rdi,rbx
    0x277b79e: mov    rsi,rax
    0x277b7a1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x277b7a6: mov    eax,0x1
    0x277b7ab: pop    rbx
    0x277b7ac: ret
    */
    throw "TODO: reconstruct 0x277b780";
}
// XP2 pending 0x277b7d0
int32 GameCore::Cache::Lua::ICityGrowth::lGetTurnsUntilGrowth(lua_State * L) {
    /* XP2 assembly
    0x277b7d0: mov    rsi,QWORD PTR [rip+0x13952c9]        # 3b10aa0 <GameCore::Cache::City::Growth::GetTurnsUntilGrowth() const+0x13f6ba0>
    0x277b7d7: xor    edx,edx
    0x277b7d9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b7d0";
}
// XP2 pending 0x277b7e0
int32 GameCore::Cache::Lua::ICityGrowth::lGetTurnsUntilStarvation(lua_State * L) {
    /* XP2 assembly
    0x277b7e0: mov    rsi,QWORD PTR [rip+0x138f651]        # 3b0ae38 <GameCore::Cache::City::Growth::GetTurnsUntilStarvation() const+0x13f0f28>
    0x277b7e7: xor    edx,edx
    0x277b7e9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b7e0";
}
// XP2 pending 0x277b7f0
int32 GameCore::Cache::Lua::ICityGrowth::lGetFoodSurplus(lua_State * L) {
    /* XP2 assembly
    0x277b7f0: mov    rsi,QWORD PTR [rip+0x1393b81]        # 3b0f378 <GameCore::Cache::City::Growth::GetFoodSurplus() const+0x13f5458>
    0x277b7f7: xor    edx,edx
    0x277b7f9: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b7f0";
}
// XP2 pending 0x277b800
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b800: mov    rsi,QWORD PTR [rip+0x138d891]        # 3b09098 <GameCore::Cache::City::Growth::GetHousingGrowthModifier() const+0x13ef158>
    0x277b807: xor    edx,edx
    0x277b809: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b800";
}
// XP2 pending 0x277b810
int32 GameCore::Cache::Lua::ICityGrowth::lGetHappinessGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b810: mov    rsi,QWORD PTR [rip+0x13938a1]        # 3b0f0b8 <GameCore::Cache::City::Growth::GetHappinessGrowthModifier() const+0x13f5158>
    0x277b817: xor    edx,edx
    0x277b819: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b810";
}
// XP2 pending 0x277b820
int32 GameCore::Cache::Lua::ICityGrowth::lGetOtherGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b820: mov    rsi,QWORD PTR [rip+0x1392ee9]        # 3b0e710 <GameCore::Cache::City::Growth::GetOtherGrowthModifier() const+0x13f4790>
    0x277b827: xor    edx,edx
    0x277b829: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b820";
}
// XP2 pending 0x277b830
int32 GameCore::Cache::Lua::ICityGrowth::lGetOccupationGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b830: mov    rsi,QWORD PTR [rip+0x13a34e1]        # 3b1ed18 <GameCore::Cache::City::Growth::GetOccupationGrowthModifier() const+0x1404d78>
    0x277b837: xor    edx,edx
    0x277b839: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b830";
}
// XP2 pending 0x277b840
int32 GameCore::Cache::Lua::ICityGrowth::lGetOverallGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b840: mov    rsi,QWORD PTR [rip+0x1395699]        # 3b10ee0 <GameCore::Cache::City::Growth::GetOverallGrowthModifier() const+0x13f6f00>
    0x277b847: xor    edx,edx
    0x277b849: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b840";
}
// XP2 pending 0x277b850
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousing(lua_State * L) {
    /* XP2 assembly
    0x277b850: mov    rsi,QWORD PTR [rip+0x13a5d91]        # 3b215e8 <GameCore::Cache::City::Growth::GetHousing() const+0x14075e8>
    0x277b857: xor    edx,edx
    0x277b859: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b850";
}
// XP2 pending 0x277b860
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromWater(lua_State * L) {
    /* XP2 assembly
    0x277b860: mov    rsi,QWORD PTR [rip+0x1394b81]        # 3b103e8 <GameCore::Cache::City::Growth::GetHousingFromWater() const+0x13f63d8>
    0x277b867: xor    edx,edx
    0x277b869: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b860";
}
// XP2 pending 0x277b870
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromBuildings(lua_State * L) {
    /* XP2 assembly
    0x277b870: mov    rsi,QWORD PTR [rip+0x139b799]        # 3b17010 <GameCore::Cache::City::Growth::GetHousingFromBuildings() const+0x13fcff0>
    0x277b877: xor    edx,edx
    0x277b879: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b870";
}
// XP2 pending 0x277b880
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromImprovements(lua_State * L) {
    /* XP2 assembly
    0x277b880: mov    rsi,QWORD PTR [rip+0x139e331]        # 3b19bb8 <GameCore::Cache::City::Growth::GetHousingFromImprovements() const+0x13ffb88>
    0x277b887: xor    edx,edx
    0x277b889: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b880";
}
// XP2 pending 0x277b890
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromDistricts(lua_State * L) {
    /* XP2 assembly
    0x277b890: mov    rsi,QWORD PTR [rip+0x13a2321]        # 3b1dbb8 <GameCore::Cache::City::Growth::GetHousingFromDistricts() const+0x1403b78>
    0x277b897: xor    edx,edx
    0x277b899: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b890";
}
// XP2 pending 0x277b8a0
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromCivics(lua_State * L) {
    /* XP2 assembly
    0x277b8a0: mov    rsi,QWORD PTR [rip+0x139cbf1]        # 3b18498 <GameCore::Cache::City::Growth::GetHousingFromCivics() const+0x13fe448>
    0x277b8a7: xor    edx,edx
    0x277b8a9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b8a0";
}
// XP2 pending 0x277b8b0
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromGreatPeople(lua_State * L) {
    /* XP2 assembly
    0x277b8b0: mov    rsi,QWORD PTR [rip+0x139c7e1]        # 3b18098 <GameCore::Cache::City::Growth::GetHousingFromGreatPeople() const+0x13fe038>
    0x277b8b7: xor    edx,edx
    0x277b8b9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b8b0";
}
// XP2 pending 0x277b8c0
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromStartingEra(lua_State * L) {
    /* XP2 assembly
    0x277b8c0: mov    rsi,QWORD PTR [rip+0x139afd9]        # 3b168a0 <GameCore::Cache::City::Growth::GetHousingFromStartingEra() const+0x13fc830>
    0x277b8c7: xor    edx,edx
    0x277b8c9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b8c0";
}
// XP2 pending 0x277b8d0
int32 GameCore::Cache::Lua::ICityGrowth::lGetHousingFromGreatWorks(lua_State * L) {
    /* XP2 assembly
    0x277b8d0: mov    rsi,QWORD PTR [rip+0x138db81]        # 3b09458 <GameCore::Cache::City::Growth::GetHousingFromGreatWorks() const+0x13ef3d8>
    0x277b8d7: xor    edx,edx
    0x277b8d9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b8d0";
}
// XP2 pending 0x277b8e0
int32 GameCore::Cache::Lua::ICityGrowth::lGetFood(lua_State * L) {
    /* XP2 assembly
    0x277b8e0: mov    rsi,QWORD PTR [rip+0x139d0d1]        # 3b189b8 <GameCore::Cache::City::Growth::GetFood() const+0x13fe7e8>
    0x277b8e7: xor    edx,edx
    0x277b8e9: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b8e0";
}
// XP2 pending 0x277b8f0
int32 GameCore::Cache::Lua::ICityGrowth::lGetGrowthThreshold(lua_State * L) {
    /* XP2 assembly
    0x277b8f0: mov    rsi,QWORD PTR [rip+0x13911d1]        # 3b0cac8 <GameCore::Cache::City::Growth::GetGrowthThreshold() const+0x13f28d8>
    0x277b8f7: xor    edx,edx
    0x277b8f9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b8f0";
}
// XP2 pending 0x277b900
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesNeeded(lua_State * L) {
    /* XP2 assembly
    0x277b900: mov    rsi,QWORD PTR [rip+0x138f7d1]        # 3b0b0d8 <GameCore::Cache::City::Growth::GetAmenitiesNeeded() const+0x13f1048>
    0x277b907: xor    edx,edx
    0x277b909: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b900";
}
// XP2 pending 0x277b910
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenities(lua_State * L) {
    /* XP2 assembly
    0x277b910: mov    rsi,QWORD PTR [rip+0x13a5e29]        # 3b21740 <GameCore::Cache::City::Growth::GetAmenities() const+0x14076a0>
    0x277b917: xor    edx,edx
    0x277b919: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b910";
}
// XP2 pending 0x277b920
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromLuxuries(lua_State * L) {
    /* XP2 assembly
    0x277b920: mov    rsi,QWORD PTR [rip+0x1399231]        # 3b14b58 <GameCore::Cache::City::Growth::GetAmenitiesFromLuxuries() const+0x13faaa8>
    0x277b927: xor    edx,edx
    0x277b929: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b920";
}
// XP2 pending 0x277b930
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromEntertainment(lua_State * L) {
    /* XP2 assembly
    0x277b930: mov    rsi,QWORD PTR [rip+0x13a3ce9]        # 3b1f620 <GameCore::Cache::City::Growth::GetAmenitiesFromEntertainment() const+0x1405560>
    0x277b937: xor    edx,edx
    0x277b939: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b930";
}
// XP2 pending 0x277b940
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromCivics(lua_State * L) {
    /* XP2 assembly
    0x277b940: mov    rsi,QWORD PTR [rip+0x13a6431]        # 3b21d78 <GameCore::Cache::City::Growth::GetAmenitiesFromCivics() const+0x1407ca8>
    0x277b947: xor    edx,edx
    0x277b949: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b940";
}
// XP2 pending 0x277b950
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromGreatPeople(lua_State * L) {
    /* XP2 assembly
    0x277b950: mov    rsi,QWORD PTR [rip+0x139c099]        # 3b179f0 <GameCore::Cache::City::Growth::GetAmenitiesFromGreatPeople() const+0x13fd910>
    0x277b957: xor    edx,edx
    0x277b959: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b950";
}
// XP2 pending 0x277b960
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromCityStates(lua_State * L) {
    /* XP2 assembly
    0x277b960: mov    rsi,QWORD PTR [rip+0x13a6571]        # 3b21ed8 <GameCore::Cache::City::Growth::GetAmenitiesFromCityStates() const+0x1407de8>
    0x277b967: xor    edx,edx
    0x277b969: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b960";
}
// XP2 pending 0x277b970
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromReligion(lua_State * L) {
    /* XP2 assembly
    0x277b970: mov    rsi,QWORD PTR [rip+0x13a4ed1]        # 3b20848 <GameCore::Cache::City::Growth::GetAmenitiesFromReligion() const+0x1406748>
    0x277b977: xor    edx,edx
    0x277b979: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b970";
}
// XP2 pending 0x277b980
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromNationalParks(lua_State * L) {
    /* XP2 assembly
    0x277b980: mov    rsi,QWORD PTR [rip+0x1396da9]        # 3b12730 <GameCore::Cache::City::Growth::GetAmenitiesFromNationalParks() const+0x13f8620>
    0x277b987: xor    edx,edx
    0x277b989: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b980";
}
// XP2 pending 0x277b990
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromStartingEra(lua_State * L) {
    /* XP2 assembly
    0x277b990: mov    rsi,QWORD PTR [rip+0x13904d9]        # 3b0be70 <GameCore::Cache::City::Growth::GetAmenitiesFromStartingEra() const+0x13f1d50>
    0x277b997: xor    edx,edx
    0x277b999: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b990";
}
// XP2 pending 0x277b9a0
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromImprovements(lua_State * L) {
    /* XP2 assembly
    0x277b9a0: mov    rsi,QWORD PTR [rip+0x13a3b59]        # 3b1f500 <GameCore::Cache::City::Growth::GetAmenitiesFromImprovements() const+0x14053d0>
    0x277b9a7: xor    edx,edx
    0x277b9a9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b9a0";
}
// XP2 pending 0x277b9b0
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesLostFromWarWeariness(lua_State * L) {
    /* XP2 assembly
    0x277b9b0: mov    rsi,QWORD PTR [rip+0x13a3911]        # 3b1f2c8 <GameCore::Cache::City::Growth::GetAmenitiesLostFromWarWeariness() const+0x1405188>
    0x277b9b7: xor    edx,edx
    0x277b9b9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b9b0";
}
// XP2 pending 0x277b9c0
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesLostFromBankruptcy(lua_State * L) {
    /* XP2 assembly
    0x277b9c0: mov    rsi,QWORD PTR [rip+0x1398af9]        # 3b144c0 <GameCore::Cache::City::Growth::GetAmenitiesLostFromBankruptcy() const+0x13fa370>
    0x277b9c7: xor    edx,edx
    0x277b9c9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b9c0";
}
// XP2 pending 0x277b9d0
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromDistricts(lua_State * L) {
    /* XP2 assembly
    0x277b9d0: mov    rsi,QWORD PTR [rip+0x138ae39]        # 3b06810 <GameCore::Cache::City::Growth::GetAmenitiesFromDistricts() const+0x13ec6a0>
    0x277b9d7: xor    edx,edx
    0x277b9d9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b9d0";
}
// XP2 pending 0x277b9e0
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromNaturalWonders(lua_State * L) {
    /* XP2 assembly
    0x277b9e0: mov    rsi,QWORD PTR [rip+0x139ff99]        # 3b1b980 <GameCore::Cache::City::Growth::GetAmenitiesFromNaturalWonders() const+0x1401800>
    0x277b9e7: xor    edx,edx
    0x277b9e9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b9e0";
}
// XP2 pending 0x277b9f0
int32 GameCore::Cache::Lua::ICityGrowth::lGetAmenitiesFromTraits(lua_State * L) {
    /* XP2 assembly
    0x277b9f0: mov    rsi,QWORD PTR [rip+0x138aeb9]        # 3b068b0 <GameCore::Cache::City::Growth::GetAmenitiesFromTraits() const+0x13ec720>
    0x277b9f7: xor    edx,edx
    0x277b9f9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277b9f0";
}
// XP2 pending 0x277ba00
int32 GameCore::Cache::Lua::ICityGrowth::lGetHappiness(lua_State * L) {
    /* XP2 assembly
    0x277ba00: mov    rsi,QWORD PTR [rip+0x13958f1]        # 3b112f8 <GameCore::Cache::City::Growth::GetHappiness() const+0x13f7158>
    0x277ba07: xor    edx,edx
    0x277ba09: jmp    1f7ec70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<GameCore::HappinessTypes>(lua_State*, GameCore::HappinessTypes (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277ba00";
}
// XP2 pending 0x277ba10
int32 GameCore::Cache::Lua::ICityGrowth::lGetHappinessNonFoodYieldModifier(lua_State * L) {
    /* XP2 assembly
    0x277ba10: mov    rsi,QWORD PTR [rip+0x138ecc1]        # 3b0a6d8 <GameCore::Cache::City::Growth::GetHappinessNonFoodYieldModifier() const+0x13f0528>
    0x277ba17: xor    edx,edx
    0x277ba19: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277ba10";
}
#endif // XP2 scaffold
