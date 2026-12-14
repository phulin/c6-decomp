
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameFalloutManager
// XP2 pending 0x2786930
GameCore::Cache::Lua::IGameFalloutManager::IGameFalloutManager() {
    /* XP2 assembly
    0x2786930: mov    rax,QWORD PTR [rip+0x138dec1]        # 3b147f8 <vtable for GameCore::Cache::Lua::IGameFalloutManager+0x5e048>
    0x2786937: add    rax,0x10
    0x278693b: mov    QWORD PTR [rdi],rax
    0x278693e: ret
    */
    throw "TODO: reconstruct 0x2786930";
}
// XP2 pending 0x27866c0
void GameCore::Cache::Lua::IGameFalloutManager::Register(lua_State * L) {
    /* XP2 assembly
    0x27866c0: push   r14
    0x27866c2: push   rbx
    0x27866c3: push   rax
    0x27866c4: mov    r14,QWORD PTR [rip+0x138cbbd]        # 3b13288 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::ms_pkInitializer-0xef7c8>
    0x27866cb: cmp    QWORD PTR [r14],0x0
    0x27866cf: je     27866d9
    0x27866d1: add    rsp,0x8
    0x27866d5: pop    rbx
    0x27866d6: pop    r14
    0x27866d8: ret
    0x27866d9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27866de: lea    rdx,[rip+0x7865f7]        # 2f0ccdc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x24c>
    0x27866e5: mov    edi,0x8
    0x27866ea: mov    ecx,0x1a
    0x27866ef: mov    r8d,0x33
    0x27866f5: xor    r9d,r9d
    0x27866f8: mov    esi,eax
    0x27866fa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27866ff: mov    rbx,rax
    0x2786702: mov    QWORD PTR [rbx],0x0
    0x2786709: mov    rdi,rbx
    0x278670c: call   1f41b40 <GameCore::Cache::Lua::IGameFalloutManager::IGameFalloutManager()@plt>
    0x2786711: mov    rdi,QWORD PTR [r14]
    0x2786714: mov    QWORD PTR [r14],rbx
    0x2786717: test   rdi,rdi
    0x278671a: je     27866d1
    0x278671c: add    rsp,0x8
    0x2786720: pop    rbx
    0x2786721: pop    r14
    0x2786723: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27866c0";
}
// XP2 pending 0x2786740
void GameCore::Cache::Lua::IGameFalloutManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2786740: push   rbp
    0x2786741: push   rbx
    0x2786742: push   rax
    0x2786743: mov    ebp,edx
    0x2786745: mov    rbx,rsi
    0x2786748: mov    rsi,QWORD PTR [rip+0x13963d1]        # 3b1cb20 <GameCore::Cache::Lua::IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State*)+0x1396320>
    0x278674f: lea    rcx,[rip+0x7865e2]        # 2f0cd38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2a8>
    0x2786756: xor    edx,edx
    0x2786758: xor    r8d,r8d
    0x278675b: mov    rdi,rbx
    0x278675e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2786763: lea    rdx,[rip+0x7865cf]        # 2f0cd39 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2a9>
    0x278676a: mov    rdi,rbx
    0x278676d: mov    esi,ebp
    0x278676f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2786774: mov    rsi,QWORD PTR [rip+0x139573d]        # 3b1beb8 <GameCore::Cache::Lua::IGameFalloutManager::lHasFallout(lua_State*)+0x1395648>
    0x278677b: lea    rcx,[rip+0x7865d0]        # 2f0cd52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2c2>
    0x2786782: xor    edx,edx
    0x2786784: xor    r8d,r8d
    0x2786787: mov    rdi,rbx
    0x278678a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278678f: lea    rdx,[rip+0x7865bd]        # 2f0cd53 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2c3>
    0x2786796: mov    rdi,rbx
    0x2786799: mov    esi,ebp
    0x278679b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27867a0: mov    rsi,QWORD PTR [rip+0x1382639]        # 3b08de0 <GameCore::Cache::Lua::IGameFalloutManager::lGetFalloutPreventsWork(lua_State*)+0x1382510>
    0x27867a7: lea    rcx,[rip+0x7865b0]        # 2f0cd5e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2ce>
    0x27867ae: xor    edx,edx
    0x27867b0: xor    r8d,r8d
    0x27867b3: mov    rdi,rbx
    0x27867b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27867bb: lea    rdx,[rip+0x78659d]        # 2f0cd5f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2cf>
    0x27867c2: mov    rdi,rbx
    0x27867c5: mov    esi,ebp
    0x27867c7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27867cc: mov    rsi,QWORD PTR [rip+0x1394ee5]        # 3b1b6b8 <GameCore::Cache::Lua::IGameFalloutManager::lGetFalloutDamageOverride(lua_State*)+0x1394d68>
    0x27867d3: lea    rcx,[rip+0x78659c]        # 2f0cd76 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2e6>
    0x27867da: xor    edx,edx
    0x27867dc: xor    r8d,r8d
    0x27867df: mov    rdi,rbx
    0x27867e2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27867e7: lea    rdx,[rip+0x786589]        # 2f0cd77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2e7>
    0x27867ee: mov    rdi,rbx
    0x27867f1: mov    esi,ebp
    0x27867f3: add    rsp,0x8
    0x27867f7: pop    rbx
    0x27867f8: pop    rbp
    0x27867f9: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2786740";
}
// XP2 pending 0x2786730
void GameCore::Cache::Lua::IGameFalloutManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2786730: jmp    1e662f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2786730";
}
// XP2 pending 0x2786ac0
const char * GameCore::Cache::Lua::IGameFalloutManager::GetTypeName() {
    /* XP2 assembly
    0x2786ac0: lea    rax,[rip+0x7862c9]        # 2f0cd90 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x300>
    0x2786ac7: ret
    */
    throw "TODO: reconstruct 0x2786ac0";
}
// XP2 pending 0x2786800
int32 GameCore::Cache::Lua::IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x2786800: push   r14
    0x2786802: push   rbx
    0x2786803: push   rax
    0x2786804: mov    rbx,rdi
    0x2786807: mov    esi,0x1
    0x278680c: mov    edx,0x1
    0x2786811: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2786816: mov    r14,rax
    0x2786819: lea    rsi,[rsp+0x4]
    0x278681e: mov    edx,0x2
    0x2786823: xor    ecx,ecx
    0x2786825: xor    r8d,r8d
    0x2786828: mov    rdi,rbx
    0x278682b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2786830: test   al,al
    0x2786832: je     278684b
    0x2786834: mov    esi,DWORD PTR [rsp+0x4]
    0x2786838: test   esi,esi
    0x278683a: js     278684b
    0x278683c: mov    rdi,r14
    0x278683f: call   1e63940 <GameCore::Cache::Game::Fallout::Manager::GetFalloutTurnsRemaining(int)@plt>
    0x2786844: mov    rdi,rbx
    0x2786847: mov    esi,eax
    0x2786849: jmp    2786853
    0x278684b: mov    esi,0xffffffff
    0x2786850: mov    rdi,rbx
    0x2786853: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2786858: mov    eax,0x1
    0x278685d: add    rsp,0x8
    0x2786861: pop    rbx
    0x2786862: pop    r14
    0x2786864: ret
    */
    throw "TODO: reconstruct 0x2786800";
}
// XP2 pending 0x2786870
int32 GameCore::Cache::Lua::IGameFalloutManager::lHasFallout(lua_State * L) {
    /* XP2 assembly
    0x2786870: push   r14
    0x2786872: push   rbx
    0x2786873: push   rax
    0x2786874: mov    rbx,rdi
    0x2786877: mov    esi,0x1
    0x278687c: mov    edx,0x1
    0x2786881: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2786886: mov    r14,rax
    0x2786889: lea    rsi,[rsp+0x4]
    0x278688e: mov    edx,0x2
    0x2786893: xor    ecx,ecx
    0x2786895: xor    r8d,r8d
    0x2786898: mov    rdi,rbx
    0x278689b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x27868a0: test   al,al
    0x27868a2: je     27868b9
    0x27868a4: mov    esi,DWORD PTR [rsp+0x4]
    0x27868a8: test   esi,esi
    0x27868aa: js     27868b9
    0x27868ac: mov    rdi,r14
    0x27868af: call   1f81b60 <GameCore::Cache::Game::Fallout::Manager::HasFallout(int)@plt>
    0x27868b4: movzx  esi,al
    0x27868b7: jmp    27868bb
    0x27868b9: xor    esi,esi
    0x27868bb: mov    rdi,rbx
    0x27868be: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27868c3: mov    eax,0x1
    0x27868c8: add    rsp,0x8
    0x27868cc: pop    rbx
    0x27868cd: pop    r14
    0x27868cf: ret
    */
    throw "TODO: reconstruct 0x2786870";
}
// XP2 pending 0x27868d0
int32 GameCore::Cache::Lua::IGameFalloutManager::lGetFalloutPreventsWork(lua_State * L) {
    /* XP2 assembly
    0x27868d0: push   r14
    0x27868d2: push   rbx
    0x27868d3: push   rax
    0x27868d4: mov    rbx,rdi
    0x27868d7: mov    esi,0x1
    0x27868dc: mov    edx,0x1
    0x27868e1: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27868e6: mov    r14,rax
    0x27868e9: lea    rsi,[rsp+0x4]
    0x27868ee: mov    edx,0x2
    0x27868f3: xor    ecx,ecx
    0x27868f5: xor    r8d,r8d
    0x27868f8: mov    rdi,rbx
    0x27868fb: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2786900: test   al,al
    0x2786902: je     2786919
    0x2786904: mov    esi,DWORD PTR [rsp+0x4]
    0x2786908: test   esi,esi
    0x278690a: js     2786919
    0x278690c: mov    rdi,r14
    0x278690f: call   1ec0f20 <GameCore::Cache::Game::Fallout::Manager::GetFalloutPreventsWork(int)@plt>
    0x2786914: movzx  esi,al
    0x2786917: jmp    278691b
    0x2786919: xor    esi,esi
    0x278691b: mov    rdi,rbx
    0x278691e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2786923: mov    eax,0x1
    0x2786928: add    rsp,0x8
    0x278692c: pop    rbx
    0x278692d: pop    r14
    0x278692f: ret
    */
    throw "TODO: reconstruct 0x27868d0";
}
// XP2 pending 0x2786950
int32 GameCore::Cache::Lua::IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
    /* XP2 assembly
    0x2786950: mov    rsi,QWORD PTR [rip+0x1390e81]        # 3b177d8 <GameCore::Cache::Game::Fallout::Manager::GetFalloutDamageOverride() const+0x1390d28>
    0x2786957: xor    edx,edx
    0x2786959: jmp    1f2e290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Fallout::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2786950";
}
#endif // XP2 scaffold
