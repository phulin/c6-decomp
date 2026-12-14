
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityCitizens
// XP2 pending 0x27768f0
GameCore::Cache::Lua::ICityCitizens::ICityCitizens() {
    /* XP2 assembly
    0x27768f0: mov    rax,QWORD PTR [rip+0x139bdd9]        # 3b126d0 <vtable for GameCore::Cache::Lua::ICityCitizens+0x5c4f0>
    0x27768f7: add    rax,0x10
    0x27768fb: mov    QWORD PTR [rdi],rax
    0x27768fe: ret
    */
    throw "TODO: reconstruct 0x27768f0";
}
// XP2 pending 0x2776740
void GameCore::Cache::Lua::ICityCitizens::Register(lua_State * L) {
    /* XP2 assembly
    0x2776740: push   r14
    0x2776742: push   rbx
    0x2776743: push   rax
    0x2776744: mov    r14,QWORD PTR [rip+0x13a1f65]        # 3b186b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::ms_pkInitializer-0xea2e0>
    0x277674b: cmp    QWORD PTR [r14],0x0
    0x277674f: je     2776759
    0x2776751: add    rsp,0x8
    0x2776755: pop    rbx
    0x2776756: pop    r14
    0x2776758: ret
    0x2776759: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277675e: lea    rdx,[rip+0x793fee]        # 2f0a753 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0x53>
    0x2776765: mov    edi,0x8
    0x277676a: mov    ecx,0x1c
    0x277676f: mov    r8d,0x33
    0x2776775: xor    r9d,r9d
    0x2776778: mov    esi,eax
    0x277677a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277677f: mov    rbx,rax
    0x2776782: mov    QWORD PTR [rbx],0x0
    0x2776789: mov    rdi,rbx
    0x277678c: call   1e3a0f0 <GameCore::Cache::Lua::ICityCitizens::ICityCitizens()@plt>
    0x2776791: mov    rdi,QWORD PTR [r14]
    0x2776794: mov    QWORD PTR [r14],rbx
    0x2776797: test   rdi,rdi
    0x277679a: je     2776751
    0x277679c: add    rsp,0x8
    0x27767a0: pop    rbx
    0x27767a1: pop    r14
    0x27767a3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2776740";
}
// XP2 pending 0x27767c0
void GameCore::Cache::Lua::ICityCitizens::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27767c0: push   rbp
    0x27767c1: push   rbx
    0x27767c2: push   rax
    0x27767c3: mov    ebp,edx
    0x27767c5: mov    rbx,rsi
    0x27767c8: mov    rsi,QWORD PTR [rip+0x13a5fc1]        # 3b1c790 <GameCore::Cache::Lua::ICityCitizens::lIsPlotWorked(lua_State*)+0x13a5f30>
    0x27767cf: lea    rcx,[rip+0x793fd7]        # 2f0a7ad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0xad>
    0x27767d6: xor    edx,edx
    0x27767d8: xor    r8d,r8d
    0x27767db: mov    rdi,rbx
    0x27767de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27767e3: lea    rdx,[rip+0x793fc4]        # 2f0a7ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0xae>
    0x27767ea: mov    rdi,rbx
    0x27767ed: mov    esi,ebp
    0x27767ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27767f4: mov    rsi,QWORD PTR [rip+0x139bded]        # 3b125e8 <GameCore::Cache::Lua::ICityCitizens::lIsFavoredYield(lua_State*)+0x139bcd8>
    0x27767fb: lea    rcx,[rip+0x793fb9]        # 2f0a7bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0xbb>
    0x2776802: xor    edx,edx
    0x2776804: xor    r8d,r8d
    0x2776807: mov    rdi,rbx
    0x277680a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277680f: lea    rdx,[rip+0x793fa6]        # 2f0a7bc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0xbc>
    0x2776816: mov    rdi,rbx
    0x2776819: mov    esi,ebp
    0x277681b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776820: mov    rsi,QWORD PTR [rip+0x13a2e21]        # 3b19648 <GameCore::Cache::Lua::ICityCitizens::lIsDisfavoredYield(lua_State*)+0x13a2d28>
    0x2776827: lea    rcx,[rip+0x793f9d]        # 2f0a7cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0xcb>
    0x277682e: xor    edx,edx
    0x2776830: xor    r8d,r8d
    0x2776833: mov    rdi,rbx
    0x2776836: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277683b: lea    rdx,[rip+0x793f8a]        # 2f0a7cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>+0xcc>
    0x2776842: mov    rdi,rbx
    0x2776845: mov    esi,ebp
    0x2776847: add    rsp,0x8
    0x277684b: pop    rbx
    0x277684c: pop    rbp
    0x277684d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27767c0";
}
// XP2 pending 0x27767b0
void GameCore::Cache::Lua::ICityCitizens::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27767b0: jmp    1f49c60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27767b0";
}
// XP2 pending 0x2773e40
const char * GameCore::Cache::Lua::ICityCitizens::GetTypeName() {
    /* XP2 assembly
    0x2773e40: lea    rax,[rip+0x79617e]        # 2f09fc5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2b5>
    0x2773e47: ret
    */
    throw "TODO: reconstruct 0x2773e40";
}
// XP2 pending 0x2776860
int32 GameCore::Cache::Lua::ICityCitizens::lIsPlotWorked(lua_State * L) {
    /* XP2 assembly
    0x2776860: push   rbp
    0x2776861: push   r14
    0x2776863: push   rbx
    0x2776864: sub    rsp,0x10
    0x2776868: mov    r14,rdi
    0x277686b: mov    esi,0x2
    0x2776870: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2776875: mov    ebp,eax
    0x2776877: mov    esi,0x3
    0x277687c: mov    rdi,r14
    0x277687f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2776884: mov    ebx,eax
    0x2776886: lea    rdi,[rsp+0x8]
    0x277688b: mov    esi,ebp
    0x277688d: mov    edx,ebx
    0x277688f: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2776894: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2776899: mov    rcx,QWORD PTR [rax]
    0x277689c: mov    rdi,rax
    0x277689f: mov    esi,ebp
    0x27768a1: mov    edx,ebx
    0x27768a3: call   QWORD PTR [rcx+0x68]
    0x27768a6: test   rax,rax
    0x27768a9: je     27768dc
    0x27768ab: mov    ebp,0x1
    0x27768b0: mov    esi,0x1
    0x27768b5: mov    edx,0x1
    0x27768ba: mov    rdi,r14
    0x27768bd: call   1f33e60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::GetInstance(lua_State*, int, bool)@plt>
    0x27768c2: lea    rsi,[rsp+0x8]
    0x27768c7: mov    rdi,rax
    0x27768ca: call   1e6b6f0 <GameCore::Cache::City::Citizens::IsPlotWorked(GameCore::PlotCoord const&) const@plt>
    0x27768cf: movzx  esi,al
    0x27768d2: mov    rdi,r14
    0x27768d5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27768da: jmp    27768de
    0x27768dc: xor    ebp,ebp
    0x27768de: mov    eax,ebp
    0x27768e0: add    rsp,0x10
    0x27768e4: pop    rbx
    0x27768e5: pop    r14
    0x27768e7: pop    rbp
    0x27768e8: ret
    */
    throw "TODO: reconstruct 0x2776860";
}
// XP2 pending 0x2776910
int32 GameCore::Cache::Lua::ICityCitizens::lIsFavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2776910: mov    rsi,QWORD PTR [rip+0x1397769]        # 3b0e080 <GameCore::Cache::City::Citizens::IsFavoredYield(GameCore::YieldTypes) const+0x13fda30>
    0x2776917: xor    edx,edx
    0x2776919: jmp    1fac3a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2776910";
}
// XP2 pending 0x2776920
int32 GameCore::Cache::Lua::ICityCitizens::lIsDisfavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2776920: mov    rsi,QWORD PTR [rip+0x138f909]        # 3b06230 <GameCore::Cache::City::Citizens::IsDisfavoredYield(GameCore::YieldTypes) const+0x13f5ba0>
    0x2776927: xor    edx,edx
    0x2776929: jmp    1fac3a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2776920";
}
#endif // XP2 scaffold
