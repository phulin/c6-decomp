
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerTechs
// XP2 pending 0x27a8950
GameCore::Cache::Lua::IPlayerTechs::IPlayerTechs() {
    /* XP2 assembly
    0x27a8950: mov    rax,QWORD PTR [rip+0x135ffe9]        # 3b08940 <vtable for GameCore::Cache::Lua::IPlayerTechs+0x514d0>
    0x27a8957: add    rax,0x10
    0x27a895b: mov    QWORD PTR [rdi],rax
    0x27a895e: ret
    */
    throw "TODO: reconstruct 0x27a8950";
}
// XP2 pending 0x27a81e0
void GameCore::Cache::Lua::IPlayerTechs::Register(lua_State * L) {
    /* XP2 assembly
    0x27a81e0: push   r14
    0x27a81e2: push   rbx
    0x27a81e3: push   rax
    0x27a81e4: mov    r14,QWORD PTR [rip+0x1372bf5]        # 3b1ade0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::ms_pkInitializer-0xe7e00>
    0x27a81eb: cmp    QWORD PTR [r14],0x0
    0x27a81ef: je     27a81f9
    0x27a81f1: add    rsp,0x8
    0x27a81f5: pop    rbx
    0x27a81f6: pop    r14
    0x27a81f8: ret
    0x27a81f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a81fe: lea    rdx,[rip+0x76a13a]        # 2f1233f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x4f>
    0x27a8205: mov    edi,0x8
    0x27a820a: mov    ecx,0x1f
    0x27a820f: mov    r8d,0x33
    0x27a8215: xor    r9d,r9d
    0x27a8218: mov    esi,eax
    0x27a821a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a821f: mov    rbx,rax
    0x27a8222: mov    QWORD PTR [rbx],0x0
    0x27a8229: mov    rdi,rbx
    0x27a822c: call   1eae7b0 <GameCore::Cache::Lua::IPlayerTechs::IPlayerTechs()@plt>
    0x27a8231: mov    rdi,QWORD PTR [r14]
    0x27a8234: mov    QWORD PTR [r14],rbx
    0x27a8237: test   rdi,rdi
    0x27a823a: je     27a81f1
    0x27a823c: add    rsp,0x8
    0x27a8240: pop    rbx
    0x27a8241: pop    r14
    0x27a8243: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a81e0";
}
// XP2 pending 0x27a8260
void GameCore::Cache::Lua::IPlayerTechs::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a8260: push   rbp
    0x27a8261: push   rbx
    0x27a8262: push   rax
    0x27a8263: mov    ebp,edx
    0x27a8265: mov    rbx,rsi
    0x27a8268: mov    rsi,QWORD PTR [rip+0x136d5c1]        # 3b15830 <GameCore::Cache::Lua::IPlayerTechs::lResearchQueue(lua_State*)+0x136d2d0>
    0x27a826f: lea    rcx,[rip+0x76a122]        # 2f12398 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xa8>
    0x27a8276: xor    edx,edx
    0x27a8278: xor    r8d,r8d
    0x27a827b: mov    rdi,rbx
    0x27a827e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8283: lea    rdx,[rip+0x7c0361]        # 2f685eb <Serialization::CurrentVersion+0x7>
    0x27a828a: mov    rdi,rbx
    0x27a828d: mov    esi,ebp
    0x27a828f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8294: mov    rsi,QWORD PTR [rip+0x1369e85]        # 3b12120 <GameCore::Cache::Lua::IPlayerTechs::lResearchQueueAux(lua_State*)+0x1369b70>
    0x27a829b: lea    rcx,[rip+0x76a1e6]        # 2f12488 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x198>
    0x27a82a2: xor    edx,edx
    0x27a82a4: xor    r8d,r8d
    0x27a82a7: mov    rdi,rbx
    0x27a82aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a82af: lea    rdx,[rip+0x76a1d3]        # 2f12489 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x199>
    0x27a82b6: mov    rdi,rbx
    0x27a82b9: mov    esi,ebp
    0x27a82bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a82c0: mov    rsi,QWORD PTR [rip+0x136b611]        # 3b138d8 <GameCore::Cache::Lua::IPlayerTechs::lGetScienceYield(lua_State*)+0x136af68>
    0x27a82c7: lea    rcx,[rip+0x76a0d9]        # 2f123a7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xb7>
    0x27a82ce: xor    edx,edx
    0x27a82d0: xor    r8d,r8d
    0x27a82d3: mov    rdi,rbx
    0x27a82d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a82db: lea    rdx,[rip+0x76a0c6]        # 2f123a8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xb8>
    0x27a82e2: mov    rdi,rbx
    0x27a82e5: mov    esi,ebp
    0x27a82e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a82ec: mov    rsi,QWORD PTR [rip+0x136ec45]        # 3b16f38 <GameCore::Cache::Lua::IPlayerTechs::lGetScienceYieldToolTip(lua_State*)+0x136e5b8>
    0x27a82f3: lea    rcx,[rip+0x76a0be]        # 2f123b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xc8>
    0x27a82fa: xor    edx,edx
    0x27a82fc: xor    r8d,r8d
    0x27a82ff: mov    rdi,rbx
    0x27a8302: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8307: lea    rdx,[rip+0x76a0ab]        # 2f123b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xc9>
    0x27a830e: mov    rdi,rbx
    0x27a8311: mov    esi,ebp
    0x27a8313: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8318: mov    rsi,QWORD PTR [rip+0x13764d1]        # 3b1e7f0 <GameCore::Cache::Lua::IPlayerTechs::lIsResearchingTech(lua_State*)+0x1375e60>
    0x27a831f: lea    rcx,[rip+0x76a0aa]        # 2f123d0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xe0>
    0x27a8326: xor    edx,edx
    0x27a8328: xor    r8d,r8d
    0x27a832b: mov    rdi,rbx
    0x27a832e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8333: lea    rdx,[rip+0x76a097]        # 2f123d1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xe1>
    0x27a833a: mov    rdi,rbx
    0x27a833d: mov    esi,ebp
    0x27a833f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8344: mov    rsi,QWORD PTR [rip+0x136864d]        # 3b10998 <GameCore::Cache::Lua::IPlayerTechs::lGetResearchingTech(lua_State*)+0x1367ff8>
    0x27a834b: lea    rcx,[rip+0x76a091]        # 2f123e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xf3>
    0x27a8352: xor    edx,edx
    0x27a8354: xor    r8d,r8d
    0x27a8357: mov    rdi,rbx
    0x27a835a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a835f: lea    rdx,[rip+0x76a07e]        # 2f123e4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xf4>
    0x27a8366: mov    rdi,rbx
    0x27a8369: mov    esi,ebp
    0x27a836b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8370: mov    rsi,QWORD PTR [rip+0x1369369]        # 3b116e0 <GameCore::Cache::Lua::IPlayerTechs::lGetResearchCost(lua_State*)+0x1368d30>
    0x27a8377: lea    rcx,[rip+0x76a079]        # 2f123f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x107>
    0x27a837e: xor    edx,edx
    0x27a8380: xor    r8d,r8d
    0x27a8383: mov    rdi,rbx
    0x27a8386: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a838b: lea    rdx,[rip+0x76a066]        # 2f123f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x108>
    0x27a8392: mov    rdi,rbx
    0x27a8395: mov    esi,ebp
    0x27a8397: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a839c: mov    rsi,QWORD PTR [rip+0x13688b5]        # 3b10c58 <GameCore::Cache::Lua::IPlayerTechs::lGetResearchProgress(lua_State*)+0x1368298>
    0x27a83a3: lea    rcx,[rip+0x76a05e]        # 2f12408 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x118>
    0x27a83aa: xor    edx,edx
    0x27a83ac: xor    r8d,r8d
    0x27a83af: mov    rdi,rbx
    0x27a83b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a83b7: lea    rdx,[rip+0x76a04b]        # 2f12409 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x119>
    0x27a83be: mov    rdi,rbx
    0x27a83c1: mov    esi,ebp
    0x27a83c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a83c8: mov    rsi,QWORD PTR [rip+0x1361269]        # 3b09638 <GameCore::Cache::Lua::IPlayerTechs::lGetTurnsLeft(lua_State*)+0x1360f88>
    0x27a83cf: lea    rcx,[rip+0x761e23]        # 2f0a1f9 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xe9>
    0x27a83d6: xor    edx,edx
    0x27a83d8: xor    r8d,r8d
    0x27a83db: mov    rdi,rbx
    0x27a83de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a83e3: lea    rdx,[rip+0x761e10]        # 2f0a1fa <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xea>
    0x27a83ea: mov    rdi,rbx
    0x27a83ed: mov    esi,ebp
    0x27a83ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a83f4: mov    rsi,QWORD PTR [rip+0x137967d]        # 3b21a78 <GameCore::Cache::Lua::IPlayerTechs::lGetTurnsToResearch(lua_State*)+0x1379398>
    0x27a83fb: lea    rcx,[rip+0x76a01b]        # 2f1241d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x12d>
    0x27a8402: xor    edx,edx
    0x27a8404: xor    r8d,r8d
    0x27a8407: mov    rdi,rbx
    0x27a840a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a840f: lea    rdx,[rip+0x76a008]        # 2f1241e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x12e>
    0x27a8416: mov    rdi,rbx
    0x27a8419: mov    esi,ebp
    0x27a841b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8420: mov    rsi,QWORD PTR [rip+0x135e241]        # 3b06668 <GameCore::Cache::Lua::IPlayerTechs::lGetResearchPath(lua_State*)+0x135df38>
    0x27a8427: lea    rcx,[rip+0x76a003]        # 2f12431 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x141>
    0x27a842e: xor    edx,edx
    0x27a8430: xor    r8d,r8d
    0x27a8433: mov    rdi,rbx
    0x27a8436: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a843b: lea    rdx,[rip+0x769ff0]        # 2f12432 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x142>
    0x27a8442: mov    rdi,rbx
    0x27a8445: mov    esi,ebp
    0x27a8447: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a844c: mov    rsi,QWORD PTR [rip+0x136a32d]        # 3b12780 <GameCore::Cache::Lua::IPlayerTechs::lGetResearchQueue(lua_State*)+0x1369ed0>
    0x27a8453: lea    rcx,[rip+0x769fe8]        # 2f12442 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x152>
    0x27a845a: xor    edx,edx
    0x27a845c: xor    r8d,r8d
    0x27a845f: mov    rdi,rbx
    0x27a8462: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8467: lea    rdx,[rip+0x769fd5]        # 2f12443 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x153>
    0x27a846e: mov    rdi,rbx
    0x27a8471: mov    esi,ebp
    0x27a8473: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8478: mov    rsi,QWORD PTR [rip+0x1367d61]        # 3b101e0 <GameCore::Cache::Lua::IPlayerTechs::lCanResearch(lua_State*)+0x1367810>
    0x27a847f: lea    rcx,[rip+0x769fce]        # 2f12454 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x164>
    0x27a8486: xor    edx,edx
    0x27a8488: xor    r8d,r8d
    0x27a848b: mov    rdi,rbx
    0x27a848e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8493: lea    rdx,[rip+0x769fbb]        # 2f12455 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x165>
    0x27a849a: mov    rdi,rbx
    0x27a849d: mov    esi,ebp
    0x27a849f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a84a4: mov    rsi,QWORD PTR [rip+0x1364dfd]        # 3b0d2a8 <GameCore::Cache::Lua::IPlayerTechs::lHasTech(lua_State*)+0x13648c8>
    0x27a84ab: lea    rcx,[rip+0x769faf]        # 2f12461 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x171>
    0x27a84b2: xor    edx,edx
    0x27a84b4: xor    r8d,r8d
    0x27a84b7: mov    rdi,rbx
    0x27a84ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a84bf: lea    rdx,[rip+0x7c0160]        # 2f68626 <Serialization::CurrentVersion+0x42>
    0x27a84c6: mov    rdi,rbx
    0x27a84c9: mov    esi,ebp
    0x27a84cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a84d0: mov    rsi,QWORD PTR [rip+0x1376c69]        # 3b1f140 <GameCore::Cache::Lua::IPlayerTechs::lHasBoostBeenTriggered(lua_State*)+0x1376750>
    0x27a84d7: lea    rcx,[rip+0x7683f4]        # 2f108d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x382>
    0x27a84de: xor    edx,edx
    0x27a84e0: xor    r8d,r8d
    0x27a84e3: mov    rdi,rbx
    0x27a84e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a84eb: lea    rdx,[rip+0x7683e1]        # 2f108d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x383>
    0x27a84f2: mov    rdi,rbx
    0x27a84f5: mov    esi,ebp
    0x27a84f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a84fc: mov    rsi,QWORD PTR [rip+0x135e125]        # 3b06628 <GameCore::Cache::Lua::IPlayerTechs::lCanTriggerBoost(lua_State*)+0x135dc28>
    0x27a8503: lea    rcx,[rip+0x7683b7]        # 2f108c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x371>
    0x27a850a: xor    edx,edx
    0x27a850c: xor    r8d,r8d
    0x27a850f: mov    rdi,rbx
    0x27a8512: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8517: lea    rdx,[rip+0x7683a4]        # 2f108c2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x372>
    0x27a851e: mov    rdi,rbx
    0x27a8521: mov    esi,ebp
    0x27a8523: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a8528: mov    rsi,QWORD PTR [rip+0x136ed61]        # 3b17290 <GameCore::Cache::Lua::IPlayerTechs::lIsTechRevealed(lua_State*)+0x136e880>
    0x27a852f: lea    rcx,[rip+0x769f34]        # 2f1246a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x17a>
    0x27a8536: xor    edx,edx
    0x27a8538: xor    r8d,r8d
    0x27a853b: mov    rdi,rbx
    0x27a853e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a8543: lea    rdx,[rip+0x769f21]        # 2f1246b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x17b>
    0x27a854a: mov    rdi,rbx
    0x27a854d: mov    esi,ebp
    0x27a854f: add    rsp,0x8
    0x27a8553: pop    rbx
    0x27a8554: pop    rbp
    0x27a8555: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a8260";
}
// XP2 pending 0x27a8250
void GameCore::Cache::Lua::IPlayerTechs::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a8250: jmp    1ee1ee0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a8250";
}
// XP2 pending 0x279e910
const char * GameCore::Cache::Lua::IPlayerTechs::GetTypeName() {
    /* XP2 assembly
    0x279e910: lea    rax,[rip+0x7718ed]        # 2f10204 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x244>
    0x279e917: ret
    */
    throw "TODO: reconstruct 0x279e910";
}
// XP2 pending 0x27a8560
int32 GameCore::Cache::Lua::IPlayerTechs::lResearchQueue(lua_State * L) {
    /* XP2 assembly
    0x27a8560: push   rbx
    0x27a8561: mov    rbx,rdi
    0x27a8564: mov    esi,0x1
    0x27a8569: xor    edx,edx
    0x27a856b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a8570: mov    rsi,QWORD PTR [rip+0x1369ba9]        # 3b12120 <GameCore::Cache::Lua::IPlayerTechs::lResearchQueueAux(lua_State*)+0x1369b70>
    0x27a8577: lea    rcx,[rip+0x769efc]        # 2f1247a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x18a>
    0x27a857e: mov    edx,0x1
    0x27a8583: xor    r8d,r8d
    0x27a8586: mov    rdi,rbx
    0x27a8589: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a858e: mov    esi,0x1
    0x27a8593: mov    rdi,rbx
    0x27a8596: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a859b: mov    eax,0x2
    0x27a85a0: pop    rbx
    0x27a85a1: ret
    */
    throw "TODO: reconstruct 0x27a8560";
}
// XP2 pending 0x27a85b0
int32 GameCore::Cache::Lua::IPlayerTechs::lResearchQueueAux(lua_State * L) {
    /* XP2 assembly
    0x27a85b0: push   rbp
    0x27a85b1: push   r15
    0x27a85b3: push   r14
    0x27a85b5: push   r12
    0x27a85b7: push   rbx
    0x27a85b8: mov    rbx,rdi
    0x27a85bb: mov    esi,0x1
    0x27a85c0: mov    edx,0x1
    0x27a85c5: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a85ca: mov    rdi,rax
    0x27a85cd: call   1f96680 <GameCore::Cache::Player::Techs::GetResearchQueue() const@plt>
    0x27a85d2: mov    r15,rax
    0x27a85d5: mov    esi,0xffffd8ed
    0x27a85da: mov    rdi,rbx
    0x27a85dd: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a85e2: mov    rdi,rbx
    0x27a85e5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a85ea: mov    r14d,eax
    0x27a85ed: mov    edx,0x1
    0x27a85f2: mov    rdi,rbx
    0x27a85f5: mov    esi,r14d
    0x27a85f8: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x27a85fd: mov    esi,0xffffffff
    0x27a8602: mov    rdi,rbx
    0x27a8605: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a860a: test   eax,eax
    0x27a860c: jle    27a8638
    0x27a860e: mov    esi,0xffffffff
    0x27a8613: mov    rdi,rbx
    0x27a8616: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a861b: mov    ebp,eax
    0x27a861d: add    ebp,0x1
    0x27a8620: mov    rdi,r15
    0x27a8623: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8628: cmp    ebp,eax
    0x27a862a: jae    27a8656
    0x27a862c: mov    esi,ebp
    0x27a862e: mov    rdi,r15
    0x27a8631: call   1edd3b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x27a8636: jmp    27a864e
    0x27a8638: mov    rdi,r15
    0x27a863b: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8640: xor    ebp,ebp
    0x27a8642: test   eax,eax
    0x27a8644: je     27a865b
    0x27a8646: mov    rdi,r15
    0x27a8649: call   1e0f7f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x27a864e: mov    r15d,DWORD PTR [rax]
    0x27a8651: mov    r12b,0x1
    0x27a8654: jmp    27a865e
    0x27a8656: xor    r12d,r12d
    0x27a8659: jmp    27a865e
    0x27a865b: xor    r12d,r12d
    0x27a865e: mov    esi,0x1
    0x27a8663: mov    rdi,rbx
    0x27a8666: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27a866b: mov    rdi,rbx
    0x27a866e: mov    esi,ebp
    0x27a8670: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a8675: mov    edx,0x1
    0x27a867a: mov    rdi,rbx
    0x27a867d: mov    esi,r14d
    0x27a8680: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a8685: xor    eax,eax
    0x27a8687: test   r12b,r12b
    0x27a868a: je     27a869c
    0x27a868c: mov    rdi,rbx
    0x27a868f: mov    esi,r15d
    0x27a8692: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a8697: mov    eax,0x1
    0x27a869c: pop    rbx
    0x27a869d: pop    r12
    0x27a869f: pop    r14
    0x27a86a1: pop    r15
    0x27a86a3: pop    rbp
    0x27a86a4: ret
    */
    throw "TODO: reconstruct 0x27a85b0";
}
// XP2 pending 0x27a8970
int32 GameCore::Cache::Lua::IPlayerTechs::lGetScienceYield(lua_State * L) {
    /* XP2 assembly
    0x27a8970: mov    rsi,QWORD PTR [rip+0x1368be1]        # 3b11558 <GameCore::Cache::Player::Techs::GetScienceYield() const+0x1368978>
    0x27a8977: xor    edx,edx
    0x27a8979: jmp    1f34300 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Techs::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a8970";
}
// XP2 pending 0x27a8980
int32 GameCore::Cache::Lua::IPlayerTechs::lGetScienceYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a8980: mov    rsi,QWORD PTR [rip+0x135f029]        # 3b079b0 <GameCore::Cache::Player::Techs::GetScienceYieldToolTip() const+0x131af20>
    0x27a8987: xor    edx,edx
    0x27a8989: jmp    1e66510 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a8980";
}
// XP2 pending 0x27a8990
int32 GameCore::Cache::Lua::IPlayerTechs::lIsResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x27a8990: mov    rsi,QWORD PTR [rip+0x1371751]        # 3b1a0e8 <GameCore::Cache::Player::Techs::IsResearchingTech(GameCore::TechTypes) const+0x132d608>
    0x27a8997: xor    edx,edx
    0x27a8999: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a8990";
}
// XP2 pending 0x27a89a0
int32 GameCore::Cache::Lua::IPlayerTechs::lGetResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x27a89a0: mov    rsi,QWORD PTR [rip+0x1369091]        # 3b11a38 <GameCore::Cache::Player::Techs::GetResearchingTech() const+0x1368ce8>
    0x27a89a7: xor    edx,edx
    0x27a89a9: jmp    1f82280 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State*, GameCore::TechTypes (GameCore::Cache::Player::Techs::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a89a0";
}
// XP2 pending 0x27a89b0
int32 GameCore::Cache::Lua::IPlayerTechs::lGetResearchCost(lua_State * L) {
    /* XP2 assembly
    0x27a89b0: mov    rsi,QWORD PTR [rip+0x135f299]        # 3b07c50 <GameCore::Cache::Player::Techs::GetResearchCost(GameCore::TechTypes) const+0x131b140>
    0x27a89b7: xor    edx,edx
    0x27a89b9: jmp    1e96530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<int, GameCore::TechTypes>(lua_State*, int (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a89b0";
}
// XP2 pending 0x27a89c0
int32 GameCore::Cache::Lua::IPlayerTechs::lGetResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x27a89c0: mov    rsi,QWORD PTR [rip+0x1365d21]        # 3b0e6e8 <GameCore::Cache::Player::Techs::GetResearchProgress(GameCore::TechTypes) const+0x1365898>
    0x27a89c7: xor    edx,edx
    0x27a89c9: jmp    1f350e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<FixedPointT<8u>, GameCore::TechTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a89c0";
}
// XP2 pending 0x27a86b0
int32 GameCore::Cache::Lua::IPlayerTechs::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x27a86b0: push   rbx
    0x27a86b1: mov    rbx,rdi
    0x27a86b4: mov    esi,0x1
    0x27a86b9: mov    edx,0x1
    0x27a86be: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a86c3: mov    rdi,rax
    0x27a86c6: call   1e23c70 <GameCore::Cache::Player::Techs::GetTurnsLeft() const@plt>
    0x27a86cb: mov    rdi,rbx
    0x27a86ce: mov    esi,eax
    0x27a86d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a86d5: mov    eax,0x1
    0x27a86da: pop    rbx
    0x27a86db: ret
    */
    throw "TODO: reconstruct 0x27a86b0";
}
// XP2 pending 0x27a86e0
int32 GameCore::Cache::Lua::IPlayerTechs::lGetTurnsToResearch(lua_State * L) {
    /* XP2 assembly
    0x27a86e0: push   r14
    0x27a86e2: push   rbx
    0x27a86e3: push   rax
    0x27a86e4: mov    rbx,rdi
    0x27a86e7: mov    esi,0x1
    0x27a86ec: mov    edx,0x1
    0x27a86f1: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a86f6: mov    r14,rax
    0x27a86f9: mov    esi,0x2
    0x27a86fe: mov    rdi,rbx
    0x27a8701: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a8706: mov    rdi,r14
    0x27a8709: mov    esi,eax
    0x27a870b: call   1e91780 <GameCore::Cache::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x27a8710: mov    rdi,rbx
    0x27a8713: mov    esi,eax
    0x27a8715: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a871a: mov    eax,0x1
    0x27a871f: add    rsp,0x8
    0x27a8723: pop    rbx
    0x27a8724: pop    r14
    0x27a8726: ret
    */
    throw "TODO: reconstruct 0x27a86e0";
}
// XP2 pending 0x27a89d0
int32 GameCore::Cache::Lua::IPlayerTechs::lCanResearch(lua_State * L) {
    /* XP2 assembly
    0x27a89d0: mov    rsi,QWORD PTR [rip+0x1362d01]        # 3b0b6d8 <GameCore::Cache::Player::Techs::CanResearch(GameCore::TechTypes) const+0x131eb68>
    0x27a89d7: xor    edx,edx
    0x27a89d9: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a89d0";
}
// XP2 pending 0x27a89e0
int32 GameCore::Cache::Lua::IPlayerTechs::lHasTech(lua_State * L) {
    /* XP2 assembly
    0x27a89e0: mov    rsi,QWORD PTR [rip+0x1374f29]        # 3b1d910 <GameCore::Cache::Player::Techs::HasTech(GameCore::TechTypes) const+0x1374dd0>
    0x27a89e7: xor    edx,edx
    0x27a89e9: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a89e0";
}
// XP2 pending 0x27a89f0
int32 GameCore::Cache::Lua::IPlayerTechs::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x27a89f0: mov    rsi,QWORD PTR [rip+0x1371669]        # 3b1a060 <GameCore::Cache::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const+0x13711c0>
    0x27a89f7: xor    edx,edx
    0x27a89f9: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a89f0";
}
// XP2 pending 0x27a8a00
int32 GameCore::Cache::Lua::IPlayerTechs::lCanTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x27a8a00: mov    rsi,QWORD PTR [rip+0x135dd19]        # 3b06720 <GameCore::Cache::Player::Techs::CanTriggerBoost(GameCore::TechTypes) const+0x135d840>
    0x27a8a07: xor    edx,edx
    0x27a8a09: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a8a00";
}
// XP2 pending 0x27a8730
int32 GameCore::Cache::Lua::IPlayerTechs::lGetResearchPath(lua_State * L) {
    /* XP2 assembly
    0x27a8730: push   rbp
    0x27a8731: push   r15
    0x27a8733: push   r14
    0x27a8735: push   r12
    0x27a8737: push   rbx
    0x27a8738: sub    rsp,0x20
    0x27a873c: mov    r15,rdi
    0x27a873f: mov    esi,0x1
    0x27a8744: mov    edx,0x1
    0x27a8749: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a874e: mov    r12,rax
    0x27a8751: mov    rdi,r15
    0x27a8754: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a8759: xor    r14d,r14d
    0x27a875c: cmp    eax,0x2
    0x27a875f: jl     27a887a
    0x27a8765: mov    esi,0x2
    0x27a876a: mov    rdi,r15
    0x27a876d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a8772: mov    ebx,eax
    0x27a8774: mov    rbp,rsp
    0x27a8777: mov    rdi,rbp
    0x27a877a: call   1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    0x27a877f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27a8784: mov    rdi,rax
    0x27a8787: call   1ebcf00 <GameCore::Game::Instance::GetAnalysisManager() const@plt>
    0x27a878c: mov    rdi,rax
    0x27a878f: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x27a8794: mov    rdi,rax
    0x27a8797: mov    esi,ebx
    0x27a8799: mov    rdx,rbp
    0x27a879c: call   1f99940 <GameCore::Analysis::Technology::FindFullResearchPath(GameCore::TechTypes, eastl::vector<GameCore::TechTypes, eastl::allocator>&) const@plt>
    0x27a87a1: mov    rbp,rsp
    0x27a87a4: mov    rdi,rbp
    0x27a87a7: call   1ecb150 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin()@plt>
    0x27a87ac: mov    rbx,rax
    0x27a87af: mov    rdi,rbp
    0x27a87b2: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x27a87b7: cmp    rbx,rax
    0x27a87ba: je     27a87f1
    0x27a87bc: mov    rbp,rsp
    0x27a87bf: nop
    0x27a87c0: mov    esi,DWORD PTR [rbx]
    0x27a87c2: mov    rdi,r12
    0x27a87c5: call   1fb9590 <GameCore::Cache::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x27a87ca: test   al,al
    0x27a87cc: je     27a87e0
    0x27a87ce: mov    rdi,rbp
    0x27a87d1: mov    rsi,rbx
    0x27a87d4: call   1e621d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::erase(GameCore::TechTypes*)@plt>
    0x27a87d9: mov    rbx,rax
    0x27a87dc: jmp    27a87e4
    0x27a87de: xchg   ax,ax
    0x27a87e0: add    rbx,0x4
    0x27a87e4: mov    rdi,rbp
    0x27a87e7: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x27a87ec: cmp    rbx,rax
    0x27a87ef: jne    27a87c0
    0x27a87f1: mov    rdi,rsp
    0x27a87f4: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x27a87f9: mov    rdi,rsp
    0x27a87fc: test   eax,eax
    0x27a87fe: je     27a8875
    0x27a8800: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x27a8805: xor    edx,edx
    0x27a8807: mov    rdi,r15
    0x27a880a: mov    esi,eax
    0x27a880c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a8811: mov    rbp,rsp
    0x27a8814: mov    rdi,rbp
    0x27a8817: call   1ecb150 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin()@plt>
    0x27a881c: mov    rbx,rax
    0x27a881f: mov    rdi,rbp
    0x27a8822: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x27a8827: mov    r14,rax
    0x27a882a: cmp    rbx,r14
    0x27a882d: je     27a8865
    0x27a882f: mov    ebp,0x1
    0x27a8834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a8840: mov    esi,DWORD PTR [rbx]
    0x27a8842: mov    rdi,r15
    0x27a8845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a884a: mov    esi,0xfffffffe
    0x27a884f: mov    rdi,r15
    0x27a8852: mov    edx,ebp
    0x27a8854: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a8859: add    ebp,0x1
    0x27a885c: add    rbx,0x4
    0x27a8860: cmp    r14,rbx
    0x27a8863: jne    27a8840
    0x27a8865: mov    rdi,rsp
    0x27a8868: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x27a886d: mov    r14d,0x1
    0x27a8873: jmp    27a887a
    0x27a8875: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x27a887a: mov    eax,r14d
    0x27a887d: add    rsp,0x20
    0x27a8881: pop    rbx
    0x27a8882: pop    r12
    0x27a8884: pop    r14
    0x27a8886: pop    r15
    0x27a8888: pop    rbp
    0x27a8889: ret
    0x27a888a: jmp    27a888e
    0x27a888c: jmp    27a888e
    0x27a888e: mov    rbx,rax
    0x27a8891: mov    rdi,rsp
    0x27a8894: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x27a8899: mov    rdi,rbx
    0x27a889c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a8730";
}
// XP2 pending 0x27a88b0
int32 GameCore::Cache::Lua::IPlayerTechs::lGetResearchQueue(lua_State * L) {
    /* XP2 assembly
    0x27a88b0: push   rbp
    0x27a88b1: push   r15
    0x27a88b3: push   r14
    0x27a88b5: push   r12
    0x27a88b7: push   rbx
    0x27a88b8: mov    r14,rdi
    0x27a88bb: mov    r15d,0x1
    0x27a88c1: mov    esi,0x1
    0x27a88c6: mov    edx,0x1
    0x27a88cb: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a88d0: mov    rdi,rax
    0x27a88d3: call   1f96680 <GameCore::Cache::Player::Techs::GetResearchQueue() const@plt>
    0x27a88d8: mov    r12,rax
    0x27a88db: mov    rdi,r12
    0x27a88de: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a88e3: xor    edx,edx
    0x27a88e5: mov    rdi,r14
    0x27a88e8: mov    esi,eax
    0x27a88ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a88ef: mov    rdi,r12
    0x27a88f2: call   1f64a30 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x27a88f7: mov    rbx,rax
    0x27a88fa: mov    rdi,r12
    0x27a88fd: call   1eb3d60 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x27a8902: mov    r12,rax
    0x27a8905: cmp    rbx,r12
    0x27a8908: je     27a893a
    0x27a890a: nop    WORD PTR [rax+rax*1+0x0]
    0x27a8910: mov    esi,DWORD PTR [rbx]
    0x27a8912: mov    rdi,r14
    0x27a8915: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a891a: lea    ebp,[r15+0x1]
    0x27a891e: mov    esi,0xfffffffe
    0x27a8923: mov    rdi,r14
    0x27a8926: mov    edx,r15d
    0x27a8929: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a892e: add    rbx,0x4
    0x27a8932: mov    r15d,ebp
    0x27a8935: cmp    r12,rbx
    0x27a8938: jne    27a8910
    0x27a893a: mov    eax,0x1
    0x27a893f: pop    rbx
    0x27a8940: pop    r12
    0x27a8942: pop    r14
    0x27a8944: pop    r15
    0x27a8946: pop    rbp
    0x27a8947: ret
    */
    throw "TODO: reconstruct 0x27a88b0";
}
// XP2 pending 0x27a8a10
int32 GameCore::Cache::Lua::IPlayerTechs::lIsTechRevealed(lua_State * L) {
    /* XP2 assembly
    0x27a8a10: mov    rsi,QWORD PTR [rip+0x13659b9]        # 3b0e3d0 <GameCore::Cache::Player::Techs::IsTechRevealed(GameCore::TechTypes) const+0x13654b0>
    0x27a8a17: xor    edx,edx
    0x27a8a19: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a8a10";
}
#endif // XP2 scaffold
