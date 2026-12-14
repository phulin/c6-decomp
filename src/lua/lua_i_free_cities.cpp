
#if 0 // XP2 scaffold
// GameCore::Lua::IFreeCities
// XP2 pending 0x2cb2330
void GameCore::Lua::IFreeCities::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cb2330: push   rbp
    0x2cb2331: push   rbx
    0x2cb2332: push   rax
    0x2cb2333: mov    ebp,esi
    0x2cb2335: mov    rbx,rdi
    0x2cb2338: mov    rsi,QWORD PTR [rip+0xe54f31]        # 3b07270 <GameCore::Lua::IFreeCities::lGetIndex(lua_State*)+0xe54d70>
    0x2cb233f: lea    rcx,[rip+0x2ccae3]        # 2f7ee29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x109>
    0x2cb2346: xor    edx,edx
    0x2cb2348: xor    r8d,r8d
    0x2cb234b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb2350: lea    rdx,[rip+0x2ccad3]        # 2f7ee2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x10a>
    0x2cb2357: mov    rdi,rbx
    0x2cb235a: mov    esi,ebp
    0x2cb235c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb2361: mov    rsi,QWORD PTR [rip+0xe67330]        # 3b19698 <GameCore::Lua::IFreeCities::lGetLocation(lua_State*)+0xe67248>
    0x2cb2368: lea    rcx,[rip+0x257a4e]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x2cb236f: xor    edx,edx
    0x2cb2371: xor    r8d,r8d
    0x2cb2374: mov    rdi,rbx
    0x2cb2377: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb237c: lea    rdx,[rip+0x257a3b]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x2cb2383: mov    rdi,rbx
    0x2cb2386: mov    esi,ebp
    0x2cb2388: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb238d: mov    rsi,QWORD PTR [rip+0xe60fac]        # 3b13340 <GameCore::Lua::IFreeCities::lGetX(lua_State*)+0xe60e30>
    0x2cb2394: lea    rcx,[rip+0x257a16]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2cb239b: xor    edx,edx
    0x2cb239d: xor    r8d,r8d
    0x2cb23a0: mov    rdi,rbx
    0x2cb23a3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb23a8: lea    rdx,[rip+0x257a03]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x2cb23af: mov    rdi,rbx
    0x2cb23b2: mov    esi,ebp
    0x2cb23b4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb23b9: mov    rsi,QWORD PTR [rip+0xe6f370]        # 3b21730 <GameCore::Lua::IFreeCities::lGetY(lua_State*)+0xe6f210>
    0x2cb23c0: lea    rcx,[rip+0x2579f0]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2cb23c7: xor    edx,edx
    0x2cb23c9: xor    r8d,r8d
    0x2cb23cc: mov    rdi,rbx
    0x2cb23cf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb23d4: lea    rdx,[rip+0x2579dd]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x2cb23db: mov    rdi,rbx
    0x2cb23de: mov    esi,ebp
    0x2cb23e0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb23e5: mov    rsi,QWORD PTR [rip+0xe6f7dc]        # 3b21bc8 <GameCore::Lua::IFreeCities::lGetPlot(lua_State*)+0xe6f748>
    0x2cb23ec: lea    rcx,[rip+0x2c8d24]        # 2f7b117 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x347>
    0x2cb23f3: xor    edx,edx
    0x2cb23f5: xor    r8d,r8d
    0x2cb23f8: mov    rdi,rbx
    0x2cb23fb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb2400: lea    rdx,[rip+0x2c8d11]        # 2f7b118 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x348>
    0x2cb2407: mov    rdi,rbx
    0x2cb240a: mov    esi,ebp
    0x2cb240c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb2411: mov    rsi,QWORD PTR [rip+0xe59fc0]        # 3b0c3d8 <GameCore::Lua::IFreeCities::lGetUrbanDefenses(lua_State*)+0xe59ea8>
    0x2cb2418: lea    rcx,[rip+0x2cca14]        # 2f7ee33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x113>
    0x2cb241f: xor    edx,edx
    0x2cb2421: xor    r8d,r8d
    0x2cb2424: mov    rdi,rbx
    0x2cb2427: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb242c: lea    rdx,[rip+0x2cca01]        # 2f7ee34 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x114>
    0x2cb2433: mov    rdi,rbx
    0x2cb2436: mov    esi,ebp
    0x2cb2438: add    rsp,0x8
    0x2cb243c: pop    rbx
    0x2cb243d: pop    rbp
    0x2cb243e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb2330";
}
// XP2 pending 0x2cb24f0
void GameCore::Lua::IFreeCities::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cb24f0: jmp    1eaeec0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb24f0";
}
// XP2 pending 0x2cb2710
const char * GameCore::Lua::IFreeCities::GetTypeName() {
    /* XP2 assembly
    0x2cb2710: lea    rax,[rip+0x2a0a45]        # 2f5315c <typeinfo name for GameCore::Game::Stats+0xcc>
    0x2cb2717: ret
    */
    throw "TODO: reconstruct 0x2cb2710";
}
// XP2 pending 0x2cb2500
int32 GameCore::Lua::IFreeCities::lGetIndex(lua_State * L) {
    /* XP2 assembly
    0x2cb2500: mov    rsi,QWORD PTR [rip+0xe567c1]        # 3b08cc8 <GameCore::FreeCities::Instance::GetIndex() const+0xe56638>
    0x2cb2507: xor    edx,edx
    0x2cb2509: jmp    1f8ddd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb2500";
}
// XP2 pending 0x2cb2450
int32 GameCore::Lua::IFreeCities::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2cb2450: push   rbx
    0x2cb2451: mov    rbx,rdi
    0x2cb2454: mov    esi,0x1
    0x2cb2459: mov    edx,0x1
    0x2cb245e: call   1ea9a50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb2463: mov    rdi,rax
    0x2cb2466: call   1f1dba0 <GameCore::FreeCities::Instance::GetLocation() const@plt>
    0x2cb246b: mov    rdi,rbx
    0x2cb246e: mov    rsi,rax
    0x2cb2471: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2cb2476: mov    eax,0x1
    0x2cb247b: pop    rbx
    0x2cb247c: ret
    */
    throw "TODO: reconstruct 0x2cb2450";
}
// XP2 pending 0x2cb2510
int32 GameCore::Lua::IFreeCities::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2cb2510: mov    rsi,QWORD PTR [rip+0xe63011]        # 3b15528 <GameCore::FreeCities::Instance::GetX() const+0xe62e88>
    0x2cb2517: xor    edx,edx
    0x2cb2519: jmp    1f8ddd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb2510";
}
// XP2 pending 0x2cb2520
int32 GameCore::Lua::IFreeCities::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2cb2520: mov    rsi,QWORD PTR [rip+0xe57d61]        # 3b0a288 <GameCore::FreeCities::Instance::GetY() const+0xe57bd8>
    0x2cb2527: xor    edx,edx
    0x2cb2529: jmp    1f8ddd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb2520";
}
// XP2 pending 0x2cb2480
int32 GameCore::Lua::IFreeCities::lGetPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb2480: push   rbp
    0x2cb2481: push   r15
    0x2cb2483: push   r14
    0x2cb2485: push   r12
    0x2cb2487: push   rbx
    0x2cb2488: mov    r15,rdi
    0x2cb248b: mov    r14d,0x1
    0x2cb2491: mov    esi,0x1
    0x2cb2496: mov    edx,0x1
    0x2cb249b: call   1ea9a50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb24a0: mov    rbp,rax
    0x2cb24a3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cb24a8: mov    rbx,rax
    0x2cb24ab: mov    rax,QWORD PTR [rbx]
    0x2cb24ae: mov    r12,QWORD PTR [rax+0x78]
    0x2cb24b2: mov    rdi,rbp
    0x2cb24b5: call   1f1dba0 <GameCore::FreeCities::Instance::GetLocation() const@plt>
    0x2cb24ba: mov    rdi,rbx
    0x2cb24bd: mov    rsi,rax
    0x2cb24c0: call   r12
    0x2cb24c3: test   rax,rax
    0x2cb24c6: je     2cb24d5
    0x2cb24c8: mov    rdi,r15
    0x2cb24cb: mov    rsi,rax
    0x2cb24ce: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cb24d3: jmp    2cb24d8
    0x2cb24d5: xor    r14d,r14d
    0x2cb24d8: mov    eax,r14d
    0x2cb24db: pop    rbx
    0x2cb24dc: pop    r12
    0x2cb24de: pop    r14
    0x2cb24e0: pop    r15
    0x2cb24e2: pop    rbp
    0x2cb24e3: ret
    */
    throw "TODO: reconstruct 0x2cb2480";
}
// XP2 pending 0x2cb2530
int32 GameCore::Lua::IFreeCities::lGetUrbanDefenses(lua_State * L) {
    /* XP2 assembly
    0x2cb2530: mov    rsi,QWORD PTR [rip+0xe5cf29]        # 3b0f460 <GameCore::FreeCities::Instance::GetUrbanDefenses() const+0x19a7c00>
    0x2cb2537: xor    edx,edx
    0x2cb2539: jmp    1eb4ee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb2530";
}
#endif // XP2 scaffold
