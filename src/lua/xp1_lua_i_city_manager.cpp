
#if 0 // XP2 scaffold
// GameCore::Lua::XP1::ICityManager
// XP2 pending 0x2cea190
GameCore::Lua::XP1::ICityManager::ICityManager() {
    /* XP2 assembly
    0x2cea190: push   rbx
    0x2cea191: mov    rbx,rdi
    0x2cea194: call   1f36de0 <GameCore::Lua::ICityManager::ICityManager()@plt>
    0x2cea199: mov    rax,QWORD PTR [rip+0xe2c898]        # 3b16a38 <vtable for GameCore::Lua::XP1::ICityManager+0x23338>
    0x2cea1a0: add    rax,0x10
    0x2cea1a4: mov    QWORD PTR [rbx],rax
    0x2cea1a7: pop    rbx
    0x2cea1a8: ret
    */
    throw "TODO: reconstruct 0x2cea190";
}
// XP2 pending 0x2cea090
void GameCore::Lua::XP1::ICityManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2cea090: push   r15
    0x2cea092: push   r14
    0x2cea094: push   rbx
    0x2cea095: mov    r14,rdi
    0x2cea098: mov    r15,QWORD PTR [rip+0xe2c1a1]        # 3b16240 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::ms_pkInitializer-0xf0ea8>
    0x2cea09f: cmp    QWORD PTR [r15],0x0
    0x2cea0a3: jne    2cea0ed
    0x2cea0a5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cea0aa: lea    rdx,[rip+0x299019]        # 2f830ca <typeinfo name for GameCore::Lua::XP1::ICity+0x1a>
    0x2cea0b1: mov    edi,0x8
    0x2cea0b6: mov    ecx,0x17
    0x2cea0bb: mov    r8d,0x33
    0x2cea0c1: xor    r9d,r9d
    0x2cea0c4: mov    esi,eax
    0x2cea0c6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cea0cb: mov    rbx,rax
    0x2cea0ce: mov    QWORD PTR [rbx],0x0
    0x2cea0d5: mov    rdi,rbx
    0x2cea0d8: call   1f25400 <GameCore::Lua::XP1::ICityManager::ICityManager()@plt>
    0x2cea0dd: mov    rdi,QWORD PTR [r15]
    0x2cea0e0: mov    QWORD PTR [r15],rbx
    0x2cea0e3: test   rdi,rdi
    0x2cea0e6: je     2cea0ed
    0x2cea0e8: call   1e79f60 <operator delete(void*)@plt>
    0x2cea0ed: mov    rdi,r14
    0x2cea0f0: pop    rbx
    0x2cea0f1: pop    r14
    0x2cea0f3: pop    r15
    0x2cea0f5: jmp    1f30550 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cea090";
}
// XP2 pending 0x2cea100
void GameCore::Lua::XP1::ICityManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cea100: push   rbx
    0x2cea101: mov    rbx,rsi
    0x2cea104: call   1e50d30 <GameCore::Lua::ICityManager::RegisterMembers(lua_State*)@plt>
    0x2cea109: mov    rsi,QWORD PTR [rip+0xe20e18]        # 3b0af28 <GameCore::Lua::XP1::ICityManager::lGetFreeCityAt(lua_State*)+0xe20e08>
    0x2cea110: lea    rdx,[rip+0x299007]        # 2f8311e <typeinfo name for GameCore::Lua::XP1::ICity+0x6e>
    0x2cea117: mov    rdi,rbx
    0x2cea11a: pop    rbx
    0x2cea11b: jmp    1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cea100";
}
// XP2 pending 0x2cea120
int32 GameCore::Lua::XP1::ICityManager::lGetFreeCityAt(lua_State * L) {
    /* XP2 assembly
    0x2cea120: push   r15
    0x2cea122: push   r14
    0x2cea124: push   rbx
    0x2cea125: sub    rsp,0x10
    0x2cea129: mov    r14,rdi
    0x2cea12c: lea    r15,[rsp+0x8]
    0x2cea131: mov    rdi,r15
    0x2cea134: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cea139: xor    ebx,ebx
    0x2cea13b: mov    edx,0x1
    0x2cea140: xor    ecx,ecx
    0x2cea142: xor    r8d,r8d
    0x2cea145: mov    rdi,r14
    0x2cea148: mov    rsi,r15
    0x2cea14b: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cea150: test   al,al
    0x2cea152: je     2cea176
    0x2cea154: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x2cea159: lea    rsi,[rsp+0x8]
    0x2cea15e: mov    rdi,rax
    0x2cea161: call   1fa18b0 <GameCore::FreeCities::Manager::GetFreeCityAt(GameCore::PlotCoord const&) const@plt>
    0x2cea166: mov    rdi,r14
    0x2cea169: mov    rsi,rax
    0x2cea16c: call   1e15be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::Push(lua_State*, GameCore::FreeCities::Instance*)@plt>
    0x2cea171: mov    ebx,0x1
    0x2cea176: mov    eax,ebx
    0x2cea178: add    rsp,0x10
    0x2cea17c: pop    rbx
    0x2cea17d: pop    r14
    0x2cea17f: pop    r15
    0x2cea181: ret
    */
    throw "TODO: reconstruct 0x2cea120";
}
#endif // XP2 scaffold
