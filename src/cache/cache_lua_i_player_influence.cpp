
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerInfluence
// XP2 pending 0x27a5490
GameCore::Cache::Lua::IPlayerInfluence::IPlayerInfluence() {
    /* XP2 assembly
    0x27a5490: mov    rax,QWORD PTR [rip+0x136be29]        # 3b112c0 <vtable for GameCore::Cache::Lua::IPlayerInfluence+0x5a080>
    0x27a5497: add    rax,0x10
    0x27a549b: mov    QWORD PTR [rdi],rax
    0x27a549e: ret
    */
    throw "TODO: reconstruct 0x27a5490";
}
// XP2 pending 0x27a5110
void GameCore::Cache::Lua::IPlayerInfluence::Register(lua_State * L) {
    /* XP2 assembly
    0x27a5110: push   r14
    0x27a5112: push   rbx
    0x27a5113: push   rax
    0x27a5114: mov    r14,QWORD PTR [rip+0x1363e4d]        # 3b08f68 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::ms_pkInitializer-0xf9d18>
    0x27a511b: cmp    QWORD PTR [r14],0x0
    0x27a511f: je     27a5129
    0x27a5121: add    rsp,0x8
    0x27a5125: pop    rbx
    0x27a5126: pop    r14
    0x27a5128: ret
    0x27a5129: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a512e: lea    rdx,[rip+0x76c689]        # 2f117be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x5e>
    0x27a5135: mov    edi,0x8
    0x27a513a: mov    ecx,0x1b
    0x27a513f: mov    r8d,0x33
    0x27a5145: xor    r9d,r9d
    0x27a5148: mov    esi,eax
    0x27a514a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a514f: mov    rbx,rax
    0x27a5152: mov    QWORD PTR [rbx],0x0
    0x27a5159: mov    rdi,rbx
    0x27a515c: call   1e93950 <GameCore::Cache::Lua::IPlayerInfluence::IPlayerInfluence()@plt>
    0x27a5161: mov    rdi,QWORD PTR [r14]
    0x27a5164: mov    QWORD PTR [r14],rbx
    0x27a5167: test   rdi,rdi
    0x27a516a: je     27a5121
    0x27a516c: add    rsp,0x8
    0x27a5170: pop    rbx
    0x27a5171: pop    r14
    0x27a5173: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a5110";
}
// XP2 pending 0x27a5190
void GameCore::Cache::Lua::IPlayerInfluence::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a5190: push   rbp
    0x27a5191: push   rbx
    0x27a5192: push   rax
    0x27a5193: mov    ebp,edx
    0x27a5195: mov    rbx,rsi
    0x27a5198: mov    rsi,QWORD PTR [rip+0x136e341]        # 3b134e0 <GameCore::Cache::Lua::IPlayerInfluence::lCanGiveInfluence(lua_State*)+0x136e030>
    0x27a519f: lea    rcx,[rip+0x76c675]        # 2f1181b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xbb>
    0x27a51a6: xor    edx,edx
    0x27a51a8: xor    r8d,r8d
    0x27a51ab: mov    rdi,rbx
    0x27a51ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a51b3: lea    rdx,[rip+0x76c662]        # 2f1181c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xbc>
    0x27a51ba: mov    rdi,rbx
    0x27a51bd: mov    esi,ebp
    0x27a51bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a51c4: mov    rsi,QWORD PTR [rip+0x136dcfd]        # 3b12ec8 <GameCore::Cache::Lua::IPlayerInfluence::lCanGiveTokensToPlayer(lua_State*)+0x136da08>
    0x27a51cb: lea    rcx,[rip+0x76c65b]        # 2f1182d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xcd>
    0x27a51d2: xor    edx,edx
    0x27a51d4: xor    r8d,r8d
    0x27a51d7: mov    rdi,rbx
    0x27a51da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a51df: lea    rdx,[rip+0x76c648]        # 2f1182e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xce>
    0x27a51e6: mov    rdi,rbx
    0x27a51e9: mov    esi,ebp
    0x27a51eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a51f0: mov    rsi,QWORD PTR [rip+0x1364559]        # 3b09750 <GameCore::Cache::Lua::IPlayerInfluence::lGetPointsEarned(lua_State*)+0x1364280>
    0x27a51f7: lea    rcx,[rip+0x76c646]        # 2f11844 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xe4>
    0x27a51fe: xor    edx,edx
    0x27a5200: xor    r8d,r8d
    0x27a5203: mov    rdi,rbx
    0x27a5206: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a520b: lea    rdx,[rip+0x76c633]        # 2f11845 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xe5>
    0x27a5212: mov    rdi,rbx
    0x27a5215: mov    esi,ebp
    0x27a5217: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a521c: mov    rsi,QWORD PTR [rip+0x1370e1d]        # 3b16040 <GameCore::Cache::Lua::IPlayerInfluence::lGetPointsPerTurn(lua_State*)+0x1370b60>
    0x27a5223: lea    rcx,[rip+0x76c302]        # 2f1152c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xcc>
    0x27a522a: xor    edx,edx
    0x27a522c: xor    r8d,r8d
    0x27a522f: mov    rdi,rbx
    0x27a5232: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a5237: lea    rdx,[rip+0x76c2ef]        # 2f1152d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xcd>
    0x27a523e: mov    rdi,rbx
    0x27a5241: mov    esi,ebp
    0x27a5243: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a5248: mov    rsi,QWORD PTR [rip+0x1367ed9]        # 3b0d128 <GameCore::Cache::Lua::IPlayerInfluence::lGetPointsThreshold(lua_State*)+0x1367c38>
    0x27a524f: lea    rcx,[rip+0x76c5ff]        # 2f11855 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xf5>
    0x27a5256: xor    edx,edx
    0x27a5258: xor    r8d,r8d
    0x27a525b: mov    rdi,rbx
    0x27a525e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a5263: lea    rdx,[rip+0x76c5ec]        # 2f11856 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xf6>
    0x27a526a: mov    rdi,rbx
    0x27a526d: mov    esi,ebp
    0x27a526f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a5274: mov    rsi,QWORD PTR [rip+0x136c255]        # 3b114d0 <GameCore::Cache::Lua::IPlayerInfluence::lGetTokensPerThreshold(lua_State*)+0x136bfd0>
    0x27a527b: lea    rcx,[rip+0x76c5e7]        # 2f11869 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x109>
    0x27a5282: xor    edx,edx
    0x27a5284: xor    r8d,r8d
    0x27a5287: mov    rdi,rbx
    0x27a528a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a528f: lea    rdx,[rip+0x76c5d4]        # 2f1186a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x10a>
    0x27a5296: mov    rdi,rbx
    0x27a5299: mov    esi,ebp
    0x27a529b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a52a0: mov    rsi,QWORD PTR [rip+0x1376f41]        # 3b1c1e8 <GameCore::Cache::Lua::IPlayerInfluence::lGetTokensToGive(lua_State*)+0x1376cd8>
    0x27a52a7: lea    rcx,[rip+0x76c5d2]        # 2f11880 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x120>
    0x27a52ae: xor    edx,edx
    0x27a52b0: xor    r8d,r8d
    0x27a52b3: mov    rdi,rbx
    0x27a52b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a52bb: lea    rdx,[rip+0x76c5bf]        # 2f11881 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x121>
    0x27a52c2: mov    rdi,rbx
    0x27a52c5: mov    esi,ebp
    0x27a52c7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a52cc: mov    rsi,QWORD PTR [rip+0x136cafd]        # 3b11dd0 <GameCore::Cache::Lua::IPlayerInfluence::lCanLevyMilitary(lua_State*)+0x136c8b0>
    0x27a52d3: lea    rcx,[rip+0x76c5b7]        # 2f11891 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x131>
    0x27a52da: xor    edx,edx
    0x27a52dc: xor    r8d,r8d
    0x27a52df: mov    rdi,rbx
    0x27a52e2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a52e7: lea    rdx,[rip+0x76c5a4]        # 2f11892 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x132>
    0x27a52ee: mov    rdi,rbx
    0x27a52f1: mov    esi,ebp
    0x27a52f3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a52f8: mov    rsi,QWORD PTR [rip+0x136b3e1]        # 3b106e0 <GameCore::Cache::Lua::IPlayerInfluence::lGetLevyMilitaryCost(lua_State*)+0x136b1b0>
    0x27a52ff: lea    rcx,[rip+0x76c59c]        # 2f118a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x142>
    0x27a5306: xor    edx,edx
    0x27a5308: xor    r8d,r8d
    0x27a530b: mov    rdi,rbx
    0x27a530e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a5313: lea    rdx,[rip+0x76c589]        # 2f118a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x143>
    0x27a531a: mov    rdi,rbx
    0x27a531d: mov    esi,ebp
    0x27a531f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a5324: mov    rsi,QWORD PTR [rip+0x1362b7d]        # 3b07ea8 <GameCore::Cache::Lua::IPlayerInfluence::lIsGivingTokensConsidered(lua_State*)+0x1362968>
    0x27a532b: lea    rcx,[rip+0x76c585]        # 2f118b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x157>
    0x27a5332: xor    edx,edx
    0x27a5334: xor    r8d,r8d
    0x27a5337: mov    rdi,rbx
    0x27a533a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a533f: lea    rdx,[rip+0x76c572]        # 2f118b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x158>
    0x27a5346: mov    rdi,rbx
    0x27a5349: mov    esi,ebp
    0x27a534b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a5350: mov    rsi,QWORD PTR [rip+0x137b339]        # 3b20690 <GameCore::Cache::Lua::IPlayerInfluence::lSetGivingTokensConsidered(lua_State*)+0x137b140>
    0x27a5357: lea    rcx,[rip+0x76c573]        # 2f118d1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x171>
    0x27a535e: xor    edx,edx
    0x27a5360: xor    r8d,r8d
    0x27a5363: mov    rdi,rbx
    0x27a5366: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a536b: lea    rdx,[rip+0x76c560]        # 2f118d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x172>
    0x27a5372: mov    rdi,rbx
    0x27a5375: mov    esi,ebp
    0x27a5377: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a537c: mov    rsi,QWORD PTR [rip+0x13799fd]        # 3b1ed80 <GameCore::Cache::Lua::IPlayerInfluence::lCanReceiveInfluence(lua_State*)+0x1379820>
    0x27a5383: lea    rcx,[rip+0x76c562]        # 2f118ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x18c>
    0x27a538a: xor    edx,edx
    0x27a538c: xor    r8d,r8d
    0x27a538f: mov    rdi,rbx
    0x27a5392: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a5397: lea    rdx,[rip+0x76c54f]        # 2f118ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x18d>
    0x27a539e: mov    rdi,rbx
    0x27a53a1: mov    esi,ebp
    0x27a53a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a53a8: mov    rsi,QWORD PTR [rip+0x1375239]        # 3b1a5e8 <GameCore::Cache::Lua::IPlayerInfluence::lGetSuzerain(lua_State*)+0x1375078>
    0x27a53af: lea    rcx,[rip+0x76c54b]        # 2f11901 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1a1>
    0x27a53b6: xor    edx,edx
    0x27a53b8: xor    r8d,r8d
    0x27a53bb: mov    rdi,rbx
    0x27a53be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a53c3: lea    rdx,[rip+0x76c538]        # 2f11902 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1a2>
    0x27a53ca: mov    rdi,rbx
    0x27a53cd: mov    esi,ebp
    0x27a53cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a53d4: mov    rsi,QWORD PTR [rip+0x137b6c5]        # 3b20aa0 <GameCore::Cache::Lua::IPlayerInfluence::lGetTokensReceived(lua_State*)+0x137b520>
    0x27a53db: lea    rcx,[rip+0x76c52c]        # 2f1190e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1ae>
    0x27a53e2: xor    edx,edx
    0x27a53e4: xor    r8d,r8d
    0x27a53e7: mov    rdi,rbx
    0x27a53ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a53ef: lea    rdx,[rip+0x76c519]        # 2f1190f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1af>
    0x27a53f6: mov    rdi,rbx
    0x27a53f9: mov    esi,ebp
    0x27a53fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a5400: mov    rsi,QWORD PTR [rip+0x136bde1]        # 3b111e8 <GameCore::Cache::Lua::IPlayerInfluence::lGetMostTokensReceived(lua_State*)+0x136bc58>
    0x27a5407: lea    rcx,[rip+0x76c513]        # 2f11921 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1c1>
    0x27a540e: xor    edx,edx
    0x27a5410: xor    r8d,r8d
    0x27a5413: mov    rdi,rbx
    0x27a5416: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a541b: lea    rdx,[rip+0x76c500]        # 2f11922 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1c2>
    0x27a5422: mov    rdi,rbx
    0x27a5425: mov    esi,ebp
    0x27a5427: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a542c: mov    rsi,QWORD PTR [rip+0x137abc5]        # 3b1fff8 <GameCore::Cache::Lua::IPlayerInfluence::lGetLevyTurnCounter(lua_State*)+0x137aa58>
    0x27a5433: lea    rcx,[rip+0x76c4fe]        # 2f11938 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1d8>
    0x27a543a: xor    edx,edx
    0x27a543c: xor    r8d,r8d
    0x27a543f: mov    rdi,rbx
    0x27a5442: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a5447: lea    rdx,[rip+0x76c4eb]        # 2f11939 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1d9>
    0x27a544e: mov    rdi,rbx
    0x27a5451: mov    esi,ebp
    0x27a5453: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a5458: mov    rsi,QWORD PTR [rip+0x1374151]        # 3b195b0 <GameCore::Cache::Lua::IPlayerInfluence::lGetLevyTurnLimit(lua_State*)+0x1374000>
    0x27a545f: lea    rcx,[rip+0x76c4e6]        # 2f1194c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1ec>
    0x27a5466: xor    edx,edx
    0x27a5468: xor    r8d,r8d
    0x27a546b: mov    rdi,rbx
    0x27a546e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a5473: lea    rdx,[rip+0x76c4d3]        # 2f1194d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1ed>
    0x27a547a: mov    rdi,rbx
    0x27a547d: mov    esi,ebp
    0x27a547f: add    rsp,0x8
    0x27a5483: pop    rbx
    0x27a5484: pop    rbp
    0x27a5485: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a5190";
}
// XP2 pending 0x27a5180
void GameCore::Cache::Lua::IPlayerInfluence::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a5180: jmp    1e34790 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a5180";
}
// XP2 pending 0x279e9b0
const char * GameCore::Cache::Lua::IPlayerInfluence::GetTypeName() {
    /* XP2 assembly
    0x279e9b0: lea    rax,[rip+0x771916]        # 2f102cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x30d>
    0x279e9b7: ret
    */
    throw "TODO: reconstruct 0x279e9b0";
}
// XP2 pending 0x27a54b0
int32 GameCore::Cache::Lua::IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x27a54b0: mov    rsi,QWORD PTR [rip+0x13678c1]        # 3b0cd78 <GameCore::Cache::Player::Influence::CanGiveInfluence() const+0x132e608>
    0x27a54b7: xor    edx,edx
    0x27a54b9: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a54b0";
}
// XP2 pending 0x27a54c0
int32 GameCore::Cache::Lua::IPlayerInfluence::lCanGiveTokensToPlayer(lua_State * L) {
    /* XP2 assembly
    0x27a54c0: mov    rsi,QWORD PTR [rip+0x1378939]        # 3b1de00 <GameCore::Cache::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes) const+0x133f680>
    0x27a54c7: xor    edx,edx
    0x27a54c9: jmp    1f3df70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a54c0";
}
// XP2 pending 0x27a54d0
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    /* XP2 assembly
    0x27a54d0: mov    rsi,QWORD PTR [rip+0x1375271]        # 3b1a748 <GameCore::Cache::Player::Influence::GetPointsEarned() const+0x133bfa8>
    0x27a54d7: xor    edx,edx
    0x27a54d9: jmp    1e33120 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a54d0";
}
// XP2 pending 0x27a54e0
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x27a54e0: mov    rsi,QWORD PTR [rip+0x136bdf1]        # 3b112d8 <GameCore::Cache::Player::Influence::GetPointsPerTurn() const+0x1332b18>
    0x27a54e7: xor    edx,edx
    0x27a54e9: jmp    1e33120 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a54e0";
}
// XP2 pending 0x27a54f0
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    /* XP2 assembly
    0x27a54f0: mov    rsi,QWORD PTR [rip+0x1370cd9]        # 3b161d0 <GameCore::Cache::Player::Influence::GetPointsThreshold() const+0x13379f0>
    0x27a54f7: xor    edx,edx
    0x27a54f9: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a54f0";
}
// XP2 pending 0x27a5500
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    /* XP2 assembly
    0x27a5500: mov    rsi,QWORD PTR [rip+0x1372251]        # 3b17758 <GameCore::Cache::Player::Influence::GetTokensPerThreshold() const+0x1338f68>
    0x27a5507: xor    edx,edx
    0x27a5509: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a5500";
}
// XP2 pending 0x27a5510
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    /* XP2 assembly
    0x27a5510: mov    rsi,QWORD PTR [rip+0x1377789]        # 3b1cca0 <GameCore::Cache::Player::Influence::GetTokensToGive() const+0x133e4a0>
    0x27a5517: xor    edx,edx
    0x27a5519: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a5510";
}
// XP2 pending 0x27a5520
int32 GameCore::Cache::Lua::IPlayerInfluence::lCanLevyMilitary(lua_State * L) {
    /* XP2 assembly
    0x27a5520: mov    rsi,QWORD PTR [rip+0x136fda9]        # 3b152d0 <GameCore::Cache::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes) const+0x1336ac0>
    0x27a5527: xor    edx,edx
    0x27a5529: jmp    1f3df70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a5520";
}
// XP2 pending 0x27a5530
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetLevyMilitaryCost(lua_State * L) {
    /* XP2 assembly
    0x27a5530: mov    rsi,QWORD PTR [rip+0x1361309]        # 3b06840 <GameCore::Cache::Player::Influence::GetLevyMilitaryCost(GameCore::PlayerTypes) const+0x1328000>
    0x27a5537: xor    edx,edx
    0x27a5539: jmp    1e516d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a5530";
}
// XP2 pending 0x27a5540
int32 GameCore::Cache::Lua::IPlayerInfluence::lIsGivingTokensConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a5540: mov    rsi,QWORD PTR [rip+0x136aad1]        # 3b10018 <GameCore::Cache::Player::Influence::IsGivingTokensConsidered() const+0x13317a8>
    0x27a5547: xor    edx,edx
    0x27a5549: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a5540";
}
// XP2 pending 0x27a5550
int32 GameCore::Cache::Lua::IPlayerInfluence::lSetGivingTokensConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a5550: mov    rsi,QWORD PTR [rip+0x1377981]        # 3b1ced8 <GameCore::Cache::Player::Influence::SetGivingTokensConsidered(bool)+0x133e638>
    0x27a5557: xor    edx,edx
    0x27a5559: jmp    1f7ffb0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Cache::Player::Influence::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x27a5550";
}
// XP2 pending 0x27a5560
int32 GameCore::Cache::Lua::IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x27a5560: mov    rsi,QWORD PTR [rip+0x1375619]        # 3b1ab80 <GameCore::Cache::Player::Influence::CanReceiveInfluence() const+0x133c2b0>
    0x27a5567: xor    edx,edx
    0x27a5569: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a5560";
}
// XP2 pending 0x27a5570
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetSuzerain(lua_State * L) {
    /* XP2 assembly
    0x27a5570: mov    rsi,QWORD PTR [rip+0x1370381]        # 3b158f8 <GameCore::Cache::Player::Influence::GetSuzerain() const+0x1337018>
    0x27a5577: xor    edx,edx
    0x27a5579: jmp    1e62090 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a5570";
}
// XP2 pending 0x27a5580
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x27a5580: mov    rsi,QWORD PTR [rip+0x13668a1]        # 3b0be28 <GameCore::Cache::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const+0x132d528>
    0x27a5587: xor    edx,edx
    0x27a5589: jmp    1e516d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a5580";
}
// XP2 pending 0x27a5590
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x27a5590: mov    rsi,QWORD PTR [rip+0x1371b51]        # 3b170e8 <GameCore::Cache::Player::Influence::GetMostTokensReceived() const+0x13387c8>
    0x27a5597: xor    edx,edx
    0x27a5599: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a5590";
}
// XP2 pending 0x27a55a0
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetLevyTurnCounter(lua_State * L) {
    /* XP2 assembly
    0x27a55a0: mov    rsi,QWORD PTR [rip+0x136a209]        # 3b0f7b0 <GameCore::Cache::Player::Influence::GetLevyTurnCounter() const+0x1330e80>
    0x27a55a7: xor    edx,edx
    0x27a55a9: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a55a0";
}
// XP2 pending 0x27a55b0
int32 GameCore::Cache::Lua::IPlayerInfluence::lGetLevyTurnLimit(lua_State * L) {
    /* XP2 assembly
    0x27a55b0: mov    rsi,QWORD PTR [rip+0x13679d9]        # 3b0cf90 <GameCore::Cache::Player::Influence::GetLevyTurnLimit() const+0x132e650>
    0x27a55b7: xor    edx,edx
    0x27a55b9: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a55b0";
}
#endif // XP2 scaffold
