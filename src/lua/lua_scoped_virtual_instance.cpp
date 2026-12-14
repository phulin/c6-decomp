
#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>
// XP2 pending 0x2773570
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::Push(lua_State * L, GameCore::Cache::AI::CityBuild * pkType) {
    /* XP2 assembly
    0x2773570: push   rbp
    0x2773571: push   r15
    0x2773573: push   r14
    0x2773575: push   rbx
    0x2773576: push   rax
    0x2773577: mov    r14,rsi
    0x277357a: mov    rbx,rdi
    0x277357d: test   r14,r14
    0x2773580: je     27737ca
    0x2773586: call   1f578c0 <GameCore::Cache::Lua::IAiCityBuild::GetTypeName()@plt>
    0x277358b: mov    rdi,rbx
    0x277358e: mov    rsi,rax
    0x2773591: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2773596: mov    esi,0xffffffff
    0x277359b: mov    rdi,rbx
    0x277359e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27735a3: test   eax,eax
    0x27735a5: je     27736ad
    0x27735ab: mov    esi,0x1
    0x27735b0: mov    rdi,rbx
    0x27735b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27735b8: xor    esi,esi
    0x27735ba: xor    edx,edx
    0x27735bc: mov    rdi,rbx
    0x27735bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27735c4: lea    rsi,[rip+0x7964c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27735cb: mov    rdi,rbx
    0x27735ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27735d3: xor    esi,esi
    0x27735d5: xor    edx,edx
    0x27735d7: mov    rdi,rbx
    0x27735da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27735df: xor    esi,esi
    0x27735e1: xor    edx,edx
    0x27735e3: mov    rdi,rbx
    0x27735e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27735eb: lea    rsi,[rip+0x7964ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27735f2: mov    rdi,rbx
    0x27735f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27735fa: lea    rsi,[rip+0x7f284d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2773601: mov    rdi,rbx
    0x2773604: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773609: mov    esi,0xfffffffd
    0x277360e: mov    rdi,rbx
    0x2773611: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2773616: mov    esi,0xfffffffe
    0x277361b: mov    rdi,rbx
    0x277361e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2773623: mov    esi,0xfffffffd
    0x2773628: mov    rdi,rbx
    0x277362b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2773630: lea    rsi,[rip+0x801fed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2773637: mov    rdi,rbx
    0x277363a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277363f: call   1f578c0 <GameCore::Cache::Lua::IAiCityBuild::GetTypeName()@plt>
    0x2773644: mov    rdi,rbx
    0x2773647: mov    rsi,rax
    0x277364a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277364f: mov    esi,0xfffffffd
    0x2773654: mov    rdi,rbx
    0x2773657: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277365c: mov    esi,0xffffffff
    0x2773661: mov    rdi,rbx
    0x2773664: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2773669: call   1f578c0 <GameCore::Cache::Lua::IAiCityBuild::GetTypeName()@plt>
    0x277366e: mov    rdi,rbx
    0x2773671: mov    rsi,rax
    0x2773674: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2773679: mov    rbp,QWORD PTR [rip+0x13ac568]        # 3b1fbe8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::ms_pkInitializer-0xe2d18>
    0x2773680: cmp    QWORD PTR [rbp+0x0],0x0
    0x2773685: jne    277368f
    0x2773687: mov    rdi,rbx
    0x277368a: call   1f78c50 <GameCore::Cache::Lua::IAiCityBuild::Register(lua_State*)@plt>
    0x277368f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2773693: mov    rax,QWORD PTR [rbp+0x0]
    0x2773697: mov    r15,QWORD PTR [rax]
    0x277369a: mov    rdi,rbx
    0x277369d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27736a2: mov    rdi,rbp
    0x27736a5: mov    rsi,rbx
    0x27736a8: mov    edx,eax
    0x27736aa: call   r15
    0x27736ad: mov    rdi,rbx
    0x27736b0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27736b5: mov    r15d,eax
    0x27736b8: lea    rsi,[rip+0x7963d4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27736bf: mov    rdi,rbx
    0x27736c2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27736c7: mov    esi,0xfffffffe
    0x27736cc: mov    rdi,rbx
    0x27736cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27736d4: mov    rdi,rbx
    0x27736d7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27736dc: mov    ebp,eax
    0x27736de: mov    rdi,rbx
    0x27736e1: mov    rsi,r14
    0x27736e4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27736e9: mov    esi,0xfffffffe
    0x27736ee: mov    rdi,rbx
    0x27736f1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27736f6: mov    esi,0xffffffff
    0x27736fb: mov    rdi,rbx
    0x27736fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2773703: test   eax,eax
    0x2773705: je     27737ab
    0x277370b: mov    esi,0x1
    0x2773710: mov    rdi,rbx
    0x2773713: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2773718: xor    esi,esi
    0x277371a: mov    edx,0x1
    0x277371f: mov    rdi,rbx
    0x2773722: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2773727: mov    rdi,rbx
    0x277372a: mov    rsi,r14
    0x277372d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773732: lea    rdx,[rip+0x795bd4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2773739: mov    esi,0xfffffffe
    0x277373e: mov    rdi,rbx
    0x2773741: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2773746: xor    esi,esi
    0x2773748: mov    edx,0x1
    0x277374d: mov    rdi,rbx
    0x2773750: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2773755: lea    rsi,[rip+0x79634a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x277375c: mov    rdi,rbx
    0x277375f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773764: mov    rdi,rbx
    0x2773767: mov    esi,r15d
    0x277376a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277376f: mov    esi,0xfffffffd
    0x2773774: mov    rdi,rbx
    0x2773777: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277377c: mov    esi,0xfffffffe
    0x2773781: mov    rdi,rbx
    0x2773784: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2773789: mov    rdi,rbx
    0x277378c: mov    rsi,r14
    0x277378f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773794: mov    esi,0xfffffffe
    0x2773799: mov    rdi,rbx
    0x277379c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27737a1: mov    rdi,rbx
    0x27737a4: mov    esi,ebp
    0x27737a6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27737ab: mov    rdi,rbx
    0x27737ae: mov    esi,ebp
    0x27737b0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27737b5: mov    rdi,rbx
    0x27737b8: mov    esi,r15d
    0x27737bb: add    rsp,0x8
    0x27737bf: pop    rbx
    0x27737c0: pop    r14
    0x27737c2: pop    r15
    0x27737c4: pop    rbp
    0x27737c5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27737ca: mov    rdi,rbx
    0x27737cd: add    rsp,0x8
    0x27737d1: pop    rbx
    0x27737d2: pop    r14
    0x27737d4: pop    r15
    0x27737d6: pop    rbp
    0x27737d7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2773570";
}
// XP2 pending 0x276d560
GameCore::Cache::AI::CityBuild * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x276d560: push   rbp
    0x276d561: push   r15
    0x276d563: push   r14
    0x276d565: push   r13
    0x276d567: push   r12
    0x276d569: push   rbx
    0x276d56a: push   rax
    0x276d56b: mov    r14d,edx
    0x276d56e: mov    ebp,esi
    0x276d570: mov    rbx,rdi
    0x276d573: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276d578: mov    r15d,eax
    0x276d57b: call   1f578c0 <GameCore::Cache::Lua::IAiCityBuild::GetTypeName()@plt>
    0x276d580: mov    rdi,rbx
    0x276d583: mov    esi,ebp
    0x276d585: mov    rdx,rax
    0x276d588: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x276d58d: test   al,al
    0x276d58f: je     276d5df
    0x276d591: mov    rdi,rbx
    0x276d594: mov    esi,ebp
    0x276d596: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276d59b: mov    r13b,0x1
    0x276d59e: cmp    eax,0x5
    0x276d5a1: jne    276d61f
    0x276d5a3: lea    rdx,[rip+0x79bd63]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x276d5aa: mov    rdi,rbx
    0x276d5ad: mov    esi,ebp
    0x276d5af: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x276d5b4: mov    esi,0xffffffff
    0x276d5b9: mov    rdi,rbx
    0x276d5bc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276d5c1: cmp    eax,0x2
    0x276d5c4: jne    276d61f
    0x276d5c6: mov    esi,0xffffffff
    0x276d5cb: mov    rdi,rbx
    0x276d5ce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x276d5d3: mov    r12,rax
    0x276d5d6: test   r12,r12
    0x276d5d9: sete   r13b
    0x276d5dd: jmp    276d622
    0x276d5df: mov    r13b,0x1
    0x276d5e2: xor    r12d,r12d
    0x276d5e5: test   r13b,r13b
    0x276d5e8: je     276d60d
    0x276d5ea: test   r14b,r14b
    0x276d5ed: je     276d60d
    0x276d5ef: cmp    ebp,0x1
    0x276d5f2: jne    276d605
    0x276d5f4: lea    rsi,[rip+0x79bd1d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x276d5fb: xor    eax,eax
    0x276d5fd: mov    rdi,rbx
    0x276d600: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x276d605: mov    rdi,rbx
    0x276d608: call   1e82980 <GameCore::Cache::Lua::IAiCityBuild::HandleMissingInstance(lua_State*)@plt>
    0x276d60d: mov    rax,r12
    0x276d610: add    rsp,0x8
    0x276d614: pop    rbx
    0x276d615: pop    r12
    0x276d617: pop    r13
    0x276d619: pop    r14
    0x276d61b: pop    r15
    0x276d61d: pop    rbp
    0x276d61e: ret
    0x276d61f: xor    r12d,r12d
    0x276d622: mov    rdi,rbx
    0x276d625: mov    esi,r15d
    0x276d628: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x276d62d: test   r13b,r13b
    0x276d630: jne    276d5ea
    0x276d632: jmp    276d60d
    */
    throw "TODO: reconstruct 0x276d560";
}
// XP2 pending 0x276d540
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276d540: lea    rsi,[rip+0x79bdad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x276d547: xor    eax,eax
    0x276d549: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x276d540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>
// XP2 pending 0x279c360
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::Push(lua_State * L, GameCore::Cache::AI::Diplomatic * pkType) {
    /* XP2 assembly
    0x279c360: push   rbp
    0x279c361: push   r15
    0x279c363: push   r14
    0x279c365: push   rbx
    0x279c366: push   rax
    0x279c367: mov    r14,rsi
    0x279c36a: mov    rbx,rdi
    0x279c36d: test   r14,r14
    0x279c370: je     279c5ba
    0x279c376: call   1ed0a80 <GameCore::Cache::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x279c37b: mov    rdi,rbx
    0x279c37e: mov    rsi,rax
    0x279c381: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279c386: mov    esi,0xffffffff
    0x279c38b: mov    rdi,rbx
    0x279c38e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c393: test   eax,eax
    0x279c395: je     279c49d
    0x279c39b: mov    esi,0x1
    0x279c3a0: mov    rdi,rbx
    0x279c3a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c3a8: xor    esi,esi
    0x279c3aa: xor    edx,edx
    0x279c3ac: mov    rdi,rbx
    0x279c3af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c3b4: lea    rsi,[rip+0x76d6d8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c3bb: mov    rdi,rbx
    0x279c3be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c3c3: xor    esi,esi
    0x279c3c5: xor    edx,edx
    0x279c3c7: mov    rdi,rbx
    0x279c3ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c3cf: xor    esi,esi
    0x279c3d1: xor    edx,edx
    0x279c3d3: mov    rdi,rbx
    0x279c3d6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c3db: lea    rsi,[rip+0x76d6bd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279c3e2: mov    rdi,rbx
    0x279c3e5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c3ea: lea    rsi,[rip+0x7c9a5d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279c3f1: mov    rdi,rbx
    0x279c3f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c3f9: mov    esi,0xfffffffd
    0x279c3fe: mov    rdi,rbx
    0x279c401: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c406: mov    esi,0xfffffffe
    0x279c40b: mov    rdi,rbx
    0x279c40e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c413: mov    esi,0xfffffffd
    0x279c418: mov    rdi,rbx
    0x279c41b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c420: lea    rsi,[rip+0x7d91fd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279c427: mov    rdi,rbx
    0x279c42a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c42f: call   1ed0a80 <GameCore::Cache::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x279c434: mov    rdi,rbx
    0x279c437: mov    rsi,rax
    0x279c43a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c43f: mov    esi,0xfffffffd
    0x279c444: mov    rdi,rbx
    0x279c447: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c44c: mov    esi,0xffffffff
    0x279c451: mov    rdi,rbx
    0x279c454: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c459: call   1ed0a80 <GameCore::Cache::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x279c45e: mov    rdi,rbx
    0x279c461: mov    rsi,rax
    0x279c464: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279c469: mov    rbp,QWORD PTR [rip+0x1375f30]        # 3b123a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::ms_pkInitializer-0xf0570>
    0x279c470: cmp    QWORD PTR [rbp+0x0],0x0
    0x279c475: jne    279c47f
    0x279c477: mov    rdi,rbx
    0x279c47a: call   1eee2c0 <GameCore::Cache::Lua::IAiDiplomacy::Register(lua_State*)@plt>
    0x279c47f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279c483: mov    rax,QWORD PTR [rbp+0x0]
    0x279c487: mov    r15,QWORD PTR [rax]
    0x279c48a: mov    rdi,rbx
    0x279c48d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c492: mov    rdi,rbp
    0x279c495: mov    rsi,rbx
    0x279c498: mov    edx,eax
    0x279c49a: call   r15
    0x279c49d: mov    rdi,rbx
    0x279c4a0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c4a5: mov    r15d,eax
    0x279c4a8: lea    rsi,[rip+0x76d5e4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c4af: mov    rdi,rbx
    0x279c4b2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c4b7: mov    esi,0xfffffffe
    0x279c4bc: mov    rdi,rbx
    0x279c4bf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c4c4: mov    rdi,rbx
    0x279c4c7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c4cc: mov    ebp,eax
    0x279c4ce: mov    rdi,rbx
    0x279c4d1: mov    rsi,r14
    0x279c4d4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c4d9: mov    esi,0xfffffffe
    0x279c4de: mov    rdi,rbx
    0x279c4e1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c4e6: mov    esi,0xffffffff
    0x279c4eb: mov    rdi,rbx
    0x279c4ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c4f3: test   eax,eax
    0x279c4f5: je     279c59b
    0x279c4fb: mov    esi,0x1
    0x279c500: mov    rdi,rbx
    0x279c503: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c508: xor    esi,esi
    0x279c50a: mov    edx,0x1
    0x279c50f: mov    rdi,rbx
    0x279c512: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c517: mov    rdi,rbx
    0x279c51a: mov    rsi,r14
    0x279c51d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c522: lea    rdx,[rip+0x76cde4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279c529: mov    esi,0xfffffffe
    0x279c52e: mov    rdi,rbx
    0x279c531: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279c536: xor    esi,esi
    0x279c538: mov    edx,0x1
    0x279c53d: mov    rdi,rbx
    0x279c540: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c545: lea    rsi,[rip+0x76d55a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279c54c: mov    rdi,rbx
    0x279c54f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c554: mov    rdi,rbx
    0x279c557: mov    esi,r15d
    0x279c55a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c55f: mov    esi,0xfffffffd
    0x279c564: mov    rdi,rbx
    0x279c567: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c56c: mov    esi,0xfffffffe
    0x279c571: mov    rdi,rbx
    0x279c574: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c579: mov    rdi,rbx
    0x279c57c: mov    rsi,r14
    0x279c57f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c584: mov    esi,0xfffffffe
    0x279c589: mov    rdi,rbx
    0x279c58c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c591: mov    rdi,rbx
    0x279c594: mov    esi,ebp
    0x279c596: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c59b: mov    rdi,rbx
    0x279c59e: mov    esi,ebp
    0x279c5a0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c5a5: mov    rdi,rbx
    0x279c5a8: mov    esi,r15d
    0x279c5ab: add    rsp,0x8
    0x279c5af: pop    rbx
    0x279c5b0: pop    r14
    0x279c5b2: pop    r15
    0x279c5b4: pop    rbp
    0x279c5b5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c5ba: mov    rdi,rbx
    0x279c5bd: add    rsp,0x8
    0x279c5c1: pop    rbx
    0x279c5c2: pop    r14
    0x279c5c4: pop    r15
    0x279c5c6: pop    rbp
    0x279c5c7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279c360";
}
// XP2 pending 0x276e3d0
GameCore::Cache::AI::Diplomatic * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x276e3d0: push   rbp
    0x276e3d1: push   r15
    0x276e3d3: push   r14
    0x276e3d5: push   r13
    0x276e3d7: push   r12
    0x276e3d9: push   rbx
    0x276e3da: push   rax
    0x276e3db: mov    r14d,edx
    0x276e3de: mov    ebp,esi
    0x276e3e0: mov    rbx,rdi
    0x276e3e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276e3e8: mov    r15d,eax
    0x276e3eb: call   1ed0a80 <GameCore::Cache::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x276e3f0: mov    rdi,rbx
    0x276e3f3: mov    esi,ebp
    0x276e3f5: mov    rdx,rax
    0x276e3f8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x276e3fd: test   al,al
    0x276e3ff: je     276e44f
    0x276e401: mov    rdi,rbx
    0x276e404: mov    esi,ebp
    0x276e406: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276e40b: mov    r13b,0x1
    0x276e40e: cmp    eax,0x5
    0x276e411: jne    276e48f
    0x276e413: lea    rdx,[rip+0x79aef3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x276e41a: mov    rdi,rbx
    0x276e41d: mov    esi,ebp
    0x276e41f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x276e424: mov    esi,0xffffffff
    0x276e429: mov    rdi,rbx
    0x276e42c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276e431: cmp    eax,0x2
    0x276e434: jne    276e48f
    0x276e436: mov    esi,0xffffffff
    0x276e43b: mov    rdi,rbx
    0x276e43e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x276e443: mov    r12,rax
    0x276e446: test   r12,r12
    0x276e449: sete   r13b
    0x276e44d: jmp    276e492
    0x276e44f: mov    r13b,0x1
    0x276e452: xor    r12d,r12d
    0x276e455: test   r13b,r13b
    0x276e458: je     276e47d
    0x276e45a: test   r14b,r14b
    0x276e45d: je     276e47d
    0x276e45f: cmp    ebp,0x1
    0x276e462: jne    276e475
    0x276e464: lea    rsi,[rip+0x79aead]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x276e46b: xor    eax,eax
    0x276e46d: mov    rdi,rbx
    0x276e470: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x276e475: mov    rdi,rbx
    0x276e478: call   1f3db20 <GameCore::Cache::Lua::IAiDiplomacy::HandleMissingInstance(lua_State*)@plt>
    0x276e47d: mov    rax,r12
    0x276e480: add    rsp,0x8
    0x276e484: pop    rbx
    0x276e485: pop    r12
    0x276e487: pop    r13
    0x276e489: pop    r14
    0x276e48b: pop    r15
    0x276e48d: pop    rbp
    0x276e48e: ret
    0x276e48f: xor    r12d,r12d
    0x276e492: mov    rdi,rbx
    0x276e495: mov    esi,r15d
    0x276e498: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x276e49d: test   r13b,r13b
    0x276e4a0: jne    276e45a
    0x276e4a2: jmp    276e47d
    */
    throw "TODO: reconstruct 0x276e3d0";
}
// XP2 pending 0x276e550
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetStartingArgIndex() {
    /* XP2 assembly
    0x276e550: mov    eax,0x2
    0x276e555: ret
    */
    throw "TODO: reconstruct 0x276e550";
}
// XP2 pending 0x276e360
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276e360: lea    rsi,[rip+0x79af8d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x276e367: xor    eax,eax
    0x276e369: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x276e360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>
// XP2 pending 0x279c5d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::Push(lua_State * L, GameCore::Cache::AI::GrandStrategic * pkType) {
    /* XP2 assembly
    0x279c5d0: push   rbp
    0x279c5d1: push   r15
    0x279c5d3: push   r14
    0x279c5d5: push   rbx
    0x279c5d6: push   rax
    0x279c5d7: mov    r14,rsi
    0x279c5da: mov    rbx,rdi
    0x279c5dd: test   r14,r14
    0x279c5e0: je     279c82a
    0x279c5e6: call   1f71c30 <GameCore::Cache::Lua::IAiGrandStrategic::GetTypeName()@plt>
    0x279c5eb: mov    rdi,rbx
    0x279c5ee: mov    rsi,rax
    0x279c5f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279c5f6: mov    esi,0xffffffff
    0x279c5fb: mov    rdi,rbx
    0x279c5fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c603: test   eax,eax
    0x279c605: je     279c70d
    0x279c60b: mov    esi,0x1
    0x279c610: mov    rdi,rbx
    0x279c613: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c618: xor    esi,esi
    0x279c61a: xor    edx,edx
    0x279c61c: mov    rdi,rbx
    0x279c61f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c624: lea    rsi,[rip+0x76d468]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c62b: mov    rdi,rbx
    0x279c62e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c633: xor    esi,esi
    0x279c635: xor    edx,edx
    0x279c637: mov    rdi,rbx
    0x279c63a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c63f: xor    esi,esi
    0x279c641: xor    edx,edx
    0x279c643: mov    rdi,rbx
    0x279c646: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c64b: lea    rsi,[rip+0x76d44d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279c652: mov    rdi,rbx
    0x279c655: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c65a: lea    rsi,[rip+0x7c97ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279c661: mov    rdi,rbx
    0x279c664: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c669: mov    esi,0xfffffffd
    0x279c66e: mov    rdi,rbx
    0x279c671: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c676: mov    esi,0xfffffffe
    0x279c67b: mov    rdi,rbx
    0x279c67e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c683: mov    esi,0xfffffffd
    0x279c688: mov    rdi,rbx
    0x279c68b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c690: lea    rsi,[rip+0x7d8f8d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279c697: mov    rdi,rbx
    0x279c69a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c69f: call   1f71c30 <GameCore::Cache::Lua::IAiGrandStrategic::GetTypeName()@plt>
    0x279c6a4: mov    rdi,rbx
    0x279c6a7: mov    rsi,rax
    0x279c6aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c6af: mov    esi,0xfffffffd
    0x279c6b4: mov    rdi,rbx
    0x279c6b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c6bc: mov    esi,0xffffffff
    0x279c6c1: mov    rdi,rbx
    0x279c6c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c6c9: call   1f71c30 <GameCore::Cache::Lua::IAiGrandStrategic::GetTypeName()@plt>
    0x279c6ce: mov    rdi,rbx
    0x279c6d1: mov    rsi,rax
    0x279c6d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279c6d9: mov    rbp,QWORD PTR [rip+0x137b080]        # 3b17760 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::ms_pkInitializer-0xeb1c0>
    0x279c6e0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279c6e5: jne    279c6ef
    0x279c6e7: mov    rdi,rbx
    0x279c6ea: call   1ee80f0 <GameCore::Cache::Lua::IAiGrandStrategic::Register(lua_State*)@plt>
    0x279c6ef: mov    rbp,QWORD PTR [rbp+0x0]
    0x279c6f3: mov    rax,QWORD PTR [rbp+0x0]
    0x279c6f7: mov    r15,QWORD PTR [rax]
    0x279c6fa: mov    rdi,rbx
    0x279c6fd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c702: mov    rdi,rbp
    0x279c705: mov    rsi,rbx
    0x279c708: mov    edx,eax
    0x279c70a: call   r15
    0x279c70d: mov    rdi,rbx
    0x279c710: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c715: mov    r15d,eax
    0x279c718: lea    rsi,[rip+0x76d374]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c71f: mov    rdi,rbx
    0x279c722: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c727: mov    esi,0xfffffffe
    0x279c72c: mov    rdi,rbx
    0x279c72f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c734: mov    rdi,rbx
    0x279c737: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c73c: mov    ebp,eax
    0x279c73e: mov    rdi,rbx
    0x279c741: mov    rsi,r14
    0x279c744: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c749: mov    esi,0xfffffffe
    0x279c74e: mov    rdi,rbx
    0x279c751: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c756: mov    esi,0xffffffff
    0x279c75b: mov    rdi,rbx
    0x279c75e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c763: test   eax,eax
    0x279c765: je     279c80b
    0x279c76b: mov    esi,0x1
    0x279c770: mov    rdi,rbx
    0x279c773: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c778: xor    esi,esi
    0x279c77a: mov    edx,0x1
    0x279c77f: mov    rdi,rbx
    0x279c782: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c787: mov    rdi,rbx
    0x279c78a: mov    rsi,r14
    0x279c78d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c792: lea    rdx,[rip+0x76cb74]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279c799: mov    esi,0xfffffffe
    0x279c79e: mov    rdi,rbx
    0x279c7a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279c7a6: xor    esi,esi
    0x279c7a8: mov    edx,0x1
    0x279c7ad: mov    rdi,rbx
    0x279c7b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c7b5: lea    rsi,[rip+0x76d2ea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279c7bc: mov    rdi,rbx
    0x279c7bf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c7c4: mov    rdi,rbx
    0x279c7c7: mov    esi,r15d
    0x279c7ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c7cf: mov    esi,0xfffffffd
    0x279c7d4: mov    rdi,rbx
    0x279c7d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c7dc: mov    esi,0xfffffffe
    0x279c7e1: mov    rdi,rbx
    0x279c7e4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c7e9: mov    rdi,rbx
    0x279c7ec: mov    rsi,r14
    0x279c7ef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c7f4: mov    esi,0xfffffffe
    0x279c7f9: mov    rdi,rbx
    0x279c7fc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c801: mov    rdi,rbx
    0x279c804: mov    esi,ebp
    0x279c806: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c80b: mov    rdi,rbx
    0x279c80e: mov    esi,ebp
    0x279c810: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c815: mov    rdi,rbx
    0x279c818: mov    esi,r15d
    0x279c81b: add    rsp,0x8
    0x279c81f: pop    rbx
    0x279c820: pop    r14
    0x279c822: pop    r15
    0x279c824: pop    rbp
    0x279c825: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c82a: mov    rdi,rbx
    0x279c82d: add    rsp,0x8
    0x279c831: pop    rbx
    0x279c832: pop    r14
    0x279c834: pop    r15
    0x279c836: pop    rbp
    0x279c837: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279c5d0";
}
// XP2 pending 0x276edf0
GameCore::Cache::AI::GrandStrategic * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x276edf0: push   rbp
    0x276edf1: push   r15
    0x276edf3: push   r14
    0x276edf5: push   r13
    0x276edf7: push   r12
    0x276edf9: push   rbx
    0x276edfa: push   rax
    0x276edfb: mov    r14d,edx
    0x276edfe: mov    ebp,esi
    0x276ee00: mov    rbx,rdi
    0x276ee03: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276ee08: mov    r15d,eax
    0x276ee0b: call   1f71c30 <GameCore::Cache::Lua::IAiGrandStrategic::GetTypeName()@plt>
    0x276ee10: mov    rdi,rbx
    0x276ee13: mov    esi,ebp
    0x276ee15: mov    rdx,rax
    0x276ee18: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x276ee1d: test   al,al
    0x276ee1f: je     276ee6f
    0x276ee21: mov    rdi,rbx
    0x276ee24: mov    esi,ebp
    0x276ee26: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276ee2b: mov    r13b,0x1
    0x276ee2e: cmp    eax,0x5
    0x276ee31: jne    276eeaf
    0x276ee33: lea    rdx,[rip+0x79a4d3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x276ee3a: mov    rdi,rbx
    0x276ee3d: mov    esi,ebp
    0x276ee3f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x276ee44: mov    esi,0xffffffff
    0x276ee49: mov    rdi,rbx
    0x276ee4c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276ee51: cmp    eax,0x2
    0x276ee54: jne    276eeaf
    0x276ee56: mov    esi,0xffffffff
    0x276ee5b: mov    rdi,rbx
    0x276ee5e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x276ee63: mov    r12,rax
    0x276ee66: test   r12,r12
    0x276ee69: sete   r13b
    0x276ee6d: jmp    276eeb2
    0x276ee6f: mov    r13b,0x1
    0x276ee72: xor    r12d,r12d
    0x276ee75: test   r13b,r13b
    0x276ee78: je     276ee9d
    0x276ee7a: test   r14b,r14b
    0x276ee7d: je     276ee9d
    0x276ee7f: cmp    ebp,0x1
    0x276ee82: jne    276ee95
    0x276ee84: lea    rsi,[rip+0x79a48d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x276ee8b: xor    eax,eax
    0x276ee8d: mov    rdi,rbx
    0x276ee90: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x276ee95: mov    rdi,rbx
    0x276ee98: call   1eee260 <GameCore::Cache::Lua::IAiGrandStrategic::HandleMissingInstance(lua_State*)@plt>
    0x276ee9d: mov    rax,r12
    0x276eea0: add    rsp,0x8
    0x276eea4: pop    rbx
    0x276eea5: pop    r12
    0x276eea7: pop    r13
    0x276eea9: pop    r14
    0x276eeab: pop    r15
    0x276eead: pop    rbp
    0x276eeae: ret
    0x276eeaf: xor    r12d,r12d
    0x276eeb2: mov    rdi,rbx
    0x276eeb5: mov    esi,r15d
    0x276eeb8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x276eebd: test   r13b,r13b
    0x276eec0: jne    276ee7a
    0x276eec2: jmp    276ee9d
    */
    throw "TODO: reconstruct 0x276edf0";
}
// XP2 pending 0x276ede0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276ede0: lea    rsi,[rip+0x79a50d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x276ede7: xor    eax,eax
    0x276ede9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x276ede0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>
// XP2 pending 0x27899d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::Push(lua_State * L, GameCore::Cache::Barbarian::Manager * pkType) {
    /* XP2 assembly
    0x27899d0: push   rbp
    0x27899d1: push   r15
    0x27899d3: push   r14
    0x27899d5: push   rbx
    0x27899d6: push   rax
    0x27899d7: mov    r14,rsi
    0x27899da: mov    rbx,rdi
    0x27899dd: test   r14,r14
    0x27899e0: je     2789c2a
    0x27899e6: call   1e31dc0 <GameCore::Cache::Lua::IBarbarians::GetTypeName()@plt>
    0x27899eb: mov    rdi,rbx
    0x27899ee: mov    rsi,rax
    0x27899f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27899f6: mov    esi,0xffffffff
    0x27899fb: mov    rdi,rbx
    0x27899fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789a03: test   eax,eax
    0x2789a05: je     2789b0d
    0x2789a0b: mov    esi,0x1
    0x2789a10: mov    rdi,rbx
    0x2789a13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789a18: xor    esi,esi
    0x2789a1a: xor    edx,edx
    0x2789a1c: mov    rdi,rbx
    0x2789a1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789a24: lea    rsi,[rip+0x780068]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2789a2b: mov    rdi,rbx
    0x2789a2e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789a33: xor    esi,esi
    0x2789a35: xor    edx,edx
    0x2789a37: mov    rdi,rbx
    0x2789a3a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789a3f: xor    esi,esi
    0x2789a41: xor    edx,edx
    0x2789a43: mov    rdi,rbx
    0x2789a46: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789a4b: lea    rsi,[rip+0x78004d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2789a52: mov    rdi,rbx
    0x2789a55: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789a5a: lea    rsi,[rip+0x7dc3ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2789a61: mov    rdi,rbx
    0x2789a64: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789a69: mov    esi,0xfffffffd
    0x2789a6e: mov    rdi,rbx
    0x2789a71: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789a76: mov    esi,0xfffffffe
    0x2789a7b: mov    rdi,rbx
    0x2789a7e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789a83: mov    esi,0xfffffffd
    0x2789a88: mov    rdi,rbx
    0x2789a8b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789a90: lea    rsi,[rip+0x7ebb8d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789a97: mov    rdi,rbx
    0x2789a9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789a9f: call   1e31dc0 <GameCore::Cache::Lua::IBarbarians::GetTypeName()@plt>
    0x2789aa4: mov    rdi,rbx
    0x2789aa7: mov    rsi,rax
    0x2789aaa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789aaf: mov    esi,0xfffffffd
    0x2789ab4: mov    rdi,rbx
    0x2789ab7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789abc: mov    esi,0xffffffff
    0x2789ac1: mov    rdi,rbx
    0x2789ac4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789ac9: call   1e31dc0 <GameCore::Cache::Lua::IBarbarians::GetTypeName()@plt>
    0x2789ace: mov    rdi,rbx
    0x2789ad1: mov    rsi,rax
    0x2789ad4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2789ad9: mov    rbp,QWORD PTR [rip+0x1380948]        # 3b0a428 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::ms_pkInitializer-0xf8508>
    0x2789ae0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2789ae5: jne    2789aef
    0x2789ae7: mov    rdi,rbx
    0x2789aea: call   1e05590 <GameCore::Cache::Lua::IBarbarians::Register(lua_State*)@plt>
    0x2789aef: mov    rbp,QWORD PTR [rbp+0x0]
    0x2789af3: mov    rax,QWORD PTR [rbp+0x0]
    0x2789af7: mov    r15,QWORD PTR [rax]
    0x2789afa: mov    rdi,rbx
    0x2789afd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789b02: mov    rdi,rbp
    0x2789b05: mov    rsi,rbx
    0x2789b08: mov    edx,eax
    0x2789b0a: call   r15
    0x2789b0d: mov    rdi,rbx
    0x2789b10: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789b15: mov    r15d,eax
    0x2789b18: lea    rsi,[rip+0x77ff74]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2789b1f: mov    rdi,rbx
    0x2789b22: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789b27: mov    esi,0xfffffffe
    0x2789b2c: mov    rdi,rbx
    0x2789b2f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789b34: mov    rdi,rbx
    0x2789b37: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789b3c: mov    ebp,eax
    0x2789b3e: mov    rdi,rbx
    0x2789b41: mov    rsi,r14
    0x2789b44: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789b49: mov    esi,0xfffffffe
    0x2789b4e: mov    rdi,rbx
    0x2789b51: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789b56: mov    esi,0xffffffff
    0x2789b5b: mov    rdi,rbx
    0x2789b5e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789b63: test   eax,eax
    0x2789b65: je     2789c0b
    0x2789b6b: mov    esi,0x1
    0x2789b70: mov    rdi,rbx
    0x2789b73: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789b78: xor    esi,esi
    0x2789b7a: mov    edx,0x1
    0x2789b7f: mov    rdi,rbx
    0x2789b82: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789b87: mov    rdi,rbx
    0x2789b8a: mov    rsi,r14
    0x2789b8d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789b92: lea    rdx,[rip+0x77f774]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2789b99: mov    esi,0xfffffffe
    0x2789b9e: mov    rdi,rbx
    0x2789ba1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2789ba6: xor    esi,esi
    0x2789ba8: mov    edx,0x1
    0x2789bad: mov    rdi,rbx
    0x2789bb0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789bb5: lea    rsi,[rip+0x77feea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2789bbc: mov    rdi,rbx
    0x2789bbf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789bc4: mov    rdi,rbx
    0x2789bc7: mov    esi,r15d
    0x2789bca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789bcf: mov    esi,0xfffffffd
    0x2789bd4: mov    rdi,rbx
    0x2789bd7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789bdc: mov    esi,0xfffffffe
    0x2789be1: mov    rdi,rbx
    0x2789be4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789be9: mov    rdi,rbx
    0x2789bec: mov    rsi,r14
    0x2789bef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789bf4: mov    esi,0xfffffffe
    0x2789bf9: mov    rdi,rbx
    0x2789bfc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789c01: mov    rdi,rbx
    0x2789c04: mov    esi,ebp
    0x2789c06: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789c0b: mov    rdi,rbx
    0x2789c0e: mov    esi,ebp
    0x2789c10: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789c15: mov    rdi,rbx
    0x2789c18: mov    esi,r15d
    0x2789c1b: add    rsp,0x8
    0x2789c1f: pop    rbx
    0x2789c20: pop    r14
    0x2789c22: pop    r15
    0x2789c24: pop    rbp
    0x2789c25: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789c2a: mov    rdi,rbx
    0x2789c2d: add    rsp,0x8
    0x2789c31: pop    rbx
    0x2789c32: pop    r14
    0x2789c34: pop    r15
    0x2789c36: pop    rbp
    0x2789c37: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27899d0";
}
// XP2 pending 0x276f640
GameCore::Cache::Barbarian::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x276f640: push   rbp
    0x276f641: push   r15
    0x276f643: push   r14
    0x276f645: push   r13
    0x276f647: push   r12
    0x276f649: push   rbx
    0x276f64a: push   rax
    0x276f64b: mov    r14d,edx
    0x276f64e: mov    ebp,esi
    0x276f650: mov    rbx,rdi
    0x276f653: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276f658: mov    r15d,eax
    0x276f65b: call   1e31dc0 <GameCore::Cache::Lua::IBarbarians::GetTypeName()@plt>
    0x276f660: mov    rdi,rbx
    0x276f663: mov    esi,ebp
    0x276f665: mov    rdx,rax
    0x276f668: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x276f66d: test   al,al
    0x276f66f: je     276f6bf
    0x276f671: mov    rdi,rbx
    0x276f674: mov    esi,ebp
    0x276f676: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276f67b: mov    r13b,0x1
    0x276f67e: cmp    eax,0x5
    0x276f681: jne    276f6ff
    0x276f683: lea    rdx,[rip+0x799c83]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x276f68a: mov    rdi,rbx
    0x276f68d: mov    esi,ebp
    0x276f68f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x276f694: mov    esi,0xffffffff
    0x276f699: mov    rdi,rbx
    0x276f69c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x276f6a1: cmp    eax,0x2
    0x276f6a4: jne    276f6ff
    0x276f6a6: mov    esi,0xffffffff
    0x276f6ab: mov    rdi,rbx
    0x276f6ae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x276f6b3: mov    r12,rax
    0x276f6b6: test   r12,r12
    0x276f6b9: sete   r13b
    0x276f6bd: jmp    276f702
    0x276f6bf: mov    r13b,0x1
    0x276f6c2: xor    r12d,r12d
    0x276f6c5: test   r13b,r13b
    0x276f6c8: je     276f6ed
    0x276f6ca: test   r14b,r14b
    0x276f6cd: je     276f6ed
    0x276f6cf: cmp    ebp,0x1
    0x276f6d2: jne    276f6e5
    0x276f6d4: lea    rsi,[rip+0x799c3d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x276f6db: xor    eax,eax
    0x276f6dd: mov    rdi,rbx
    0x276f6e0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x276f6e5: mov    rdi,rbx
    0x276f6e8: call   1e13b00 <GameCore::Cache::Lua::IBarbarians::HandleMissingInstance(lua_State*)@plt>
    0x276f6ed: mov    rax,r12
    0x276f6f0: add    rsp,0x8
    0x276f6f4: pop    rbx
    0x276f6f5: pop    r12
    0x276f6f7: pop    r13
    0x276f6f9: pop    r14
    0x276f6fb: pop    r15
    0x276f6fd: pop    rbp
    0x276f6fe: ret
    0x276f6ff: xor    r12d,r12d
    0x276f702: mov    rdi,rbx
    0x276f705: mov    esi,r15d
    0x276f708: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x276f70d: test   r13b,r13b
    0x276f710: jne    276f6ca
    0x276f712: jmp    276f6ed
    */
    throw "TODO: reconstruct 0x276f640";
}
// XP2 pending 0x276fa90
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x276fa90: mov    eax,0x2
    0x276fa95: ret
    */
    throw "TODO: reconstruct 0x276fa90";
}
// XP2 pending 0x276f580
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276f580: lea    rsi,[rip+0x799d6d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x276f587: xor    eax,eax
    0x276f589: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x276f580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>
// XP2 pending 0x2770c70
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State * L, GameCore::Cache::City::Instance * pkType) {
    /* XP2 assembly
    0x2770c70: push   rbp
    0x2770c71: push   r15
    0x2770c73: push   r14
    0x2770c75: push   rbx
    0x2770c76: push   rax
    0x2770c77: mov    r14,rsi
    0x2770c7a: mov    rbx,rdi
    0x2770c7d: test   r14,r14
    0x2770c80: je     2770eca
    0x2770c86: call   1e0e670 <GameCore::Cache::Lua::ICity::GetTypeName()@plt>
    0x2770c8b: mov    rdi,rbx
    0x2770c8e: mov    rsi,rax
    0x2770c91: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2770c96: mov    esi,0xffffffff
    0x2770c9b: mov    rdi,rbx
    0x2770c9e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2770ca3: test   eax,eax
    0x2770ca5: je     2770dad
    0x2770cab: mov    esi,0x1
    0x2770cb0: mov    rdi,rbx
    0x2770cb3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2770cb8: xor    esi,esi
    0x2770cba: xor    edx,edx
    0x2770cbc: mov    rdi,rbx
    0x2770cbf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2770cc4: lea    rsi,[rip+0x798dc8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2770ccb: mov    rdi,rbx
    0x2770cce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770cd3: xor    esi,esi
    0x2770cd5: xor    edx,edx
    0x2770cd7: mov    rdi,rbx
    0x2770cda: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2770cdf: xor    esi,esi
    0x2770ce1: xor    edx,edx
    0x2770ce3: mov    rdi,rbx
    0x2770ce6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2770ceb: lea    rsi,[rip+0x798dad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2770cf2: mov    rdi,rbx
    0x2770cf5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770cfa: lea    rsi,[rip+0x7f514d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2770d01: mov    rdi,rbx
    0x2770d04: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770d09: mov    esi,0xfffffffd
    0x2770d0e: mov    rdi,rbx
    0x2770d11: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2770d16: mov    esi,0xfffffffe
    0x2770d1b: mov    rdi,rbx
    0x2770d1e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2770d23: mov    esi,0xfffffffd
    0x2770d28: mov    rdi,rbx
    0x2770d2b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2770d30: lea    rsi,[rip+0x8048ed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2770d37: mov    rdi,rbx
    0x2770d3a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770d3f: call   1e0e670 <GameCore::Cache::Lua::ICity::GetTypeName()@plt>
    0x2770d44: mov    rdi,rbx
    0x2770d47: mov    rsi,rax
    0x2770d4a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770d4f: mov    esi,0xfffffffd
    0x2770d54: mov    rdi,rbx
    0x2770d57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2770d5c: mov    esi,0xffffffff
    0x2770d61: mov    rdi,rbx
    0x2770d64: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2770d69: call   1e0e670 <GameCore::Cache::Lua::ICity::GetTypeName()@plt>
    0x2770d6e: mov    rdi,rbx
    0x2770d71: mov    rsi,rax
    0x2770d74: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2770d79: mov    rbp,QWORD PTR [rip+0x1399b18]        # 3b0a898 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::ms_pkInitializer-0xf80c8>
    0x2770d80: cmp    QWORD PTR [rbp+0x0],0x0
    0x2770d85: jne    2770d8f
    0x2770d87: mov    rdi,rbx
    0x2770d8a: call   1f29830 <GameCore::Cache::Lua::ICity::Register(lua_State*)@plt>
    0x2770d8f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2770d93: mov    rax,QWORD PTR [rbp+0x0]
    0x2770d97: mov    r15,QWORD PTR [rax]
    0x2770d9a: mov    rdi,rbx
    0x2770d9d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2770da2: mov    rdi,rbp
    0x2770da5: mov    rsi,rbx
    0x2770da8: mov    edx,eax
    0x2770daa: call   r15
    0x2770dad: mov    rdi,rbx
    0x2770db0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2770db5: mov    r15d,eax
    0x2770db8: lea    rsi,[rip+0x798cd4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2770dbf: mov    rdi,rbx
    0x2770dc2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770dc7: mov    esi,0xfffffffe
    0x2770dcc: mov    rdi,rbx
    0x2770dcf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2770dd4: mov    rdi,rbx
    0x2770dd7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2770ddc: mov    ebp,eax
    0x2770dde: mov    rdi,rbx
    0x2770de1: mov    rsi,r14
    0x2770de4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2770de9: mov    esi,0xfffffffe
    0x2770dee: mov    rdi,rbx
    0x2770df1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2770df6: mov    esi,0xffffffff
    0x2770dfb: mov    rdi,rbx
    0x2770dfe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2770e03: test   eax,eax
    0x2770e05: je     2770eab
    0x2770e0b: mov    esi,0x1
    0x2770e10: mov    rdi,rbx
    0x2770e13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2770e18: xor    esi,esi
    0x2770e1a: mov    edx,0x1
    0x2770e1f: mov    rdi,rbx
    0x2770e22: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2770e27: mov    rdi,rbx
    0x2770e2a: mov    rsi,r14
    0x2770e2d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2770e32: lea    rdx,[rip+0x7984d4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2770e39: mov    esi,0xfffffffe
    0x2770e3e: mov    rdi,rbx
    0x2770e41: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2770e46: xor    esi,esi
    0x2770e48: mov    edx,0x1
    0x2770e4d: mov    rdi,rbx
    0x2770e50: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2770e55: lea    rsi,[rip+0x798c4a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2770e5c: mov    rdi,rbx
    0x2770e5f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770e64: mov    rdi,rbx
    0x2770e67: mov    esi,r15d
    0x2770e6a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2770e6f: mov    esi,0xfffffffd
    0x2770e74: mov    rdi,rbx
    0x2770e77: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2770e7c: mov    esi,0xfffffffe
    0x2770e81: mov    rdi,rbx
    0x2770e84: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2770e89: mov    rdi,rbx
    0x2770e8c: mov    rsi,r14
    0x2770e8f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2770e94: mov    esi,0xfffffffe
    0x2770e99: mov    rdi,rbx
    0x2770e9c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2770ea1: mov    rdi,rbx
    0x2770ea4: mov    esi,ebp
    0x2770ea6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2770eab: mov    rdi,rbx
    0x2770eae: mov    esi,ebp
    0x2770eb0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2770eb5: mov    rdi,rbx
    0x2770eb8: mov    esi,r15d
    0x2770ebb: add    rsp,0x8
    0x2770ebf: pop    rbx
    0x2770ec0: pop    r14
    0x2770ec2: pop    r15
    0x2770ec4: pop    rbp
    0x2770ec5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2770eca: mov    rdi,rbx
    0x2770ecd: add    rsp,0x8
    0x2770ed1: pop    rbx
    0x2770ed2: pop    r14
    0x2770ed4: pop    r15
    0x2770ed6: pop    rbp
    0x2770ed7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2770c70";
}
// XP2 pending 0x2771e20
GameCore::Cache::City::Instance * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2771e20: push   rbp
    0x2771e21: push   r15
    0x2771e23: push   r14
    0x2771e25: push   r13
    0x2771e27: push   r12
    0x2771e29: push   rbx
    0x2771e2a: push   rax
    0x2771e2b: mov    r14d,edx
    0x2771e2e: mov    ebp,esi
    0x2771e30: mov    rbx,rdi
    0x2771e33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2771e38: mov    r15d,eax
    0x2771e3b: call   1e0e670 <GameCore::Cache::Lua::ICity::GetTypeName()@plt>
    0x2771e40: mov    rdi,rbx
    0x2771e43: mov    esi,ebp
    0x2771e45: mov    rdx,rax
    0x2771e48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2771e4d: test   al,al
    0x2771e4f: je     2771e9f
    0x2771e51: mov    rdi,rbx
    0x2771e54: mov    esi,ebp
    0x2771e56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2771e5b: mov    r13b,0x1
    0x2771e5e: cmp    eax,0x5
    0x2771e61: jne    2771edf
    0x2771e63: lea    rdx,[rip+0x7974a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2771e6a: mov    rdi,rbx
    0x2771e6d: mov    esi,ebp
    0x2771e6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2771e74: mov    esi,0xffffffff
    0x2771e79: mov    rdi,rbx
    0x2771e7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2771e81: cmp    eax,0x2
    0x2771e84: jne    2771edf
    0x2771e86: mov    esi,0xffffffff
    0x2771e8b: mov    rdi,rbx
    0x2771e8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2771e93: mov    r12,rax
    0x2771e96: test   r12,r12
    0x2771e99: sete   r13b
    0x2771e9d: jmp    2771ee2
    0x2771e9f: mov    r13b,0x1
    0x2771ea2: xor    r12d,r12d
    0x2771ea5: test   r13b,r13b
    0x2771ea8: je     2771ecd
    0x2771eaa: test   r14b,r14b
    0x2771ead: je     2771ecd
    0x2771eaf: cmp    ebp,0x1
    0x2771eb2: jne    2771ec5
    0x2771eb4: lea    rsi,[rip+0x79745d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2771ebb: xor    eax,eax
    0x2771ebd: mov    rdi,rbx
    0x2771ec0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2771ec5: mov    rdi,rbx
    0x2771ec8: call   1fa76f0 <GameCore::Cache::Lua::ICity::HandleMissingInstance(lua_State*)@plt>
    0x2771ecd: mov    rax,r12
    0x2771ed0: add    rsp,0x8
    0x2771ed4: pop    rbx
    0x2771ed5: pop    r12
    0x2771ed7: pop    r13
    0x2771ed9: pop    r14
    0x2771edb: pop    r15
    0x2771edd: pop    rbp
    0x2771ede: ret
    0x2771edf: xor    r12d,r12d
    0x2771ee2: mov    rdi,rbx
    0x2771ee5: mov    esi,r15d
    0x2771ee8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2771eed: test   r13b,r13b
    0x2771ef0: jne    2771eaa
    0x2771ef2: jmp    2771ecd
    */
    throw "TODO: reconstruct 0x2771e20";
}
// XP2 pending 0x2771d40
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2771d40: lea    rsi,[rip+0x7975ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2771d47: xor    eax,eax
    0x2771d49: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2771d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>
// XP2 pending 0x2772180
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::Push(lua_State * L, GameCore::Cache::City::BuildQueue * pkType) {
    /* XP2 assembly
    0x2772180: push   rbp
    0x2772181: push   r15
    0x2772183: push   r14
    0x2772185: push   rbx
    0x2772186: push   rax
    0x2772187: mov    r14,rsi
    0x277218a: mov    rbx,rdi
    0x277218d: test   r14,r14
    0x2772190: je     27723da
    0x2772196: call   1e4cba0 <GameCore::Cache::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x277219b: mov    rdi,rbx
    0x277219e: mov    rsi,rax
    0x27721a1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27721a6: mov    esi,0xffffffff
    0x27721ab: mov    rdi,rbx
    0x27721ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27721b3: test   eax,eax
    0x27721b5: je     27722bd
    0x27721bb: mov    esi,0x1
    0x27721c0: mov    rdi,rbx
    0x27721c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27721c8: xor    esi,esi
    0x27721ca: xor    edx,edx
    0x27721cc: mov    rdi,rbx
    0x27721cf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27721d4: lea    rsi,[rip+0x7978b8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27721db: mov    rdi,rbx
    0x27721de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27721e3: xor    esi,esi
    0x27721e5: xor    edx,edx
    0x27721e7: mov    rdi,rbx
    0x27721ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27721ef: xor    esi,esi
    0x27721f1: xor    edx,edx
    0x27721f3: mov    rdi,rbx
    0x27721f6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27721fb: lea    rsi,[rip+0x79789d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2772202: mov    rdi,rbx
    0x2772205: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277220a: lea    rsi,[rip+0x7f3c3d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2772211: mov    rdi,rbx
    0x2772214: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772219: mov    esi,0xfffffffd
    0x277221e: mov    rdi,rbx
    0x2772221: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772226: mov    esi,0xfffffffe
    0x277222b: mov    rdi,rbx
    0x277222e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772233: mov    esi,0xfffffffd
    0x2772238: mov    rdi,rbx
    0x277223b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772240: lea    rsi,[rip+0x8033dd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2772247: mov    rdi,rbx
    0x277224a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277224f: call   1e4cba0 <GameCore::Cache::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x2772254: mov    rdi,rbx
    0x2772257: mov    rsi,rax
    0x277225a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277225f: mov    esi,0xfffffffd
    0x2772264: mov    rdi,rbx
    0x2772267: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277226c: mov    esi,0xffffffff
    0x2772271: mov    rdi,rbx
    0x2772274: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772279: call   1e4cba0 <GameCore::Cache::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x277227e: mov    rdi,rbx
    0x2772281: mov    rsi,rax
    0x2772284: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2772289: mov    rbp,QWORD PTR [rip+0x13ad018]        # 3b1f2a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::ms_pkInitializer-0xe36d8>
    0x2772290: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772295: jne    277229f
    0x2772297: mov    rdi,rbx
    0x277229a: call   1f66bd0 <GameCore::Cache::Lua::ICityBuildQueue::Register(lua_State*)@plt>
    0x277229f: mov    rbp,QWORD PTR [rbp+0x0]
    0x27722a3: mov    rax,QWORD PTR [rbp+0x0]
    0x27722a7: mov    r15,QWORD PTR [rax]
    0x27722aa: mov    rdi,rbx
    0x27722ad: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27722b2: mov    rdi,rbp
    0x27722b5: mov    rsi,rbx
    0x27722b8: mov    edx,eax
    0x27722ba: call   r15
    0x27722bd: mov    rdi,rbx
    0x27722c0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27722c5: mov    r15d,eax
    0x27722c8: lea    rsi,[rip+0x7977c4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27722cf: mov    rdi,rbx
    0x27722d2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27722d7: mov    esi,0xfffffffe
    0x27722dc: mov    rdi,rbx
    0x27722df: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27722e4: mov    rdi,rbx
    0x27722e7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27722ec: mov    ebp,eax
    0x27722ee: mov    rdi,rbx
    0x27722f1: mov    rsi,r14
    0x27722f4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27722f9: mov    esi,0xfffffffe
    0x27722fe: mov    rdi,rbx
    0x2772301: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772306: mov    esi,0xffffffff
    0x277230b: mov    rdi,rbx
    0x277230e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772313: test   eax,eax
    0x2772315: je     27723bb
    0x277231b: mov    esi,0x1
    0x2772320: mov    rdi,rbx
    0x2772323: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772328: xor    esi,esi
    0x277232a: mov    edx,0x1
    0x277232f: mov    rdi,rbx
    0x2772332: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772337: mov    rdi,rbx
    0x277233a: mov    rsi,r14
    0x277233d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772342: lea    rdx,[rip+0x796fc4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2772349: mov    esi,0xfffffffe
    0x277234e: mov    rdi,rbx
    0x2772351: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2772356: xor    esi,esi
    0x2772358: mov    edx,0x1
    0x277235d: mov    rdi,rbx
    0x2772360: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772365: lea    rsi,[rip+0x79773a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x277236c: mov    rdi,rbx
    0x277236f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772374: mov    rdi,rbx
    0x2772377: mov    esi,r15d
    0x277237a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277237f: mov    esi,0xfffffffd
    0x2772384: mov    rdi,rbx
    0x2772387: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277238c: mov    esi,0xfffffffe
    0x2772391: mov    rdi,rbx
    0x2772394: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772399: mov    rdi,rbx
    0x277239c: mov    rsi,r14
    0x277239f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27723a4: mov    esi,0xfffffffe
    0x27723a9: mov    rdi,rbx
    0x27723ac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27723b1: mov    rdi,rbx
    0x27723b4: mov    esi,ebp
    0x27723b6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27723bb: mov    rdi,rbx
    0x27723be: mov    esi,ebp
    0x27723c0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27723c5: mov    rdi,rbx
    0x27723c8: mov    esi,r15d
    0x27723cb: add    rsp,0x8
    0x27723cf: pop    rbx
    0x27723d0: pop    r14
    0x27723d2: pop    r15
    0x27723d4: pop    rbp
    0x27723d5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27723da: mov    rdi,rbx
    0x27723dd: add    rsp,0x8
    0x27723e1: pop    rbx
    0x27723e2: pop    r14
    0x27723e4: pop    r15
    0x27723e6: pop    rbp
    0x27723e7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2772180";
}
// XP2 pending 0x27753c0
GameCore::Cache::City::BuildQueue * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27753c0: push   rbp
    0x27753c1: push   r15
    0x27753c3: push   r14
    0x27753c5: push   r13
    0x27753c7: push   r12
    0x27753c9: push   rbx
    0x27753ca: push   rax
    0x27753cb: mov    r14d,edx
    0x27753ce: mov    ebp,esi
    0x27753d0: mov    rbx,rdi
    0x27753d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27753d8: mov    r15d,eax
    0x27753db: call   1e4cba0 <GameCore::Cache::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x27753e0: mov    rdi,rbx
    0x27753e3: mov    esi,ebp
    0x27753e5: mov    rdx,rax
    0x27753e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27753ed: test   al,al
    0x27753ef: je     277543f
    0x27753f1: mov    rdi,rbx
    0x27753f4: mov    esi,ebp
    0x27753f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27753fb: mov    r13b,0x1
    0x27753fe: cmp    eax,0x5
    0x2775401: jne    277547f
    0x2775403: lea    rdx,[rip+0x793f03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277540a: mov    rdi,rbx
    0x277540d: mov    esi,ebp
    0x277540f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2775414: mov    esi,0xffffffff
    0x2775419: mov    rdi,rbx
    0x277541c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2775421: cmp    eax,0x2
    0x2775424: jne    277547f
    0x2775426: mov    esi,0xffffffff
    0x277542b: mov    rdi,rbx
    0x277542e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2775433: mov    r12,rax
    0x2775436: test   r12,r12
    0x2775439: sete   r13b
    0x277543d: jmp    2775482
    0x277543f: mov    r13b,0x1
    0x2775442: xor    r12d,r12d
    0x2775445: test   r13b,r13b
    0x2775448: je     277546d
    0x277544a: test   r14b,r14b
    0x277544d: je     277546d
    0x277544f: cmp    ebp,0x1
    0x2775452: jne    2775465
    0x2775454: lea    rsi,[rip+0x793ebd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277545b: xor    eax,eax
    0x277545d: mov    rdi,rbx
    0x2775460: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2775465: mov    rdi,rbx
    0x2775468: call   1f5ee10 <GameCore::Cache::Lua::ICityBuildQueue::HandleMissingInstance(lua_State*)@plt>
    0x277546d: mov    rax,r12
    0x2775470: add    rsp,0x8
    0x2775474: pop    rbx
    0x2775475: pop    r12
    0x2775477: pop    r13
    0x2775479: pop    r14
    0x277547b: pop    r15
    0x277547d: pop    rbp
    0x277547e: ret
    0x277547f: xor    r12d,r12d
    0x2775482: mov    rdi,rbx
    0x2775485: mov    esi,r15d
    0x2775488: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277548d: test   r13b,r13b
    0x2775490: jne    277544a
    0x2775492: jmp    277546d
    */
    throw "TODO: reconstruct 0x27753c0";
}
// XP2 pending 0x27753b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27753b0: lea    rsi,[rip+0x793f3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27753b7: xor    eax,eax
    0x27753b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27753b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>
// XP2 pending 0x2771f00
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::Push(lua_State * L, GameCore::Cache::City::Buildings * pkType) {
    /* XP2 assembly
    0x2771f00: push   rbp
    0x2771f01: push   r15
    0x2771f03: push   r14
    0x2771f05: push   rbx
    0x2771f06: push   rax
    0x2771f07: mov    r14,rsi
    0x2771f0a: mov    rbx,rdi
    0x2771f0d: test   r14,r14
    0x2771f10: je     277215a
    0x2771f16: call   1e8d160 <GameCore::Cache::Lua::ICityBuildings::GetTypeName()@plt>
    0x2771f1b: mov    rdi,rbx
    0x2771f1e: mov    rsi,rax
    0x2771f21: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2771f26: mov    esi,0xffffffff
    0x2771f2b: mov    rdi,rbx
    0x2771f2e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2771f33: test   eax,eax
    0x2771f35: je     277203d
    0x2771f3b: mov    esi,0x1
    0x2771f40: mov    rdi,rbx
    0x2771f43: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2771f48: xor    esi,esi
    0x2771f4a: xor    edx,edx
    0x2771f4c: mov    rdi,rbx
    0x2771f4f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2771f54: lea    rsi,[rip+0x797b38]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2771f5b: mov    rdi,rbx
    0x2771f5e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771f63: xor    esi,esi
    0x2771f65: xor    edx,edx
    0x2771f67: mov    rdi,rbx
    0x2771f6a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2771f6f: xor    esi,esi
    0x2771f71: xor    edx,edx
    0x2771f73: mov    rdi,rbx
    0x2771f76: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2771f7b: lea    rsi,[rip+0x797b1d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2771f82: mov    rdi,rbx
    0x2771f85: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771f8a: lea    rsi,[rip+0x7f3ebd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2771f91: mov    rdi,rbx
    0x2771f94: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771f99: mov    esi,0xfffffffd
    0x2771f9e: mov    rdi,rbx
    0x2771fa1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2771fa6: mov    esi,0xfffffffe
    0x2771fab: mov    rdi,rbx
    0x2771fae: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2771fb3: mov    esi,0xfffffffd
    0x2771fb8: mov    rdi,rbx
    0x2771fbb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2771fc0: lea    rsi,[rip+0x80365d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2771fc7: mov    rdi,rbx
    0x2771fca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771fcf: call   1e8d160 <GameCore::Cache::Lua::ICityBuildings::GetTypeName()@plt>
    0x2771fd4: mov    rdi,rbx
    0x2771fd7: mov    rsi,rax
    0x2771fda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771fdf: mov    esi,0xfffffffd
    0x2771fe4: mov    rdi,rbx
    0x2771fe7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2771fec: mov    esi,0xffffffff
    0x2771ff1: mov    rdi,rbx
    0x2771ff4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2771ff9: call   1e8d160 <GameCore::Cache::Lua::ICityBuildings::GetTypeName()@plt>
    0x2771ffe: mov    rdi,rbx
    0x2772001: mov    rsi,rax
    0x2772004: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2772009: mov    rbp,QWORD PTR [rip+0x13ae170]        # 3b20180 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::ms_pkInitializer-0xe27f0>
    0x2772010: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772015: jne    277201f
    0x2772017: mov    rdi,rbx
    0x277201a: call   1e12a00 <GameCore::Cache::Lua::ICityBuildings::Register(lua_State*)@plt>
    0x277201f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2772023: mov    rax,QWORD PTR [rbp+0x0]
    0x2772027: mov    r15,QWORD PTR [rax]
    0x277202a: mov    rdi,rbx
    0x277202d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772032: mov    rdi,rbp
    0x2772035: mov    rsi,rbx
    0x2772038: mov    edx,eax
    0x277203a: call   r15
    0x277203d: mov    rdi,rbx
    0x2772040: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772045: mov    r15d,eax
    0x2772048: lea    rsi,[rip+0x797a44]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277204f: mov    rdi,rbx
    0x2772052: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772057: mov    esi,0xfffffffe
    0x277205c: mov    rdi,rbx
    0x277205f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772064: mov    rdi,rbx
    0x2772067: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277206c: mov    ebp,eax
    0x277206e: mov    rdi,rbx
    0x2772071: mov    rsi,r14
    0x2772074: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772079: mov    esi,0xfffffffe
    0x277207e: mov    rdi,rbx
    0x2772081: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772086: mov    esi,0xffffffff
    0x277208b: mov    rdi,rbx
    0x277208e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772093: test   eax,eax
    0x2772095: je     277213b
    0x277209b: mov    esi,0x1
    0x27720a0: mov    rdi,rbx
    0x27720a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27720a8: xor    esi,esi
    0x27720aa: mov    edx,0x1
    0x27720af: mov    rdi,rbx
    0x27720b2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27720b7: mov    rdi,rbx
    0x27720ba: mov    rsi,r14
    0x27720bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27720c2: lea    rdx,[rip+0x797244]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27720c9: mov    esi,0xfffffffe
    0x27720ce: mov    rdi,rbx
    0x27720d1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27720d6: xor    esi,esi
    0x27720d8: mov    edx,0x1
    0x27720dd: mov    rdi,rbx
    0x27720e0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27720e5: lea    rsi,[rip+0x7979ba]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27720ec: mov    rdi,rbx
    0x27720ef: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27720f4: mov    rdi,rbx
    0x27720f7: mov    esi,r15d
    0x27720fa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27720ff: mov    esi,0xfffffffd
    0x2772104: mov    rdi,rbx
    0x2772107: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277210c: mov    esi,0xfffffffe
    0x2772111: mov    rdi,rbx
    0x2772114: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772119: mov    rdi,rbx
    0x277211c: mov    rsi,r14
    0x277211f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772124: mov    esi,0xfffffffe
    0x2772129: mov    rdi,rbx
    0x277212c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772131: mov    rdi,rbx
    0x2772134: mov    esi,ebp
    0x2772136: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277213b: mov    rdi,rbx
    0x277213e: mov    esi,ebp
    0x2772140: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2772145: mov    rdi,rbx
    0x2772148: mov    esi,r15d
    0x277214b: add    rsp,0x8
    0x277214f: pop    rbx
    0x2772150: pop    r14
    0x2772152: pop    r15
    0x2772154: pop    rbp
    0x2772155: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x277215a: mov    rdi,rbx
    0x277215d: add    rsp,0x8
    0x2772161: pop    rbx
    0x2772162: pop    r14
    0x2772164: pop    r15
    0x2772166: pop    rbp
    0x2772167: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2771f00";
}
// XP2 pending 0x2776140
GameCore::Cache::City::Buildings * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2776140: push   rbp
    0x2776141: push   r15
    0x2776143: push   r14
    0x2776145: push   r13
    0x2776147: push   r12
    0x2776149: push   rbx
    0x277614a: push   rax
    0x277614b: mov    r14d,edx
    0x277614e: mov    ebp,esi
    0x2776150: mov    rbx,rdi
    0x2776153: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2776158: mov    r15d,eax
    0x277615b: call   1e8d160 <GameCore::Cache::Lua::ICityBuildings::GetTypeName()@plt>
    0x2776160: mov    rdi,rbx
    0x2776163: mov    esi,ebp
    0x2776165: mov    rdx,rax
    0x2776168: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277616d: test   al,al
    0x277616f: je     27761bf
    0x2776171: mov    rdi,rbx
    0x2776174: mov    esi,ebp
    0x2776176: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277617b: mov    r13b,0x1
    0x277617e: cmp    eax,0x5
    0x2776181: jne    27761ff
    0x2776183: lea    rdx,[rip+0x793183]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277618a: mov    rdi,rbx
    0x277618d: mov    esi,ebp
    0x277618f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2776194: mov    esi,0xffffffff
    0x2776199: mov    rdi,rbx
    0x277619c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27761a1: cmp    eax,0x2
    0x27761a4: jne    27761ff
    0x27761a6: mov    esi,0xffffffff
    0x27761ab: mov    rdi,rbx
    0x27761ae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27761b3: mov    r12,rax
    0x27761b6: test   r12,r12
    0x27761b9: sete   r13b
    0x27761bd: jmp    2776202
    0x27761bf: mov    r13b,0x1
    0x27761c2: xor    r12d,r12d
    0x27761c5: test   r13b,r13b
    0x27761c8: je     27761ed
    0x27761ca: test   r14b,r14b
    0x27761cd: je     27761ed
    0x27761cf: cmp    ebp,0x1
    0x27761d2: jne    27761e5
    0x27761d4: lea    rsi,[rip+0x79313d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27761db: xor    eax,eax
    0x27761dd: mov    rdi,rbx
    0x27761e0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27761e5: mov    rdi,rbx
    0x27761e8: call   1f4e090 <GameCore::Cache::Lua::ICityBuildings::HandleMissingInstance(lua_State*)@plt>
    0x27761ed: mov    rax,r12
    0x27761f0: add    rsp,0x8
    0x27761f4: pop    rbx
    0x27761f5: pop    r12
    0x27761f7: pop    r13
    0x27761f9: pop    r14
    0x27761fb: pop    r15
    0x27761fd: pop    rbp
    0x27761fe: ret
    0x27761ff: xor    r12d,r12d
    0x2776202: mov    rdi,rbx
    0x2776205: mov    esi,r15d
    0x2776208: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277620d: test   r13b,r13b
    0x2776210: jne    27761ca
    0x2776212: jmp    27761ed
    */
    throw "TODO: reconstruct 0x2776140";
}
// XP2 pending 0x2776290
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2776290: mov    eax,0x2
    0x2776295: ret
    */
    throw "TODO: reconstruct 0x2776290";
}
// XP2 pending 0x2776080
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2776080: lea    rsi,[rip+0x79326d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2776087: xor    eax,eax
    0x2776089: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2776080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>
// XP2 pending 0x2772400
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::Push(lua_State * L, GameCore::Cache::City::Citizens * pkType) {
    /* XP2 assembly
    0x2772400: push   rbp
    0x2772401: push   r15
    0x2772403: push   r14
    0x2772405: push   rbx
    0x2772406: push   rax
    0x2772407: mov    r14,rsi
    0x277240a: mov    rbx,rdi
    0x277240d: test   r14,r14
    0x2772410: je     277265a
    0x2772416: call   1e8e050 <GameCore::Cache::Lua::ICityCitizens::GetTypeName()@plt>
    0x277241b: mov    rdi,rbx
    0x277241e: mov    rsi,rax
    0x2772421: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2772426: mov    esi,0xffffffff
    0x277242b: mov    rdi,rbx
    0x277242e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772433: test   eax,eax
    0x2772435: je     277253d
    0x277243b: mov    esi,0x1
    0x2772440: mov    rdi,rbx
    0x2772443: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772448: xor    esi,esi
    0x277244a: xor    edx,edx
    0x277244c: mov    rdi,rbx
    0x277244f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772454: lea    rsi,[rip+0x797638]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277245b: mov    rdi,rbx
    0x277245e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772463: xor    esi,esi
    0x2772465: xor    edx,edx
    0x2772467: mov    rdi,rbx
    0x277246a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277246f: xor    esi,esi
    0x2772471: xor    edx,edx
    0x2772473: mov    rdi,rbx
    0x2772476: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277247b: lea    rsi,[rip+0x79761d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2772482: mov    rdi,rbx
    0x2772485: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277248a: lea    rsi,[rip+0x7f39bd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2772491: mov    rdi,rbx
    0x2772494: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772499: mov    esi,0xfffffffd
    0x277249e: mov    rdi,rbx
    0x27724a1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27724a6: mov    esi,0xfffffffe
    0x27724ab: mov    rdi,rbx
    0x27724ae: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27724b3: mov    esi,0xfffffffd
    0x27724b8: mov    rdi,rbx
    0x27724bb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27724c0: lea    rsi,[rip+0x80315d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27724c7: mov    rdi,rbx
    0x27724ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27724cf: call   1e8e050 <GameCore::Cache::Lua::ICityCitizens::GetTypeName()@plt>
    0x27724d4: mov    rdi,rbx
    0x27724d7: mov    rsi,rax
    0x27724da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27724df: mov    esi,0xfffffffd
    0x27724e4: mov    rdi,rbx
    0x27724e7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27724ec: mov    esi,0xffffffff
    0x27724f1: mov    rdi,rbx
    0x27724f4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27724f9: call   1e8e050 <GameCore::Cache::Lua::ICityCitizens::GetTypeName()@plt>
    0x27724fe: mov    rdi,rbx
    0x2772501: mov    rsi,rax
    0x2772504: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2772509: mov    rbp,QWORD PTR [rip+0x13a61a0]        # 3b186b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::ms_pkInitializer-0xea2e0>
    0x2772510: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772515: jne    277251f
    0x2772517: mov    rdi,rbx
    0x277251a: call   1e646f0 <GameCore::Cache::Lua::ICityCitizens::Register(lua_State*)@plt>
    0x277251f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2772523: mov    rax,QWORD PTR [rbp+0x0]
    0x2772527: mov    r15,QWORD PTR [rax]
    0x277252a: mov    rdi,rbx
    0x277252d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772532: mov    rdi,rbp
    0x2772535: mov    rsi,rbx
    0x2772538: mov    edx,eax
    0x277253a: call   r15
    0x277253d: mov    rdi,rbx
    0x2772540: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772545: mov    r15d,eax
    0x2772548: lea    rsi,[rip+0x797544]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277254f: mov    rdi,rbx
    0x2772552: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772557: mov    esi,0xfffffffe
    0x277255c: mov    rdi,rbx
    0x277255f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772564: mov    rdi,rbx
    0x2772567: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277256c: mov    ebp,eax
    0x277256e: mov    rdi,rbx
    0x2772571: mov    rsi,r14
    0x2772574: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772579: mov    esi,0xfffffffe
    0x277257e: mov    rdi,rbx
    0x2772581: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772586: mov    esi,0xffffffff
    0x277258b: mov    rdi,rbx
    0x277258e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772593: test   eax,eax
    0x2772595: je     277263b
    0x277259b: mov    esi,0x1
    0x27725a0: mov    rdi,rbx
    0x27725a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27725a8: xor    esi,esi
    0x27725aa: mov    edx,0x1
    0x27725af: mov    rdi,rbx
    0x27725b2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27725b7: mov    rdi,rbx
    0x27725ba: mov    rsi,r14
    0x27725bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27725c2: lea    rdx,[rip+0x796d44]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27725c9: mov    esi,0xfffffffe
    0x27725ce: mov    rdi,rbx
    0x27725d1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27725d6: xor    esi,esi
    0x27725d8: mov    edx,0x1
    0x27725dd: mov    rdi,rbx
    0x27725e0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27725e5: lea    rsi,[rip+0x7974ba]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27725ec: mov    rdi,rbx
    0x27725ef: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27725f4: mov    rdi,rbx
    0x27725f7: mov    esi,r15d
    0x27725fa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27725ff: mov    esi,0xfffffffd
    0x2772604: mov    rdi,rbx
    0x2772607: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277260c: mov    esi,0xfffffffe
    0x2772611: mov    rdi,rbx
    0x2772614: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772619: mov    rdi,rbx
    0x277261c: mov    rsi,r14
    0x277261f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772624: mov    esi,0xfffffffe
    0x2772629: mov    rdi,rbx
    0x277262c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772631: mov    rdi,rbx
    0x2772634: mov    esi,ebp
    0x2772636: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277263b: mov    rdi,rbx
    0x277263e: mov    esi,ebp
    0x2772640: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2772645: mov    rdi,rbx
    0x2772648: mov    esi,r15d
    0x277264b: add    rsp,0x8
    0x277264f: pop    rbx
    0x2772650: pop    r14
    0x2772652: pop    r15
    0x2772654: pop    rbp
    0x2772655: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x277265a: mov    rdi,rbx
    0x277265d: add    rsp,0x8
    0x2772661: pop    rbx
    0x2772662: pop    r14
    0x2772664: pop    r15
    0x2772666: pop    rbp
    0x2772667: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2772400";
}
// XP2 pending 0x2776930
GameCore::Cache::City::Citizens * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2776930: push   rbp
    0x2776931: push   r15
    0x2776933: push   r14
    0x2776935: push   r13
    0x2776937: push   r12
    0x2776939: push   rbx
    0x277693a: push   rax
    0x277693b: mov    r14d,edx
    0x277693e: mov    ebp,esi
    0x2776940: mov    rbx,rdi
    0x2776943: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2776948: mov    r15d,eax
    0x277694b: call   1e8e050 <GameCore::Cache::Lua::ICityCitizens::GetTypeName()@plt>
    0x2776950: mov    rdi,rbx
    0x2776953: mov    esi,ebp
    0x2776955: mov    rdx,rax
    0x2776958: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277695d: test   al,al
    0x277695f: je     27769af
    0x2776961: mov    rdi,rbx
    0x2776964: mov    esi,ebp
    0x2776966: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277696b: mov    r13b,0x1
    0x277696e: cmp    eax,0x5
    0x2776971: jne    27769ef
    0x2776973: lea    rdx,[rip+0x792993]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277697a: mov    rdi,rbx
    0x277697d: mov    esi,ebp
    0x277697f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2776984: mov    esi,0xffffffff
    0x2776989: mov    rdi,rbx
    0x277698c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2776991: cmp    eax,0x2
    0x2776994: jne    27769ef
    0x2776996: mov    esi,0xffffffff
    0x277699b: mov    rdi,rbx
    0x277699e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27769a3: mov    r12,rax
    0x27769a6: test   r12,r12
    0x27769a9: sete   r13b
    0x27769ad: jmp    27769f2
    0x27769af: mov    r13b,0x1
    0x27769b2: xor    r12d,r12d
    0x27769b5: test   r13b,r13b
    0x27769b8: je     27769dd
    0x27769ba: test   r14b,r14b
    0x27769bd: je     27769dd
    0x27769bf: cmp    ebp,0x1
    0x27769c2: jne    27769d5
    0x27769c4: lea    rsi,[rip+0x79294d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27769cb: xor    eax,eax
    0x27769cd: mov    rdi,rbx
    0x27769d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27769d5: mov    rdi,rbx
    0x27769d8: call   1e6a580 <GameCore::Cache::Lua::ICityCitizens::HandleMissingInstance(lua_State*)@plt>
    0x27769dd: mov    rax,r12
    0x27769e0: add    rsp,0x8
    0x27769e4: pop    rbx
    0x27769e5: pop    r12
    0x27769e7: pop    r13
    0x27769e9: pop    r14
    0x27769eb: pop    r15
    0x27769ed: pop    rbp
    0x27769ee: ret
    0x27769ef: xor    r12d,r12d
    0x27769f2: mov    rdi,rbx
    0x27769f5: mov    esi,r15d
    0x27769f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27769fd: test   r13b,r13b
    0x2776a00: jne    27769ba
    0x2776a02: jmp    27769dd
    */
    throw "TODO: reconstruct 0x2776930";
}
// XP2 pending 0x2776a80
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2776a80: mov    eax,0x2
    0x2776a85: ret
    */
    throw "TODO: reconstruct 0x2776a80";
}
// XP2 pending 0x2776900
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2776900: lea    rsi,[rip+0x7929ed]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2776907: xor    eax,eax
    0x2776909: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2776900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>
// XP2 pending 0x280db50
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::Push(lua_State * L, GameCore::Cache::City::CulturalIdentity * pkType) {
    /* XP2 assembly
    0x280db50: push   rbp
    0x280db51: push   r15
    0x280db53: push   r14
    0x280db55: push   rbx
    0x280db56: push   rax
    0x280db57: mov    r14,rsi
    0x280db5a: mov    rbx,rdi
    0x280db5d: test   r14,r14
    0x280db60: je     280ddaa
    0x280db66: call   1e5d0f0 <GameCore::Cache::Lua::ICityCulturalIdentity::GetTypeName()@plt>
    0x280db6b: mov    rdi,rbx
    0x280db6e: mov    rsi,rax
    0x280db71: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x280db76: mov    esi,0xffffffff
    0x280db7b: mov    rdi,rbx
    0x280db7e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280db83: test   eax,eax
    0x280db85: je     280dc8d
    0x280db8b: mov    esi,0x1
    0x280db90: mov    rdi,rbx
    0x280db93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280db98: xor    esi,esi
    0x280db9a: xor    edx,edx
    0x280db9c: mov    rdi,rbx
    0x280db9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280dba4: lea    rsi,[rip+0x6fbee8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280dbab: mov    rdi,rbx
    0x280dbae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dbb3: xor    esi,esi
    0x280dbb5: xor    edx,edx
    0x280dbb7: mov    rdi,rbx
    0x280dbba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280dbbf: xor    esi,esi
    0x280dbc1: xor    edx,edx
    0x280dbc3: mov    rdi,rbx
    0x280dbc6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280dbcb: lea    rsi,[rip+0x6fbecd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x280dbd2: mov    rdi,rbx
    0x280dbd5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dbda: lea    rsi,[rip+0x75826d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x280dbe1: mov    rdi,rbx
    0x280dbe4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dbe9: mov    esi,0xfffffffd
    0x280dbee: mov    rdi,rbx
    0x280dbf1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280dbf6: mov    esi,0xfffffffe
    0x280dbfb: mov    rdi,rbx
    0x280dbfe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280dc03: mov    esi,0xfffffffd
    0x280dc08: mov    rdi,rbx
    0x280dc0b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280dc10: lea    rsi,[rip+0x767a0d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x280dc17: mov    rdi,rbx
    0x280dc1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dc1f: call   1e5d0f0 <GameCore::Cache::Lua::ICityCulturalIdentity::GetTypeName()@plt>
    0x280dc24: mov    rdi,rbx
    0x280dc27: mov    rsi,rax
    0x280dc2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dc2f: mov    esi,0xfffffffd
    0x280dc34: mov    rdi,rbx
    0x280dc37: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280dc3c: mov    esi,0xffffffff
    0x280dc41: mov    rdi,rbx
    0x280dc44: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280dc49: call   1e5d0f0 <GameCore::Cache::Lua::ICityCulturalIdentity::GetTypeName()@plt>
    0x280dc4e: mov    rdi,rbx
    0x280dc51: mov    rsi,rax
    0x280dc54: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x280dc59: mov    rbp,QWORD PTR [rip+0x1307668]        # 3b152c8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::ms_pkInitializer-0xed738>
    0x280dc60: cmp    QWORD PTR [rbp+0x0],0x0
    0x280dc65: jne    280dc6f
    0x280dc67: mov    rdi,rbx
    0x280dc6a: call   1f54c60 <GameCore::Cache::Lua::ICityCulturalIdentity::Register(lua_State*)@plt>
    0x280dc6f: mov    rbp,QWORD PTR [rbp+0x0]
    0x280dc73: mov    rax,QWORD PTR [rbp+0x0]
    0x280dc77: mov    r15,QWORD PTR [rax]
    0x280dc7a: mov    rdi,rbx
    0x280dc7d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280dc82: mov    rdi,rbp
    0x280dc85: mov    rsi,rbx
    0x280dc88: mov    edx,eax
    0x280dc8a: call   r15
    0x280dc8d: mov    rdi,rbx
    0x280dc90: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280dc95: mov    r15d,eax
    0x280dc98: lea    rsi,[rip+0x6fbdf4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280dc9f: mov    rdi,rbx
    0x280dca2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dca7: mov    esi,0xfffffffe
    0x280dcac: mov    rdi,rbx
    0x280dcaf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280dcb4: mov    rdi,rbx
    0x280dcb7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280dcbc: mov    ebp,eax
    0x280dcbe: mov    rdi,rbx
    0x280dcc1: mov    rsi,r14
    0x280dcc4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280dcc9: mov    esi,0xfffffffe
    0x280dcce: mov    rdi,rbx
    0x280dcd1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280dcd6: mov    esi,0xffffffff
    0x280dcdb: mov    rdi,rbx
    0x280dcde: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280dce3: test   eax,eax
    0x280dce5: je     280dd8b
    0x280dceb: mov    esi,0x1
    0x280dcf0: mov    rdi,rbx
    0x280dcf3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280dcf8: xor    esi,esi
    0x280dcfa: mov    edx,0x1
    0x280dcff: mov    rdi,rbx
    0x280dd02: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280dd07: mov    rdi,rbx
    0x280dd0a: mov    rsi,r14
    0x280dd0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280dd12: lea    rdx,[rip+0x6fb5f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x280dd19: mov    esi,0xfffffffe
    0x280dd1e: mov    rdi,rbx
    0x280dd21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280dd26: xor    esi,esi
    0x280dd28: mov    edx,0x1
    0x280dd2d: mov    rdi,rbx
    0x280dd30: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280dd35: lea    rsi,[rip+0x6fbd6a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x280dd3c: mov    rdi,rbx
    0x280dd3f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280dd44: mov    rdi,rbx
    0x280dd47: mov    esi,r15d
    0x280dd4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280dd4f: mov    esi,0xfffffffd
    0x280dd54: mov    rdi,rbx
    0x280dd57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280dd5c: mov    esi,0xfffffffe
    0x280dd61: mov    rdi,rbx
    0x280dd64: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280dd69: mov    rdi,rbx
    0x280dd6c: mov    rsi,r14
    0x280dd6f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280dd74: mov    esi,0xfffffffe
    0x280dd79: mov    rdi,rbx
    0x280dd7c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280dd81: mov    rdi,rbx
    0x280dd84: mov    esi,ebp
    0x280dd86: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280dd8b: mov    rdi,rbx
    0x280dd8e: mov    esi,ebp
    0x280dd90: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280dd95: mov    rdi,rbx
    0x280dd98: mov    esi,r15d
    0x280dd9b: add    rsp,0x8
    0x280dd9f: pop    rbx
    0x280dda0: pop    r14
    0x280dda2: pop    r15
    0x280dda4: pop    rbp
    0x280dda5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280ddaa: mov    rdi,rbx
    0x280ddad: add    rsp,0x8
    0x280ddb1: pop    rbx
    0x280ddb2: pop    r14
    0x280ddb4: pop    r15
    0x280ddb6: pop    rbp
    0x280ddb7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280db50";
}
// XP2 pending 0x2779430
GameCore::Cache::City::CulturalIdentity * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2779430: push   rbp
    0x2779431: push   r15
    0x2779433: push   r14
    0x2779435: push   r13
    0x2779437: push   r12
    0x2779439: push   rbx
    0x277943a: push   rax
    0x277943b: mov    r14d,edx
    0x277943e: mov    ebp,esi
    0x2779440: mov    rbx,rdi
    0x2779443: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2779448: mov    r15d,eax
    0x277944b: call   1e5d0f0 <GameCore::Cache::Lua::ICityCulturalIdentity::GetTypeName()@plt>
    0x2779450: mov    rdi,rbx
    0x2779453: mov    esi,ebp
    0x2779455: mov    rdx,rax
    0x2779458: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277945d: test   al,al
    0x277945f: je     27794af
    0x2779461: mov    rdi,rbx
    0x2779464: mov    esi,ebp
    0x2779466: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277946b: mov    r13b,0x1
    0x277946e: cmp    eax,0x5
    0x2779471: jne    27794ef
    0x2779473: lea    rdx,[rip+0x78fe93]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277947a: mov    rdi,rbx
    0x277947d: mov    esi,ebp
    0x277947f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2779484: mov    esi,0xffffffff
    0x2779489: mov    rdi,rbx
    0x277948c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2779491: cmp    eax,0x2
    0x2779494: jne    27794ef
    0x2779496: mov    esi,0xffffffff
    0x277949b: mov    rdi,rbx
    0x277949e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27794a3: mov    r12,rax
    0x27794a6: test   r12,r12
    0x27794a9: sete   r13b
    0x27794ad: jmp    27794f2
    0x27794af: mov    r13b,0x1
    0x27794b2: xor    r12d,r12d
    0x27794b5: test   r13b,r13b
    0x27794b8: je     27794dd
    0x27794ba: test   r14b,r14b
    0x27794bd: je     27794dd
    0x27794bf: cmp    ebp,0x1
    0x27794c2: jne    27794d5
    0x27794c4: lea    rsi,[rip+0x78fe4d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27794cb: xor    eax,eax
    0x27794cd: mov    rdi,rbx
    0x27794d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27794d5: mov    rdi,rbx
    0x27794d8: call   1ecfd30 <GameCore::Cache::Lua::ICityCulturalIdentity::HandleMissingInstance(lua_State*)@plt>
    0x27794dd: mov    rax,r12
    0x27794e0: add    rsp,0x8
    0x27794e4: pop    rbx
    0x27794e5: pop    r12
    0x27794e7: pop    r13
    0x27794e9: pop    r14
    0x27794eb: pop    r15
    0x27794ed: pop    rbp
    0x27794ee: ret
    0x27794ef: xor    r12d,r12d
    0x27794f2: mov    rdi,rbx
    0x27794f5: mov    esi,r15d
    0x27794f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27794fd: test   r13b,r13b
    0x2779500: jne    27794ba
    0x2779502: jmp    27794dd
    */
    throw "TODO: reconstruct 0x2779430";
}
// XP2 pending 0x2779390
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2779390: lea    rsi,[rip+0x78ff5d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2779397: xor    eax,eax
    0x2779399: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2779390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>
// XP2 pending 0x2772df0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::Push(lua_State * L, GameCore::Cache::City::Culture * pkType) {
    /* XP2 assembly
    0x2772df0: push   rbp
    0x2772df1: push   r15
    0x2772df3: push   r14
    0x2772df5: push   rbx
    0x2772df6: push   rax
    0x2772df7: mov    r14,rsi
    0x2772dfa: mov    rbx,rdi
    0x2772dfd: test   r14,r14
    0x2772e00: je     277304a
    0x2772e06: call   1e61320 <GameCore::Cache::Lua::ICityCulture::GetTypeName()@plt>
    0x2772e0b: mov    rdi,rbx
    0x2772e0e: mov    rsi,rax
    0x2772e11: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2772e16: mov    esi,0xffffffff
    0x2772e1b: mov    rdi,rbx
    0x2772e1e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772e23: test   eax,eax
    0x2772e25: je     2772f2d
    0x2772e2b: mov    esi,0x1
    0x2772e30: mov    rdi,rbx
    0x2772e33: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772e38: xor    esi,esi
    0x2772e3a: xor    edx,edx
    0x2772e3c: mov    rdi,rbx
    0x2772e3f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772e44: lea    rsi,[rip+0x796c48]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2772e4b: mov    rdi,rbx
    0x2772e4e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772e53: xor    esi,esi
    0x2772e55: xor    edx,edx
    0x2772e57: mov    rdi,rbx
    0x2772e5a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772e5f: xor    esi,esi
    0x2772e61: xor    edx,edx
    0x2772e63: mov    rdi,rbx
    0x2772e66: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772e6b: lea    rsi,[rip+0x796c2d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2772e72: mov    rdi,rbx
    0x2772e75: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772e7a: lea    rsi,[rip+0x7f2fcd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2772e81: mov    rdi,rbx
    0x2772e84: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772e89: mov    esi,0xfffffffd
    0x2772e8e: mov    rdi,rbx
    0x2772e91: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772e96: mov    esi,0xfffffffe
    0x2772e9b: mov    rdi,rbx
    0x2772e9e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772ea3: mov    esi,0xfffffffd
    0x2772ea8: mov    rdi,rbx
    0x2772eab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772eb0: lea    rsi,[rip+0x80276d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2772eb7: mov    rdi,rbx
    0x2772eba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772ebf: call   1e61320 <GameCore::Cache::Lua::ICityCulture::GetTypeName()@plt>
    0x2772ec4: mov    rdi,rbx
    0x2772ec7: mov    rsi,rax
    0x2772eca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772ecf: mov    esi,0xfffffffd
    0x2772ed4: mov    rdi,rbx
    0x2772ed7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772edc: mov    esi,0xffffffff
    0x2772ee1: mov    rdi,rbx
    0x2772ee4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772ee9: call   1e61320 <GameCore::Cache::Lua::ICityCulture::GetTypeName()@plt>
    0x2772eee: mov    rdi,rbx
    0x2772ef1: mov    rsi,rax
    0x2772ef4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2772ef9: mov    rbp,QWORD PTR [rip+0x139dbb0]        # 3b10ab0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::ms_pkInitializer-0xf1f20>
    0x2772f00: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772f05: jne    2772f0f
    0x2772f07: mov    rdi,rbx
    0x2772f0a: call   1f7fd90 <GameCore::Cache::Lua::ICityCulture::Register(lua_State*)@plt>
    0x2772f0f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2772f13: mov    rax,QWORD PTR [rbp+0x0]
    0x2772f17: mov    r15,QWORD PTR [rax]
    0x2772f1a: mov    rdi,rbx
    0x2772f1d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772f22: mov    rdi,rbp
    0x2772f25: mov    rsi,rbx
    0x2772f28: mov    edx,eax
    0x2772f2a: call   r15
    0x2772f2d: mov    rdi,rbx
    0x2772f30: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772f35: mov    r15d,eax
    0x2772f38: lea    rsi,[rip+0x796b54]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2772f3f: mov    rdi,rbx
    0x2772f42: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772f47: mov    esi,0xfffffffe
    0x2772f4c: mov    rdi,rbx
    0x2772f4f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772f54: mov    rdi,rbx
    0x2772f57: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772f5c: mov    ebp,eax
    0x2772f5e: mov    rdi,rbx
    0x2772f61: mov    rsi,r14
    0x2772f64: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772f69: mov    esi,0xfffffffe
    0x2772f6e: mov    rdi,rbx
    0x2772f71: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772f76: mov    esi,0xffffffff
    0x2772f7b: mov    rdi,rbx
    0x2772f7e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772f83: test   eax,eax
    0x2772f85: je     277302b
    0x2772f8b: mov    esi,0x1
    0x2772f90: mov    rdi,rbx
    0x2772f93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772f98: xor    esi,esi
    0x2772f9a: mov    edx,0x1
    0x2772f9f: mov    rdi,rbx
    0x2772fa2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772fa7: mov    rdi,rbx
    0x2772faa: mov    rsi,r14
    0x2772fad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772fb2: lea    rdx,[rip+0x796354]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2772fb9: mov    esi,0xfffffffe
    0x2772fbe: mov    rdi,rbx
    0x2772fc1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2772fc6: xor    esi,esi
    0x2772fc8: mov    edx,0x1
    0x2772fcd: mov    rdi,rbx
    0x2772fd0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772fd5: lea    rsi,[rip+0x796aca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2772fdc: mov    rdi,rbx
    0x2772fdf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772fe4: mov    rdi,rbx
    0x2772fe7: mov    esi,r15d
    0x2772fea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772fef: mov    esi,0xfffffffd
    0x2772ff4: mov    rdi,rbx
    0x2772ff7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772ffc: mov    esi,0xfffffffe
    0x2773001: mov    rdi,rbx
    0x2773004: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2773009: mov    rdi,rbx
    0x277300c: mov    rsi,r14
    0x277300f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773014: mov    esi,0xfffffffe
    0x2773019: mov    rdi,rbx
    0x277301c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2773021: mov    rdi,rbx
    0x2773024: mov    esi,ebp
    0x2773026: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277302b: mov    rdi,rbx
    0x277302e: mov    esi,ebp
    0x2773030: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2773035: mov    rdi,rbx
    0x2773038: mov    esi,r15d
    0x277303b: add    rsp,0x8
    0x277303f: pop    rbx
    0x2773040: pop    r14
    0x2773042: pop    r15
    0x2773044: pop    rbp
    0x2773045: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x277304a: mov    rdi,rbx
    0x277304d: add    rsp,0x8
    0x2773051: pop    rbx
    0x2773052: pop    r14
    0x2773054: pop    r15
    0x2773056: pop    rbp
    0x2773057: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2772df0";
}
// XP2 pending 0x2779ee0
GameCore::Cache::City::Culture * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2779ee0: push   rbp
    0x2779ee1: push   r15
    0x2779ee3: push   r14
    0x2779ee5: push   r13
    0x2779ee7: push   r12
    0x2779ee9: push   rbx
    0x2779eea: push   rax
    0x2779eeb: mov    r14d,edx
    0x2779eee: mov    ebp,esi
    0x2779ef0: mov    rbx,rdi
    0x2779ef3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2779ef8: mov    r15d,eax
    0x2779efb: call   1e61320 <GameCore::Cache::Lua::ICityCulture::GetTypeName()@plt>
    0x2779f00: mov    rdi,rbx
    0x2779f03: mov    esi,ebp
    0x2779f05: mov    rdx,rax
    0x2779f08: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2779f0d: test   al,al
    0x2779f0f: je     2779f5f
    0x2779f11: mov    rdi,rbx
    0x2779f14: mov    esi,ebp
    0x2779f16: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2779f1b: mov    r13b,0x1
    0x2779f1e: cmp    eax,0x5
    0x2779f21: jne    2779f9f
    0x2779f23: lea    rdx,[rip+0x78f3e3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2779f2a: mov    rdi,rbx
    0x2779f2d: mov    esi,ebp
    0x2779f2f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2779f34: mov    esi,0xffffffff
    0x2779f39: mov    rdi,rbx
    0x2779f3c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2779f41: cmp    eax,0x2
    0x2779f44: jne    2779f9f
    0x2779f46: mov    esi,0xffffffff
    0x2779f4b: mov    rdi,rbx
    0x2779f4e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2779f53: mov    r12,rax
    0x2779f56: test   r12,r12
    0x2779f59: sete   r13b
    0x2779f5d: jmp    2779fa2
    0x2779f5f: mov    r13b,0x1
    0x2779f62: xor    r12d,r12d
    0x2779f65: test   r13b,r13b
    0x2779f68: je     2779f8d
    0x2779f6a: test   r14b,r14b
    0x2779f6d: je     2779f8d
    0x2779f6f: cmp    ebp,0x1
    0x2779f72: jne    2779f85
    0x2779f74: lea    rsi,[rip+0x78f39d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2779f7b: xor    eax,eax
    0x2779f7d: mov    rdi,rbx
    0x2779f80: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2779f85: mov    rdi,rbx
    0x2779f88: call   1f35190 <GameCore::Cache::Lua::ICityCulture::HandleMissingInstance(lua_State*)@plt>
    0x2779f8d: mov    rax,r12
    0x2779f90: add    rsp,0x8
    0x2779f94: pop    rbx
    0x2779f95: pop    r12
    0x2779f97: pop    r13
    0x2779f99: pop    r14
    0x2779f9b: pop    r15
    0x2779f9d: pop    rbp
    0x2779f9e: ret
    0x2779f9f: xor    r12d,r12d
    0x2779fa2: mov    rdi,rbx
    0x2779fa5: mov    esi,r15d
    0x2779fa8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2779fad: test   r13b,r13b
    0x2779fb0: jne    2779f6a
    0x2779fb2: jmp    2779f8d
    */
    throw "TODO: reconstruct 0x2779ee0";
}
// XP2 pending 0x2779e70
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2779e70: lea    rsi,[rip+0x78f47d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2779e77: xor    eax,eax
    0x2779e79: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2779e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>
// XP2 pending 0x2772680
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::Push(lua_State * L, GameCore::Cache::City::Districts * pkType) {
    /* XP2 assembly
    0x2772680: push   rbp
    0x2772681: push   r15
    0x2772683: push   r14
    0x2772685: push   rbx
    0x2772686: push   rax
    0x2772687: mov    r14,rsi
    0x277268a: mov    rbx,rdi
    0x277268d: test   r14,r14
    0x2772690: je     27728da
    0x2772696: call   1f03b50 <GameCore::Cache::Lua::ICityDistricts::GetTypeName()@plt>
    0x277269b: mov    rdi,rbx
    0x277269e: mov    rsi,rax
    0x27726a1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27726a6: mov    esi,0xffffffff
    0x27726ab: mov    rdi,rbx
    0x27726ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27726b3: test   eax,eax
    0x27726b5: je     27727bd
    0x27726bb: mov    esi,0x1
    0x27726c0: mov    rdi,rbx
    0x27726c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27726c8: xor    esi,esi
    0x27726ca: xor    edx,edx
    0x27726cc: mov    rdi,rbx
    0x27726cf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27726d4: lea    rsi,[rip+0x7973b8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27726db: mov    rdi,rbx
    0x27726de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27726e3: xor    esi,esi
    0x27726e5: xor    edx,edx
    0x27726e7: mov    rdi,rbx
    0x27726ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27726ef: xor    esi,esi
    0x27726f1: xor    edx,edx
    0x27726f3: mov    rdi,rbx
    0x27726f6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27726fb: lea    rsi,[rip+0x79739d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2772702: mov    rdi,rbx
    0x2772705: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277270a: lea    rsi,[rip+0x7f373d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2772711: mov    rdi,rbx
    0x2772714: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772719: mov    esi,0xfffffffd
    0x277271e: mov    rdi,rbx
    0x2772721: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772726: mov    esi,0xfffffffe
    0x277272b: mov    rdi,rbx
    0x277272e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772733: mov    esi,0xfffffffd
    0x2772738: mov    rdi,rbx
    0x277273b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772740: lea    rsi,[rip+0x802edd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2772747: mov    rdi,rbx
    0x277274a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277274f: call   1f03b50 <GameCore::Cache::Lua::ICityDistricts::GetTypeName()@plt>
    0x2772754: mov    rdi,rbx
    0x2772757: mov    rsi,rax
    0x277275a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277275f: mov    esi,0xfffffffd
    0x2772764: mov    rdi,rbx
    0x2772767: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277276c: mov    esi,0xffffffff
    0x2772771: mov    rdi,rbx
    0x2772774: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772779: call   1f03b50 <GameCore::Cache::Lua::ICityDistricts::GetTypeName()@plt>
    0x277277e: mov    rdi,rbx
    0x2772781: mov    rsi,rax
    0x2772784: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2772789: mov    rbp,QWORD PTR [rip+0x1397cb8]        # 3b0a448 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::ms_pkInitializer-0xf8558>
    0x2772790: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772795: jne    277279f
    0x2772797: mov    rdi,rbx
    0x277279a: call   1e385b0 <GameCore::Cache::Lua::ICityDistricts::Register(lua_State*)@plt>
    0x277279f: mov    rbp,QWORD PTR [rbp+0x0]
    0x27727a3: mov    rax,QWORD PTR [rbp+0x0]
    0x27727a7: mov    r15,QWORD PTR [rax]
    0x27727aa: mov    rdi,rbx
    0x27727ad: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27727b2: mov    rdi,rbp
    0x27727b5: mov    rsi,rbx
    0x27727b8: mov    edx,eax
    0x27727ba: call   r15
    0x27727bd: mov    rdi,rbx
    0x27727c0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27727c5: mov    r15d,eax
    0x27727c8: lea    rsi,[rip+0x7972c4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27727cf: mov    rdi,rbx
    0x27727d2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27727d7: mov    esi,0xfffffffe
    0x27727dc: mov    rdi,rbx
    0x27727df: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27727e4: mov    rdi,rbx
    0x27727e7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27727ec: mov    ebp,eax
    0x27727ee: mov    rdi,rbx
    0x27727f1: mov    rsi,r14
    0x27727f4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27727f9: mov    esi,0xfffffffe
    0x27727fe: mov    rdi,rbx
    0x2772801: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772806: mov    esi,0xffffffff
    0x277280b: mov    rdi,rbx
    0x277280e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772813: test   eax,eax
    0x2772815: je     27728bb
    0x277281b: mov    esi,0x1
    0x2772820: mov    rdi,rbx
    0x2772823: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772828: xor    esi,esi
    0x277282a: mov    edx,0x1
    0x277282f: mov    rdi,rbx
    0x2772832: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772837: mov    rdi,rbx
    0x277283a: mov    rsi,r14
    0x277283d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772842: lea    rdx,[rip+0x796ac4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2772849: mov    esi,0xfffffffe
    0x277284e: mov    rdi,rbx
    0x2772851: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2772856: xor    esi,esi
    0x2772858: mov    edx,0x1
    0x277285d: mov    rdi,rbx
    0x2772860: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772865: lea    rsi,[rip+0x79723a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x277286c: mov    rdi,rbx
    0x277286f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772874: mov    rdi,rbx
    0x2772877: mov    esi,r15d
    0x277287a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277287f: mov    esi,0xfffffffd
    0x2772884: mov    rdi,rbx
    0x2772887: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277288c: mov    esi,0xfffffffe
    0x2772891: mov    rdi,rbx
    0x2772894: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772899: mov    rdi,rbx
    0x277289c: mov    rsi,r14
    0x277289f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27728a4: mov    esi,0xfffffffe
    0x27728a9: mov    rdi,rbx
    0x27728ac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27728b1: mov    rdi,rbx
    0x27728b4: mov    esi,ebp
    0x27728b6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27728bb: mov    rdi,rbx
    0x27728be: mov    esi,ebp
    0x27728c0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27728c5: mov    rdi,rbx
    0x27728c8: mov    esi,r15d
    0x27728cb: add    rsp,0x8
    0x27728cf: pop    rbx
    0x27728d0: pop    r14
    0x27728d2: pop    r15
    0x27728d4: pop    rbp
    0x27728d5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27728da: mov    rdi,rbx
    0x27728dd: add    rsp,0x8
    0x27728e1: pop    rbx
    0x27728e2: pop    r14
    0x27728e4: pop    r15
    0x27728e6: pop    rbp
    0x27728e7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2772680";
}
// XP2 pending 0x277a620
GameCore::Cache::City::Districts * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277a620: push   rbp
    0x277a621: push   r15
    0x277a623: push   r14
    0x277a625: push   r13
    0x277a627: push   r12
    0x277a629: push   rbx
    0x277a62a: push   rax
    0x277a62b: mov    r14d,edx
    0x277a62e: mov    ebp,esi
    0x277a630: mov    rbx,rdi
    0x277a633: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277a638: mov    r15d,eax
    0x277a63b: call   1f03b50 <GameCore::Cache::Lua::ICityDistricts::GetTypeName()@plt>
    0x277a640: mov    rdi,rbx
    0x277a643: mov    esi,ebp
    0x277a645: mov    rdx,rax
    0x277a648: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277a64d: test   al,al
    0x277a64f: je     277a69f
    0x277a651: mov    rdi,rbx
    0x277a654: mov    esi,ebp
    0x277a656: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277a65b: mov    r13b,0x1
    0x277a65e: cmp    eax,0x5
    0x277a661: jne    277a6df
    0x277a663: lea    rdx,[rip+0x78eca3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277a66a: mov    rdi,rbx
    0x277a66d: mov    esi,ebp
    0x277a66f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277a674: mov    esi,0xffffffff
    0x277a679: mov    rdi,rbx
    0x277a67c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277a681: cmp    eax,0x2
    0x277a684: jne    277a6df
    0x277a686: mov    esi,0xffffffff
    0x277a68b: mov    rdi,rbx
    0x277a68e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277a693: mov    r12,rax
    0x277a696: test   r12,r12
    0x277a699: sete   r13b
    0x277a69d: jmp    277a6e2
    0x277a69f: mov    r13b,0x1
    0x277a6a2: xor    r12d,r12d
    0x277a6a5: test   r13b,r13b
    0x277a6a8: je     277a6cd
    0x277a6aa: test   r14b,r14b
    0x277a6ad: je     277a6cd
    0x277a6af: cmp    ebp,0x1
    0x277a6b2: jne    277a6c5
    0x277a6b4: lea    rsi,[rip+0x78ec5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277a6bb: xor    eax,eax
    0x277a6bd: mov    rdi,rbx
    0x277a6c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277a6c5: mov    rdi,rbx
    0x277a6c8: call   1ead860 <GameCore::Cache::Lua::ICityDistricts::HandleMissingInstance(lua_State*)@plt>
    0x277a6cd: mov    rax,r12
    0x277a6d0: add    rsp,0x8
    0x277a6d4: pop    rbx
    0x277a6d5: pop    r12
    0x277a6d7: pop    r13
    0x277a6d9: pop    r14
    0x277a6db: pop    r15
    0x277a6dd: pop    rbp
    0x277a6de: ret
    0x277a6df: xor    r12d,r12d
    0x277a6e2: mov    rdi,rbx
    0x277a6e5: mov    esi,r15d
    0x277a6e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277a6ed: test   r13b,r13b
    0x277a6f0: jne    277a6aa
    0x277a6f2: jmp    277a6cd
    */
    throw "TODO: reconstruct 0x277a620";
}
// XP2 pending 0x277aa40
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetStartingArgIndex() {
    /* XP2 assembly
    0x277aa40: mov    eax,0x2
    0x277aa45: ret
    */
    throw "TODO: reconstruct 0x277aa40";
}
// XP2 pending 0x277a5c0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277a5c0: lea    rsi,[rip+0x78ed2d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x277a5c7: xor    eax,eax
    0x277a5c9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x277a5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>
// XP2 pending 0x27728f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::Push(lua_State * L, GameCore::Cache::City::Gold * pkType) {
    /* XP2 assembly
    0x27728f0: push   rbp
    0x27728f1: push   r15
    0x27728f3: push   r14
    0x27728f5: push   rbx
    0x27728f6: push   rax
    0x27728f7: mov    r14,rsi
    0x27728fa: mov    rbx,rdi
    0x27728fd: test   r14,r14
    0x2772900: je     2772b4a
    0x2772906: call   1efd750 <GameCore::Cache::Lua::ICityGold::GetTypeName()@plt>
    0x277290b: mov    rdi,rbx
    0x277290e: mov    rsi,rax
    0x2772911: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2772916: mov    esi,0xffffffff
    0x277291b: mov    rdi,rbx
    0x277291e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772923: test   eax,eax
    0x2772925: je     2772a2d
    0x277292b: mov    esi,0x1
    0x2772930: mov    rdi,rbx
    0x2772933: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772938: xor    esi,esi
    0x277293a: xor    edx,edx
    0x277293c: mov    rdi,rbx
    0x277293f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772944: lea    rsi,[rip+0x797148]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277294b: mov    rdi,rbx
    0x277294e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772953: xor    esi,esi
    0x2772955: xor    edx,edx
    0x2772957: mov    rdi,rbx
    0x277295a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277295f: xor    esi,esi
    0x2772961: xor    edx,edx
    0x2772963: mov    rdi,rbx
    0x2772966: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277296b: lea    rsi,[rip+0x79712d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2772972: mov    rdi,rbx
    0x2772975: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277297a: lea    rsi,[rip+0x7f34cd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2772981: mov    rdi,rbx
    0x2772984: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772989: mov    esi,0xfffffffd
    0x277298e: mov    rdi,rbx
    0x2772991: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772996: mov    esi,0xfffffffe
    0x277299b: mov    rdi,rbx
    0x277299e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27729a3: mov    esi,0xfffffffd
    0x27729a8: mov    rdi,rbx
    0x27729ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27729b0: lea    rsi,[rip+0x802c6d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27729b7: mov    rdi,rbx
    0x27729ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27729bf: call   1efd750 <GameCore::Cache::Lua::ICityGold::GetTypeName()@plt>
    0x27729c4: mov    rdi,rbx
    0x27729c7: mov    rsi,rax
    0x27729ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27729cf: mov    esi,0xfffffffd
    0x27729d4: mov    rdi,rbx
    0x27729d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27729dc: mov    esi,0xffffffff
    0x27729e1: mov    rdi,rbx
    0x27729e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27729e9: call   1efd750 <GameCore::Cache::Lua::ICityGold::GetTypeName()@plt>
    0x27729ee: mov    rdi,rbx
    0x27729f1: mov    rsi,rax
    0x27729f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27729f9: mov    rbp,QWORD PTR [rip+0x13a0390]        # 3b12d90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::ms_pkInitializer-0xefc20>
    0x2772a00: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772a05: jne    2772a0f
    0x2772a07: mov    rdi,rbx
    0x2772a0a: call   1f01fd0 <GameCore::Cache::Lua::ICityGold::Register(lua_State*)@plt>
    0x2772a0f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2772a13: mov    rax,QWORD PTR [rbp+0x0]
    0x2772a17: mov    r15,QWORD PTR [rax]
    0x2772a1a: mov    rdi,rbx
    0x2772a1d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772a22: mov    rdi,rbp
    0x2772a25: mov    rsi,rbx
    0x2772a28: mov    edx,eax
    0x2772a2a: call   r15
    0x2772a2d: mov    rdi,rbx
    0x2772a30: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772a35: mov    r15d,eax
    0x2772a38: lea    rsi,[rip+0x797054]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2772a3f: mov    rdi,rbx
    0x2772a42: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772a47: mov    esi,0xfffffffe
    0x2772a4c: mov    rdi,rbx
    0x2772a4f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772a54: mov    rdi,rbx
    0x2772a57: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772a5c: mov    ebp,eax
    0x2772a5e: mov    rdi,rbx
    0x2772a61: mov    rsi,r14
    0x2772a64: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772a69: mov    esi,0xfffffffe
    0x2772a6e: mov    rdi,rbx
    0x2772a71: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772a76: mov    esi,0xffffffff
    0x2772a7b: mov    rdi,rbx
    0x2772a7e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772a83: test   eax,eax
    0x2772a85: je     2772b2b
    0x2772a8b: mov    esi,0x1
    0x2772a90: mov    rdi,rbx
    0x2772a93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772a98: xor    esi,esi
    0x2772a9a: mov    edx,0x1
    0x2772a9f: mov    rdi,rbx
    0x2772aa2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772aa7: mov    rdi,rbx
    0x2772aaa: mov    rsi,r14
    0x2772aad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772ab2: lea    rdx,[rip+0x796854]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2772ab9: mov    esi,0xfffffffe
    0x2772abe: mov    rdi,rbx
    0x2772ac1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2772ac6: xor    esi,esi
    0x2772ac8: mov    edx,0x1
    0x2772acd: mov    rdi,rbx
    0x2772ad0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772ad5: lea    rsi,[rip+0x796fca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2772adc: mov    rdi,rbx
    0x2772adf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772ae4: mov    rdi,rbx
    0x2772ae7: mov    esi,r15d
    0x2772aea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772aef: mov    esi,0xfffffffd
    0x2772af4: mov    rdi,rbx
    0x2772af7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772afc: mov    esi,0xfffffffe
    0x2772b01: mov    rdi,rbx
    0x2772b04: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772b09: mov    rdi,rbx
    0x2772b0c: mov    rsi,r14
    0x2772b0f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772b14: mov    esi,0xfffffffe
    0x2772b19: mov    rdi,rbx
    0x2772b1c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772b21: mov    rdi,rbx
    0x2772b24: mov    esi,ebp
    0x2772b26: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772b2b: mov    rdi,rbx
    0x2772b2e: mov    esi,ebp
    0x2772b30: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2772b35: mov    rdi,rbx
    0x2772b38: mov    esi,r15d
    0x2772b3b: add    rsp,0x8
    0x2772b3f: pop    rbx
    0x2772b40: pop    r14
    0x2772b42: pop    r15
    0x2772b44: pop    rbp
    0x2772b45: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2772b4a: mov    rdi,rbx
    0x2772b4d: add    rsp,0x8
    0x2772b51: pop    rbx
    0x2772b52: pop    r14
    0x2772b54: pop    r15
    0x2772b56: pop    rbp
    0x2772b57: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27728f0";
}
// XP2 pending 0x277af80
GameCore::Cache::City::Gold * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277af80: push   rbp
    0x277af81: push   r15
    0x277af83: push   r14
    0x277af85: push   r13
    0x277af87: push   r12
    0x277af89: push   rbx
    0x277af8a: push   rax
    0x277af8b: mov    r14d,edx
    0x277af8e: mov    ebp,esi
    0x277af90: mov    rbx,rdi
    0x277af93: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277af98: mov    r15d,eax
    0x277af9b: call   1efd750 <GameCore::Cache::Lua::ICityGold::GetTypeName()@plt>
    0x277afa0: mov    rdi,rbx
    0x277afa3: mov    esi,ebp
    0x277afa5: mov    rdx,rax
    0x277afa8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277afad: test   al,al
    0x277afaf: je     277afff
    0x277afb1: mov    rdi,rbx
    0x277afb4: mov    esi,ebp
    0x277afb6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277afbb: mov    r13b,0x1
    0x277afbe: cmp    eax,0x5
    0x277afc1: jne    277b03f
    0x277afc3: lea    rdx,[rip+0x78e343]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277afca: mov    rdi,rbx
    0x277afcd: mov    esi,ebp
    0x277afcf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277afd4: mov    esi,0xffffffff
    0x277afd9: mov    rdi,rbx
    0x277afdc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277afe1: cmp    eax,0x2
    0x277afe4: jne    277b03f
    0x277afe6: mov    esi,0xffffffff
    0x277afeb: mov    rdi,rbx
    0x277afee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277aff3: mov    r12,rax
    0x277aff6: test   r12,r12
    0x277aff9: sete   r13b
    0x277affd: jmp    277b042
    0x277afff: mov    r13b,0x1
    0x277b002: xor    r12d,r12d
    0x277b005: test   r13b,r13b
    0x277b008: je     277b02d
    0x277b00a: test   r14b,r14b
    0x277b00d: je     277b02d
    0x277b00f: cmp    ebp,0x1
    0x277b012: jne    277b025
    0x277b014: lea    rsi,[rip+0x78e2fd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277b01b: xor    eax,eax
    0x277b01d: mov    rdi,rbx
    0x277b020: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277b025: mov    rdi,rbx
    0x277b028: call   1ee9a90 <GameCore::Cache::Lua::ICityGold::HandleMissingInstance(lua_State*)@plt>
    0x277b02d: mov    rax,r12
    0x277b030: add    rsp,0x8
    0x277b034: pop    rbx
    0x277b035: pop    r12
    0x277b037: pop    r13
    0x277b039: pop    r14
    0x277b03b: pop    r15
    0x277b03d: pop    rbp
    0x277b03e: ret
    0x277b03f: xor    r12d,r12d
    0x277b042: mov    rdi,rbx
    0x277b045: mov    esi,r15d
    0x277b048: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277b04d: test   r13b,r13b
    0x277b050: jne    277b00a
    0x277b052: jmp    277b02d
    */
    throw "TODO: reconstruct 0x277af80";
}
// XP2 pending 0x277af70
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277af70: lea    rsi,[rip+0x78e37d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x277af77: xor    eax,eax
    0x277af79: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x277af70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>
// XP2 pending 0x2772b70
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::Push(lua_State * L, GameCore::Cache::City::Growth * pkType) {
    /* XP2 assembly
    0x2772b70: push   rbp
    0x2772b71: push   r15
    0x2772b73: push   r14
    0x2772b75: push   rbx
    0x2772b76: push   rax
    0x2772b77: mov    r14,rsi
    0x2772b7a: mov    rbx,rdi
    0x2772b7d: test   r14,r14
    0x2772b80: je     2772dca
    0x2772b86: call   1f15160 <GameCore::Cache::Lua::ICityGrowth::GetTypeName()@plt>
    0x2772b8b: mov    rdi,rbx
    0x2772b8e: mov    rsi,rax
    0x2772b91: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2772b96: mov    esi,0xffffffff
    0x2772b9b: mov    rdi,rbx
    0x2772b9e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772ba3: test   eax,eax
    0x2772ba5: je     2772cad
    0x2772bab: mov    esi,0x1
    0x2772bb0: mov    rdi,rbx
    0x2772bb3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772bb8: xor    esi,esi
    0x2772bba: xor    edx,edx
    0x2772bbc: mov    rdi,rbx
    0x2772bbf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772bc4: lea    rsi,[rip+0x796ec8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2772bcb: mov    rdi,rbx
    0x2772bce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772bd3: xor    esi,esi
    0x2772bd5: xor    edx,edx
    0x2772bd7: mov    rdi,rbx
    0x2772bda: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772bdf: xor    esi,esi
    0x2772be1: xor    edx,edx
    0x2772be3: mov    rdi,rbx
    0x2772be6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772beb: lea    rsi,[rip+0x796ead]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2772bf2: mov    rdi,rbx
    0x2772bf5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772bfa: lea    rsi,[rip+0x7f324d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2772c01: mov    rdi,rbx
    0x2772c04: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772c09: mov    esi,0xfffffffd
    0x2772c0e: mov    rdi,rbx
    0x2772c11: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772c16: mov    esi,0xfffffffe
    0x2772c1b: mov    rdi,rbx
    0x2772c1e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772c23: mov    esi,0xfffffffd
    0x2772c28: mov    rdi,rbx
    0x2772c2b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772c30: lea    rsi,[rip+0x8029ed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2772c37: mov    rdi,rbx
    0x2772c3a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772c3f: call   1f15160 <GameCore::Cache::Lua::ICityGrowth::GetTypeName()@plt>
    0x2772c44: mov    rdi,rbx
    0x2772c47: mov    rsi,rax
    0x2772c4a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772c4f: mov    esi,0xfffffffd
    0x2772c54: mov    rdi,rbx
    0x2772c57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772c5c: mov    esi,0xffffffff
    0x2772c61: mov    rdi,rbx
    0x2772c64: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772c69: call   1f15160 <GameCore::Cache::Lua::ICityGrowth::GetTypeName()@plt>
    0x2772c6e: mov    rdi,rbx
    0x2772c71: mov    rsi,rax
    0x2772c74: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2772c79: mov    rbp,QWORD PTR [rip+0x139eba0]        # 3b11820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::ms_pkInitializer-0xf11a0>
    0x2772c80: cmp    QWORD PTR [rbp+0x0],0x0
    0x2772c85: jne    2772c8f
    0x2772c87: mov    rdi,rbx
    0x2772c8a: call   1f803f0 <GameCore::Cache::Lua::ICityGrowth::Register(lua_State*)@plt>
    0x2772c8f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2772c93: mov    rax,QWORD PTR [rbp+0x0]
    0x2772c97: mov    r15,QWORD PTR [rax]
    0x2772c9a: mov    rdi,rbx
    0x2772c9d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772ca2: mov    rdi,rbp
    0x2772ca5: mov    rsi,rbx
    0x2772ca8: mov    edx,eax
    0x2772caa: call   r15
    0x2772cad: mov    rdi,rbx
    0x2772cb0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772cb5: mov    r15d,eax
    0x2772cb8: lea    rsi,[rip+0x796dd4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2772cbf: mov    rdi,rbx
    0x2772cc2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772cc7: mov    esi,0xfffffffe
    0x2772ccc: mov    rdi,rbx
    0x2772ccf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772cd4: mov    rdi,rbx
    0x2772cd7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2772cdc: mov    ebp,eax
    0x2772cde: mov    rdi,rbx
    0x2772ce1: mov    rsi,r14
    0x2772ce4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772ce9: mov    esi,0xfffffffe
    0x2772cee: mov    rdi,rbx
    0x2772cf1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2772cf6: mov    esi,0xffffffff
    0x2772cfb: mov    rdi,rbx
    0x2772cfe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2772d03: test   eax,eax
    0x2772d05: je     2772dab
    0x2772d0b: mov    esi,0x1
    0x2772d10: mov    rdi,rbx
    0x2772d13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2772d18: xor    esi,esi
    0x2772d1a: mov    edx,0x1
    0x2772d1f: mov    rdi,rbx
    0x2772d22: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772d27: mov    rdi,rbx
    0x2772d2a: mov    rsi,r14
    0x2772d2d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772d32: lea    rdx,[rip+0x7965d4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2772d39: mov    esi,0xfffffffe
    0x2772d3e: mov    rdi,rbx
    0x2772d41: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2772d46: xor    esi,esi
    0x2772d48: mov    edx,0x1
    0x2772d4d: mov    rdi,rbx
    0x2772d50: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2772d55: lea    rsi,[rip+0x796d4a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2772d5c: mov    rdi,rbx
    0x2772d5f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2772d64: mov    rdi,rbx
    0x2772d67: mov    esi,r15d
    0x2772d6a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772d6f: mov    esi,0xfffffffd
    0x2772d74: mov    rdi,rbx
    0x2772d77: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772d7c: mov    esi,0xfffffffe
    0x2772d81: mov    rdi,rbx
    0x2772d84: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2772d89: mov    rdi,rbx
    0x2772d8c: mov    rsi,r14
    0x2772d8f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2772d94: mov    esi,0xfffffffe
    0x2772d99: mov    rdi,rbx
    0x2772d9c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2772da1: mov    rdi,rbx
    0x2772da4: mov    esi,ebp
    0x2772da6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2772dab: mov    rdi,rbx
    0x2772dae: mov    esi,ebp
    0x2772db0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2772db5: mov    rdi,rbx
    0x2772db8: mov    esi,r15d
    0x2772dbb: add    rsp,0x8
    0x2772dbf: pop    rbx
    0x2772dc0: pop    r14
    0x2772dc2: pop    r15
    0x2772dc4: pop    rbp
    0x2772dc5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2772dca: mov    rdi,rbx
    0x2772dcd: add    rsp,0x8
    0x2772dd1: pop    rbx
    0x2772dd2: pop    r14
    0x2772dd4: pop    r15
    0x2772dd6: pop    rbp
    0x2772dd7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2772b70";
}
// XP2 pending 0x277ba20
GameCore::Cache::City::Growth * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277ba20: push   rbp
    0x277ba21: push   r15
    0x277ba23: push   r14
    0x277ba25: push   r13
    0x277ba27: push   r12
    0x277ba29: push   rbx
    0x277ba2a: push   rax
    0x277ba2b: mov    r14d,edx
    0x277ba2e: mov    ebp,esi
    0x277ba30: mov    rbx,rdi
    0x277ba33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277ba38: mov    r15d,eax
    0x277ba3b: call   1f15160 <GameCore::Cache::Lua::ICityGrowth::GetTypeName()@plt>
    0x277ba40: mov    rdi,rbx
    0x277ba43: mov    esi,ebp
    0x277ba45: mov    rdx,rax
    0x277ba48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277ba4d: test   al,al
    0x277ba4f: je     277ba9f
    0x277ba51: mov    rdi,rbx
    0x277ba54: mov    esi,ebp
    0x277ba56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277ba5b: mov    r13b,0x1
    0x277ba5e: cmp    eax,0x5
    0x277ba61: jne    277badf
    0x277ba63: lea    rdx,[rip+0x78d8a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277ba6a: mov    rdi,rbx
    0x277ba6d: mov    esi,ebp
    0x277ba6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277ba74: mov    esi,0xffffffff
    0x277ba79: mov    rdi,rbx
    0x277ba7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277ba81: cmp    eax,0x2
    0x277ba84: jne    277badf
    0x277ba86: mov    esi,0xffffffff
    0x277ba8b: mov    rdi,rbx
    0x277ba8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277ba93: mov    r12,rax
    0x277ba96: test   r12,r12
    0x277ba99: sete   r13b
    0x277ba9d: jmp    277bae2
    0x277ba9f: mov    r13b,0x1
    0x277baa2: xor    r12d,r12d
    0x277baa5: test   r13b,r13b
    0x277baa8: je     277bacd
    0x277baaa: test   r14b,r14b
    0x277baad: je     277bacd
    0x277baaf: cmp    ebp,0x1
    0x277bab2: jne    277bac5
    0x277bab4: lea    rsi,[rip+0x78d85d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277babb: xor    eax,eax
    0x277babd: mov    rdi,rbx
    0x277bac0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277bac5: mov    rdi,rbx
    0x277bac8: call   1e27710 <GameCore::Cache::Lua::ICityGrowth::HandleMissingInstance(lua_State*)@plt>
    0x277bacd: mov    rax,r12
    0x277bad0: add    rsp,0x8
    0x277bad4: pop    rbx
    0x277bad5: pop    r12
    0x277bad7: pop    r13
    0x277bad9: pop    r14
    0x277badb: pop    r15
    0x277badd: pop    rbp
    0x277bade: ret
    0x277badf: xor    r12d,r12d
    0x277bae2: mov    rdi,rbx
    0x277bae5: mov    esi,r15d
    0x277bae8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277baed: test   r13b,r13b
    0x277baf0: jne    277baaa
    0x277baf2: jmp    277bacd
    */
    throw "TODO: reconstruct 0x277ba20";
}
// XP2 pending 0x277b7c0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277b7c0: lea    rsi,[rip+0x78db2d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x277b7c7: xor    eax,eax
    0x277b7c9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x277b7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>
// XP2 pending 0x2773070
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::Push(lua_State * L, GameCore::Cache::City::Religion * pkType) {
    /* XP2 assembly
    0x2773070: push   rbp
    0x2773071: push   r15
    0x2773073: push   r14
    0x2773075: push   rbx
    0x2773076: push   rax
    0x2773077: mov    r14,rsi
    0x277307a: mov    rbx,rdi
    0x277307d: test   r14,r14
    0x2773080: je     27732ca
    0x2773086: call   1e6a520 <GameCore::Cache::Lua::ICityReligion::GetTypeName()@plt>
    0x277308b: mov    rdi,rbx
    0x277308e: mov    rsi,rax
    0x2773091: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2773096: mov    esi,0xffffffff
    0x277309b: mov    rdi,rbx
    0x277309e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27730a3: test   eax,eax
    0x27730a5: je     27731ad
    0x27730ab: mov    esi,0x1
    0x27730b0: mov    rdi,rbx
    0x27730b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27730b8: xor    esi,esi
    0x27730ba: xor    edx,edx
    0x27730bc: mov    rdi,rbx
    0x27730bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27730c4: lea    rsi,[rip+0x7969c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27730cb: mov    rdi,rbx
    0x27730ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27730d3: xor    esi,esi
    0x27730d5: xor    edx,edx
    0x27730d7: mov    rdi,rbx
    0x27730da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27730df: xor    esi,esi
    0x27730e1: xor    edx,edx
    0x27730e3: mov    rdi,rbx
    0x27730e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27730eb: lea    rsi,[rip+0x7969ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27730f2: mov    rdi,rbx
    0x27730f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27730fa: lea    rsi,[rip+0x7f2d4d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2773101: mov    rdi,rbx
    0x2773104: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773109: mov    esi,0xfffffffd
    0x277310e: mov    rdi,rbx
    0x2773111: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2773116: mov    esi,0xfffffffe
    0x277311b: mov    rdi,rbx
    0x277311e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2773123: mov    esi,0xfffffffd
    0x2773128: mov    rdi,rbx
    0x277312b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2773130: lea    rsi,[rip+0x8024ed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2773137: mov    rdi,rbx
    0x277313a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277313f: call   1e6a520 <GameCore::Cache::Lua::ICityReligion::GetTypeName()@plt>
    0x2773144: mov    rdi,rbx
    0x2773147: mov    rsi,rax
    0x277314a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277314f: mov    esi,0xfffffffd
    0x2773154: mov    rdi,rbx
    0x2773157: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277315c: mov    esi,0xffffffff
    0x2773161: mov    rdi,rbx
    0x2773164: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2773169: call   1e6a520 <GameCore::Cache::Lua::ICityReligion::GetTypeName()@plt>
    0x277316e: mov    rdi,rbx
    0x2773171: mov    rsi,rax
    0x2773174: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2773179: mov    rbp,QWORD PTR [rip+0x13ad6f8]        # 3b20878 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::ms_pkInitializer-0xe2168>
    0x2773180: cmp    QWORD PTR [rbp+0x0],0x0
    0x2773185: jne    277318f
    0x2773187: mov    rdi,rbx
    0x277318a: call   1e9e6a0 <GameCore::Cache::Lua::ICityReligion::Register(lua_State*)@plt>
    0x277318f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2773193: mov    rax,QWORD PTR [rbp+0x0]
    0x2773197: mov    r15,QWORD PTR [rax]
    0x277319a: mov    rdi,rbx
    0x277319d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27731a2: mov    rdi,rbp
    0x27731a5: mov    rsi,rbx
    0x27731a8: mov    edx,eax
    0x27731aa: call   r15
    0x27731ad: mov    rdi,rbx
    0x27731b0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27731b5: mov    r15d,eax
    0x27731b8: lea    rsi,[rip+0x7968d4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27731bf: mov    rdi,rbx
    0x27731c2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27731c7: mov    esi,0xfffffffe
    0x27731cc: mov    rdi,rbx
    0x27731cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27731d4: mov    rdi,rbx
    0x27731d7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27731dc: mov    ebp,eax
    0x27731de: mov    rdi,rbx
    0x27731e1: mov    rsi,r14
    0x27731e4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27731e9: mov    esi,0xfffffffe
    0x27731ee: mov    rdi,rbx
    0x27731f1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27731f6: mov    esi,0xffffffff
    0x27731fb: mov    rdi,rbx
    0x27731fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2773203: test   eax,eax
    0x2773205: je     27732ab
    0x277320b: mov    esi,0x1
    0x2773210: mov    rdi,rbx
    0x2773213: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2773218: xor    esi,esi
    0x277321a: mov    edx,0x1
    0x277321f: mov    rdi,rbx
    0x2773222: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2773227: mov    rdi,rbx
    0x277322a: mov    rsi,r14
    0x277322d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773232: lea    rdx,[rip+0x7960d4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2773239: mov    esi,0xfffffffe
    0x277323e: mov    rdi,rbx
    0x2773241: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2773246: xor    esi,esi
    0x2773248: mov    edx,0x1
    0x277324d: mov    rdi,rbx
    0x2773250: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2773255: lea    rsi,[rip+0x79684a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x277325c: mov    rdi,rbx
    0x277325f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773264: mov    rdi,rbx
    0x2773267: mov    esi,r15d
    0x277326a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277326f: mov    esi,0xfffffffd
    0x2773274: mov    rdi,rbx
    0x2773277: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277327c: mov    esi,0xfffffffe
    0x2773281: mov    rdi,rbx
    0x2773284: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2773289: mov    rdi,rbx
    0x277328c: mov    rsi,r14
    0x277328f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773294: mov    esi,0xfffffffe
    0x2773299: mov    rdi,rbx
    0x277329c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27732a1: mov    rdi,rbx
    0x27732a4: mov    esi,ebp
    0x27732a6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27732ab: mov    rdi,rbx
    0x27732ae: mov    esi,ebp
    0x27732b0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27732b5: mov    rdi,rbx
    0x27732b8: mov    esi,r15d
    0x27732bb: add    rsp,0x8
    0x27732bf: pop    rbx
    0x27732c0: pop    r14
    0x27732c2: pop    r15
    0x27732c4: pop    rbp
    0x27732c5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27732ca: mov    rdi,rbx
    0x27732cd: add    rsp,0x8
    0x27732d1: pop    rbx
    0x27732d2: pop    r14
    0x27732d4: pop    r15
    0x27732d6: pop    rbp
    0x27732d7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2773070";
}
// XP2 pending 0x277f520
GameCore::Cache::City::Religion * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277f520: push   rbp
    0x277f521: push   r15
    0x277f523: push   r14
    0x277f525: push   r13
    0x277f527: push   r12
    0x277f529: push   rbx
    0x277f52a: push   rax
    0x277f52b: mov    r14d,edx
    0x277f52e: mov    ebp,esi
    0x277f530: mov    rbx,rdi
    0x277f533: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277f538: mov    r15d,eax
    0x277f53b: call   1e6a520 <GameCore::Cache::Lua::ICityReligion::GetTypeName()@plt>
    0x277f540: mov    rdi,rbx
    0x277f543: mov    esi,ebp
    0x277f545: mov    rdx,rax
    0x277f548: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277f54d: test   al,al
    0x277f54f: je     277f59f
    0x277f551: mov    rdi,rbx
    0x277f554: mov    esi,ebp
    0x277f556: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277f55b: mov    r13b,0x1
    0x277f55e: cmp    eax,0x5
    0x277f561: jne    277f5df
    0x277f563: lea    rdx,[rip+0x789da3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277f56a: mov    rdi,rbx
    0x277f56d: mov    esi,ebp
    0x277f56f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277f574: mov    esi,0xffffffff
    0x277f579: mov    rdi,rbx
    0x277f57c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277f581: cmp    eax,0x2
    0x277f584: jne    277f5df
    0x277f586: mov    esi,0xffffffff
    0x277f58b: mov    rdi,rbx
    0x277f58e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277f593: mov    r12,rax
    0x277f596: test   r12,r12
    0x277f599: sete   r13b
    0x277f59d: jmp    277f5e2
    0x277f59f: mov    r13b,0x1
    0x277f5a2: xor    r12d,r12d
    0x277f5a5: test   r13b,r13b
    0x277f5a8: je     277f5cd
    0x277f5aa: test   r14b,r14b
    0x277f5ad: je     277f5cd
    0x277f5af: cmp    ebp,0x1
    0x277f5b2: jne    277f5c5
    0x277f5b4: lea    rsi,[rip+0x789d5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277f5bb: xor    eax,eax
    0x277f5bd: mov    rdi,rbx
    0x277f5c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277f5c5: mov    rdi,rbx
    0x277f5c8: call   1f1de10 <GameCore::Cache::Lua::ICityReligion::HandleMissingInstance(lua_State*)@plt>
    0x277f5cd: mov    rax,r12
    0x277f5d0: add    rsp,0x8
    0x277f5d4: pop    rbx
    0x277f5d5: pop    r12
    0x277f5d7: pop    r13
    0x277f5d9: pop    r14
    0x277f5db: pop    r15
    0x277f5dd: pop    rbp
    0x277f5de: ret
    0x277f5df: xor    r12d,r12d
    0x277f5e2: mov    rdi,rbx
    0x277f5e5: mov    esi,r15d
    0x277f5e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277f5ed: test   r13b,r13b
    0x277f5f0: jne    277f5aa
    0x277f5f2: jmp    277f5cd
    */
    throw "TODO: reconstruct 0x277f520";
}
// XP2 pending 0x277f7c0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetStartingArgIndex() {
    /* XP2 assembly
    0x277f7c0: mov    eax,0x2
    0x277f7c5: ret
    */
    throw "TODO: reconstruct 0x277f7c0";
}
// XP2 pending 0x277f4b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277f4b0: lea    rsi,[rip+0x789e3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x277f4b7: xor    eax,eax
    0x277f4b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x277f4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>
// XP2 pending 0x27732f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::Push(lua_State * L, GameCore::Cache::City::Trade * pkType) {
    /* XP2 assembly
    0x27732f0: push   rbp
    0x27732f1: push   r15
    0x27732f3: push   r14
    0x27732f5: push   rbx
    0x27732f6: push   rax
    0x27732f7: mov    r14,rsi
    0x27732fa: mov    rbx,rdi
    0x27732fd: test   r14,r14
    0x2773300: je     277354a
    0x2773306: call   1ebefd0 <GameCore::Cache::Lua::ICityTrade::GetTypeName()@plt>
    0x277330b: mov    rdi,rbx
    0x277330e: mov    rsi,rax
    0x2773311: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2773316: mov    esi,0xffffffff
    0x277331b: mov    rdi,rbx
    0x277331e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2773323: test   eax,eax
    0x2773325: je     277342d
    0x277332b: mov    esi,0x1
    0x2773330: mov    rdi,rbx
    0x2773333: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2773338: xor    esi,esi
    0x277333a: xor    edx,edx
    0x277333c: mov    rdi,rbx
    0x277333f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2773344: lea    rsi,[rip+0x796748]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277334b: mov    rdi,rbx
    0x277334e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773353: xor    esi,esi
    0x2773355: xor    edx,edx
    0x2773357: mov    rdi,rbx
    0x277335a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277335f: xor    esi,esi
    0x2773361: xor    edx,edx
    0x2773363: mov    rdi,rbx
    0x2773366: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277336b: lea    rsi,[rip+0x79672d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2773372: mov    rdi,rbx
    0x2773375: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277337a: lea    rsi,[rip+0x7f2acd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2773381: mov    rdi,rbx
    0x2773384: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773389: mov    esi,0xfffffffd
    0x277338e: mov    rdi,rbx
    0x2773391: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2773396: mov    esi,0xfffffffe
    0x277339b: mov    rdi,rbx
    0x277339e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27733a3: mov    esi,0xfffffffd
    0x27733a8: mov    rdi,rbx
    0x27733ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27733b0: lea    rsi,[rip+0x80226d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27733b7: mov    rdi,rbx
    0x27733ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27733bf: call   1ebefd0 <GameCore::Cache::Lua::ICityTrade::GetTypeName()@plt>
    0x27733c4: mov    rdi,rbx
    0x27733c7: mov    rsi,rax
    0x27733ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27733cf: mov    esi,0xfffffffd
    0x27733d4: mov    rdi,rbx
    0x27733d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27733dc: mov    esi,0xffffffff
    0x27733e1: mov    rdi,rbx
    0x27733e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27733e9: call   1ebefd0 <GameCore::Cache::Lua::ICityTrade::GetTypeName()@plt>
    0x27733ee: mov    rdi,rbx
    0x27733f1: mov    rsi,rax
    0x27733f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27733f9: mov    rbp,QWORD PTR [rip+0x13970e8]        # 3b0a4e8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::ms_pkInitializer-0xf8508>
    0x2773400: cmp    QWORD PTR [rbp+0x0],0x0
    0x2773405: jne    277340f
    0x2773407: mov    rdi,rbx
    0x277340a: call   1e823a0 <GameCore::Cache::Lua::ICityTrade::Register(lua_State*)@plt>
    0x277340f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2773413: mov    rax,QWORD PTR [rbp+0x0]
    0x2773417: mov    r15,QWORD PTR [rax]
    0x277341a: mov    rdi,rbx
    0x277341d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2773422: mov    rdi,rbp
    0x2773425: mov    rsi,rbx
    0x2773428: mov    edx,eax
    0x277342a: call   r15
    0x277342d: mov    rdi,rbx
    0x2773430: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2773435: mov    r15d,eax
    0x2773438: lea    rsi,[rip+0x796654]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277343f: mov    rdi,rbx
    0x2773442: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2773447: mov    esi,0xfffffffe
    0x277344c: mov    rdi,rbx
    0x277344f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2773454: mov    rdi,rbx
    0x2773457: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277345c: mov    ebp,eax
    0x277345e: mov    rdi,rbx
    0x2773461: mov    rsi,r14
    0x2773464: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773469: mov    esi,0xfffffffe
    0x277346e: mov    rdi,rbx
    0x2773471: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2773476: mov    esi,0xffffffff
    0x277347b: mov    rdi,rbx
    0x277347e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2773483: test   eax,eax
    0x2773485: je     277352b
    0x277348b: mov    esi,0x1
    0x2773490: mov    rdi,rbx
    0x2773493: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2773498: xor    esi,esi
    0x277349a: mov    edx,0x1
    0x277349f: mov    rdi,rbx
    0x27734a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27734a7: mov    rdi,rbx
    0x27734aa: mov    rsi,r14
    0x27734ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27734b2: lea    rdx,[rip+0x795e54]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27734b9: mov    esi,0xfffffffe
    0x27734be: mov    rdi,rbx
    0x27734c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27734c6: xor    esi,esi
    0x27734c8: mov    edx,0x1
    0x27734cd: mov    rdi,rbx
    0x27734d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27734d5: lea    rsi,[rip+0x7965ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27734dc: mov    rdi,rbx
    0x27734df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27734e4: mov    rdi,rbx
    0x27734e7: mov    esi,r15d
    0x27734ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27734ef: mov    esi,0xfffffffd
    0x27734f4: mov    rdi,rbx
    0x27734f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27734fc: mov    esi,0xfffffffe
    0x2773501: mov    rdi,rbx
    0x2773504: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2773509: mov    rdi,rbx
    0x277350c: mov    rsi,r14
    0x277350f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2773514: mov    esi,0xfffffffe
    0x2773519: mov    rdi,rbx
    0x277351c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2773521: mov    rdi,rbx
    0x2773524: mov    esi,ebp
    0x2773526: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277352b: mov    rdi,rbx
    0x277352e: mov    esi,ebp
    0x2773530: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2773535: mov    rdi,rbx
    0x2773538: mov    esi,r15d
    0x277353b: add    rsp,0x8
    0x277353f: pop    rbx
    0x2773540: pop    r14
    0x2773542: pop    r15
    0x2773544: pop    rbp
    0x2773545: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x277354a: mov    rdi,rbx
    0x277354d: add    rsp,0x8
    0x2773551: pop    rbx
    0x2773552: pop    r14
    0x2773554: pop    r15
    0x2773556: pop    rbp
    0x2773557: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27732f0";
}
// XP2 pending 0x277feb0
GameCore::Cache::City::Trade * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277feb0: push   rbp
    0x277feb1: push   r15
    0x277feb3: push   r14
    0x277feb5: push   r13
    0x277feb7: push   r12
    0x277feb9: push   rbx
    0x277feba: push   rax
    0x277febb: mov    r14d,edx
    0x277febe: mov    ebp,esi
    0x277fec0: mov    rbx,rdi
    0x277fec3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277fec8: mov    r15d,eax
    0x277fecb: call   1ebefd0 <GameCore::Cache::Lua::ICityTrade::GetTypeName()@plt>
    0x277fed0: mov    rdi,rbx
    0x277fed3: mov    esi,ebp
    0x277fed5: mov    rdx,rax
    0x277fed8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277fedd: test   al,al
    0x277fedf: je     277ff2f
    0x277fee1: mov    rdi,rbx
    0x277fee4: mov    esi,ebp
    0x277fee6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277feeb: mov    r13b,0x1
    0x277feee: cmp    eax,0x5
    0x277fef1: jne    277ff6f
    0x277fef3: lea    rdx,[rip+0x789413]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277fefa: mov    rdi,rbx
    0x277fefd: mov    esi,ebp
    0x277feff: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277ff04: mov    esi,0xffffffff
    0x277ff09: mov    rdi,rbx
    0x277ff0c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277ff11: cmp    eax,0x2
    0x277ff14: jne    277ff6f
    0x277ff16: mov    esi,0xffffffff
    0x277ff1b: mov    rdi,rbx
    0x277ff1e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277ff23: mov    r12,rax
    0x277ff26: test   r12,r12
    0x277ff29: sete   r13b
    0x277ff2d: jmp    277ff72
    0x277ff2f: mov    r13b,0x1
    0x277ff32: xor    r12d,r12d
    0x277ff35: test   r13b,r13b
    0x277ff38: je     277ff5d
    0x277ff3a: test   r14b,r14b
    0x277ff3d: je     277ff5d
    0x277ff3f: cmp    ebp,0x1
    0x277ff42: jne    277ff55
    0x277ff44: lea    rsi,[rip+0x7893cd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277ff4b: xor    eax,eax
    0x277ff4d: mov    rdi,rbx
    0x277ff50: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277ff55: mov    rdi,rbx
    0x277ff58: call   1e2bbe0 <GameCore::Cache::Lua::ICityTrade::HandleMissingInstance(lua_State*)@plt>
    0x277ff5d: mov    rax,r12
    0x277ff60: add    rsp,0x8
    0x277ff64: pop    rbx
    0x277ff65: pop    r12
    0x277ff67: pop    r13
    0x277ff69: pop    r14
    0x277ff6b: pop    r15
    0x277ff6d: pop    rbp
    0x277ff6e: ret
    0x277ff6f: xor    r12d,r12d
    0x277ff72: mov    rdi,rbx
    0x277ff75: mov    esi,r15d
    0x277ff78: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277ff7d: test   r13b,r13b
    0x277ff80: jne    277ff3a
    0x277ff82: jmp    277ff5d
    */
    throw "TODO: reconstruct 0x277feb0";
}
// XP2 pending 0x2780040
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2780040: mov    eax,0x2
    0x2780045: ret
    */
    throw "TODO: reconstruct 0x2780040";
}
// XP2 pending 0x277fe80
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277fe80: lea    rsi,[rip+0x78946d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x277fe87: xor    eax,eax
    0x277fe89: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x277fe80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>
// XP2 pending 0x277a710
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State * L, GameCore::Cache::District::Instance * pkType) {
    /* XP2 assembly
    0x277a710: push   rbp
    0x277a711: push   r15
    0x277a713: push   r14
    0x277a715: push   rbx
    0x277a716: push   rax
    0x277a717: mov    r14,rsi
    0x277a71a: mov    rbx,rdi
    0x277a71d: test   r14,r14
    0x277a720: je     277a96a
    0x277a726: call   1f89a00 <GameCore::Cache::Lua::IDistrict::GetTypeName()@plt>
    0x277a72b: mov    rdi,rbx
    0x277a72e: mov    rsi,rax
    0x277a731: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x277a736: mov    esi,0xffffffff
    0x277a73b: mov    rdi,rbx
    0x277a73e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x277a743: test   eax,eax
    0x277a745: je     277a84d
    0x277a74b: mov    esi,0x1
    0x277a750: mov    rdi,rbx
    0x277a753: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277a758: xor    esi,esi
    0x277a75a: xor    edx,edx
    0x277a75c: mov    rdi,rbx
    0x277a75f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277a764: lea    rsi,[rip+0x78f328]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277a76b: mov    rdi,rbx
    0x277a76e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a773: xor    esi,esi
    0x277a775: xor    edx,edx
    0x277a777: mov    rdi,rbx
    0x277a77a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277a77f: xor    esi,esi
    0x277a781: xor    edx,edx
    0x277a783: mov    rdi,rbx
    0x277a786: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277a78b: lea    rsi,[rip+0x78f30d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x277a792: mov    rdi,rbx
    0x277a795: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a79a: lea    rsi,[rip+0x7eb6ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x277a7a1: mov    rdi,rbx
    0x277a7a4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a7a9: mov    esi,0xfffffffd
    0x277a7ae: mov    rdi,rbx
    0x277a7b1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277a7b6: mov    esi,0xfffffffe
    0x277a7bb: mov    rdi,rbx
    0x277a7be: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x277a7c3: mov    esi,0xfffffffd
    0x277a7c8: mov    rdi,rbx
    0x277a7cb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277a7d0: lea    rsi,[rip+0x7fae4d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x277a7d7: mov    rdi,rbx
    0x277a7da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a7df: call   1f89a00 <GameCore::Cache::Lua::IDistrict::GetTypeName()@plt>
    0x277a7e4: mov    rdi,rbx
    0x277a7e7: mov    rsi,rax
    0x277a7ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a7ef: mov    esi,0xfffffffd
    0x277a7f4: mov    rdi,rbx
    0x277a7f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277a7fc: mov    esi,0xffffffff
    0x277a801: mov    rdi,rbx
    0x277a804: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a809: call   1f89a00 <GameCore::Cache::Lua::IDistrict::GetTypeName()@plt>
    0x277a80e: mov    rdi,rbx
    0x277a811: mov    rsi,rax
    0x277a814: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x277a819: mov    rbp,QWORD PTR [rip+0x1391758]        # 3b0bf78 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::ms_pkInitializer-0xf6a98>
    0x277a820: cmp    QWORD PTR [rbp+0x0],0x0
    0x277a825: jne    277a82f
    0x277a827: mov    rdi,rbx
    0x277a82a: call   1f033a0 <GameCore::Cache::Lua::IDistrict::Register(lua_State*)@plt>
    0x277a82f: mov    rbp,QWORD PTR [rbp+0x0]
    0x277a833: mov    rax,QWORD PTR [rbp+0x0]
    0x277a837: mov    r15,QWORD PTR [rax]
    0x277a83a: mov    rdi,rbx
    0x277a83d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277a842: mov    rdi,rbp
    0x277a845: mov    rsi,rbx
    0x277a848: mov    edx,eax
    0x277a84a: call   r15
    0x277a84d: mov    rdi,rbx
    0x277a850: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277a855: mov    r15d,eax
    0x277a858: lea    rsi,[rip+0x78f234]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x277a85f: mov    rdi,rbx
    0x277a862: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a867: mov    esi,0xfffffffe
    0x277a86c: mov    rdi,rbx
    0x277a86f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x277a874: mov    rdi,rbx
    0x277a877: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277a87c: mov    ebp,eax
    0x277a87e: mov    rdi,rbx
    0x277a881: mov    rsi,r14
    0x277a884: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x277a889: mov    esi,0xfffffffe
    0x277a88e: mov    rdi,rbx
    0x277a891: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x277a896: mov    esi,0xffffffff
    0x277a89b: mov    rdi,rbx
    0x277a89e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x277a8a3: test   eax,eax
    0x277a8a5: je     277a94b
    0x277a8ab: mov    esi,0x1
    0x277a8b0: mov    rdi,rbx
    0x277a8b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277a8b8: xor    esi,esi
    0x277a8ba: mov    edx,0x1
    0x277a8bf: mov    rdi,rbx
    0x277a8c2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277a8c7: mov    rdi,rbx
    0x277a8ca: mov    rsi,r14
    0x277a8cd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x277a8d2: lea    rdx,[rip+0x78ea34]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277a8d9: mov    esi,0xfffffffe
    0x277a8de: mov    rdi,rbx
    0x277a8e1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a8e6: xor    esi,esi
    0x277a8e8: mov    edx,0x1
    0x277a8ed: mov    rdi,rbx
    0x277a8f0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277a8f5: lea    rsi,[rip+0x78f1aa]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x277a8fc: mov    rdi,rbx
    0x277a8ff: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277a904: mov    rdi,rbx
    0x277a907: mov    esi,r15d
    0x277a90a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a90f: mov    esi,0xfffffffd
    0x277a914: mov    rdi,rbx
    0x277a917: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277a91c: mov    esi,0xfffffffe
    0x277a921: mov    rdi,rbx
    0x277a924: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x277a929: mov    rdi,rbx
    0x277a92c: mov    rsi,r14
    0x277a92f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x277a934: mov    esi,0xfffffffe
    0x277a939: mov    rdi,rbx
    0x277a93c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a941: mov    rdi,rbx
    0x277a944: mov    esi,ebp
    0x277a946: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x277a94b: mov    rdi,rbx
    0x277a94e: mov    esi,ebp
    0x277a950: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x277a955: mov    rdi,rbx
    0x277a958: mov    esi,r15d
    0x277a95b: add    rsp,0x8
    0x277a95f: pop    rbx
    0x277a960: pop    r14
    0x277a962: pop    r15
    0x277a964: pop    rbp
    0x277a965: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x277a96a: mov    rdi,rbx
    0x277a96d: add    rsp,0x8
    0x277a971: pop    rbx
    0x277a972: pop    r14
    0x277a974: pop    r15
    0x277a976: pop    rbp
    0x277a977: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277a710";
}
// XP2 pending 0x277c820
GameCore::Cache::District::Instance * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277c820: push   rbp
    0x277c821: push   r15
    0x277c823: push   r14
    0x277c825: push   r13
    0x277c827: push   r12
    0x277c829: push   rbx
    0x277c82a: push   rax
    0x277c82b: mov    r14d,edx
    0x277c82e: mov    ebp,esi
    0x277c830: mov    rbx,rdi
    0x277c833: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c838: mov    r15d,eax
    0x277c83b: call   1f89a00 <GameCore::Cache::Lua::IDistrict::GetTypeName()@plt>
    0x277c840: mov    rdi,rbx
    0x277c843: mov    esi,ebp
    0x277c845: mov    rdx,rax
    0x277c848: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277c84d: test   al,al
    0x277c84f: je     277c89f
    0x277c851: mov    rdi,rbx
    0x277c854: mov    esi,ebp
    0x277c856: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277c85b: mov    r13b,0x1
    0x277c85e: cmp    eax,0x5
    0x277c861: jne    277c8df
    0x277c863: lea    rdx,[rip+0x78caa3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277c86a: mov    rdi,rbx
    0x277c86d: mov    esi,ebp
    0x277c86f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277c874: mov    esi,0xffffffff
    0x277c879: mov    rdi,rbx
    0x277c87c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277c881: cmp    eax,0x2
    0x277c884: jne    277c8df
    0x277c886: mov    esi,0xffffffff
    0x277c88b: mov    rdi,rbx
    0x277c88e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277c893: mov    r12,rax
    0x277c896: test   r12,r12
    0x277c899: sete   r13b
    0x277c89d: jmp    277c8e2
    0x277c89f: mov    r13b,0x1
    0x277c8a2: xor    r12d,r12d
    0x277c8a5: test   r13b,r13b
    0x277c8a8: je     277c8cd
    0x277c8aa: test   r14b,r14b
    0x277c8ad: je     277c8cd
    0x277c8af: cmp    ebp,0x1
    0x277c8b2: jne    277c8c5
    0x277c8b4: lea    rsi,[rip+0x78ca5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277c8bb: xor    eax,eax
    0x277c8bd: mov    rdi,rbx
    0x277c8c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277c8c5: mov    rdi,rbx
    0x277c8c8: call   1ec66d0 <GameCore::Cache::Lua::IDistrict::HandleMissingInstance(lua_State*)@plt>
    0x277c8cd: mov    rax,r12
    0x277c8d0: add    rsp,0x8
    0x277c8d4: pop    rbx
    0x277c8d5: pop    r12
    0x277c8d7: pop    r13
    0x277c8d9: pop    r14
    0x277c8db: pop    r15
    0x277c8dd: pop    rbp
    0x277c8de: ret
    0x277c8df: xor    r12d,r12d
    0x277c8e2: mov    rdi,rbx
    0x277c8e5: mov    esi,r15d
    0x277c8e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277c8ed: test   r13b,r13b
    0x277c8f0: jne    277c8aa
    0x277c8f2: jmp    277c8cd
    */
    throw "TODO: reconstruct 0x277c820";
}
// XP2 pending 0x27821d0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27821d0: mov    eax,0x2
    0x27821d5: ret
    */
    throw "TODO: reconstruct 0x27821d0";
}
// XP2 pending 0x2781d60
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2781d60: lea    rsi,[rip+0x78758d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2781d67: xor    eax,eax
    0x2781d69: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2781d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>
// XP2 pending 0x278a150
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::Push(lua_State * L, GameCore::Cache::Game::DiplomaticRelations * pkType) {
    /* XP2 assembly
    0x278a150: push   rbp
    0x278a151: push   r15
    0x278a153: push   r14
    0x278a155: push   rbx
    0x278a156: push   rax
    0x278a157: mov    r14,rsi
    0x278a15a: mov    rbx,rdi
    0x278a15d: test   r14,r14
    0x278a160: je     278a3aa
    0x278a166: call   1e42950 <GameCore::Cache::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x278a16b: mov    rdi,rbx
    0x278a16e: mov    rsi,rax
    0x278a171: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x278a176: mov    esi,0xffffffff
    0x278a17b: mov    rdi,rbx
    0x278a17e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278a183: test   eax,eax
    0x278a185: je     278a28d
    0x278a18b: mov    esi,0x1
    0x278a190: mov    rdi,rbx
    0x278a193: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278a198: xor    esi,esi
    0x278a19a: xor    edx,edx
    0x278a19c: mov    rdi,rbx
    0x278a19f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a1a4: lea    rsi,[rip+0x77f8e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278a1ab: mov    rdi,rbx
    0x278a1ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a1b3: xor    esi,esi
    0x278a1b5: xor    edx,edx
    0x278a1b7: mov    rdi,rbx
    0x278a1ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a1bf: xor    esi,esi
    0x278a1c1: xor    edx,edx
    0x278a1c3: mov    rdi,rbx
    0x278a1c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a1cb: lea    rsi,[rip+0x77f8cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x278a1d2: mov    rdi,rbx
    0x278a1d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a1da: lea    rsi,[rip+0x7dbc6d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x278a1e1: mov    rdi,rbx
    0x278a1e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a1e9: mov    esi,0xfffffffd
    0x278a1ee: mov    rdi,rbx
    0x278a1f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a1f6: mov    esi,0xfffffffe
    0x278a1fb: mov    rdi,rbx
    0x278a1fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278a203: mov    esi,0xfffffffd
    0x278a208: mov    rdi,rbx
    0x278a20b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a210: lea    rsi,[rip+0x7eb40d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x278a217: mov    rdi,rbx
    0x278a21a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a21f: call   1e42950 <GameCore::Cache::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x278a224: mov    rdi,rbx
    0x278a227: mov    rsi,rax
    0x278a22a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a22f: mov    esi,0xfffffffd
    0x278a234: mov    rdi,rbx
    0x278a237: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a23c: mov    esi,0xffffffff
    0x278a241: mov    rdi,rbx
    0x278a244: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a249: call   1e42950 <GameCore::Cache::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x278a24e: mov    rdi,rbx
    0x278a251: mov    rsi,rax
    0x278a254: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x278a259: mov    rbp,QWORD PTR [rip+0x1382900]        # 3b0cb60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::ms_pkInitializer-0xf6000>
    0x278a260: cmp    QWORD PTR [rbp+0x0],0x0
    0x278a265: jne    278a26f
    0x278a267: mov    rdi,rbx
    0x278a26a: call   1f92ca0 <GameCore::Cache::Lua::IGameDiplomacy::Register(lua_State*)@plt>
    0x278a26f: mov    rbp,QWORD PTR [rbp+0x0]
    0x278a273: mov    rax,QWORD PTR [rbp+0x0]
    0x278a277: mov    r15,QWORD PTR [rax]
    0x278a27a: mov    rdi,rbx
    0x278a27d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a282: mov    rdi,rbp
    0x278a285: mov    rsi,rbx
    0x278a288: mov    edx,eax
    0x278a28a: call   r15
    0x278a28d: mov    rdi,rbx
    0x278a290: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a295: mov    r15d,eax
    0x278a298: lea    rsi,[rip+0x77f7f4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278a29f: mov    rdi,rbx
    0x278a2a2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a2a7: mov    esi,0xfffffffe
    0x278a2ac: mov    rdi,rbx
    0x278a2af: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278a2b4: mov    rdi,rbx
    0x278a2b7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a2bc: mov    ebp,eax
    0x278a2be: mov    rdi,rbx
    0x278a2c1: mov    rsi,r14
    0x278a2c4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a2c9: mov    esi,0xfffffffe
    0x278a2ce: mov    rdi,rbx
    0x278a2d1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278a2d6: mov    esi,0xffffffff
    0x278a2db: mov    rdi,rbx
    0x278a2de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278a2e3: test   eax,eax
    0x278a2e5: je     278a38b
    0x278a2eb: mov    esi,0x1
    0x278a2f0: mov    rdi,rbx
    0x278a2f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278a2f8: xor    esi,esi
    0x278a2fa: mov    edx,0x1
    0x278a2ff: mov    rdi,rbx
    0x278a302: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a307: mov    rdi,rbx
    0x278a30a: mov    rsi,r14
    0x278a30d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a312: lea    rdx,[rip+0x77eff4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278a319: mov    esi,0xfffffffe
    0x278a31e: mov    rdi,rbx
    0x278a321: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278a326: xor    esi,esi
    0x278a328: mov    edx,0x1
    0x278a32d: mov    rdi,rbx
    0x278a330: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a335: lea    rsi,[rip+0x77f76a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x278a33c: mov    rdi,rbx
    0x278a33f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a344: mov    rdi,rbx
    0x278a347: mov    esi,r15d
    0x278a34a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a34f: mov    esi,0xfffffffd
    0x278a354: mov    rdi,rbx
    0x278a357: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a35c: mov    esi,0xfffffffe
    0x278a361: mov    rdi,rbx
    0x278a364: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278a369: mov    rdi,rbx
    0x278a36c: mov    rsi,r14
    0x278a36f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a374: mov    esi,0xfffffffe
    0x278a379: mov    rdi,rbx
    0x278a37c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a381: mov    rdi,rbx
    0x278a384: mov    esi,ebp
    0x278a386: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a38b: mov    rdi,rbx
    0x278a38e: mov    esi,ebp
    0x278a390: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278a395: mov    rdi,rbx
    0x278a398: mov    esi,r15d
    0x278a39b: add    rsp,0x8
    0x278a39f: pop    rbx
    0x278a3a0: pop    r14
    0x278a3a2: pop    r15
    0x278a3a4: pop    rbp
    0x278a3a5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278a3aa: mov    rdi,rbx
    0x278a3ad: add    rsp,0x8
    0x278a3b1: pop    rbx
    0x278a3b2: pop    r14
    0x278a3b4: pop    r15
    0x278a3b6: pop    rbp
    0x278a3b7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278a150";
}
// XP2 pending 0x278bb60
GameCore::Cache::Game::DiplomaticRelations * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278bb60: push   rbp
    0x278bb61: push   r15
    0x278bb63: push   r14
    0x278bb65: push   r13
    0x278bb67: push   r12
    0x278bb69: push   rbx
    0x278bb6a: push   rax
    0x278bb6b: mov    r14d,edx
    0x278bb6e: mov    ebp,esi
    0x278bb70: mov    rbx,rdi
    0x278bb73: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278bb78: mov    r15d,eax
    0x278bb7b: call   1e42950 <GameCore::Cache::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x278bb80: mov    rdi,rbx
    0x278bb83: mov    esi,ebp
    0x278bb85: mov    rdx,rax
    0x278bb88: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278bb8d: test   al,al
    0x278bb8f: je     278bbdf
    0x278bb91: mov    rdi,rbx
    0x278bb94: mov    esi,ebp
    0x278bb96: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278bb9b: mov    r13b,0x1
    0x278bb9e: cmp    eax,0x5
    0x278bba1: jne    278bc1f
    0x278bba3: lea    rdx,[rip+0x77d763]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278bbaa: mov    rdi,rbx
    0x278bbad: mov    esi,ebp
    0x278bbaf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278bbb4: mov    esi,0xffffffff
    0x278bbb9: mov    rdi,rbx
    0x278bbbc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278bbc1: cmp    eax,0x2
    0x278bbc4: jne    278bc1f
    0x278bbc6: mov    esi,0xffffffff
    0x278bbcb: mov    rdi,rbx
    0x278bbce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278bbd3: mov    r12,rax
    0x278bbd6: test   r12,r12
    0x278bbd9: sete   r13b
    0x278bbdd: jmp    278bc22
    0x278bbdf: mov    r13b,0x1
    0x278bbe2: xor    r12d,r12d
    0x278bbe5: test   r13b,r13b
    0x278bbe8: je     278bc0d
    0x278bbea: test   r14b,r14b
    0x278bbed: je     278bc0d
    0x278bbef: cmp    ebp,0x1
    0x278bbf2: jne    278bc05
    0x278bbf4: lea    rsi,[rip+0x77d71d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278bbfb: xor    eax,eax
    0x278bbfd: mov    rdi,rbx
    0x278bc00: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278bc05: mov    rdi,rbx
    0x278bc08: call   1ea8a90 <GameCore::Cache::Lua::IGameDiplomacy::HandleMissingInstance(lua_State*)@plt>
    0x278bc0d: mov    rax,r12
    0x278bc10: add    rsp,0x8
    0x278bc14: pop    rbx
    0x278bc15: pop    r12
    0x278bc17: pop    r13
    0x278bc19: pop    r14
    0x278bc1b: pop    r15
    0x278bc1d: pop    rbp
    0x278bc1e: ret
    0x278bc1f: xor    r12d,r12d
    0x278bc22: mov    rdi,rbx
    0x278bc25: mov    esi,r15d
    0x278bc28: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278bc2d: test   r13b,r13b
    0x278bc30: jne    278bbea
    0x278bc32: jmp    278bc0d
    */
    throw "TODO: reconstruct 0x278bb60";
}
// XP2 pending 0x278bb50
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278bb50: lea    rsi,[rip+0x77d79d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278bb57: xor    eax,eax
    0x278bb59: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278bb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>
// XP2 pending 0x2789750
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::Push(lua_State * L, GameCore::Cache::Game::Economic::Manager * pkType) {
    /* XP2 assembly
    0x2789750: push   rbp
    0x2789751: push   r15
    0x2789753: push   r14
    0x2789755: push   rbx
    0x2789756: push   rax
    0x2789757: mov    r14,rsi
    0x278975a: mov    rbx,rdi
    0x278975d: test   r14,r14
    0x2789760: je     27899aa
    0x2789766: call   1ed9530 <GameCore::Cache::Lua::IGameEconomicManager::GetTypeName()@plt>
    0x278976b: mov    rdi,rbx
    0x278976e: mov    rsi,rax
    0x2789771: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2789776: mov    esi,0xffffffff
    0x278977b: mov    rdi,rbx
    0x278977e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789783: test   eax,eax
    0x2789785: je     278988d
    0x278978b: mov    esi,0x1
    0x2789790: mov    rdi,rbx
    0x2789793: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789798: xor    esi,esi
    0x278979a: xor    edx,edx
    0x278979c: mov    rdi,rbx
    0x278979f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27897a4: lea    rsi,[rip+0x7802e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27897ab: mov    rdi,rbx
    0x27897ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27897b3: xor    esi,esi
    0x27897b5: xor    edx,edx
    0x27897b7: mov    rdi,rbx
    0x27897ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27897bf: xor    esi,esi
    0x27897c1: xor    edx,edx
    0x27897c3: mov    rdi,rbx
    0x27897c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27897cb: lea    rsi,[rip+0x7802cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27897d2: mov    rdi,rbx
    0x27897d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27897da: lea    rsi,[rip+0x7dc66d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27897e1: mov    rdi,rbx
    0x27897e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27897e9: mov    esi,0xfffffffd
    0x27897ee: mov    rdi,rbx
    0x27897f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27897f6: mov    esi,0xfffffffe
    0x27897fb: mov    rdi,rbx
    0x27897fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789803: mov    esi,0xfffffffd
    0x2789808: mov    rdi,rbx
    0x278980b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789810: lea    rsi,[rip+0x7ebe0d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789817: mov    rdi,rbx
    0x278981a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278981f: call   1ed9530 <GameCore::Cache::Lua::IGameEconomicManager::GetTypeName()@plt>
    0x2789824: mov    rdi,rbx
    0x2789827: mov    rsi,rax
    0x278982a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278982f: mov    esi,0xfffffffd
    0x2789834: mov    rdi,rbx
    0x2789837: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278983c: mov    esi,0xffffffff
    0x2789841: mov    rdi,rbx
    0x2789844: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789849: call   1ed9530 <GameCore::Cache::Lua::IGameEconomicManager::GetTypeName()@plt>
    0x278984e: mov    rdi,rbx
    0x2789851: mov    rsi,rax
    0x2789854: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2789859: mov    rbp,QWORD PTR [rip+0x137c440]        # 3b05ca0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::ms_pkInitializer-0xfce90>
    0x2789860: cmp    QWORD PTR [rbp+0x0],0x0
    0x2789865: jne    278986f
    0x2789867: mov    rdi,rbx
    0x278986a: call   1f90db0 <GameCore::Cache::Lua::IGameEconomicManager::Register(lua_State*)@plt>
    0x278986f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2789873: mov    rax,QWORD PTR [rbp+0x0]
    0x2789877: mov    r15,QWORD PTR [rax]
    0x278987a: mov    rdi,rbx
    0x278987d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789882: mov    rdi,rbp
    0x2789885: mov    rsi,rbx
    0x2789888: mov    edx,eax
    0x278988a: call   r15
    0x278988d: mov    rdi,rbx
    0x2789890: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789895: mov    r15d,eax
    0x2789898: lea    rsi,[rip+0x7801f4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278989f: mov    rdi,rbx
    0x27898a2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27898a7: mov    esi,0xfffffffe
    0x27898ac: mov    rdi,rbx
    0x27898af: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27898b4: mov    rdi,rbx
    0x27898b7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27898bc: mov    ebp,eax
    0x27898be: mov    rdi,rbx
    0x27898c1: mov    rsi,r14
    0x27898c4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27898c9: mov    esi,0xfffffffe
    0x27898ce: mov    rdi,rbx
    0x27898d1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27898d6: mov    esi,0xffffffff
    0x27898db: mov    rdi,rbx
    0x27898de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27898e3: test   eax,eax
    0x27898e5: je     278998b
    0x27898eb: mov    esi,0x1
    0x27898f0: mov    rdi,rbx
    0x27898f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27898f8: xor    esi,esi
    0x27898fa: mov    edx,0x1
    0x27898ff: mov    rdi,rbx
    0x2789902: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789907: mov    rdi,rbx
    0x278990a: mov    rsi,r14
    0x278990d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789912: lea    rdx,[rip+0x77f9f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2789919: mov    esi,0xfffffffe
    0x278991e: mov    rdi,rbx
    0x2789921: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2789926: xor    esi,esi
    0x2789928: mov    edx,0x1
    0x278992d: mov    rdi,rbx
    0x2789930: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789935: lea    rsi,[rip+0x78016a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x278993c: mov    rdi,rbx
    0x278993f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789944: mov    rdi,rbx
    0x2789947: mov    esi,r15d
    0x278994a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278994f: mov    esi,0xfffffffd
    0x2789954: mov    rdi,rbx
    0x2789957: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278995c: mov    esi,0xfffffffe
    0x2789961: mov    rdi,rbx
    0x2789964: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789969: mov    rdi,rbx
    0x278996c: mov    rsi,r14
    0x278996f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789974: mov    esi,0xfffffffe
    0x2789979: mov    rdi,rbx
    0x278997c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789981: mov    rdi,rbx
    0x2789984: mov    esi,ebp
    0x2789986: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278998b: mov    rdi,rbx
    0x278998e: mov    esi,ebp
    0x2789990: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789995: mov    rdi,rbx
    0x2789998: mov    esi,r15d
    0x278999b: add    rsp,0x8
    0x278999f: pop    rbx
    0x27899a0: pop    r14
    0x27899a2: pop    r15
    0x27899a4: pop    rbp
    0x27899a5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27899aa: mov    rdi,rbx
    0x27899ad: add    rsp,0x8
    0x27899b1: pop    rbx
    0x27899b2: pop    r14
    0x27899b4: pop    r15
    0x27899b6: pop    rbp
    0x27899b7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2789750";
}
// XP2 pending 0x278c390
GameCore::Cache::Game::Economic::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278c390: push   rbp
    0x278c391: push   r15
    0x278c393: push   r14
    0x278c395: push   r13
    0x278c397: push   r12
    0x278c399: push   rbx
    0x278c39a: push   rax
    0x278c39b: mov    r14d,edx
    0x278c39e: mov    ebp,esi
    0x278c3a0: mov    rbx,rdi
    0x278c3a3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278c3a8: mov    r15d,eax
    0x278c3ab: call   1ed9530 <GameCore::Cache::Lua::IGameEconomicManager::GetTypeName()@plt>
    0x278c3b0: mov    rdi,rbx
    0x278c3b3: mov    esi,ebp
    0x278c3b5: mov    rdx,rax
    0x278c3b8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278c3bd: test   al,al
    0x278c3bf: je     278c40f
    0x278c3c1: mov    rdi,rbx
    0x278c3c4: mov    esi,ebp
    0x278c3c6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278c3cb: mov    r13b,0x1
    0x278c3ce: cmp    eax,0x5
    0x278c3d1: jne    278c44f
    0x278c3d3: lea    rdx,[rip+0x77cf33]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278c3da: mov    rdi,rbx
    0x278c3dd: mov    esi,ebp
    0x278c3df: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278c3e4: mov    esi,0xffffffff
    0x278c3e9: mov    rdi,rbx
    0x278c3ec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278c3f1: cmp    eax,0x2
    0x278c3f4: jne    278c44f
    0x278c3f6: mov    esi,0xffffffff
    0x278c3fb: mov    rdi,rbx
    0x278c3fe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278c403: mov    r12,rax
    0x278c406: test   r12,r12
    0x278c409: sete   r13b
    0x278c40d: jmp    278c452
    0x278c40f: mov    r13b,0x1
    0x278c412: xor    r12d,r12d
    0x278c415: test   r13b,r13b
    0x278c418: je     278c43d
    0x278c41a: test   r14b,r14b
    0x278c41d: je     278c43d
    0x278c41f: cmp    ebp,0x1
    0x278c422: jne    278c435
    0x278c424: lea    rsi,[rip+0x77ceed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278c42b: xor    eax,eax
    0x278c42d: mov    rdi,rbx
    0x278c430: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278c435: mov    rdi,rbx
    0x278c438: call   1edaf20 <GameCore::Cache::Lua::IGameEconomicManager::HandleMissingInstance(lua_State*)@plt>
    0x278c43d: mov    rax,r12
    0x278c440: add    rsp,0x8
    0x278c444: pop    rbx
    0x278c445: pop    r12
    0x278c447: pop    r13
    0x278c449: pop    r14
    0x278c44b: pop    r15
    0x278c44d: pop    rbp
    0x278c44e: ret
    0x278c44f: xor    r12d,r12d
    0x278c452: mov    rdi,rbx
    0x278c455: mov    esi,r15d
    0x278c458: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278c45d: test   r13b,r13b
    0x278c460: jne    278c41a
    0x278c462: jmp    278c43d
    */
    throw "TODO: reconstruct 0x278c390";
}
// XP2 pending 0x278c4f0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x278c4f0: mov    eax,0x2
    0x278c4f5: ret
    */
    throw "TODO: reconstruct 0x278c4f0";
}
// XP2 pending 0x278c320
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278c320: lea    rsi,[rip+0x77cfcd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278c327: xor    eax,eax
    0x278c329: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278c320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>
// XP2 pending 0x2789250
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::Push(lua_State * L, GameCore::Cache::Game::Fallout::Manager * pkType) {
    /* XP2 assembly
    0x2789250: push   rbp
    0x2789251: push   r15
    0x2789253: push   r14
    0x2789255: push   rbx
    0x2789256: push   rax
    0x2789257: mov    r14,rsi
    0x278925a: mov    rbx,rdi
    0x278925d: test   r14,r14
    0x2789260: je     27894aa
    0x2789266: call   1f44860 <GameCore::Cache::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x278926b: mov    rdi,rbx
    0x278926e: mov    rsi,rax
    0x2789271: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2789276: mov    esi,0xffffffff
    0x278927b: mov    rdi,rbx
    0x278927e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789283: test   eax,eax
    0x2789285: je     278938d
    0x278928b: mov    esi,0x1
    0x2789290: mov    rdi,rbx
    0x2789293: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789298: xor    esi,esi
    0x278929a: xor    edx,edx
    0x278929c: mov    rdi,rbx
    0x278929f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27892a4: lea    rsi,[rip+0x7807e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27892ab: mov    rdi,rbx
    0x27892ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27892b3: xor    esi,esi
    0x27892b5: xor    edx,edx
    0x27892b7: mov    rdi,rbx
    0x27892ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27892bf: xor    esi,esi
    0x27892c1: xor    edx,edx
    0x27892c3: mov    rdi,rbx
    0x27892c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27892cb: lea    rsi,[rip+0x7807cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27892d2: mov    rdi,rbx
    0x27892d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27892da: lea    rsi,[rip+0x7dcb6d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27892e1: mov    rdi,rbx
    0x27892e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27892e9: mov    esi,0xfffffffd
    0x27892ee: mov    rdi,rbx
    0x27892f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27892f6: mov    esi,0xfffffffe
    0x27892fb: mov    rdi,rbx
    0x27892fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789303: mov    esi,0xfffffffd
    0x2789308: mov    rdi,rbx
    0x278930b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789310: lea    rsi,[rip+0x7ec30d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789317: mov    rdi,rbx
    0x278931a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278931f: call   1f44860 <GameCore::Cache::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x2789324: mov    rdi,rbx
    0x2789327: mov    rsi,rax
    0x278932a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278932f: mov    esi,0xfffffffd
    0x2789334: mov    rdi,rbx
    0x2789337: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278933c: mov    esi,0xffffffff
    0x2789341: mov    rdi,rbx
    0x2789344: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789349: call   1f44860 <GameCore::Cache::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x278934e: mov    rdi,rbx
    0x2789351: mov    rsi,rax
    0x2789354: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2789359: mov    rbp,QWORD PTR [rip+0x1389f28]        # 3b13288 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::ms_pkInitializer-0xef7c8>
    0x2789360: cmp    QWORD PTR [rbp+0x0],0x0
    0x2789365: jne    278936f
    0x2789367: mov    rdi,rbx
    0x278936a: call   1f5ad20 <GameCore::Cache::Lua::IGameFalloutManager::Register(lua_State*)@plt>
    0x278936f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2789373: mov    rax,QWORD PTR [rbp+0x0]
    0x2789377: mov    r15,QWORD PTR [rax]
    0x278937a: mov    rdi,rbx
    0x278937d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789382: mov    rdi,rbp
    0x2789385: mov    rsi,rbx
    0x2789388: mov    edx,eax
    0x278938a: call   r15
    0x278938d: mov    rdi,rbx
    0x2789390: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789395: mov    r15d,eax
    0x2789398: lea    rsi,[rip+0x7806f4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278939f: mov    rdi,rbx
    0x27893a2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27893a7: mov    esi,0xfffffffe
    0x27893ac: mov    rdi,rbx
    0x27893af: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27893b4: mov    rdi,rbx
    0x27893b7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27893bc: mov    ebp,eax
    0x27893be: mov    rdi,rbx
    0x27893c1: mov    rsi,r14
    0x27893c4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27893c9: mov    esi,0xfffffffe
    0x27893ce: mov    rdi,rbx
    0x27893d1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27893d6: mov    esi,0xffffffff
    0x27893db: mov    rdi,rbx
    0x27893de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27893e3: test   eax,eax
    0x27893e5: je     278948b
    0x27893eb: mov    esi,0x1
    0x27893f0: mov    rdi,rbx
    0x27893f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27893f8: xor    esi,esi
    0x27893fa: mov    edx,0x1
    0x27893ff: mov    rdi,rbx
    0x2789402: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789407: mov    rdi,rbx
    0x278940a: mov    rsi,r14
    0x278940d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789412: lea    rdx,[rip+0x77fef4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2789419: mov    esi,0xfffffffe
    0x278941e: mov    rdi,rbx
    0x2789421: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2789426: xor    esi,esi
    0x2789428: mov    edx,0x1
    0x278942d: mov    rdi,rbx
    0x2789430: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789435: lea    rsi,[rip+0x78066a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x278943c: mov    rdi,rbx
    0x278943f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789444: mov    rdi,rbx
    0x2789447: mov    esi,r15d
    0x278944a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278944f: mov    esi,0xfffffffd
    0x2789454: mov    rdi,rbx
    0x2789457: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278945c: mov    esi,0xfffffffe
    0x2789461: mov    rdi,rbx
    0x2789464: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789469: mov    rdi,rbx
    0x278946c: mov    rsi,r14
    0x278946f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789474: mov    esi,0xfffffffe
    0x2789479: mov    rdi,rbx
    0x278947c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789481: mov    rdi,rbx
    0x2789484: mov    esi,ebp
    0x2789486: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278948b: mov    rdi,rbx
    0x278948e: mov    esi,ebp
    0x2789490: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789495: mov    rdi,rbx
    0x2789498: mov    esi,r15d
    0x278949b: add    rsp,0x8
    0x278949f: pop    rbx
    0x27894a0: pop    r14
    0x27894a2: pop    r15
    0x27894a4: pop    rbp
    0x27894a5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27894aa: mov    rdi,rbx
    0x27894ad: add    rsp,0x8
    0x27894b1: pop    rbx
    0x27894b2: pop    r14
    0x27894b4: pop    r15
    0x27894b6: pop    rbp
    0x27894b7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2789250";
}
// XP2 pending 0x2786960
GameCore::Cache::Game::Fallout::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2786960: push   rbp
    0x2786961: push   r15
    0x2786963: push   r14
    0x2786965: push   r13
    0x2786967: push   r12
    0x2786969: push   rbx
    0x278696a: push   rax
    0x278696b: mov    r14d,edx
    0x278696e: mov    ebp,esi
    0x2786970: mov    rbx,rdi
    0x2786973: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2786978: mov    r15d,eax
    0x278697b: call   1f44860 <GameCore::Cache::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x2786980: mov    rdi,rbx
    0x2786983: mov    esi,ebp
    0x2786985: mov    rdx,rax
    0x2786988: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278698d: test   al,al
    0x278698f: je     27869df
    0x2786991: mov    rdi,rbx
    0x2786994: mov    esi,ebp
    0x2786996: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278699b: mov    r13b,0x1
    0x278699e: cmp    eax,0x5
    0x27869a1: jne    2786a1f
    0x27869a3: lea    rdx,[rip+0x782963]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27869aa: mov    rdi,rbx
    0x27869ad: mov    esi,ebp
    0x27869af: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27869b4: mov    esi,0xffffffff
    0x27869b9: mov    rdi,rbx
    0x27869bc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27869c1: cmp    eax,0x2
    0x27869c4: jne    2786a1f
    0x27869c6: mov    esi,0xffffffff
    0x27869cb: mov    rdi,rbx
    0x27869ce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27869d3: mov    r12,rax
    0x27869d6: test   r12,r12
    0x27869d9: sete   r13b
    0x27869dd: jmp    2786a22
    0x27869df: mov    r13b,0x1
    0x27869e2: xor    r12d,r12d
    0x27869e5: test   r13b,r13b
    0x27869e8: je     2786a0d
    0x27869ea: test   r14b,r14b
    0x27869ed: je     2786a0d
    0x27869ef: cmp    ebp,0x1
    0x27869f2: jne    2786a05
    0x27869f4: lea    rsi,[rip+0x78291d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27869fb: xor    eax,eax
    0x27869fd: mov    rdi,rbx
    0x2786a00: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2786a05: mov    rdi,rbx
    0x2786a08: call   1fafc10 <GameCore::Cache::Lua::IGameFalloutManager::HandleMissingInstance(lua_State*)@plt>
    0x2786a0d: mov    rax,r12
    0x2786a10: add    rsp,0x8
    0x2786a14: pop    rbx
    0x2786a15: pop    r12
    0x2786a17: pop    r13
    0x2786a19: pop    r14
    0x2786a1b: pop    r15
    0x2786a1d: pop    rbp
    0x2786a1e: ret
    0x2786a1f: xor    r12d,r12d
    0x2786a22: mov    rdi,rbx
    0x2786a25: mov    esi,r15d
    0x2786a28: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2786a2d: test   r13b,r13b
    0x2786a30: jne    27869ea
    0x2786a32: jmp    2786a0d
    */
    throw "TODO: reconstruct 0x2786960";
}
// XP2 pending 0x2786940
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2786940: lea    rsi,[rip+0x7829ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2786947: xor    eax,eax
    0x2786949: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2786940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>
// XP2 pending 0x2788fd0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>::Push(lua_State * L, GameCore::Cache::Game::Gossip::Manager * pkType) {
    /* XP2 assembly
    0x2788fd0: push   rbp
    0x2788fd1: push   r15
    0x2788fd3: push   r14
    0x2788fd5: push   rbx
    0x2788fd6: push   rax
    0x2788fd7: mov    r14,rsi
    0x2788fda: mov    rbx,rdi
    0x2788fdd: test   r14,r14
    0x2788fe0: je     278922a
    0x2788fe6: call   1f7c860 <GameCore::Cache::Lua::IGameGossipManager::GetTypeName()@plt>
    0x2788feb: mov    rdi,rbx
    0x2788fee: mov    rsi,rax
    0x2788ff1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2788ff6: mov    esi,0xffffffff
    0x2788ffb: mov    rdi,rbx
    0x2788ffe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789003: test   eax,eax
    0x2789005: je     278910d
    0x278900b: mov    esi,0x1
    0x2789010: mov    rdi,rbx
    0x2789013: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789018: xor    esi,esi
    0x278901a: xor    edx,edx
    0x278901c: mov    rdi,rbx
    0x278901f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789024: lea    rsi,[rip+0x780a68]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278902b: mov    rdi,rbx
    0x278902e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789033: xor    esi,esi
    0x2789035: xor    edx,edx
    0x2789037: mov    rdi,rbx
    0x278903a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278903f: xor    esi,esi
    0x2789041: xor    edx,edx
    0x2789043: mov    rdi,rbx
    0x2789046: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278904b: lea    rsi,[rip+0x780a4d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2789052: mov    rdi,rbx
    0x2789055: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278905a: lea    rsi,[rip+0x7dcded]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2789061: mov    rdi,rbx
    0x2789064: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789069: mov    esi,0xfffffffd
    0x278906e: mov    rdi,rbx
    0x2789071: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789076: mov    esi,0xfffffffe
    0x278907b: mov    rdi,rbx
    0x278907e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789083: mov    esi,0xfffffffd
    0x2789088: mov    rdi,rbx
    0x278908b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789090: lea    rsi,[rip+0x7ec58d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789097: mov    rdi,rbx
    0x278909a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278909f: call   1f7c860 <GameCore::Cache::Lua::IGameGossipManager::GetTypeName()@plt>
    0x27890a4: mov    rdi,rbx
    0x27890a7: mov    rsi,rax
    0x27890aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27890af: mov    esi,0xfffffffd
    0x27890b4: mov    rdi,rbx
    0x27890b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27890bc: mov    esi,0xffffffff
    0x27890c1: mov    rdi,rbx
    0x27890c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27890c9: call   1f7c860 <GameCore::Cache::Lua::IGameGossipManager::GetTypeName()@plt>
    0x27890ce: mov    rdi,rbx
    0x27890d1: mov    rsi,rax
    0x27890d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27890d9: mov    rbp,QWORD PTR [rip+0x138b740]        # 3b14820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>::ms_pkInitializer-0xee2f0>
    0x27890e0: cmp    QWORD PTR [rbp+0x0],0x0
    0x27890e5: jne    27890ef
    0x27890e7: mov    rdi,rbx
    0x27890ea: call   1e32d10 <GameCore::Cache::Lua::IGameGossipManager::Register(lua_State*)@plt>
    0x27890ef: mov    rbp,QWORD PTR [rbp+0x0]
    0x27890f3: mov    rax,QWORD PTR [rbp+0x0]
    0x27890f7: mov    r15,QWORD PTR [rax]
    0x27890fa: mov    rdi,rbx
    0x27890fd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789102: mov    rdi,rbp
    0x2789105: mov    rsi,rbx
    0x2789108: mov    edx,eax
    0x278910a: call   r15
    0x278910d: mov    rdi,rbx
    0x2789110: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789115: mov    r15d,eax
    0x2789118: lea    rsi,[rip+0x780974]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278911f: mov    rdi,rbx
    0x2789122: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789127: mov    esi,0xfffffffe
    0x278912c: mov    rdi,rbx
    0x278912f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789134: mov    rdi,rbx
    0x2789137: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278913c: mov    ebp,eax
    0x278913e: mov    rdi,rbx
    0x2789141: mov    rsi,r14
    0x2789144: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789149: mov    esi,0xfffffffe
    0x278914e: mov    rdi,rbx
    0x2789151: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789156: mov    esi,0xffffffff
    0x278915b: mov    rdi,rbx
    0x278915e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789163: test   eax,eax
    0x2789165: je     278920b
    0x278916b: mov    esi,0x1
    0x2789170: mov    rdi,rbx
    0x2789173: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789178: xor    esi,esi
    0x278917a: mov    edx,0x1
    0x278917f: mov    rdi,rbx
    0x2789182: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789187: mov    rdi,rbx
    0x278918a: mov    rsi,r14
    0x278918d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789192: lea    rdx,[rip+0x780174]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2789199: mov    esi,0xfffffffe
    0x278919e: mov    rdi,rbx
    0x27891a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27891a6: xor    esi,esi
    0x27891a8: mov    edx,0x1
    0x27891ad: mov    rdi,rbx
    0x27891b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27891b5: lea    rsi,[rip+0x7808ea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27891bc: mov    rdi,rbx
    0x27891bf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27891c4: mov    rdi,rbx
    0x27891c7: mov    esi,r15d
    0x27891ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27891cf: mov    esi,0xfffffffd
    0x27891d4: mov    rdi,rbx
    0x27891d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27891dc: mov    esi,0xfffffffe
    0x27891e1: mov    rdi,rbx
    0x27891e4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27891e9: mov    rdi,rbx
    0x27891ec: mov    rsi,r14
    0x27891ef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27891f4: mov    esi,0xfffffffe
    0x27891f9: mov    rdi,rbx
    0x27891fc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789201: mov    rdi,rbx
    0x2789204: mov    esi,ebp
    0x2789206: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278920b: mov    rdi,rbx
    0x278920e: mov    esi,ebp
    0x2789210: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789215: mov    rdi,rbx
    0x2789218: mov    esi,r15d
    0x278921b: add    rsp,0x8
    0x278921f: pop    rbx
    0x2789220: pop    r14
    0x2789222: pop    r15
    0x2789224: pop    rbp
    0x2789225: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278922a: mov    rdi,rbx
    0x278922d: add    rsp,0x8
    0x2789231: pop    rbx
    0x2789232: pop    r14
    0x2789234: pop    r15
    0x2789236: pop    rbp
    0x2789237: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2788fd0";
}
// XP2 pending 0x278ee90
GameCore::Cache::Game::Gossip::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278ee90: push   rbp
    0x278ee91: push   r15
    0x278ee93: push   r14
    0x278ee95: push   r13
    0x278ee97: push   r12
    0x278ee99: push   rbx
    0x278ee9a: push   rax
    0x278ee9b: mov    r14d,edx
    0x278ee9e: mov    ebp,esi
    0x278eea0: mov    rbx,rdi
    0x278eea3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278eea8: mov    r15d,eax
    0x278eeab: call   1f7c860 <GameCore::Cache::Lua::IGameGossipManager::GetTypeName()@plt>
    0x278eeb0: mov    rdi,rbx
    0x278eeb3: mov    esi,ebp
    0x278eeb5: mov    rdx,rax
    0x278eeb8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278eebd: test   al,al
    0x278eebf: je     278ef0f
    0x278eec1: mov    rdi,rbx
    0x278eec4: mov    esi,ebp
    0x278eec6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278eecb: mov    r13b,0x1
    0x278eece: cmp    eax,0x5
    0x278eed1: jne    278ef4f
    0x278eed3: lea    rdx,[rip+0x77a433]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278eeda: mov    rdi,rbx
    0x278eedd: mov    esi,ebp
    0x278eedf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278eee4: mov    esi,0xffffffff
    0x278eee9: mov    rdi,rbx
    0x278eeec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278eef1: cmp    eax,0x2
    0x278eef4: jne    278ef4f
    0x278eef6: mov    esi,0xffffffff
    0x278eefb: mov    rdi,rbx
    0x278eefe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278ef03: mov    r12,rax
    0x278ef06: test   r12,r12
    0x278ef09: sete   r13b
    0x278ef0d: jmp    278ef52
    0x278ef0f: mov    r13b,0x1
    0x278ef12: xor    r12d,r12d
    0x278ef15: test   r13b,r13b
    0x278ef18: je     278ef3d
    0x278ef1a: test   r14b,r14b
    0x278ef1d: je     278ef3d
    0x278ef1f: cmp    ebp,0x1
    0x278ef22: jne    278ef35
    0x278ef24: lea    rsi,[rip+0x77a3ed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278ef2b: xor    eax,eax
    0x278ef2d: mov    rdi,rbx
    0x278ef30: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278ef35: mov    rdi,rbx
    0x278ef38: call   1ea5600 <GameCore::Cache::Lua::IGameGossipManager::HandleMissingInstance(lua_State*)@plt>
    0x278ef3d: mov    rax,r12
    0x278ef40: add    rsp,0x8
    0x278ef44: pop    rbx
    0x278ef45: pop    r12
    0x278ef47: pop    r13
    0x278ef49: pop    r14
    0x278ef4b: pop    r15
    0x278ef4d: pop    rbp
    0x278ef4e: ret
    0x278ef4f: xor    r12d,r12d
    0x278ef52: mov    rdi,rbx
    0x278ef55: mov    esi,r15d
    0x278ef58: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278ef5d: test   r13b,r13b
    0x278ef60: jne    278ef1a
    0x278ef62: jmp    278ef3d
    */
    throw "TODO: reconstruct 0x278ee90";
}
// XP2 pending 0x278ee80
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278ee80: lea    rsi,[rip+0x77a46d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278ee87: xor    eax,eax
    0x278ee89: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278ee80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>
// XP2 pending 0x2788ad0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::Push(lua_State * L, GameCore::Cache::Game::GreatPeople * pkType) {
    /* XP2 assembly
    0x2788ad0: push   rbp
    0x2788ad1: push   r15
    0x2788ad3: push   r14
    0x2788ad5: push   rbx
    0x2788ad6: push   rax
    0x2788ad7: mov    r14,rsi
    0x2788ada: mov    rbx,rdi
    0x2788add: test   r14,r14
    0x2788ae0: je     2788d2a
    0x2788ae6: call   1f6d270 <GameCore::Cache::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2788aeb: mov    rdi,rbx
    0x2788aee: mov    rsi,rax
    0x2788af1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2788af6: mov    esi,0xffffffff
    0x2788afb: mov    rdi,rbx
    0x2788afe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2788b03: test   eax,eax
    0x2788b05: je     2788c0d
    0x2788b0b: mov    esi,0x1
    0x2788b10: mov    rdi,rbx
    0x2788b13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2788b18: xor    esi,esi
    0x2788b1a: xor    edx,edx
    0x2788b1c: mov    rdi,rbx
    0x2788b1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788b24: lea    rsi,[rip+0x780f68]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2788b2b: mov    rdi,rbx
    0x2788b2e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788b33: xor    esi,esi
    0x2788b35: xor    edx,edx
    0x2788b37: mov    rdi,rbx
    0x2788b3a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788b3f: xor    esi,esi
    0x2788b41: xor    edx,edx
    0x2788b43: mov    rdi,rbx
    0x2788b46: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788b4b: lea    rsi,[rip+0x780f4d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2788b52: mov    rdi,rbx
    0x2788b55: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788b5a: lea    rsi,[rip+0x7dd2ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2788b61: mov    rdi,rbx
    0x2788b64: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788b69: mov    esi,0xfffffffd
    0x2788b6e: mov    rdi,rbx
    0x2788b71: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788b76: mov    esi,0xfffffffe
    0x2788b7b: mov    rdi,rbx
    0x2788b7e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2788b83: mov    esi,0xfffffffd
    0x2788b88: mov    rdi,rbx
    0x2788b8b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788b90: lea    rsi,[rip+0x7eca8d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2788b97: mov    rdi,rbx
    0x2788b9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788b9f: call   1f6d270 <GameCore::Cache::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2788ba4: mov    rdi,rbx
    0x2788ba7: mov    rsi,rax
    0x2788baa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788baf: mov    esi,0xfffffffd
    0x2788bb4: mov    rdi,rbx
    0x2788bb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788bbc: mov    esi,0xffffffff
    0x2788bc1: mov    rdi,rbx
    0x2788bc4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788bc9: call   1f6d270 <GameCore::Cache::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2788bce: mov    rdi,rbx
    0x2788bd1: mov    rsi,rax
    0x2788bd4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2788bd9: mov    rbp,QWORD PTR [rip+0x1395168]        # 3b1dd48 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::ms_pkInitializer-0xe4da8>
    0x2788be0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2788be5: jne    2788bef
    0x2788be7: mov    rdi,rbx
    0x2788bea: call   1ed0460 <GameCore::Cache::Lua::IGameGreatPeople::Register(lua_State*)@plt>
    0x2788bef: mov    rbp,QWORD PTR [rbp+0x0]
    0x2788bf3: mov    rax,QWORD PTR [rbp+0x0]
    0x2788bf7: mov    r15,QWORD PTR [rax]
    0x2788bfa: mov    rdi,rbx
    0x2788bfd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788c02: mov    rdi,rbp
    0x2788c05: mov    rsi,rbx
    0x2788c08: mov    edx,eax
    0x2788c0a: call   r15
    0x2788c0d: mov    rdi,rbx
    0x2788c10: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788c15: mov    r15d,eax
    0x2788c18: lea    rsi,[rip+0x780e74]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2788c1f: mov    rdi,rbx
    0x2788c22: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788c27: mov    esi,0xfffffffe
    0x2788c2c: mov    rdi,rbx
    0x2788c2f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2788c34: mov    rdi,rbx
    0x2788c37: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788c3c: mov    ebp,eax
    0x2788c3e: mov    rdi,rbx
    0x2788c41: mov    rsi,r14
    0x2788c44: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788c49: mov    esi,0xfffffffe
    0x2788c4e: mov    rdi,rbx
    0x2788c51: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2788c56: mov    esi,0xffffffff
    0x2788c5b: mov    rdi,rbx
    0x2788c5e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2788c63: test   eax,eax
    0x2788c65: je     2788d0b
    0x2788c6b: mov    esi,0x1
    0x2788c70: mov    rdi,rbx
    0x2788c73: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2788c78: xor    esi,esi
    0x2788c7a: mov    edx,0x1
    0x2788c7f: mov    rdi,rbx
    0x2788c82: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788c87: mov    rdi,rbx
    0x2788c8a: mov    rsi,r14
    0x2788c8d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788c92: lea    rdx,[rip+0x780674]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2788c99: mov    esi,0xfffffffe
    0x2788c9e: mov    rdi,rbx
    0x2788ca1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2788ca6: xor    esi,esi
    0x2788ca8: mov    edx,0x1
    0x2788cad: mov    rdi,rbx
    0x2788cb0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788cb5: lea    rsi,[rip+0x780dea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2788cbc: mov    rdi,rbx
    0x2788cbf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788cc4: mov    rdi,rbx
    0x2788cc7: mov    esi,r15d
    0x2788cca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788ccf: mov    esi,0xfffffffd
    0x2788cd4: mov    rdi,rbx
    0x2788cd7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788cdc: mov    esi,0xfffffffe
    0x2788ce1: mov    rdi,rbx
    0x2788ce4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2788ce9: mov    rdi,rbx
    0x2788cec: mov    rsi,r14
    0x2788cef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788cf4: mov    esi,0xfffffffe
    0x2788cf9: mov    rdi,rbx
    0x2788cfc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788d01: mov    rdi,rbx
    0x2788d04: mov    esi,ebp
    0x2788d06: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788d0b: mov    rdi,rbx
    0x2788d0e: mov    esi,ebp
    0x2788d10: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2788d15: mov    rdi,rbx
    0x2788d18: mov    esi,r15d
    0x2788d1b: add    rsp,0x8
    0x2788d1f: pop    rbx
    0x2788d20: pop    r14
    0x2788d22: pop    r15
    0x2788d24: pop    rbp
    0x2788d25: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2788d2a: mov    rdi,rbx
    0x2788d2d: add    rsp,0x8
    0x2788d31: pop    rbx
    0x2788d32: pop    r14
    0x2788d34: pop    r15
    0x2788d36: pop    rbp
    0x2788d37: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2788ad0";
}
// XP2 pending 0x278f780
GameCore::Cache::Game::GreatPeople * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278f780: push   rbp
    0x278f781: push   r15
    0x278f783: push   r14
    0x278f785: push   r13
    0x278f787: push   r12
    0x278f789: push   rbx
    0x278f78a: push   rax
    0x278f78b: mov    r14d,edx
    0x278f78e: mov    ebp,esi
    0x278f790: mov    rbx,rdi
    0x278f793: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278f798: mov    r15d,eax
    0x278f79b: call   1f6d270 <GameCore::Cache::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x278f7a0: mov    rdi,rbx
    0x278f7a3: mov    esi,ebp
    0x278f7a5: mov    rdx,rax
    0x278f7a8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278f7ad: test   al,al
    0x278f7af: je     278f7ff
    0x278f7b1: mov    rdi,rbx
    0x278f7b4: mov    esi,ebp
    0x278f7b6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278f7bb: mov    r13b,0x1
    0x278f7be: cmp    eax,0x5
    0x278f7c1: jne    278f83f
    0x278f7c3: lea    rdx,[rip+0x779b43]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278f7ca: mov    rdi,rbx
    0x278f7cd: mov    esi,ebp
    0x278f7cf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278f7d4: mov    esi,0xffffffff
    0x278f7d9: mov    rdi,rbx
    0x278f7dc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278f7e1: cmp    eax,0x2
    0x278f7e4: jne    278f83f
    0x278f7e6: mov    esi,0xffffffff
    0x278f7eb: mov    rdi,rbx
    0x278f7ee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278f7f3: mov    r12,rax
    0x278f7f6: test   r12,r12
    0x278f7f9: sete   r13b
    0x278f7fd: jmp    278f842
    0x278f7ff: mov    r13b,0x1
    0x278f802: xor    r12d,r12d
    0x278f805: test   r13b,r13b
    0x278f808: je     278f82d
    0x278f80a: test   r14b,r14b
    0x278f80d: je     278f82d
    0x278f80f: cmp    ebp,0x1
    0x278f812: jne    278f825
    0x278f814: lea    rsi,[rip+0x779afd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278f81b: xor    eax,eax
    0x278f81d: mov    rdi,rbx
    0x278f820: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278f825: mov    rdi,rbx
    0x278f828: call   1f81400 <GameCore::Cache::Lua::IGameGreatPeople::HandleMissingInstance(lua_State*)@plt>
    0x278f82d: mov    rax,r12
    0x278f830: add    rsp,0x8
    0x278f834: pop    rbx
    0x278f835: pop    r12
    0x278f837: pop    r13
    0x278f839: pop    r14
    0x278f83b: pop    r15
    0x278f83d: pop    rbp
    0x278f83e: ret
    0x278f83f: xor    r12d,r12d
    0x278f842: mov    rdi,rbx
    0x278f845: mov    esi,r15d
    0x278f848: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278f84d: test   r13b,r13b
    0x278f850: jne    278f80a
    0x278f852: jmp    278f82d
    */
    throw "TODO: reconstruct 0x278f780";
}
// XP2 pending 0x278f900
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetStartingArgIndex() {
    /* XP2 assembly
    0x278f900: mov    eax,0x2
    0x278f905: ret
    */
    throw "TODO: reconstruct 0x278f900";
}
// XP2 pending 0x278f710
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278f710: lea    rsi,[rip+0x779bdd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278f717: xor    eax,eax
    0x278f719: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278f710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>
// XP2 pending 0x27894d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::Push(lua_State * L, GameCore::Cache::Game::HeroesManager * pkType) {
    /* XP2 assembly
    0x27894d0: push   rbp
    0x27894d1: push   r15
    0x27894d3: push   r14
    0x27894d5: push   rbx
    0x27894d6: push   rax
    0x27894d7: mov    r14,rsi
    0x27894da: mov    rbx,rdi
    0x27894dd: test   r14,r14
    0x27894e0: je     278972a
    0x27894e6: call   1e81100 <GameCore::Cache::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x27894eb: mov    rdi,rbx
    0x27894ee: mov    rsi,rax
    0x27894f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27894f6: mov    esi,0xffffffff
    0x27894fb: mov    rdi,rbx
    0x27894fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789503: test   eax,eax
    0x2789505: je     278960d
    0x278950b: mov    esi,0x1
    0x2789510: mov    rdi,rbx
    0x2789513: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789518: xor    esi,esi
    0x278951a: xor    edx,edx
    0x278951c: mov    rdi,rbx
    0x278951f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789524: lea    rsi,[rip+0x780568]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278952b: mov    rdi,rbx
    0x278952e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789533: xor    esi,esi
    0x2789535: xor    edx,edx
    0x2789537: mov    rdi,rbx
    0x278953a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278953f: xor    esi,esi
    0x2789541: xor    edx,edx
    0x2789543: mov    rdi,rbx
    0x2789546: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278954b: lea    rsi,[rip+0x78054d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2789552: mov    rdi,rbx
    0x2789555: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278955a: lea    rsi,[rip+0x7dc8ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2789561: mov    rdi,rbx
    0x2789564: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789569: mov    esi,0xfffffffd
    0x278956e: mov    rdi,rbx
    0x2789571: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789576: mov    esi,0xfffffffe
    0x278957b: mov    rdi,rbx
    0x278957e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789583: mov    esi,0xfffffffd
    0x2789588: mov    rdi,rbx
    0x278958b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789590: lea    rsi,[rip+0x7ec08d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789597: mov    rdi,rbx
    0x278959a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278959f: call   1e81100 <GameCore::Cache::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x27895a4: mov    rdi,rbx
    0x27895a7: mov    rsi,rax
    0x27895aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27895af: mov    esi,0xfffffffd
    0x27895b4: mov    rdi,rbx
    0x27895b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27895bc: mov    esi,0xffffffff
    0x27895c1: mov    rdi,rbx
    0x27895c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27895c9: call   1e81100 <GameCore::Cache::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x27895ce: mov    rdi,rbx
    0x27895d1: mov    rsi,rax
    0x27895d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27895d9: mov    rbp,QWORD PTR [rip+0x138cad0]        # 3b160b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::ms_pkInitializer-0xeca70>
    0x27895e0: cmp    QWORD PTR [rbp+0x0],0x0
    0x27895e5: jne    27895ef
    0x27895e7: mov    rdi,rbx
    0x27895ea: call   1e876f0 <GameCore::Cache::Lua::IGameHeroesManager::Register(lua_State*)@plt>
    0x27895ef: mov    rbp,QWORD PTR [rbp+0x0]
    0x27895f3: mov    rax,QWORD PTR [rbp+0x0]
    0x27895f7: mov    r15,QWORD PTR [rax]
    0x27895fa: mov    rdi,rbx
    0x27895fd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789602: mov    rdi,rbp
    0x2789605: mov    rsi,rbx
    0x2789608: mov    edx,eax
    0x278960a: call   r15
    0x278960d: mov    rdi,rbx
    0x2789610: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789615: mov    r15d,eax
    0x2789618: lea    rsi,[rip+0x780474]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278961f: mov    rdi,rbx
    0x2789622: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789627: mov    esi,0xfffffffe
    0x278962c: mov    rdi,rbx
    0x278962f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789634: mov    rdi,rbx
    0x2789637: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278963c: mov    ebp,eax
    0x278963e: mov    rdi,rbx
    0x2789641: mov    rsi,r14
    0x2789644: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789649: mov    esi,0xfffffffe
    0x278964e: mov    rdi,rbx
    0x2789651: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789656: mov    esi,0xffffffff
    0x278965b: mov    rdi,rbx
    0x278965e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789663: test   eax,eax
    0x2789665: je     278970b
    0x278966b: mov    esi,0x1
    0x2789670: mov    rdi,rbx
    0x2789673: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789678: xor    esi,esi
    0x278967a: mov    edx,0x1
    0x278967f: mov    rdi,rbx
    0x2789682: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789687: mov    rdi,rbx
    0x278968a: mov    rsi,r14
    0x278968d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789692: lea    rdx,[rip+0x77fc74]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2789699: mov    esi,0xfffffffe
    0x278969e: mov    rdi,rbx
    0x27896a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27896a6: xor    esi,esi
    0x27896a8: mov    edx,0x1
    0x27896ad: mov    rdi,rbx
    0x27896b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27896b5: lea    rsi,[rip+0x7803ea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27896bc: mov    rdi,rbx
    0x27896bf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27896c4: mov    rdi,rbx
    0x27896c7: mov    esi,r15d
    0x27896ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27896cf: mov    esi,0xfffffffd
    0x27896d4: mov    rdi,rbx
    0x27896d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27896dc: mov    esi,0xfffffffe
    0x27896e1: mov    rdi,rbx
    0x27896e4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27896e9: mov    rdi,rbx
    0x27896ec: mov    rsi,r14
    0x27896ef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27896f4: mov    esi,0xfffffffe
    0x27896f9: mov    rdi,rbx
    0x27896fc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789701: mov    rdi,rbx
    0x2789704: mov    esi,ebp
    0x2789706: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278970b: mov    rdi,rbx
    0x278970e: mov    esi,ebp
    0x2789710: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789715: mov    rdi,rbx
    0x2789718: mov    esi,r15d
    0x278971b: add    rsp,0x8
    0x278971f: pop    rbx
    0x2789720: pop    r14
    0x2789722: pop    r15
    0x2789724: pop    rbp
    0x2789725: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278972a: mov    rdi,rbx
    0x278972d: add    rsp,0x8
    0x2789731: pop    rbx
    0x2789732: pop    r14
    0x2789734: pop    r15
    0x2789736: pop    rbp
    0x2789737: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27894d0";
}
// XP2 pending 0x278fde0
GameCore::Cache::Game::HeroesManager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278fde0: push   rbp
    0x278fde1: push   r15
    0x278fde3: push   r14
    0x278fde5: push   r13
    0x278fde7: push   r12
    0x278fde9: push   rbx
    0x278fdea: push   rax
    0x278fdeb: mov    r14d,edx
    0x278fdee: mov    ebp,esi
    0x278fdf0: mov    rbx,rdi
    0x278fdf3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278fdf8: mov    r15d,eax
    0x278fdfb: call   1e81100 <GameCore::Cache::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x278fe00: mov    rdi,rbx
    0x278fe03: mov    esi,ebp
    0x278fe05: mov    rdx,rax
    0x278fe08: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278fe0d: test   al,al
    0x278fe0f: je     278fe5f
    0x278fe11: mov    rdi,rbx
    0x278fe14: mov    esi,ebp
    0x278fe16: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278fe1b: mov    r13b,0x1
    0x278fe1e: cmp    eax,0x5
    0x278fe21: jne    278fe9f
    0x278fe23: lea    rdx,[rip+0x7794e3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278fe2a: mov    rdi,rbx
    0x278fe2d: mov    esi,ebp
    0x278fe2f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278fe34: mov    esi,0xffffffff
    0x278fe39: mov    rdi,rbx
    0x278fe3c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278fe41: cmp    eax,0x2
    0x278fe44: jne    278fe9f
    0x278fe46: mov    esi,0xffffffff
    0x278fe4b: mov    rdi,rbx
    0x278fe4e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278fe53: mov    r12,rax
    0x278fe56: test   r12,r12
    0x278fe59: sete   r13b
    0x278fe5d: jmp    278fea2
    0x278fe5f: mov    r13b,0x1
    0x278fe62: xor    r12d,r12d
    0x278fe65: test   r13b,r13b
    0x278fe68: je     278fe8d
    0x278fe6a: test   r14b,r14b
    0x278fe6d: je     278fe8d
    0x278fe6f: cmp    ebp,0x1
    0x278fe72: jne    278fe85
    0x278fe74: lea    rsi,[rip+0x77949d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278fe7b: xor    eax,eax
    0x278fe7d: mov    rdi,rbx
    0x278fe80: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278fe85: mov    rdi,rbx
    0x278fe88: call   1f4e990 <GameCore::Cache::Lua::IGameHeroesManager::HandleMissingInstance(lua_State*)@plt>
    0x278fe8d: mov    rax,r12
    0x278fe90: add    rsp,0x8
    0x278fe94: pop    rbx
    0x278fe95: pop    r12
    0x278fe97: pop    r13
    0x278fe99: pop    r14
    0x278fe9b: pop    r15
    0x278fe9d: pop    rbp
    0x278fe9e: ret
    0x278fe9f: xor    r12d,r12d
    0x278fea2: mov    rdi,rbx
    0x278fea5: mov    esi,r15d
    0x278fea8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278fead: test   r13b,r13b
    0x278feb0: jne    278fe6a
    0x278feb2: jmp    278fe8d
    */
    throw "TODO: reconstruct 0x278fde0";
}
// XP2 pending 0x278ff30
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x278ff30: mov    eax,0x2
    0x278ff35: ret
    */
    throw "TODO: reconstruct 0x278ff30";
}
// XP2 pending 0x278fda0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278fda0: lea    rsi,[rip+0x77954d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278fda7: xor    eax,eax
    0x278fda9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278fda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>
// XP2 pending 0x280e2f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::Push(lua_State * L, GameCore::Cache::Game::History::Manager * pkType) {
    /* XP2 assembly
    0x280e2f0: push   rbp
    0x280e2f1: push   r15
    0x280e2f3: push   r14
    0x280e2f5: push   rbx
    0x280e2f6: push   rax
    0x280e2f7: mov    r14,rsi
    0x280e2fa: mov    rbx,rdi
    0x280e2fd: test   r14,r14
    0x280e300: je     280e54a
    0x280e306: call   1eff3e0 <GameCore::Cache::Lua::IGameHistoryManager::GetTypeName()@plt>
    0x280e30b: mov    rdi,rbx
    0x280e30e: mov    rsi,rax
    0x280e311: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x280e316: mov    esi,0xffffffff
    0x280e31b: mov    rdi,rbx
    0x280e31e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280e323: test   eax,eax
    0x280e325: je     280e42d
    0x280e32b: mov    esi,0x1
    0x280e330: mov    rdi,rbx
    0x280e333: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280e338: xor    esi,esi
    0x280e33a: xor    edx,edx
    0x280e33c: mov    rdi,rbx
    0x280e33f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e344: lea    rsi,[rip+0x6fb748]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280e34b: mov    rdi,rbx
    0x280e34e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e353: xor    esi,esi
    0x280e355: xor    edx,edx
    0x280e357: mov    rdi,rbx
    0x280e35a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e35f: xor    esi,esi
    0x280e361: xor    edx,edx
    0x280e363: mov    rdi,rbx
    0x280e366: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e36b: lea    rsi,[rip+0x6fb72d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x280e372: mov    rdi,rbx
    0x280e375: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e37a: lea    rsi,[rip+0x757acd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x280e381: mov    rdi,rbx
    0x280e384: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e389: mov    esi,0xfffffffd
    0x280e38e: mov    rdi,rbx
    0x280e391: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e396: mov    esi,0xfffffffe
    0x280e39b: mov    rdi,rbx
    0x280e39e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280e3a3: mov    esi,0xfffffffd
    0x280e3a8: mov    rdi,rbx
    0x280e3ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e3b0: lea    rsi,[rip+0x76726d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x280e3b7: mov    rdi,rbx
    0x280e3ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e3bf: call   1eff3e0 <GameCore::Cache::Lua::IGameHistoryManager::GetTypeName()@plt>
    0x280e3c4: mov    rdi,rbx
    0x280e3c7: mov    rsi,rax
    0x280e3ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e3cf: mov    esi,0xfffffffd
    0x280e3d4: mov    rdi,rbx
    0x280e3d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e3dc: mov    esi,0xffffffff
    0x280e3e1: mov    rdi,rbx
    0x280e3e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e3e9: call   1eff3e0 <GameCore::Cache::Lua::IGameHistoryManager::GetTypeName()@plt>
    0x280e3ee: mov    rdi,rbx
    0x280e3f1: mov    rsi,rax
    0x280e3f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x280e3f9: mov    rbp,QWORD PTR [rip+0x1304c18]        # 3b13018 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::ms_pkInitializer-0xefb58>
    0x280e400: cmp    QWORD PTR [rbp+0x0],0x0
    0x280e405: jne    280e40f
    0x280e407: mov    rdi,rbx
    0x280e40a: call   1f03ee0 <GameCore::Cache::Lua::IGameHistoryManager::Register(lua_State*)@plt>
    0x280e40f: mov    rbp,QWORD PTR [rbp+0x0]
    0x280e413: mov    rax,QWORD PTR [rbp+0x0]
    0x280e417: mov    r15,QWORD PTR [rax]
    0x280e41a: mov    rdi,rbx
    0x280e41d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e422: mov    rdi,rbp
    0x280e425: mov    rsi,rbx
    0x280e428: mov    edx,eax
    0x280e42a: call   r15
    0x280e42d: mov    rdi,rbx
    0x280e430: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e435: mov    r15d,eax
    0x280e438: lea    rsi,[rip+0x6fb654]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280e43f: mov    rdi,rbx
    0x280e442: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e447: mov    esi,0xfffffffe
    0x280e44c: mov    rdi,rbx
    0x280e44f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280e454: mov    rdi,rbx
    0x280e457: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e45c: mov    ebp,eax
    0x280e45e: mov    rdi,rbx
    0x280e461: mov    rsi,r14
    0x280e464: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e469: mov    esi,0xfffffffe
    0x280e46e: mov    rdi,rbx
    0x280e471: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280e476: mov    esi,0xffffffff
    0x280e47b: mov    rdi,rbx
    0x280e47e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280e483: test   eax,eax
    0x280e485: je     280e52b
    0x280e48b: mov    esi,0x1
    0x280e490: mov    rdi,rbx
    0x280e493: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280e498: xor    esi,esi
    0x280e49a: mov    edx,0x1
    0x280e49f: mov    rdi,rbx
    0x280e4a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e4a7: mov    rdi,rbx
    0x280e4aa: mov    rsi,r14
    0x280e4ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e4b2: lea    rdx,[rip+0x6fae54]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x280e4b9: mov    esi,0xfffffffe
    0x280e4be: mov    rdi,rbx
    0x280e4c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280e4c6: xor    esi,esi
    0x280e4c8: mov    edx,0x1
    0x280e4cd: mov    rdi,rbx
    0x280e4d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e4d5: lea    rsi,[rip+0x6fb5ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x280e4dc: mov    rdi,rbx
    0x280e4df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e4e4: mov    rdi,rbx
    0x280e4e7: mov    esi,r15d
    0x280e4ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e4ef: mov    esi,0xfffffffd
    0x280e4f4: mov    rdi,rbx
    0x280e4f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e4fc: mov    esi,0xfffffffe
    0x280e501: mov    rdi,rbx
    0x280e504: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280e509: mov    rdi,rbx
    0x280e50c: mov    rsi,r14
    0x280e50f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e514: mov    esi,0xfffffffe
    0x280e519: mov    rdi,rbx
    0x280e51c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e521: mov    rdi,rbx
    0x280e524: mov    esi,ebp
    0x280e526: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e52b: mov    rdi,rbx
    0x280e52e: mov    esi,ebp
    0x280e530: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280e535: mov    rdi,rbx
    0x280e538: mov    esi,r15d
    0x280e53b: add    rsp,0x8
    0x280e53f: pop    rbx
    0x280e540: pop    r14
    0x280e542: pop    r15
    0x280e544: pop    rbp
    0x280e545: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280e54a: mov    rdi,rbx
    0x280e54d: add    rsp,0x8
    0x280e551: pop    rbx
    0x280e552: pop    r14
    0x280e554: pop    r15
    0x280e556: pop    rbp
    0x280e557: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280e2f0";
}
// XP2 pending 0x2792020
GameCore::Cache::Game::History::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2792020: push   rbp
    0x2792021: push   r15
    0x2792023: push   r14
    0x2792025: push   r13
    0x2792027: push   r12
    0x2792029: push   rbx
    0x279202a: push   rax
    0x279202b: mov    r14d,edx
    0x279202e: mov    ebp,esi
    0x2792030: mov    rbx,rdi
    0x2792033: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2792038: mov    r15d,eax
    0x279203b: call   1eff3e0 <GameCore::Cache::Lua::IGameHistoryManager::GetTypeName()@plt>
    0x2792040: mov    rdi,rbx
    0x2792043: mov    esi,ebp
    0x2792045: mov    rdx,rax
    0x2792048: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279204d: test   al,al
    0x279204f: je     279209f
    0x2792051: mov    rdi,rbx
    0x2792054: mov    esi,ebp
    0x2792056: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279205b: mov    r13b,0x1
    0x279205e: cmp    eax,0x5
    0x2792061: jne    27920df
    0x2792063: lea    rdx,[rip+0x7772a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279206a: mov    rdi,rbx
    0x279206d: mov    esi,ebp
    0x279206f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2792074: mov    esi,0xffffffff
    0x2792079: mov    rdi,rbx
    0x279207c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2792081: cmp    eax,0x2
    0x2792084: jne    27920df
    0x2792086: mov    esi,0xffffffff
    0x279208b: mov    rdi,rbx
    0x279208e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2792093: mov    r12,rax
    0x2792096: test   r12,r12
    0x2792099: sete   r13b
    0x279209d: jmp    27920e2
    0x279209f: mov    r13b,0x1
    0x27920a2: xor    r12d,r12d
    0x27920a5: test   r13b,r13b
    0x27920a8: je     27920cd
    0x27920aa: test   r14b,r14b
    0x27920ad: je     27920cd
    0x27920af: cmp    ebp,0x1
    0x27920b2: jne    27920c5
    0x27920b4: lea    rsi,[rip+0x77725d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27920bb: xor    eax,eax
    0x27920bd: mov    rdi,rbx
    0x27920c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27920c5: mov    rdi,rbx
    0x27920c8: call   1e62490 <GameCore::Cache::Lua::IGameHistoryManager::HandleMissingInstance(lua_State*)@plt>
    0x27920cd: mov    rax,r12
    0x27920d0: add    rsp,0x8
    0x27920d4: pop    rbx
    0x27920d5: pop    r12
    0x27920d7: pop    r13
    0x27920d9: pop    r14
    0x27920db: pop    r15
    0x27920dd: pop    rbp
    0x27920de: ret
    0x27920df: xor    r12d,r12d
    0x27920e2: mov    rdi,rbx
    0x27920e5: mov    esi,r15d
    0x27920e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27920ed: test   r13b,r13b
    0x27920f0: jne    27920aa
    0x27920f2: jmp    27920cd
    */
    throw "TODO: reconstruct 0x2792020";
}
// XP2 pending 0x2792b60
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2792b60: mov    eax,0x2
    0x2792b65: ret
    */
    throw "TODO: reconstruct 0x2792b60";
}
// XP2 pending 0x2791ff0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2791ff0: lea    rsi,[rip+0x7772fd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2791ff7: xor    eax,eax
    0x2791ff9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2791ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>
// XP2 pending 0x2789c50
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::Push(lua_State * L, GameCore::Cache::Game::NationalParks * pkType) {
    /* XP2 assembly
    0x2789c50: push   rbp
    0x2789c51: push   r15
    0x2789c53: push   r14
    0x2789c55: push   rbx
    0x2789c56: push   rax
    0x2789c57: mov    r14,rsi
    0x2789c5a: mov    rbx,rdi
    0x2789c5d: test   r14,r14
    0x2789c60: je     2789eaa
    0x2789c66: call   1e7c8b0 <GameCore::Cache::Lua::IGameNationalParks::GetTypeName()@plt>
    0x2789c6b: mov    rdi,rbx
    0x2789c6e: mov    rsi,rax
    0x2789c71: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2789c76: mov    esi,0xffffffff
    0x2789c7b: mov    rdi,rbx
    0x2789c7e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789c83: test   eax,eax
    0x2789c85: je     2789d8d
    0x2789c8b: mov    esi,0x1
    0x2789c90: mov    rdi,rbx
    0x2789c93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789c98: xor    esi,esi
    0x2789c9a: xor    edx,edx
    0x2789c9c: mov    rdi,rbx
    0x2789c9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789ca4: lea    rsi,[rip+0x77fde8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2789cab: mov    rdi,rbx
    0x2789cae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789cb3: xor    esi,esi
    0x2789cb5: xor    edx,edx
    0x2789cb7: mov    rdi,rbx
    0x2789cba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789cbf: xor    esi,esi
    0x2789cc1: xor    edx,edx
    0x2789cc3: mov    rdi,rbx
    0x2789cc6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789ccb: lea    rsi,[rip+0x77fdcd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2789cd2: mov    rdi,rbx
    0x2789cd5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789cda: lea    rsi,[rip+0x7dc16d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2789ce1: mov    rdi,rbx
    0x2789ce4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789ce9: mov    esi,0xfffffffd
    0x2789cee: mov    rdi,rbx
    0x2789cf1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789cf6: mov    esi,0xfffffffe
    0x2789cfb: mov    rdi,rbx
    0x2789cfe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789d03: mov    esi,0xfffffffd
    0x2789d08: mov    rdi,rbx
    0x2789d0b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789d10: lea    rsi,[rip+0x7eb90d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789d17: mov    rdi,rbx
    0x2789d1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789d1f: call   1e7c8b0 <GameCore::Cache::Lua::IGameNationalParks::GetTypeName()@plt>
    0x2789d24: mov    rdi,rbx
    0x2789d27: mov    rsi,rax
    0x2789d2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789d2f: mov    esi,0xfffffffd
    0x2789d34: mov    rdi,rbx
    0x2789d37: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789d3c: mov    esi,0xffffffff
    0x2789d41: mov    rdi,rbx
    0x2789d44: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789d49: call   1e7c8b0 <GameCore::Cache::Lua::IGameNationalParks::GetTypeName()@plt>
    0x2789d4e: mov    rdi,rbx
    0x2789d51: mov    rsi,rax
    0x2789d54: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2789d59: mov    rbp,QWORD PTR [rip+0x137f410]        # 3b09170 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::ms_pkInitializer-0xf99d0>
    0x2789d60: cmp    QWORD PTR [rbp+0x0],0x0
    0x2789d65: jne    2789d6f
    0x2789d67: mov    rdi,rbx
    0x2789d6a: call   1dfeba0 <GameCore::Cache::Lua::IGameNationalParks::Register(lua_State*)@plt>
    0x2789d6f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2789d73: mov    rax,QWORD PTR [rbp+0x0]
    0x2789d77: mov    r15,QWORD PTR [rax]
    0x2789d7a: mov    rdi,rbx
    0x2789d7d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789d82: mov    rdi,rbp
    0x2789d85: mov    rsi,rbx
    0x2789d88: mov    edx,eax
    0x2789d8a: call   r15
    0x2789d8d: mov    rdi,rbx
    0x2789d90: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789d95: mov    r15d,eax
    0x2789d98: lea    rsi,[rip+0x77fcf4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2789d9f: mov    rdi,rbx
    0x2789da2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789da7: mov    esi,0xfffffffe
    0x2789dac: mov    rdi,rbx
    0x2789daf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789db4: mov    rdi,rbx
    0x2789db7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2789dbc: mov    ebp,eax
    0x2789dbe: mov    rdi,rbx
    0x2789dc1: mov    rsi,r14
    0x2789dc4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789dc9: mov    esi,0xfffffffe
    0x2789dce: mov    rdi,rbx
    0x2789dd1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2789dd6: mov    esi,0xffffffff
    0x2789ddb: mov    rdi,rbx
    0x2789dde: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789de3: test   eax,eax
    0x2789de5: je     2789e8b
    0x2789deb: mov    esi,0x1
    0x2789df0: mov    rdi,rbx
    0x2789df3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789df8: xor    esi,esi
    0x2789dfa: mov    edx,0x1
    0x2789dff: mov    rdi,rbx
    0x2789e02: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789e07: mov    rdi,rbx
    0x2789e0a: mov    rsi,r14
    0x2789e0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789e12: lea    rdx,[rip+0x77f4f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2789e19: mov    esi,0xfffffffe
    0x2789e1e: mov    rdi,rbx
    0x2789e21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2789e26: xor    esi,esi
    0x2789e28: mov    edx,0x1
    0x2789e2d: mov    rdi,rbx
    0x2789e30: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789e35: lea    rsi,[rip+0x77fc6a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2789e3c: mov    rdi,rbx
    0x2789e3f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789e44: mov    rdi,rbx
    0x2789e47: mov    esi,r15d
    0x2789e4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789e4f: mov    esi,0xfffffffd
    0x2789e54: mov    rdi,rbx
    0x2789e57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789e5c: mov    esi,0xfffffffe
    0x2789e61: mov    rdi,rbx
    0x2789e64: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789e69: mov    rdi,rbx
    0x2789e6c: mov    rsi,r14
    0x2789e6f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2789e74: mov    esi,0xfffffffe
    0x2789e79: mov    rdi,rbx
    0x2789e7c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789e81: mov    rdi,rbx
    0x2789e84: mov    esi,ebp
    0x2789e86: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789e8b: mov    rdi,rbx
    0x2789e8e: mov    esi,ebp
    0x2789e90: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789e95: mov    rdi,rbx
    0x2789e98: mov    esi,r15d
    0x2789e9b: add    rsp,0x8
    0x2789e9f: pop    rbx
    0x2789ea0: pop    r14
    0x2789ea2: pop    r15
    0x2789ea4: pop    rbp
    0x2789ea5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2789eaa: mov    rdi,rbx
    0x2789ead: add    rsp,0x8
    0x2789eb1: pop    rbx
    0x2789eb2: pop    r14
    0x2789eb4: pop    r15
    0x2789eb6: pop    rbp
    0x2789eb7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2789c50";
}
// XP2 pending 0x2795f50
GameCore::Cache::Game::NationalParks * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2795f50: push   rbp
    0x2795f51: push   r15
    0x2795f53: push   r14
    0x2795f55: push   r13
    0x2795f57: push   r12
    0x2795f59: push   rbx
    0x2795f5a: push   rax
    0x2795f5b: mov    r14d,edx
    0x2795f5e: mov    ebp,esi
    0x2795f60: mov    rbx,rdi
    0x2795f63: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2795f68: mov    r15d,eax
    0x2795f6b: call   1e7c8b0 <GameCore::Cache::Lua::IGameNationalParks::GetTypeName()@plt>
    0x2795f70: mov    rdi,rbx
    0x2795f73: mov    esi,ebp
    0x2795f75: mov    rdx,rax
    0x2795f78: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2795f7d: test   al,al
    0x2795f7f: je     2795fcf
    0x2795f81: mov    rdi,rbx
    0x2795f84: mov    esi,ebp
    0x2795f86: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2795f8b: mov    r13b,0x1
    0x2795f8e: cmp    eax,0x5
    0x2795f91: jne    279600f
    0x2795f93: lea    rdx,[rip+0x773373]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2795f9a: mov    rdi,rbx
    0x2795f9d: mov    esi,ebp
    0x2795f9f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2795fa4: mov    esi,0xffffffff
    0x2795fa9: mov    rdi,rbx
    0x2795fac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2795fb1: cmp    eax,0x2
    0x2795fb4: jne    279600f
    0x2795fb6: mov    esi,0xffffffff
    0x2795fbb: mov    rdi,rbx
    0x2795fbe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2795fc3: mov    r12,rax
    0x2795fc6: test   r12,r12
    0x2795fc9: sete   r13b
    0x2795fcd: jmp    2796012
    0x2795fcf: mov    r13b,0x1
    0x2795fd2: xor    r12d,r12d
    0x2795fd5: test   r13b,r13b
    0x2795fd8: je     2795ffd
    0x2795fda: test   r14b,r14b
    0x2795fdd: je     2795ffd
    0x2795fdf: cmp    ebp,0x1
    0x2795fe2: jne    2795ff5
    0x2795fe4: lea    rsi,[rip+0x77332d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2795feb: xor    eax,eax
    0x2795fed: mov    rdi,rbx
    0x2795ff0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2795ff5: mov    rdi,rbx
    0x2795ff8: call   1f04b20 <GameCore::Cache::Lua::IGameNationalParks::HandleMissingInstance(lua_State*)@plt>
    0x2795ffd: mov    rax,r12
    0x2796000: add    rsp,0x8
    0x2796004: pop    rbx
    0x2796005: pop    r12
    0x2796007: pop    r13
    0x2796009: pop    r14
    0x279600b: pop    r15
    0x279600d: pop    rbp
    0x279600e: ret
    0x279600f: xor    r12d,r12d
    0x2796012: mov    rdi,rbx
    0x2796015: mov    esi,r15d
    0x2796018: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x279601d: test   r13b,r13b
    0x2796020: jne    2795fda
    0x2796022: jmp    2795ffd
    */
    throw "TODO: reconstruct 0x2795f50";
}
// XP2 pending 0x2795f40
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2795f40: lea    rsi,[rip+0x7733ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2795f47: xor    eax,eax
    0x2795f49: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2795f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>
// XP2 pending 0x2789ed0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::Push(lua_State * L, GameCore::Cache::Game::Religion * pkType) {
    /* XP2 assembly
    0x2789ed0: push   rbp
    0x2789ed1: push   r15
    0x2789ed3: push   r14
    0x2789ed5: push   rbx
    0x2789ed6: push   rax
    0x2789ed7: mov    r14,rsi
    0x2789eda: mov    rbx,rdi
    0x2789edd: test   r14,r14
    0x2789ee0: je     278a12a
    0x2789ee6: call   1f35300 <GameCore::Cache::Lua::IGameReligion::GetTypeName()@plt>
    0x2789eeb: mov    rdi,rbx
    0x2789eee: mov    rsi,rax
    0x2789ef1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2789ef6: mov    esi,0xffffffff
    0x2789efb: mov    rdi,rbx
    0x2789efe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2789f03: test   eax,eax
    0x2789f05: je     278a00d
    0x2789f0b: mov    esi,0x1
    0x2789f10: mov    rdi,rbx
    0x2789f13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2789f18: xor    esi,esi
    0x2789f1a: xor    edx,edx
    0x2789f1c: mov    rdi,rbx
    0x2789f1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789f24: lea    rsi,[rip+0x77fb68]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2789f2b: mov    rdi,rbx
    0x2789f2e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789f33: xor    esi,esi
    0x2789f35: xor    edx,edx
    0x2789f37: mov    rdi,rbx
    0x2789f3a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789f3f: xor    esi,esi
    0x2789f41: xor    edx,edx
    0x2789f43: mov    rdi,rbx
    0x2789f46: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2789f4b: lea    rsi,[rip+0x77fb4d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2789f52: mov    rdi,rbx
    0x2789f55: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789f5a: lea    rsi,[rip+0x7dbeed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2789f61: mov    rdi,rbx
    0x2789f64: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789f69: mov    esi,0xfffffffd
    0x2789f6e: mov    rdi,rbx
    0x2789f71: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789f76: mov    esi,0xfffffffe
    0x2789f7b: mov    rdi,rbx
    0x2789f7e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2789f83: mov    esi,0xfffffffd
    0x2789f88: mov    rdi,rbx
    0x2789f8b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789f90: lea    rsi,[rip+0x7eb68d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2789f97: mov    rdi,rbx
    0x2789f9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789f9f: call   1f35300 <GameCore::Cache::Lua::IGameReligion::GetTypeName()@plt>
    0x2789fa4: mov    rdi,rbx
    0x2789fa7: mov    rsi,rax
    0x2789faa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2789faf: mov    esi,0xfffffffd
    0x2789fb4: mov    rdi,rbx
    0x2789fb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2789fbc: mov    esi,0xffffffff
    0x2789fc1: mov    rdi,rbx
    0x2789fc4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2789fc9: call   1f35300 <GameCore::Cache::Lua::IGameReligion::GetTypeName()@plt>
    0x2789fce: mov    rdi,rbx
    0x2789fd1: mov    rsi,rax
    0x2789fd4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2789fd9: mov    rbp,QWORD PTR [rip+0x13902a0]        # 3b1a280 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::ms_pkInitializer-0xe88d0>
    0x2789fe0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2789fe5: jne    2789fef
    0x2789fe7: mov    rdi,rbx
    0x2789fea: call   1effc00 <GameCore::Cache::Lua::IGameReligion::Register(lua_State*)@plt>
    0x2789fef: mov    rbp,QWORD PTR [rbp+0x0]
    0x2789ff3: mov    rax,QWORD PTR [rbp+0x0]
    0x2789ff7: mov    r15,QWORD PTR [rax]
    0x2789ffa: mov    rdi,rbx
    0x2789ffd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a002: mov    rdi,rbp
    0x278a005: mov    rsi,rbx
    0x278a008: mov    edx,eax
    0x278a00a: call   r15
    0x278a00d: mov    rdi,rbx
    0x278a010: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a015: mov    r15d,eax
    0x278a018: lea    rsi,[rip+0x77fa74]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278a01f: mov    rdi,rbx
    0x278a022: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a027: mov    esi,0xfffffffe
    0x278a02c: mov    rdi,rbx
    0x278a02f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278a034: mov    rdi,rbx
    0x278a037: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a03c: mov    ebp,eax
    0x278a03e: mov    rdi,rbx
    0x278a041: mov    rsi,r14
    0x278a044: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a049: mov    esi,0xfffffffe
    0x278a04e: mov    rdi,rbx
    0x278a051: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278a056: mov    esi,0xffffffff
    0x278a05b: mov    rdi,rbx
    0x278a05e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278a063: test   eax,eax
    0x278a065: je     278a10b
    0x278a06b: mov    esi,0x1
    0x278a070: mov    rdi,rbx
    0x278a073: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278a078: xor    esi,esi
    0x278a07a: mov    edx,0x1
    0x278a07f: mov    rdi,rbx
    0x278a082: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a087: mov    rdi,rbx
    0x278a08a: mov    rsi,r14
    0x278a08d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a092: lea    rdx,[rip+0x77f274]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278a099: mov    esi,0xfffffffe
    0x278a09e: mov    rdi,rbx
    0x278a0a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278a0a6: xor    esi,esi
    0x278a0a8: mov    edx,0x1
    0x278a0ad: mov    rdi,rbx
    0x278a0b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a0b5: lea    rsi,[rip+0x77f9ea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x278a0bc: mov    rdi,rbx
    0x278a0bf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a0c4: mov    rdi,rbx
    0x278a0c7: mov    esi,r15d
    0x278a0ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a0cf: mov    esi,0xfffffffd
    0x278a0d4: mov    rdi,rbx
    0x278a0d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a0dc: mov    esi,0xfffffffe
    0x278a0e1: mov    rdi,rbx
    0x278a0e4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278a0e9: mov    rdi,rbx
    0x278a0ec: mov    rsi,r14
    0x278a0ef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a0f4: mov    esi,0xfffffffe
    0x278a0f9: mov    rdi,rbx
    0x278a0fc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a101: mov    rdi,rbx
    0x278a104: mov    esi,ebp
    0x278a106: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a10b: mov    rdi,rbx
    0x278a10e: mov    esi,ebp
    0x278a110: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278a115: mov    rdi,rbx
    0x278a118: mov    esi,r15d
    0x278a11b: add    rsp,0x8
    0x278a11f: pop    rbx
    0x278a120: pop    r14
    0x278a122: pop    r15
    0x278a124: pop    rbp
    0x278a125: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278a12a: mov    rdi,rbx
    0x278a12d: add    rsp,0x8
    0x278a131: pop    rbx
    0x278a132: pop    r14
    0x278a134: pop    r15
    0x278a136: pop    rbp
    0x278a137: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2789ed0";
}
// XP2 pending 0x2796600
GameCore::Cache::Game::Religion * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2796600: push   rbp
    0x2796601: push   r15
    0x2796603: push   r14
    0x2796605: push   r13
    0x2796607: push   r12
    0x2796609: push   rbx
    0x279660a: push   rax
    0x279660b: mov    r14d,edx
    0x279660e: mov    ebp,esi
    0x2796610: mov    rbx,rdi
    0x2796613: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2796618: mov    r15d,eax
    0x279661b: call   1f35300 <GameCore::Cache::Lua::IGameReligion::GetTypeName()@plt>
    0x2796620: mov    rdi,rbx
    0x2796623: mov    esi,ebp
    0x2796625: mov    rdx,rax
    0x2796628: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279662d: test   al,al
    0x279662f: je     279667f
    0x2796631: mov    rdi,rbx
    0x2796634: mov    esi,ebp
    0x2796636: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279663b: mov    r13b,0x1
    0x279663e: cmp    eax,0x5
    0x2796641: jne    27966bf
    0x2796643: lea    rdx,[rip+0x772cc3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279664a: mov    rdi,rbx
    0x279664d: mov    esi,ebp
    0x279664f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2796654: mov    esi,0xffffffff
    0x2796659: mov    rdi,rbx
    0x279665c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2796661: cmp    eax,0x2
    0x2796664: jne    27966bf
    0x2796666: mov    esi,0xffffffff
    0x279666b: mov    rdi,rbx
    0x279666e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2796673: mov    r12,rax
    0x2796676: test   r12,r12
    0x2796679: sete   r13b
    0x279667d: jmp    27966c2
    0x279667f: mov    r13b,0x1
    0x2796682: xor    r12d,r12d
    0x2796685: test   r13b,r13b
    0x2796688: je     27966ad
    0x279668a: test   r14b,r14b
    0x279668d: je     27966ad
    0x279668f: cmp    ebp,0x1
    0x2796692: jne    27966a5
    0x2796694: lea    rsi,[rip+0x772c7d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x279669b: xor    eax,eax
    0x279669d: mov    rdi,rbx
    0x27966a0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27966a5: mov    rdi,rbx
    0x27966a8: call   1f30580 <GameCore::Cache::Lua::IGameReligion::HandleMissingInstance(lua_State*)@plt>
    0x27966ad: mov    rax,r12
    0x27966b0: add    rsp,0x8
    0x27966b4: pop    rbx
    0x27966b5: pop    r12
    0x27966b7: pop    r13
    0x27966b9: pop    r14
    0x27966bb: pop    r15
    0x27966bd: pop    rbp
    0x27966be: ret
    0x27966bf: xor    r12d,r12d
    0x27966c2: mov    rdi,rbx
    0x27966c5: mov    esi,r15d
    0x27966c8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27966cd: test   r13b,r13b
    0x27966d0: jne    279668a
    0x27966d2: jmp    27966ad
    */
    throw "TODO: reconstruct 0x2796600";
}
// XP2 pending 0x2796780
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2796780: mov    eax,0x2
    0x2796785: ret
    */
    throw "TODO: reconstruct 0x2796780";
}
// XP2 pending 0x2796580
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2796580: lea    rsi,[rip+0x772d6d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2796587: xor    eax,eax
    0x2796589: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2796580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>
// XP2 pending 0x27a45a0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State * L, GameCore::Cache::Governor::Instance * pkType) {
    /* XP2 assembly
    0x27a45a0: push   rbp
    0x27a45a1: push   r15
    0x27a45a3: push   r14
    0x27a45a5: push   rbx
    0x27a45a6: push   rax
    0x27a45a7: mov    r14,rsi
    0x27a45aa: mov    rbx,rdi
    0x27a45ad: test   r14,r14
    0x27a45b0: je     27a47fa
    0x27a45b6: call   1e021a0 <GameCore::Cache::Lua::IGovernor::GetTypeName()@plt>
    0x27a45bb: mov    rdi,rbx
    0x27a45be: mov    rsi,rax
    0x27a45c1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27a45c6: mov    esi,0xffffffff
    0x27a45cb: mov    rdi,rbx
    0x27a45ce: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27a45d3: test   eax,eax
    0x27a45d5: je     27a46dd
    0x27a45db: mov    esi,0x1
    0x27a45e0: mov    rdi,rbx
    0x27a45e3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27a45e8: xor    esi,esi
    0x27a45ea: xor    edx,edx
    0x27a45ec: mov    rdi,rbx
    0x27a45ef: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a45f4: lea    rsi,[rip+0x765498]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27a45fb: mov    rdi,rbx
    0x27a45fe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a4603: xor    esi,esi
    0x27a4605: xor    edx,edx
    0x27a4607: mov    rdi,rbx
    0x27a460a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a460f: xor    esi,esi
    0x27a4611: xor    edx,edx
    0x27a4613: mov    rdi,rbx
    0x27a4616: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a461b: lea    rsi,[rip+0x76547d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27a4622: mov    rdi,rbx
    0x27a4625: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a462a: lea    rsi,[rip+0x7c181d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27a4631: mov    rdi,rbx
    0x27a4634: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a4639: mov    esi,0xfffffffd
    0x27a463e: mov    rdi,rbx
    0x27a4641: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27a4646: mov    esi,0xfffffffe
    0x27a464b: mov    rdi,rbx
    0x27a464e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27a4653: mov    esi,0xfffffffd
    0x27a4658: mov    rdi,rbx
    0x27a465b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27a4660: lea    rsi,[rip+0x7d0fbd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27a4667: mov    rdi,rbx
    0x27a466a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a466f: call   1e021a0 <GameCore::Cache::Lua::IGovernor::GetTypeName()@plt>
    0x27a4674: mov    rdi,rbx
    0x27a4677: mov    rsi,rax
    0x27a467a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a467f: mov    esi,0xfffffffd
    0x27a4684: mov    rdi,rbx
    0x27a4687: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27a468c: mov    esi,0xffffffff
    0x27a4691: mov    rdi,rbx
    0x27a4694: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a4699: call   1e021a0 <GameCore::Cache::Lua::IGovernor::GetTypeName()@plt>
    0x27a469e: mov    rdi,rbx
    0x27a46a1: mov    rsi,rax
    0x27a46a4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27a46a9: mov    rbp,QWORD PTR [rip+0x137c530]        # 3b20be0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::ms_pkInitializer-0xe1fa0>
    0x27a46b0: cmp    QWORD PTR [rbp+0x0],0x0
    0x27a46b5: jne    27a46bf
    0x27a46b7: mov    rdi,rbx
    0x27a46ba: call   1ec39f0 <GameCore::Cache::Lua::IGovernor::Register(lua_State*)@plt>
    0x27a46bf: mov    rbp,QWORD PTR [rbp+0x0]
    0x27a46c3: mov    rax,QWORD PTR [rbp+0x0]
    0x27a46c7: mov    r15,QWORD PTR [rax]
    0x27a46ca: mov    rdi,rbx
    0x27a46cd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a46d2: mov    rdi,rbp
    0x27a46d5: mov    rsi,rbx
    0x27a46d8: mov    edx,eax
    0x27a46da: call   r15
    0x27a46dd: mov    rdi,rbx
    0x27a46e0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a46e5: mov    r15d,eax
    0x27a46e8: lea    rsi,[rip+0x7653a4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27a46ef: mov    rdi,rbx
    0x27a46f2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a46f7: mov    esi,0xfffffffe
    0x27a46fc: mov    rdi,rbx
    0x27a46ff: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27a4704: mov    rdi,rbx
    0x27a4707: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a470c: mov    ebp,eax
    0x27a470e: mov    rdi,rbx
    0x27a4711: mov    rsi,r14
    0x27a4714: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27a4719: mov    esi,0xfffffffe
    0x27a471e: mov    rdi,rbx
    0x27a4721: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27a4726: mov    esi,0xffffffff
    0x27a472b: mov    rdi,rbx
    0x27a472e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27a4733: test   eax,eax
    0x27a4735: je     27a47db
    0x27a473b: mov    esi,0x1
    0x27a4740: mov    rdi,rbx
    0x27a4743: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27a4748: xor    esi,esi
    0x27a474a: mov    edx,0x1
    0x27a474f: mov    rdi,rbx
    0x27a4752: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a4757: mov    rdi,rbx
    0x27a475a: mov    rsi,r14
    0x27a475d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27a4762: lea    rdx,[rip+0x764ba4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a4769: mov    esi,0xfffffffe
    0x27a476e: mov    rdi,rbx
    0x27a4771: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a4776: xor    esi,esi
    0x27a4778: mov    edx,0x1
    0x27a477d: mov    rdi,rbx
    0x27a4780: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a4785: lea    rsi,[rip+0x76531a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27a478c: mov    rdi,rbx
    0x27a478f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a4794: mov    rdi,rbx
    0x27a4797: mov    esi,r15d
    0x27a479a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a479f: mov    esi,0xfffffffd
    0x27a47a4: mov    rdi,rbx
    0x27a47a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27a47ac: mov    esi,0xfffffffe
    0x27a47b1: mov    rdi,rbx
    0x27a47b4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27a47b9: mov    rdi,rbx
    0x27a47bc: mov    rsi,r14
    0x27a47bf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27a47c4: mov    esi,0xfffffffe
    0x27a47c9: mov    rdi,rbx
    0x27a47cc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a47d1: mov    rdi,rbx
    0x27a47d4: mov    esi,ebp
    0x27a47d6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27a47db: mov    rdi,rbx
    0x27a47de: mov    esi,ebp
    0x27a47e0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27a47e5: mov    rdi,rbx
    0x27a47e8: mov    esi,r15d
    0x27a47eb: add    rsp,0x8
    0x27a47ef: pop    rbx
    0x27a47f0: pop    r14
    0x27a47f2: pop    r15
    0x27a47f4: pop    rbp
    0x27a47f5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27a47fa: mov    rdi,rbx
    0x27a47fd: add    rsp,0x8
    0x27a4801: pop    rbx
    0x27a4802: pop    r14
    0x27a4804: pop    r15
    0x27a4806: pop    rbp
    0x27a4807: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a45a0";
}
// XP2 pending 0x2797380
GameCore::Cache::Governor::Instance * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2797380: push   rbp
    0x2797381: push   r15
    0x2797383: push   r14
    0x2797385: push   r13
    0x2797387: push   r12
    0x2797389: push   rbx
    0x279738a: push   rax
    0x279738b: mov    r14d,edx
    0x279738e: mov    ebp,esi
    0x2797390: mov    rbx,rdi
    0x2797393: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2797398: mov    r15d,eax
    0x279739b: call   1e021a0 <GameCore::Cache::Lua::IGovernor::GetTypeName()@plt>
    0x27973a0: mov    rdi,rbx
    0x27973a3: mov    esi,ebp
    0x27973a5: mov    rdx,rax
    0x27973a8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27973ad: test   al,al
    0x27973af: je     27973ff
    0x27973b1: mov    rdi,rbx
    0x27973b4: mov    esi,ebp
    0x27973b6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27973bb: mov    r13b,0x1
    0x27973be: cmp    eax,0x5
    0x27973c1: jne    279743f
    0x27973c3: lea    rdx,[rip+0x771f43]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27973ca: mov    rdi,rbx
    0x27973cd: mov    esi,ebp
    0x27973cf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27973d4: mov    esi,0xffffffff
    0x27973d9: mov    rdi,rbx
    0x27973dc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27973e1: cmp    eax,0x2
    0x27973e4: jne    279743f
    0x27973e6: mov    esi,0xffffffff
    0x27973eb: mov    rdi,rbx
    0x27973ee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27973f3: mov    r12,rax
    0x27973f6: test   r12,r12
    0x27973f9: sete   r13b
    0x27973fd: jmp    2797442
    0x27973ff: mov    r13b,0x1
    0x2797402: xor    r12d,r12d
    0x2797405: test   r13b,r13b
    0x2797408: je     279742d
    0x279740a: test   r14b,r14b
    0x279740d: je     279742d
    0x279740f: cmp    ebp,0x1
    0x2797412: jne    2797425
    0x2797414: lea    rsi,[rip+0x771efd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x279741b: xor    eax,eax
    0x279741d: mov    rdi,rbx
    0x2797420: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2797425: mov    rdi,rbx
    0x2797428: call   1f923e0 <GameCore::Cache::Lua::IGovernor::HandleMissingInstance(lua_State*)@plt>
    0x279742d: mov    rax,r12
    0x2797430: add    rsp,0x8
    0x2797434: pop    rbx
    0x2797435: pop    r12
    0x2797437: pop    r13
    0x2797439: pop    r14
    0x279743b: pop    r15
    0x279743d: pop    rbp
    0x279743e: ret
    0x279743f: xor    r12d,r12d
    0x2797442: mov    rdi,rbx
    0x2797445: mov    esi,r15d
    0x2797448: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x279744d: test   r13b,r13b
    0x2797450: jne    279740a
    0x2797452: jmp    279742d
    */
    throw "TODO: reconstruct 0x2797380";
}
// XP2 pending 0x27972d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27972d0: lea    rsi,[rip+0x77201d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27972d7: xor    eax,eax
    0x27972d9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27972d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>
// XP2 pending 0x279d950
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::Push(lua_State * L, GameCore::Cache::AI::InfluenceMap * pkType) {
    /* XP2 assembly
    0x279d950: push   rbp
    0x279d951: push   r15
    0x279d953: push   r14
    0x279d955: push   rbx
    0x279d956: push   rax
    0x279d957: mov    r14,rsi
    0x279d95a: mov    rbx,rdi
    0x279d95d: test   r14,r14
    0x279d960: je     279dbaa
    0x279d966: call   1f650e0 <GameCore::Cache::Lua::IInfluenceMap::GetTypeName()@plt>
    0x279d96b: mov    rdi,rbx
    0x279d96e: mov    rsi,rax
    0x279d971: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279d976: mov    esi,0xffffffff
    0x279d97b: mov    rdi,rbx
    0x279d97e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d983: test   eax,eax
    0x279d985: je     279da8d
    0x279d98b: mov    esi,0x1
    0x279d990: mov    rdi,rbx
    0x279d993: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d998: xor    esi,esi
    0x279d99a: xor    edx,edx
    0x279d99c: mov    rdi,rbx
    0x279d99f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d9a4: lea    rsi,[rip+0x76c0e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d9ab: mov    rdi,rbx
    0x279d9ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d9b3: xor    esi,esi
    0x279d9b5: xor    edx,edx
    0x279d9b7: mov    rdi,rbx
    0x279d9ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d9bf: xor    esi,esi
    0x279d9c1: xor    edx,edx
    0x279d9c3: mov    rdi,rbx
    0x279d9c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d9cb: lea    rsi,[rip+0x76c0cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279d9d2: mov    rdi,rbx
    0x279d9d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d9da: lea    rsi,[rip+0x7c846d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279d9e1: mov    rdi,rbx
    0x279d9e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d9e9: mov    esi,0xfffffffd
    0x279d9ee: mov    rdi,rbx
    0x279d9f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d9f6: mov    esi,0xfffffffe
    0x279d9fb: mov    rdi,rbx
    0x279d9fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279da03: mov    esi,0xfffffffd
    0x279da08: mov    rdi,rbx
    0x279da0b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279da10: lea    rsi,[rip+0x7d7c0d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279da17: mov    rdi,rbx
    0x279da1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279da1f: call   1f650e0 <GameCore::Cache::Lua::IInfluenceMap::GetTypeName()@plt>
    0x279da24: mov    rdi,rbx
    0x279da27: mov    rsi,rax
    0x279da2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279da2f: mov    esi,0xfffffffd
    0x279da34: mov    rdi,rbx
    0x279da37: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279da3c: mov    esi,0xffffffff
    0x279da41: mov    rdi,rbx
    0x279da44: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279da49: call   1f650e0 <GameCore::Cache::Lua::IInfluenceMap::GetTypeName()@plt>
    0x279da4e: mov    rdi,rbx
    0x279da51: mov    rsi,rax
    0x279da54: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279da59: mov    rbp,QWORD PTR [rip+0x1380630]        # 3b1e090 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::ms_pkInitializer-0xe4b00>
    0x279da60: cmp    QWORD PTR [rbp+0x0],0x0
    0x279da65: jne    279da6f
    0x279da67: mov    rdi,rbx
    0x279da6a: call   1ec6600 <GameCore::Cache::Lua::IInfluenceMap::Register(lua_State*)@plt>
    0x279da6f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279da73: mov    rax,QWORD PTR [rbp+0x0]
    0x279da77: mov    r15,QWORD PTR [rax]
    0x279da7a: mov    rdi,rbx
    0x279da7d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279da82: mov    rdi,rbp
    0x279da85: mov    rsi,rbx
    0x279da88: mov    edx,eax
    0x279da8a: call   r15
    0x279da8d: mov    rdi,rbx
    0x279da90: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279da95: mov    r15d,eax
    0x279da98: lea    rsi,[rip+0x76bff4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279da9f: mov    rdi,rbx
    0x279daa2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279daa7: mov    esi,0xfffffffe
    0x279daac: mov    rdi,rbx
    0x279daaf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279dab4: mov    rdi,rbx
    0x279dab7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279dabc: mov    ebp,eax
    0x279dabe: mov    rdi,rbx
    0x279dac1: mov    rsi,r14
    0x279dac4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279dac9: mov    esi,0xfffffffe
    0x279dace: mov    rdi,rbx
    0x279dad1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279dad6: mov    esi,0xffffffff
    0x279dadb: mov    rdi,rbx
    0x279dade: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279dae3: test   eax,eax
    0x279dae5: je     279db8b
    0x279daeb: mov    esi,0x1
    0x279daf0: mov    rdi,rbx
    0x279daf3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279daf8: xor    esi,esi
    0x279dafa: mov    edx,0x1
    0x279daff: mov    rdi,rbx
    0x279db02: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279db07: mov    rdi,rbx
    0x279db0a: mov    rsi,r14
    0x279db0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279db12: lea    rdx,[rip+0x76b7f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279db19: mov    esi,0xfffffffe
    0x279db1e: mov    rdi,rbx
    0x279db21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279db26: xor    esi,esi
    0x279db28: mov    edx,0x1
    0x279db2d: mov    rdi,rbx
    0x279db30: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279db35: lea    rsi,[rip+0x76bf6a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279db3c: mov    rdi,rbx
    0x279db3f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279db44: mov    rdi,rbx
    0x279db47: mov    esi,r15d
    0x279db4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279db4f: mov    esi,0xfffffffd
    0x279db54: mov    rdi,rbx
    0x279db57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279db5c: mov    esi,0xfffffffe
    0x279db61: mov    rdi,rbx
    0x279db64: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279db69: mov    rdi,rbx
    0x279db6c: mov    rsi,r14
    0x279db6f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279db74: mov    esi,0xfffffffe
    0x279db79: mov    rdi,rbx
    0x279db7c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279db81: mov    rdi,rbx
    0x279db84: mov    esi,ebp
    0x279db86: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279db8b: mov    rdi,rbx
    0x279db8e: mov    esi,ebp
    0x279db90: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279db95: mov    rdi,rbx
    0x279db98: mov    esi,r15d
    0x279db9b: add    rsp,0x8
    0x279db9f: pop    rbx
    0x279dba0: pop    r14
    0x279dba2: pop    r15
    0x279dba4: pop    rbp
    0x279dba5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279dbaa: mov    rdi,rbx
    0x279dbad: add    rsp,0x8
    0x279dbb1: pop    rbx
    0x279dbb2: pop    r14
    0x279dbb4: pop    r15
    0x279dbb6: pop    rbp
    0x279dbb7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279d950";
}
// XP2 pending 0x2797820
GameCore::Cache::AI::InfluenceMap * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2797820: push   rbp
    0x2797821: push   r15
    0x2797823: push   r14
    0x2797825: push   r13
    0x2797827: push   r12
    0x2797829: push   rbx
    0x279782a: push   rax
    0x279782b: mov    r14d,edx
    0x279782e: mov    ebp,esi
    0x2797830: mov    rbx,rdi
    0x2797833: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2797838: mov    r15d,eax
    0x279783b: call   1f650e0 <GameCore::Cache::Lua::IInfluenceMap::GetTypeName()@plt>
    0x2797840: mov    rdi,rbx
    0x2797843: mov    esi,ebp
    0x2797845: mov    rdx,rax
    0x2797848: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279784d: test   al,al
    0x279784f: je     279789f
    0x2797851: mov    rdi,rbx
    0x2797854: mov    esi,ebp
    0x2797856: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279785b: mov    r13b,0x1
    0x279785e: cmp    eax,0x5
    0x2797861: jne    27978df
    0x2797863: lea    rdx,[rip+0x771aa3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279786a: mov    rdi,rbx
    0x279786d: mov    esi,ebp
    0x279786f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2797874: mov    esi,0xffffffff
    0x2797879: mov    rdi,rbx
    0x279787c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2797881: cmp    eax,0x2
    0x2797884: jne    27978df
    0x2797886: mov    esi,0xffffffff
    0x279788b: mov    rdi,rbx
    0x279788e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2797893: mov    r12,rax
    0x2797896: test   r12,r12
    0x2797899: sete   r13b
    0x279789d: jmp    27978e2
    0x279789f: mov    r13b,0x1
    0x27978a2: xor    r12d,r12d
    0x27978a5: test   r13b,r13b
    0x27978a8: je     27978cd
    0x27978aa: test   r14b,r14b
    0x27978ad: je     27978cd
    0x27978af: cmp    ebp,0x1
    0x27978b2: jne    27978c5
    0x27978b4: lea    rsi,[rip+0x771a5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27978bb: xor    eax,eax
    0x27978bd: mov    rdi,rbx
    0x27978c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27978c5: mov    rdi,rbx
    0x27978c8: call   1e9e740 <GameCore::Cache::Lua::IInfluenceMap::HandleMissingInstance(lua_State*)@plt>
    0x27978cd: mov    rax,r12
    0x27978d0: add    rsp,0x8
    0x27978d4: pop    rbx
    0x27978d5: pop    r12
    0x27978d7: pop    r13
    0x27978d9: pop    r14
    0x27978db: pop    r15
    0x27978dd: pop    rbp
    0x27978de: ret
    0x27978df: xor    r12d,r12d
    0x27978e2: mov    rdi,rbx
    0x27978e5: mov    esi,r15d
    0x27978e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27978ed: test   r13b,r13b
    0x27978f0: jne    27978aa
    0x27978f2: jmp    27978cd
    */
    throw "TODO: reconstruct 0x2797820";
}
// XP2 pending 0x2797810
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2797810: lea    rsi,[rip+0x771add]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2797817: xor    eax,eax
    0x2797819: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2797810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>
// XP2 pending 0x27990f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::Push(lua_State * L, GameCore::Cache::Map::CityPlots * pkType) {
    /* XP2 assembly
    0x27990f0: push   rbp
    0x27990f1: push   r15
    0x27990f3: push   r14
    0x27990f5: push   rbx
    0x27990f6: push   rax
    0x27990f7: mov    r14,rsi
    0x27990fa: mov    rbx,rdi
    0x27990fd: test   r14,r14
    0x2799100: je     279934a
    0x2799106: call   1f6d9a0 <GameCore::Cache::Lua::IMapCityPlots::GetTypeName()@plt>
    0x279910b: mov    rdi,rbx
    0x279910e: mov    rsi,rax
    0x2799111: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2799116: mov    esi,0xffffffff
    0x279911b: mov    rdi,rbx
    0x279911e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2799123: test   eax,eax
    0x2799125: je     279922d
    0x279912b: mov    esi,0x1
    0x2799130: mov    rdi,rbx
    0x2799133: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2799138: xor    esi,esi
    0x279913a: xor    edx,edx
    0x279913c: mov    rdi,rbx
    0x279913f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2799144: lea    rsi,[rip+0x770948]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279914b: mov    rdi,rbx
    0x279914e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2799153: xor    esi,esi
    0x2799155: xor    edx,edx
    0x2799157: mov    rdi,rbx
    0x279915a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279915f: xor    esi,esi
    0x2799161: xor    edx,edx
    0x2799163: mov    rdi,rbx
    0x2799166: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279916b: lea    rsi,[rip+0x77092d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2799172: mov    rdi,rbx
    0x2799175: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279917a: lea    rsi,[rip+0x7ccccd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2799181: mov    rdi,rbx
    0x2799184: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2799189: mov    esi,0xfffffffd
    0x279918e: mov    rdi,rbx
    0x2799191: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2799196: mov    esi,0xfffffffe
    0x279919b: mov    rdi,rbx
    0x279919e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27991a3: mov    esi,0xfffffffd
    0x27991a8: mov    rdi,rbx
    0x27991ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27991b0: lea    rsi,[rip+0x7dc46d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27991b7: mov    rdi,rbx
    0x27991ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27991bf: call   1f6d9a0 <GameCore::Cache::Lua::IMapCityPlots::GetTypeName()@plt>
    0x27991c4: mov    rdi,rbx
    0x27991c7: mov    rsi,rax
    0x27991ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27991cf: mov    esi,0xfffffffd
    0x27991d4: mov    rdi,rbx
    0x27991d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27991dc: mov    esi,0xffffffff
    0x27991e1: mov    rdi,rbx
    0x27991e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27991e9: call   1f6d9a0 <GameCore::Cache::Lua::IMapCityPlots::GetTypeName()@plt>
    0x27991ee: mov    rdi,rbx
    0x27991f1: mov    rsi,rax
    0x27991f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27991f9: mov    rbp,QWORD PTR [rip+0x136e088]        # 3b07288 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::ms_pkInitializer-0xfb928>
    0x2799200: cmp    QWORD PTR [rbp+0x0],0x0
    0x2799205: jne    279920f
    0x2799207: mov    rdi,rbx
    0x279920a: call   1e48120 <GameCore::Cache::Lua::IMapCityPlots::Register(lua_State*)@plt>
    0x279920f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2799213: mov    rax,QWORD PTR [rbp+0x0]
    0x2799217: mov    r15,QWORD PTR [rax]
    0x279921a: mov    rdi,rbx
    0x279921d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2799222: mov    rdi,rbp
    0x2799225: mov    rsi,rbx
    0x2799228: mov    edx,eax
    0x279922a: call   r15
    0x279922d: mov    rdi,rbx
    0x2799230: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2799235: mov    r15d,eax
    0x2799238: lea    rsi,[rip+0x770854]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279923f: mov    rdi,rbx
    0x2799242: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2799247: mov    esi,0xfffffffe
    0x279924c: mov    rdi,rbx
    0x279924f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2799254: mov    rdi,rbx
    0x2799257: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279925c: mov    ebp,eax
    0x279925e: mov    rdi,rbx
    0x2799261: mov    rsi,r14
    0x2799264: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2799269: mov    esi,0xfffffffe
    0x279926e: mov    rdi,rbx
    0x2799271: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2799276: mov    esi,0xffffffff
    0x279927b: mov    rdi,rbx
    0x279927e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2799283: test   eax,eax
    0x2799285: je     279932b
    0x279928b: mov    esi,0x1
    0x2799290: mov    rdi,rbx
    0x2799293: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2799298: xor    esi,esi
    0x279929a: mov    edx,0x1
    0x279929f: mov    rdi,rbx
    0x27992a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27992a7: mov    rdi,rbx
    0x27992aa: mov    rsi,r14
    0x27992ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27992b2: lea    rdx,[rip+0x770054]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27992b9: mov    esi,0xfffffffe
    0x27992be: mov    rdi,rbx
    0x27992c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27992c6: xor    esi,esi
    0x27992c8: mov    edx,0x1
    0x27992cd: mov    rdi,rbx
    0x27992d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27992d5: lea    rsi,[rip+0x7707ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27992dc: mov    rdi,rbx
    0x27992df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27992e4: mov    rdi,rbx
    0x27992e7: mov    esi,r15d
    0x27992ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27992ef: mov    esi,0xfffffffd
    0x27992f4: mov    rdi,rbx
    0x27992f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27992fc: mov    esi,0xfffffffe
    0x2799301: mov    rdi,rbx
    0x2799304: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2799309: mov    rdi,rbx
    0x279930c: mov    rsi,r14
    0x279930f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2799314: mov    esi,0xfffffffe
    0x2799319: mov    rdi,rbx
    0x279931c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2799321: mov    rdi,rbx
    0x2799324: mov    esi,ebp
    0x2799326: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279932b: mov    rdi,rbx
    0x279932e: mov    esi,ebp
    0x2799330: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2799335: mov    rdi,rbx
    0x2799338: mov    esi,r15d
    0x279933b: add    rsp,0x8
    0x279933f: pop    rbx
    0x2799340: pop    r14
    0x2799342: pop    r15
    0x2799344: pop    rbp
    0x2799345: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279934a: mov    rdi,rbx
    0x279934d: add    rsp,0x8
    0x2799351: pop    rbx
    0x2799352: pop    r14
    0x2799354: pop    r15
    0x2799356: pop    rbp
    0x2799357: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27990f0";
}
// XP2 pending 0x2799e40
GameCore::Cache::Map::CityPlots * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2799e40: push   rbp
    0x2799e41: push   r15
    0x2799e43: push   r14
    0x2799e45: push   r13
    0x2799e47: push   r12
    0x2799e49: push   rbx
    0x2799e4a: push   rax
    0x2799e4b: mov    r14d,edx
    0x2799e4e: mov    ebp,esi
    0x2799e50: mov    rbx,rdi
    0x2799e53: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2799e58: mov    r15d,eax
    0x2799e5b: call   1f6d9a0 <GameCore::Cache::Lua::IMapCityPlots::GetTypeName()@plt>
    0x2799e60: mov    rdi,rbx
    0x2799e63: mov    esi,ebp
    0x2799e65: mov    rdx,rax
    0x2799e68: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2799e6d: test   al,al
    0x2799e6f: je     2799ebf
    0x2799e71: mov    rdi,rbx
    0x2799e74: mov    esi,ebp
    0x2799e76: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2799e7b: mov    r13b,0x1
    0x2799e7e: cmp    eax,0x5
    0x2799e81: jne    2799eff
    0x2799e83: lea    rdx,[rip+0x76f483]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2799e8a: mov    rdi,rbx
    0x2799e8d: mov    esi,ebp
    0x2799e8f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2799e94: mov    esi,0xffffffff
    0x2799e99: mov    rdi,rbx
    0x2799e9c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2799ea1: cmp    eax,0x2
    0x2799ea4: jne    2799eff
    0x2799ea6: mov    esi,0xffffffff
    0x2799eab: mov    rdi,rbx
    0x2799eae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2799eb3: mov    r12,rax
    0x2799eb6: test   r12,r12
    0x2799eb9: sete   r13b
    0x2799ebd: jmp    2799f02
    0x2799ebf: mov    r13b,0x1
    0x2799ec2: xor    r12d,r12d
    0x2799ec5: test   r13b,r13b
    0x2799ec8: je     2799eed
    0x2799eca: test   r14b,r14b
    0x2799ecd: je     2799eed
    0x2799ecf: cmp    ebp,0x1
    0x2799ed2: jne    2799ee5
    0x2799ed4: lea    rsi,[rip+0x76f43d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2799edb: xor    eax,eax
    0x2799edd: mov    rdi,rbx
    0x2799ee0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2799ee5: mov    rdi,rbx
    0x2799ee8: call   1e07f20 <GameCore::Cache::Lua::IMapCityPlots::HandleMissingInstance(lua_State*)@plt>
    0x2799eed: mov    rax,r12
    0x2799ef0: add    rsp,0x8
    0x2799ef4: pop    rbx
    0x2799ef5: pop    r12
    0x2799ef7: pop    r13
    0x2799ef9: pop    r14
    0x2799efb: pop    r15
    0x2799efd: pop    rbp
    0x2799efe: ret
    0x2799eff: xor    r12d,r12d
    0x2799f02: mov    rdi,rbx
    0x2799f05: mov    esi,r15d
    0x2799f08: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2799f0d: test   r13b,r13b
    0x2799f10: jne    2799eca
    0x2799f12: jmp    2799eed
    */
    throw "TODO: reconstruct 0x2799e40";
}
// XP2 pending 0x2799e30
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2799e30: lea    rsi,[rip+0x76f4bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2799e37: xor    eax,eax
    0x2799e39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2799e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
// XP2 pending 0x27993f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::Push(lua_State * L, GameCore::Map::ComponentIDFixedVector * pkType) {
    /* XP2 assembly
    0x27993f0: push   rbp
    0x27993f1: push   r15
    0x27993f3: push   r14
    0x27993f5: push   rbx
    0x27993f6: push   rax
    0x27993f7: mov    r14,rsi
    0x27993fa: mov    rbx,rdi
    0x27993fd: test   r14,r14
    0x2799400: je     279964a
    0x2799406: call   1f517d0 <GameCore::Cache::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x279940b: mov    rdi,rbx
    0x279940e: mov    rsi,rax
    0x2799411: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2799416: mov    esi,0xffffffff
    0x279941b: mov    rdi,rbx
    0x279941e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2799423: test   eax,eax
    0x2799425: je     279952d
    0x279942b: mov    esi,0x1
    0x2799430: mov    rdi,rbx
    0x2799433: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2799438: xor    esi,esi
    0x279943a: xor    edx,edx
    0x279943c: mov    rdi,rbx
    0x279943f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2799444: lea    rsi,[rip+0x770648]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279944b: mov    rdi,rbx
    0x279944e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2799453: xor    esi,esi
    0x2799455: xor    edx,edx
    0x2799457: mov    rdi,rbx
    0x279945a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279945f: xor    esi,esi
    0x2799461: xor    edx,edx
    0x2799463: mov    rdi,rbx
    0x2799466: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279946b: lea    rsi,[rip+0x77062d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2799472: mov    rdi,rbx
    0x2799475: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279947a: lea    rsi,[rip+0x7cc9cd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2799481: mov    rdi,rbx
    0x2799484: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2799489: mov    esi,0xfffffffd
    0x279948e: mov    rdi,rbx
    0x2799491: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2799496: mov    esi,0xfffffffe
    0x279949b: mov    rdi,rbx
    0x279949e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27994a3: mov    esi,0xfffffffd
    0x27994a8: mov    rdi,rbx
    0x27994ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27994b0: lea    rsi,[rip+0x7dc16d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27994b7: mov    rdi,rbx
    0x27994ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27994bf: call   1f517d0 <GameCore::Cache::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x27994c4: mov    rdi,rbx
    0x27994c7: mov    rsi,rax
    0x27994ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27994cf: mov    esi,0xfffffffd
    0x27994d4: mov    rdi,rbx
    0x27994d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27994dc: mov    esi,0xffffffff
    0x27994e1: mov    rdi,rbx
    0x27994e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27994e9: call   1f517d0 <GameCore::Cache::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x27994ee: mov    rdi,rbx
    0x27994f1: mov    rsi,rax
    0x27994f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27994f9: mov    rbp,QWORD PTR [rip+0x137f6d0]        # 3b18bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::ms_pkInitializer-0xe9ff0>
    0x2799500: cmp    QWORD PTR [rbp+0x0],0x0
    0x2799505: jne    279950f
    0x2799507: mov    rdi,rbx
    0x279950a: call   1fb4200 <GameCore::Cache::Lua::IMapPlotUnitList::Register(lua_State*)@plt>
    0x279950f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2799513: mov    rax,QWORD PTR [rbp+0x0]
    0x2799517: mov    r15,QWORD PTR [rax]
    0x279951a: mov    rdi,rbx
    0x279951d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2799522: mov    rdi,rbp
    0x2799525: mov    rsi,rbx
    0x2799528: mov    edx,eax
    0x279952a: call   r15
    0x279952d: mov    rdi,rbx
    0x2799530: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2799535: mov    r15d,eax
    0x2799538: lea    rsi,[rip+0x770554]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279953f: mov    rdi,rbx
    0x2799542: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2799547: mov    esi,0xfffffffe
    0x279954c: mov    rdi,rbx
    0x279954f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2799554: mov    rdi,rbx
    0x2799557: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279955c: mov    ebp,eax
    0x279955e: mov    rdi,rbx
    0x2799561: mov    rsi,r14
    0x2799564: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2799569: mov    esi,0xfffffffe
    0x279956e: mov    rdi,rbx
    0x2799571: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2799576: mov    esi,0xffffffff
    0x279957b: mov    rdi,rbx
    0x279957e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2799583: test   eax,eax
    0x2799585: je     279962b
    0x279958b: mov    esi,0x1
    0x2799590: mov    rdi,rbx
    0x2799593: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2799598: xor    esi,esi
    0x279959a: mov    edx,0x1
    0x279959f: mov    rdi,rbx
    0x27995a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27995a7: mov    rdi,rbx
    0x27995aa: mov    rsi,r14
    0x27995ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27995b2: lea    rdx,[rip+0x76fd54]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27995b9: mov    esi,0xfffffffe
    0x27995be: mov    rdi,rbx
    0x27995c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27995c6: xor    esi,esi
    0x27995c8: mov    edx,0x1
    0x27995cd: mov    rdi,rbx
    0x27995d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27995d5: lea    rsi,[rip+0x7704ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27995dc: mov    rdi,rbx
    0x27995df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27995e4: mov    rdi,rbx
    0x27995e7: mov    esi,r15d
    0x27995ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27995ef: mov    esi,0xfffffffd
    0x27995f4: mov    rdi,rbx
    0x27995f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27995fc: mov    esi,0xfffffffe
    0x2799601: mov    rdi,rbx
    0x2799604: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2799609: mov    rdi,rbx
    0x279960c: mov    rsi,r14
    0x279960f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2799614: mov    esi,0xfffffffe
    0x2799619: mov    rdi,rbx
    0x279961c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2799621: mov    rdi,rbx
    0x2799624: mov    esi,ebp
    0x2799626: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279962b: mov    rdi,rbx
    0x279962e: mov    esi,ebp
    0x2799630: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2799635: mov    rdi,rbx
    0x2799638: mov    esi,r15d
    0x279963b: add    rsp,0x8
    0x279963f: pop    rbx
    0x2799640: pop    r14
    0x2799642: pop    r15
    0x2799644: pop    rbp
    0x2799645: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279964a: mov    rdi,rbx
    0x279964d: add    rsp,0x8
    0x2799651: pop    rbx
    0x2799652: pop    r14
    0x2799654: pop    r15
    0x2799656: pop    rbp
    0x2799657: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27993f0";
}
// XP2 pending 0x279a250
GameCore::Map::ComponentIDFixedVector * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x279a250: push   rbp
    0x279a251: push   r15
    0x279a253: push   r14
    0x279a255: push   r13
    0x279a257: push   r12
    0x279a259: push   rbx
    0x279a25a: push   rax
    0x279a25b: mov    r14d,edx
    0x279a25e: mov    ebp,esi
    0x279a260: mov    rbx,rdi
    0x279a263: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279a268: mov    r15d,eax
    0x279a26b: call   1f517d0 <GameCore::Cache::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x279a270: mov    rdi,rbx
    0x279a273: mov    esi,ebp
    0x279a275: mov    rdx,rax
    0x279a278: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279a27d: test   al,al
    0x279a27f: je     279a2cf
    0x279a281: mov    rdi,rbx
    0x279a284: mov    esi,ebp
    0x279a286: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279a28b: mov    r13b,0x1
    0x279a28e: cmp    eax,0x5
    0x279a291: jne    279a30f
    0x279a293: lea    rdx,[rip+0x76f073]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279a29a: mov    rdi,rbx
    0x279a29d: mov    esi,ebp
    0x279a29f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x279a2a4: mov    esi,0xffffffff
    0x279a2a9: mov    rdi,rbx
    0x279a2ac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279a2b1: cmp    eax,0x2
    0x279a2b4: jne    279a30f
    0x279a2b6: mov    esi,0xffffffff
    0x279a2bb: mov    rdi,rbx
    0x279a2be: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x279a2c3: mov    r12,rax
    0x279a2c6: test   r12,r12
    0x279a2c9: sete   r13b
    0x279a2cd: jmp    279a312
    0x279a2cf: mov    r13b,0x1
    0x279a2d2: xor    r12d,r12d
    0x279a2d5: test   r13b,r13b
    0x279a2d8: je     279a2fd
    0x279a2da: test   r14b,r14b
    0x279a2dd: je     279a2fd
    0x279a2df: cmp    ebp,0x1
    0x279a2e2: jne    279a2f5
    0x279a2e4: lea    rsi,[rip+0x76f02d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x279a2eb: xor    eax,eax
    0x279a2ed: mov    rdi,rbx
    0x279a2f0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x279a2f5: mov    rdi,rbx
    0x279a2f8: call   1e699d0 <GameCore::Cache::Lua::IMapPlotUnitList::HandleMissingInstance(lua_State*)@plt>
    0x279a2fd: mov    rax,r12
    0x279a300: add    rsp,0x8
    0x279a304: pop    rbx
    0x279a305: pop    r12
    0x279a307: pop    r13
    0x279a309: pop    r14
    0x279a30b: pop    r15
    0x279a30d: pop    rbp
    0x279a30e: ret
    0x279a30f: xor    r12d,r12d
    0x279a312: mov    rdi,rbx
    0x279a315: mov    esi,r15d
    0x279a318: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x279a31d: test   r13b,r13b
    0x279a320: jne    279a2da
    0x279a322: jmp    279a2fd
    */
    throw "TODO: reconstruct 0x279a250";
}
// XP2 pending 0x279a240
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x279a240: lea    rsi,[rip+0x76f0ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x279a247: xor    eax,eax
    0x279a249: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x279a240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>
// XP2 pending 0x279b5d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::Push(lua_State * L, GameCore::Lua::PlayerReference * pkType) {
    /* XP2 assembly
    0x279b5d0: push   rbp
    0x279b5d1: push   r15
    0x279b5d3: push   r14
    0x279b5d5: push   rbx
    0x279b5d6: push   rax
    0x279b5d7: mov    r14,rsi
    0x279b5da: mov    rbx,rdi
    0x279b5dd: test   r14,r14
    0x279b5e0: je     279b82a
    0x279b5e6: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b5eb: mov    rdi,rbx
    0x279b5ee: mov    rsi,rax
    0x279b5f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279b5f6: mov    esi,0xffffffff
    0x279b5fb: mov    rdi,rbx
    0x279b5fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279b603: test   eax,eax
    0x279b605: je     279b70d
    0x279b60b: mov    esi,0x1
    0x279b610: mov    rdi,rbx
    0x279b613: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279b618: xor    esi,esi
    0x279b61a: xor    edx,edx
    0x279b61c: mov    rdi,rbx
    0x279b61f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b624: lea    rsi,[rip+0x76e468]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279b62b: mov    rdi,rbx
    0x279b62e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b633: xor    esi,esi
    0x279b635: xor    edx,edx
    0x279b637: mov    rdi,rbx
    0x279b63a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b63f: xor    esi,esi
    0x279b641: xor    edx,edx
    0x279b643: mov    rdi,rbx
    0x279b646: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b64b: lea    rsi,[rip+0x76e44d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279b652: mov    rdi,rbx
    0x279b655: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b65a: lea    rsi,[rip+0x7ca7ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279b661: mov    rdi,rbx
    0x279b664: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b669: mov    esi,0xfffffffd
    0x279b66e: mov    rdi,rbx
    0x279b671: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279b676: mov    esi,0xfffffffe
    0x279b67b: mov    rdi,rbx
    0x279b67e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279b683: mov    esi,0xfffffffd
    0x279b688: mov    rdi,rbx
    0x279b68b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279b690: lea    rsi,[rip+0x7d9f8d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279b697: mov    rdi,rbx
    0x279b69a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b69f: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b6a4: mov    rdi,rbx
    0x279b6a7: mov    rsi,rax
    0x279b6aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b6af: mov    esi,0xfffffffd
    0x279b6b4: mov    rdi,rbx
    0x279b6b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279b6bc: mov    esi,0xffffffff
    0x279b6c1: mov    rdi,rbx
    0x279b6c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279b6c9: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b6ce: mov    rdi,rbx
    0x279b6d1: mov    rsi,rax
    0x279b6d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279b6d9: mov    rbp,QWORD PTR [rip+0x13778b0]        # 3b12f90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xefc40>
    0x279b6e0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279b6e5: jne    279b6ef
    0x279b6e7: mov    rdi,rbx
    0x279b6ea: call   1ef53f0 <GameCore::Cache::Lua::IPlayer::Register(lua_State*)@plt>
    0x279b6ef: mov    rbp,QWORD PTR [rbp+0x0]
    0x279b6f3: mov    rax,QWORD PTR [rbp+0x0]
    0x279b6f7: mov    r15,QWORD PTR [rax]
    0x279b6fa: mov    rdi,rbx
    0x279b6fd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279b702: mov    rdi,rbp
    0x279b705: mov    rsi,rbx
    0x279b708: mov    edx,eax
    0x279b70a: call   r15
    0x279b70d: mov    rdi,rbx
    0x279b710: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279b715: mov    r15d,eax
    0x279b718: lea    rsi,[rip+0x76e374]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279b71f: mov    rdi,rbx
    0x279b722: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b727: mov    esi,0xfffffffe
    0x279b72c: mov    rdi,rbx
    0x279b72f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279b734: mov    rdi,rbx
    0x279b737: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279b73c: mov    ebp,eax
    0x279b73e: mov    rdi,rbx
    0x279b741: mov    rsi,r14
    0x279b744: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279b749: mov    esi,0xfffffffe
    0x279b74e: mov    rdi,rbx
    0x279b751: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279b756: mov    esi,0xffffffff
    0x279b75b: mov    rdi,rbx
    0x279b75e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279b763: test   eax,eax
    0x279b765: je     279b80b
    0x279b76b: mov    esi,0x1
    0x279b770: mov    rdi,rbx
    0x279b773: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279b778: xor    esi,esi
    0x279b77a: mov    edx,0x1
    0x279b77f: mov    rdi,rbx
    0x279b782: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b787: mov    rdi,rbx
    0x279b78a: mov    rsi,r14
    0x279b78d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279b792: lea    rdx,[rip+0x76db74]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279b799: mov    esi,0xfffffffe
    0x279b79e: mov    rdi,rbx
    0x279b7a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279b7a6: xor    esi,esi
    0x279b7a8: mov    edx,0x1
    0x279b7ad: mov    rdi,rbx
    0x279b7b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b7b5: lea    rsi,[rip+0x76e2ea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279b7bc: mov    rdi,rbx
    0x279b7bf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279b7c4: mov    rdi,rbx
    0x279b7c7: mov    esi,r15d
    0x279b7ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279b7cf: mov    esi,0xfffffffd
    0x279b7d4: mov    rdi,rbx
    0x279b7d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279b7dc: mov    esi,0xfffffffe
    0x279b7e1: mov    rdi,rbx
    0x279b7e4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279b7e9: mov    rdi,rbx
    0x279b7ec: mov    rsi,r14
    0x279b7ef: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279b7f4: mov    esi,0xfffffffe
    0x279b7f9: mov    rdi,rbx
    0x279b7fc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279b801: mov    rdi,rbx
    0x279b804: mov    esi,ebp
    0x279b806: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279b80b: mov    rdi,rbx
    0x279b80e: mov    esi,ebp
    0x279b810: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279b815: mov    rdi,rbx
    0x279b818: mov    esi,r15d
    0x279b81b: add    rsp,0x8
    0x279b81f: pop    rbx
    0x279b820: pop    r14
    0x279b822: pop    r15
    0x279b824: pop    rbp
    0x279b825: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279b82a: mov    rdi,rbx
    0x279b82d: add    rsp,0x8
    0x279b831: pop    rbx
    0x279b832: pop    r14
    0x279b834: pop    r15
    0x279b836: pop    rbp
    0x279b837: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279b5d0";
}
// XP2 pending 0x279b840
GameCore::Lua::PlayerReference * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x279b840: push   rbp
    0x279b841: push   r15
    0x279b843: push   r14
    0x279b845: push   r13
    0x279b847: push   r12
    0x279b849: push   rbx
    0x279b84a: push   rax
    0x279b84b: mov    r14d,edx
    0x279b84e: mov    ebp,esi
    0x279b850: mov    rbx,rdi
    0x279b853: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279b858: mov    r15d,eax
    0x279b85b: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b860: mov    rdi,rbx
    0x279b863: mov    esi,ebp
    0x279b865: mov    rdx,rax
    0x279b868: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279b86d: test   al,al
    0x279b86f: je     279b8bf
    0x279b871: mov    rdi,rbx
    0x279b874: mov    esi,ebp
    0x279b876: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279b87b: mov    r13b,0x1
    0x279b87e: cmp    eax,0x5
    0x279b881: jne    279b8ff
    0x279b883: lea    rdx,[rip+0x76da83]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279b88a: mov    rdi,rbx
    0x279b88d: mov    esi,ebp
    0x279b88f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x279b894: mov    esi,0xffffffff
    0x279b899: mov    rdi,rbx
    0x279b89c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279b8a1: cmp    eax,0x2
    0x279b8a4: jne    279b8ff
    0x279b8a6: mov    esi,0xffffffff
    0x279b8ab: mov    rdi,rbx
    0x279b8ae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x279b8b3: mov    r12,rax
    0x279b8b6: test   r12,r12
    0x279b8b9: sete   r13b
    0x279b8bd: jmp    279b902
    0x279b8bf: mov    r13b,0x1
    0x279b8c2: xor    r12d,r12d
    0x279b8c5: test   r13b,r13b
    0x279b8c8: je     279b8ed
    0x279b8ca: test   r14b,r14b
    0x279b8cd: je     279b8ed
    0x279b8cf: cmp    ebp,0x1
    0x279b8d2: jne    279b8e5
    0x279b8d4: lea    rsi,[rip+0x76da3d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x279b8db: xor    eax,eax
    0x279b8dd: mov    rdi,rbx
    0x279b8e0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x279b8e5: mov    rdi,rbx
    0x279b8e8: call   1ef54d0 <GameCore::Cache::Lua::IPlayer::HandleMissingInstance(lua_State*)@plt>
    0x279b8ed: mov    rax,r12
    0x279b8f0: add    rsp,0x8
    0x279b8f4: pop    rbx
    0x279b8f5: pop    r12
    0x279b8f7: pop    r13
    0x279b8f9: pop    r14
    0x279b8fb: pop    r15
    0x279b8fd: pop    rbp
    0x279b8fe: ret
    0x279b8ff: xor    r12d,r12d
    0x279b902: mov    rdi,rbx
    0x279b905: mov    esi,r15d
    0x279b908: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x279b90d: test   r13b,r13b
    0x279b910: jne    279b8ca
    0x279b912: jmp    279b8ed
    */
    throw "TODO: reconstruct 0x279b840";
}
// XP2 pending 0x279b590
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x279b590: lea    rsi,[rip+0x76dd5d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x279b597: xor    eax,eax
    0x279b599: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x279b590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>
// XP2 pending 0x279cf90
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::Push(lua_State * L, GameCore::Cache::Player::Cities * pkType) {
    /* XP2 assembly
    0x279cf90: push   rbp
    0x279cf91: push   r15
    0x279cf93: push   r14
    0x279cf95: push   rbx
    0x279cf96: push   rax
    0x279cf97: mov    r14,rsi
    0x279cf9a: mov    rbx,rdi
    0x279cf9d: test   r14,r14
    0x279cfa0: je     279d1ea
    0x279cfa6: call   1f9b170 <GameCore::Cache::Lua::IPlayerCities::GetTypeName()@plt>
    0x279cfab: mov    rdi,rbx
    0x279cfae: mov    rsi,rax
    0x279cfb1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279cfb6: mov    esi,0xffffffff
    0x279cfbb: mov    rdi,rbx
    0x279cfbe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279cfc3: test   eax,eax
    0x279cfc5: je     279d0cd
    0x279cfcb: mov    esi,0x1
    0x279cfd0: mov    rdi,rbx
    0x279cfd3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279cfd8: xor    esi,esi
    0x279cfda: xor    edx,edx
    0x279cfdc: mov    rdi,rbx
    0x279cfdf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cfe4: lea    rsi,[rip+0x76caa8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279cfeb: mov    rdi,rbx
    0x279cfee: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cff3: xor    esi,esi
    0x279cff5: xor    edx,edx
    0x279cff7: mov    rdi,rbx
    0x279cffa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cfff: xor    esi,esi
    0x279d001: xor    edx,edx
    0x279d003: mov    rdi,rbx
    0x279d006: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d00b: lea    rsi,[rip+0x76ca8d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279d012: mov    rdi,rbx
    0x279d015: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d01a: lea    rsi,[rip+0x7c8e2d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279d021: mov    rdi,rbx
    0x279d024: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d029: mov    esi,0xfffffffd
    0x279d02e: mov    rdi,rbx
    0x279d031: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d036: mov    esi,0xfffffffe
    0x279d03b: mov    rdi,rbx
    0x279d03e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d043: mov    esi,0xfffffffd
    0x279d048: mov    rdi,rbx
    0x279d04b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d050: lea    rsi,[rip+0x7d85cd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279d057: mov    rdi,rbx
    0x279d05a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d05f: call   1f9b170 <GameCore::Cache::Lua::IPlayerCities::GetTypeName()@plt>
    0x279d064: mov    rdi,rbx
    0x279d067: mov    rsi,rax
    0x279d06a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d06f: mov    esi,0xfffffffd
    0x279d074: mov    rdi,rbx
    0x279d077: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d07c: mov    esi,0xffffffff
    0x279d081: mov    rdi,rbx
    0x279d084: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d089: call   1f9b170 <GameCore::Cache::Lua::IPlayerCities::GetTypeName()@plt>
    0x279d08e: mov    rdi,rbx
    0x279d091: mov    rsi,rax
    0x279d094: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279d099: mov    rbp,QWORD PTR [rip+0x137dfc0]        # 3b1b060 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::ms_pkInitializer-0xe7bf0>
    0x279d0a0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279d0a5: jne    279d0af
    0x279d0a7: mov    rdi,rbx
    0x279d0aa: call   1e28120 <GameCore::Cache::Lua::IPlayerCities::Register(lua_State*)@plt>
    0x279d0af: mov    rbp,QWORD PTR [rbp+0x0]
    0x279d0b3: mov    rax,QWORD PTR [rbp+0x0]
    0x279d0b7: mov    r15,QWORD PTR [rax]
    0x279d0ba: mov    rdi,rbx
    0x279d0bd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d0c2: mov    rdi,rbp
    0x279d0c5: mov    rsi,rbx
    0x279d0c8: mov    edx,eax
    0x279d0ca: call   r15
    0x279d0cd: mov    rdi,rbx
    0x279d0d0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d0d5: mov    r15d,eax
    0x279d0d8: lea    rsi,[rip+0x76c9b4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d0df: mov    rdi,rbx
    0x279d0e2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d0e7: mov    esi,0xfffffffe
    0x279d0ec: mov    rdi,rbx
    0x279d0ef: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d0f4: mov    rdi,rbx
    0x279d0f7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d0fc: mov    ebp,eax
    0x279d0fe: mov    rdi,rbx
    0x279d101: mov    rsi,r14
    0x279d104: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d109: mov    esi,0xfffffffe
    0x279d10e: mov    rdi,rbx
    0x279d111: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d116: mov    esi,0xffffffff
    0x279d11b: mov    rdi,rbx
    0x279d11e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d123: test   eax,eax
    0x279d125: je     279d1cb
    0x279d12b: mov    esi,0x1
    0x279d130: mov    rdi,rbx
    0x279d133: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d138: xor    esi,esi
    0x279d13a: mov    edx,0x1
    0x279d13f: mov    rdi,rbx
    0x279d142: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d147: mov    rdi,rbx
    0x279d14a: mov    rsi,r14
    0x279d14d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d152: lea    rdx,[rip+0x76c1b4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279d159: mov    esi,0xfffffffe
    0x279d15e: mov    rdi,rbx
    0x279d161: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279d166: xor    esi,esi
    0x279d168: mov    edx,0x1
    0x279d16d: mov    rdi,rbx
    0x279d170: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d175: lea    rsi,[rip+0x76c92a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279d17c: mov    rdi,rbx
    0x279d17f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d184: mov    rdi,rbx
    0x279d187: mov    esi,r15d
    0x279d18a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d18f: mov    esi,0xfffffffd
    0x279d194: mov    rdi,rbx
    0x279d197: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d19c: mov    esi,0xfffffffe
    0x279d1a1: mov    rdi,rbx
    0x279d1a4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d1a9: mov    rdi,rbx
    0x279d1ac: mov    rsi,r14
    0x279d1af: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d1b4: mov    esi,0xfffffffe
    0x279d1b9: mov    rdi,rbx
    0x279d1bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d1c1: mov    rdi,rbx
    0x279d1c4: mov    esi,ebp
    0x279d1c6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d1cb: mov    rdi,rbx
    0x279d1ce: mov    esi,ebp
    0x279d1d0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d1d5: mov    rdi,rbx
    0x279d1d8: mov    esi,r15d
    0x279d1db: add    rsp,0x8
    0x279d1df: pop    rbx
    0x279d1e0: pop    r14
    0x279d1e2: pop    r15
    0x279d1e4: pop    rbp
    0x279d1e5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d1ea: mov    rdi,rbx
    0x279d1ed: add    rsp,0x8
    0x279d1f1: pop    rbx
    0x279d1f2: pop    r14
    0x279d1f4: pop    r15
    0x279d1f6: pop    rbp
    0x279d1f7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279cf90";
}
// XP2 pending 0x279f190
GameCore::Cache::Player::Cities * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x279f190: push   rbp
    0x279f191: push   r15
    0x279f193: push   r14
    0x279f195: push   r13
    0x279f197: push   r12
    0x279f199: push   rbx
    0x279f19a: push   rax
    0x279f19b: mov    r14d,edx
    0x279f19e: mov    ebp,esi
    0x279f1a0: mov    rbx,rdi
    0x279f1a3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279f1a8: mov    r15d,eax
    0x279f1ab: call   1f9b170 <GameCore::Cache::Lua::IPlayerCities::GetTypeName()@plt>
    0x279f1b0: mov    rdi,rbx
    0x279f1b3: mov    esi,ebp
    0x279f1b5: mov    rdx,rax
    0x279f1b8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279f1bd: test   al,al
    0x279f1bf: je     279f20f
    0x279f1c1: mov    rdi,rbx
    0x279f1c4: mov    esi,ebp
    0x279f1c6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279f1cb: mov    r13b,0x1
    0x279f1ce: cmp    eax,0x5
    0x279f1d1: jne    279f24f
    0x279f1d3: lea    rdx,[rip+0x76a133]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279f1da: mov    rdi,rbx
    0x279f1dd: mov    esi,ebp
    0x279f1df: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x279f1e4: mov    esi,0xffffffff
    0x279f1e9: mov    rdi,rbx
    0x279f1ec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x279f1f1: cmp    eax,0x2
    0x279f1f4: jne    279f24f
    0x279f1f6: mov    esi,0xffffffff
    0x279f1fb: mov    rdi,rbx
    0x279f1fe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x279f203: mov    r12,rax
    0x279f206: test   r12,r12
    0x279f209: sete   r13b
    0x279f20d: jmp    279f252
    0x279f20f: mov    r13b,0x1
    0x279f212: xor    r12d,r12d
    0x279f215: test   r13b,r13b
    0x279f218: je     279f23d
    0x279f21a: test   r14b,r14b
    0x279f21d: je     279f23d
    0x279f21f: cmp    ebp,0x1
    0x279f222: jne    279f235
    0x279f224: lea    rsi,[rip+0x76a0ed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x279f22b: xor    eax,eax
    0x279f22d: mov    rdi,rbx
    0x279f230: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x279f235: mov    rdi,rbx
    0x279f238: call   1e30390 <GameCore::Cache::Lua::IPlayerCities::HandleMissingInstance(lua_State*)@plt>
    0x279f23d: mov    rax,r12
    0x279f240: add    rsp,0x8
    0x279f244: pop    rbx
    0x279f245: pop    r12
    0x279f247: pop    r13
    0x279f249: pop    r14
    0x279f24b: pop    r15
    0x279f24d: pop    rbp
    0x279f24e: ret
    0x279f24f: xor    r12d,r12d
    0x279f252: mov    rdi,rbx
    0x279f255: mov    esi,r15d
    0x279f258: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x279f25d: test   r13b,r13b
    0x279f260: jne    279f21a
    0x279f262: jmp    279f23d
    */
    throw "TODO: reconstruct 0x279f190";
}
// XP2 pending 0x279f180
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x279f180: lea    rsi,[rip+0x76a16d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x279f187: xor    eax,eax
    0x279f189: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x279f180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>
// XP2 pending 0x279be80
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::Push(lua_State * L, GameCore::Cache::Player::Culture * pkType) {
    /* XP2 assembly
    0x279be80: push   rbp
    0x279be81: push   r15
    0x279be83: push   r14
    0x279be85: push   rbx
    0x279be86: push   rax
    0x279be87: mov    r14,rsi
    0x279be8a: mov    rbx,rdi
    0x279be8d: test   r14,r14
    0x279be90: je     279c0da
    0x279be96: call   1e6d360 <GameCore::Cache::Lua::IPlayerCulture::GetTypeName()@plt>
    0x279be9b: mov    rdi,rbx
    0x279be9e: mov    rsi,rax
    0x279bea1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279bea6: mov    esi,0xffffffff
    0x279beab: mov    rdi,rbx
    0x279beae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279beb3: test   eax,eax
    0x279beb5: je     279bfbd
    0x279bebb: mov    esi,0x1
    0x279bec0: mov    rdi,rbx
    0x279bec3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279bec8: xor    esi,esi
    0x279beca: xor    edx,edx
    0x279becc: mov    rdi,rbx
    0x279becf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bed4: lea    rsi,[rip+0x76dbb8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279bedb: mov    rdi,rbx
    0x279bede: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bee3: xor    esi,esi
    0x279bee5: xor    edx,edx
    0x279bee7: mov    rdi,rbx
    0x279beea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279beef: xor    esi,esi
    0x279bef1: xor    edx,edx
    0x279bef3: mov    rdi,rbx
    0x279bef6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279befb: lea    rsi,[rip+0x76db9d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279bf02: mov    rdi,rbx
    0x279bf05: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bf0a: lea    rsi,[rip+0x7c9f3d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279bf11: mov    rdi,rbx
    0x279bf14: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bf19: mov    esi,0xfffffffd
    0x279bf1e: mov    rdi,rbx
    0x279bf21: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bf26: mov    esi,0xfffffffe
    0x279bf2b: mov    rdi,rbx
    0x279bf2e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279bf33: mov    esi,0xfffffffd
    0x279bf38: mov    rdi,rbx
    0x279bf3b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bf40: lea    rsi,[rip+0x7d96dd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279bf47: mov    rdi,rbx
    0x279bf4a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bf4f: call   1e6d360 <GameCore::Cache::Lua::IPlayerCulture::GetTypeName()@plt>
    0x279bf54: mov    rdi,rbx
    0x279bf57: mov    rsi,rax
    0x279bf5a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bf5f: mov    esi,0xfffffffd
    0x279bf64: mov    rdi,rbx
    0x279bf67: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bf6c: mov    esi,0xffffffff
    0x279bf71: mov    rdi,rbx
    0x279bf74: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279bf79: call   1e6d360 <GameCore::Cache::Lua::IPlayerCulture::GetTypeName()@plt>
    0x279bf7e: mov    rdi,rbx
    0x279bf81: mov    rsi,rax
    0x279bf84: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279bf89: mov    rbp,QWORD PTR [rip+0x13738e8]        # 3b0f878 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::ms_pkInitializer-0xf3388>
    0x279bf90: cmp    QWORD PTR [rbp+0x0],0x0
    0x279bf95: jne    279bf9f
    0x279bf97: mov    rdi,rbx
    0x279bf9a: call   1fb3b80 <GameCore::Cache::Lua::IPlayerCulture::Register(lua_State*)@plt>
    0x279bf9f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279bfa3: mov    rax,QWORD PTR [rbp+0x0]
    0x279bfa7: mov    r15,QWORD PTR [rax]
    0x279bfaa: mov    rdi,rbx
    0x279bfad: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bfb2: mov    rdi,rbp
    0x279bfb5: mov    rsi,rbx
    0x279bfb8: mov    edx,eax
    0x279bfba: call   r15
    0x279bfbd: mov    rdi,rbx
    0x279bfc0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bfc5: mov    r15d,eax
    0x279bfc8: lea    rsi,[rip+0x76dac4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279bfcf: mov    rdi,rbx
    0x279bfd2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bfd7: mov    esi,0xfffffffe
    0x279bfdc: mov    rdi,rbx
    0x279bfdf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279bfe4: mov    rdi,rbx
    0x279bfe7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bfec: mov    ebp,eax
    0x279bfee: mov    rdi,rbx
    0x279bff1: mov    rsi,r14
    0x279bff4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279bff9: mov    esi,0xfffffffe
    0x279bffe: mov    rdi,rbx
    0x279c001: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c006: mov    esi,0xffffffff
    0x279c00b: mov    rdi,rbx
    0x279c00e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c013: test   eax,eax
    0x279c015: je     279c0bb
    0x279c01b: mov    esi,0x1
    0x279c020: mov    rdi,rbx
    0x279c023: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c028: xor    esi,esi
    0x279c02a: mov    edx,0x1
    0x279c02f: mov    rdi,rbx
    0x279c032: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c037: mov    rdi,rbx
    0x279c03a: mov    rsi,r14
    0x279c03d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c042: lea    rdx,[rip+0x76d2c4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279c049: mov    esi,0xfffffffe
    0x279c04e: mov    rdi,rbx
    0x279c051: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279c056: xor    esi,esi
    0x279c058: mov    edx,0x1
    0x279c05d: mov    rdi,rbx
    0x279c060: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c065: lea    rsi,[rip+0x76da3a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279c06c: mov    rdi,rbx
    0x279c06f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c074: mov    rdi,rbx
    0x279c077: mov    esi,r15d
    0x279c07a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c07f: mov    esi,0xfffffffd
    0x279c084: mov    rdi,rbx
    0x279c087: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c08c: mov    esi,0xfffffffe
    0x279c091: mov    rdi,rbx
    0x279c094: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c099: mov    rdi,rbx
    0x279c09c: mov    rsi,r14
    0x279c09f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c0a4: mov    esi,0xfffffffe
    0x279c0a9: mov    rdi,rbx
    0x279c0ac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c0b1: mov    rdi,rbx
    0x279c0b4: mov    esi,ebp
    0x279c0b6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c0bb: mov    rdi,rbx
    0x279c0be: mov    esi,ebp
    0x279c0c0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c0c5: mov    rdi,rbx
    0x279c0c8: mov    esi,r15d
    0x279c0cb: add    rsp,0x8
    0x279c0cf: pop    rbx
    0x279c0d0: pop    r14
    0x279c0d2: pop    r15
    0x279c0d4: pop    rbp
    0x279c0d5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c0da: mov    rdi,rbx
    0x279c0dd: add    rsp,0x8
    0x279c0e1: pop    rbx
    0x279c0e2: pop    r14
    0x279c0e4: pop    r15
    0x279c0e6: pop    rbp
    0x279c0e7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279be80";
}
// XP2 pending 0x27a0e80
GameCore::Cache::Player::Culture * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a0e80: push   rbp
    0x27a0e81: push   r15
    0x27a0e83: push   r14
    0x27a0e85: push   r13
    0x27a0e87: push   r12
    0x27a0e89: push   rbx
    0x27a0e8a: push   rax
    0x27a0e8b: mov    r14d,edx
    0x27a0e8e: mov    ebp,esi
    0x27a0e90: mov    rbx,rdi
    0x27a0e93: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a0e98: mov    r15d,eax
    0x27a0e9b: call   1e6d360 <GameCore::Cache::Lua::IPlayerCulture::GetTypeName()@plt>
    0x27a0ea0: mov    rdi,rbx
    0x27a0ea3: mov    esi,ebp
    0x27a0ea5: mov    rdx,rax
    0x27a0ea8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a0ead: test   al,al
    0x27a0eaf: je     27a0eff
    0x27a0eb1: mov    rdi,rbx
    0x27a0eb4: mov    esi,ebp
    0x27a0eb6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a0ebb: mov    r13b,0x1
    0x27a0ebe: cmp    eax,0x5
    0x27a0ec1: jne    27a0f3f
    0x27a0ec3: lea    rdx,[rip+0x768443]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a0eca: mov    rdi,rbx
    0x27a0ecd: mov    esi,ebp
    0x27a0ecf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a0ed4: mov    esi,0xffffffff
    0x27a0ed9: mov    rdi,rbx
    0x27a0edc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a0ee1: cmp    eax,0x2
    0x27a0ee4: jne    27a0f3f
    0x27a0ee6: mov    esi,0xffffffff
    0x27a0eeb: mov    rdi,rbx
    0x27a0eee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a0ef3: mov    r12,rax
    0x27a0ef6: test   r12,r12
    0x27a0ef9: sete   r13b
    0x27a0efd: jmp    27a0f42
    0x27a0eff: mov    r13b,0x1
    0x27a0f02: xor    r12d,r12d
    0x27a0f05: test   r13b,r13b
    0x27a0f08: je     27a0f2d
    0x27a0f0a: test   r14b,r14b
    0x27a0f0d: je     27a0f2d
    0x27a0f0f: cmp    ebp,0x1
    0x27a0f12: jne    27a0f25
    0x27a0f14: lea    rsi,[rip+0x7683fd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a0f1b: xor    eax,eax
    0x27a0f1d: mov    rdi,rbx
    0x27a0f20: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a0f25: mov    rdi,rbx
    0x27a0f28: call   1e41be0 <GameCore::Cache::Lua::IPlayerCulture::HandleMissingInstance(lua_State*)@plt>
    0x27a0f2d: mov    rax,r12
    0x27a0f30: add    rsp,0x8
    0x27a0f34: pop    rbx
    0x27a0f35: pop    r12
    0x27a0f37: pop    r13
    0x27a0f39: pop    r14
    0x27a0f3b: pop    r15
    0x27a0f3d: pop    rbp
    0x27a0f3e: ret
    0x27a0f3f: xor    r12d,r12d
    0x27a0f42: mov    rdi,rbx
    0x27a0f45: mov    esi,r15d
    0x27a0f48: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a0f4d: test   r13b,r13b
    0x27a0f50: jne    27a0f0a
    0x27a0f52: jmp    27a0f2d
    */
    throw "TODO: reconstruct 0x27a0e80";
}
// XP2 pending 0x27a1280
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a1280: mov    eax,0x2
    0x27a1285: ret
    */
    throw "TODO: reconstruct 0x27a1280";
}
// XP2 pending 0x27a0c10
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a0c10: lea    rsi,[rip+0x7686dd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a0c17: xor    eax,eax
    0x27a0c19: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a0c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>
// XP2 pending 0x279c0f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::Push(lua_State * L, GameCore::Cache::Player::Diplomacy * pkType) {
    /* XP2 assembly
    0x279c0f0: push   rbp
    0x279c0f1: push   r15
    0x279c0f3: push   r14
    0x279c0f5: push   rbx
    0x279c0f6: push   rax
    0x279c0f7: mov    r14,rsi
    0x279c0fa: mov    rbx,rdi
    0x279c0fd: test   r14,r14
    0x279c100: je     279c34a
    0x279c106: call   1f82960 <GameCore::Cache::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x279c10b: mov    rdi,rbx
    0x279c10e: mov    rsi,rax
    0x279c111: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279c116: mov    esi,0xffffffff
    0x279c11b: mov    rdi,rbx
    0x279c11e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c123: test   eax,eax
    0x279c125: je     279c22d
    0x279c12b: mov    esi,0x1
    0x279c130: mov    rdi,rbx
    0x279c133: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c138: xor    esi,esi
    0x279c13a: xor    edx,edx
    0x279c13c: mov    rdi,rbx
    0x279c13f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c144: lea    rsi,[rip+0x76d948]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c14b: mov    rdi,rbx
    0x279c14e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c153: xor    esi,esi
    0x279c155: xor    edx,edx
    0x279c157: mov    rdi,rbx
    0x279c15a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c15f: xor    esi,esi
    0x279c161: xor    edx,edx
    0x279c163: mov    rdi,rbx
    0x279c166: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c16b: lea    rsi,[rip+0x76d92d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279c172: mov    rdi,rbx
    0x279c175: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c17a: lea    rsi,[rip+0x7c9ccd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279c181: mov    rdi,rbx
    0x279c184: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c189: mov    esi,0xfffffffd
    0x279c18e: mov    rdi,rbx
    0x279c191: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c196: mov    esi,0xfffffffe
    0x279c19b: mov    rdi,rbx
    0x279c19e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c1a3: mov    esi,0xfffffffd
    0x279c1a8: mov    rdi,rbx
    0x279c1ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c1b0: lea    rsi,[rip+0x7d946d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279c1b7: mov    rdi,rbx
    0x279c1ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c1bf: call   1f82960 <GameCore::Cache::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x279c1c4: mov    rdi,rbx
    0x279c1c7: mov    rsi,rax
    0x279c1ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c1cf: mov    esi,0xfffffffd
    0x279c1d4: mov    rdi,rbx
    0x279c1d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c1dc: mov    esi,0xffffffff
    0x279c1e1: mov    rdi,rbx
    0x279c1e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c1e9: call   1f82960 <GameCore::Cache::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x279c1ee: mov    rdi,rbx
    0x279c1f1: mov    rsi,rax
    0x279c1f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279c1f9: mov    rbp,QWORD PTR [rip+0x1384cb0]        # 3b20eb0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::ms_pkInitializer-0xe1d60>
    0x279c200: cmp    QWORD PTR [rbp+0x0],0x0
    0x279c205: jne    279c20f
    0x279c207: mov    rdi,rbx
    0x279c20a: call   1e35e90 <GameCore::Cache::Lua::IPlayerDiplomacy::Register(lua_State*)@plt>
    0x279c20f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279c213: mov    rax,QWORD PTR [rbp+0x0]
    0x279c217: mov    r15,QWORD PTR [rax]
    0x279c21a: mov    rdi,rbx
    0x279c21d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c222: mov    rdi,rbp
    0x279c225: mov    rsi,rbx
    0x279c228: mov    edx,eax
    0x279c22a: call   r15
    0x279c22d: mov    rdi,rbx
    0x279c230: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c235: mov    r15d,eax
    0x279c238: lea    rsi,[rip+0x76d854]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c23f: mov    rdi,rbx
    0x279c242: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c247: mov    esi,0xfffffffe
    0x279c24c: mov    rdi,rbx
    0x279c24f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c254: mov    rdi,rbx
    0x279c257: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c25c: mov    ebp,eax
    0x279c25e: mov    rdi,rbx
    0x279c261: mov    rsi,r14
    0x279c264: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c269: mov    esi,0xfffffffe
    0x279c26e: mov    rdi,rbx
    0x279c271: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c276: mov    esi,0xffffffff
    0x279c27b: mov    rdi,rbx
    0x279c27e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c283: test   eax,eax
    0x279c285: je     279c32b
    0x279c28b: mov    esi,0x1
    0x279c290: mov    rdi,rbx
    0x279c293: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c298: xor    esi,esi
    0x279c29a: mov    edx,0x1
    0x279c29f: mov    rdi,rbx
    0x279c2a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c2a7: mov    rdi,rbx
    0x279c2aa: mov    rsi,r14
    0x279c2ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c2b2: lea    rdx,[rip+0x76d054]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279c2b9: mov    esi,0xfffffffe
    0x279c2be: mov    rdi,rbx
    0x279c2c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279c2c6: xor    esi,esi
    0x279c2c8: mov    edx,0x1
    0x279c2cd: mov    rdi,rbx
    0x279c2d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c2d5: lea    rsi,[rip+0x76d7ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279c2dc: mov    rdi,rbx
    0x279c2df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c2e4: mov    rdi,rbx
    0x279c2e7: mov    esi,r15d
    0x279c2ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c2ef: mov    esi,0xfffffffd
    0x279c2f4: mov    rdi,rbx
    0x279c2f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c2fc: mov    esi,0xfffffffe
    0x279c301: mov    rdi,rbx
    0x279c304: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c309: mov    rdi,rbx
    0x279c30c: mov    rsi,r14
    0x279c30f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c314: mov    esi,0xfffffffe
    0x279c319: mov    rdi,rbx
    0x279c31c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c321: mov    rdi,rbx
    0x279c324: mov    esi,ebp
    0x279c326: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c32b: mov    rdi,rbx
    0x279c32e: mov    esi,ebp
    0x279c330: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c335: mov    rdi,rbx
    0x279c338: mov    esi,r15d
    0x279c33b: add    rsp,0x8
    0x279c33f: pop    rbx
    0x279c340: pop    r14
    0x279c342: pop    r15
    0x279c344: pop    rbp
    0x279c345: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279c34a: mov    rdi,rbx
    0x279c34d: add    rsp,0x8
    0x279c351: pop    rbx
    0x279c352: pop    r14
    0x279c354: pop    r15
    0x279c356: pop    rbp
    0x279c357: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279c0f0";
}
// XP2 pending 0x27a2fb0
GameCore::Cache::Player::Diplomacy * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a2fb0: push   rbp
    0x27a2fb1: push   r15
    0x27a2fb3: push   r14
    0x27a2fb5: push   r13
    0x27a2fb7: push   r12
    0x27a2fb9: push   rbx
    0x27a2fba: push   rax
    0x27a2fbb: mov    r14d,edx
    0x27a2fbe: mov    ebp,esi
    0x27a2fc0: mov    rbx,rdi
    0x27a2fc3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a2fc8: mov    r15d,eax
    0x27a2fcb: call   1f82960 <GameCore::Cache::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x27a2fd0: mov    rdi,rbx
    0x27a2fd3: mov    esi,ebp
    0x27a2fd5: mov    rdx,rax
    0x27a2fd8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a2fdd: test   al,al
    0x27a2fdf: je     27a302f
    0x27a2fe1: mov    rdi,rbx
    0x27a2fe4: mov    esi,ebp
    0x27a2fe6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a2feb: mov    r13b,0x1
    0x27a2fee: cmp    eax,0x5
    0x27a2ff1: jne    27a306f
    0x27a2ff3: lea    rdx,[rip+0x766313]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a2ffa: mov    rdi,rbx
    0x27a2ffd: mov    esi,ebp
    0x27a2fff: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a3004: mov    esi,0xffffffff
    0x27a3009: mov    rdi,rbx
    0x27a300c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a3011: cmp    eax,0x2
    0x27a3014: jne    27a306f
    0x27a3016: mov    esi,0xffffffff
    0x27a301b: mov    rdi,rbx
    0x27a301e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a3023: mov    r12,rax
    0x27a3026: test   r12,r12
    0x27a3029: sete   r13b
    0x27a302d: jmp    27a3072
    0x27a302f: mov    r13b,0x1
    0x27a3032: xor    r12d,r12d
    0x27a3035: test   r13b,r13b
    0x27a3038: je     27a305d
    0x27a303a: test   r14b,r14b
    0x27a303d: je     27a305d
    0x27a303f: cmp    ebp,0x1
    0x27a3042: jne    27a3055
    0x27a3044: lea    rsi,[rip+0x7662cd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a304b: xor    eax,eax
    0x27a304d: mov    rdi,rbx
    0x27a3050: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a3055: mov    rdi,rbx
    0x27a3058: call   1fa5790 <GameCore::Cache::Lua::IPlayerDiplomacy::HandleMissingInstance(lua_State*)@plt>
    0x27a305d: mov    rax,r12
    0x27a3060: add    rsp,0x8
    0x27a3064: pop    rbx
    0x27a3065: pop    r12
    0x27a3067: pop    r13
    0x27a3069: pop    r14
    0x27a306b: pop    r15
    0x27a306d: pop    rbp
    0x27a306e: ret
    0x27a306f: xor    r12d,r12d
    0x27a3072: mov    rdi,rbx
    0x27a3075: mov    esi,r15d
    0x27a3078: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a307d: test   r13b,r13b
    0x27a3080: jne    27a303a
    0x27a3082: jmp    27a305d
    */
    throw "TODO: reconstruct 0x27a2fb0";
}
// XP2 pending 0x27a3170
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a3170: mov    eax,0x2
    0x27a3175: ret
    */
    throw "TODO: reconstruct 0x27a3170";
}
// XP2 pending 0x27a2e00
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a2e00: lea    rsi,[rip+0x7664ed]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a2e07: xor    eax,eax
    0x27a2e09: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a2e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>
// XP2 pending 0x279d200
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::Push(lua_State * L, GameCore::Cache::Player::Districts * pkType) {
    /* XP2 assembly
    0x279d200: push   rbp
    0x279d201: push   r15
    0x279d203: push   r14
    0x279d205: push   rbx
    0x279d206: push   rax
    0x279d207: mov    r14,rsi
    0x279d20a: mov    rbx,rdi
    0x279d20d: test   r14,r14
    0x279d210: je     279d45a
    0x279d216: call   1eb7260 <GameCore::Cache::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x279d21b: mov    rdi,rbx
    0x279d21e: mov    rsi,rax
    0x279d221: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279d226: mov    esi,0xffffffff
    0x279d22b: mov    rdi,rbx
    0x279d22e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d233: test   eax,eax
    0x279d235: je     279d33d
    0x279d23b: mov    esi,0x1
    0x279d240: mov    rdi,rbx
    0x279d243: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d248: xor    esi,esi
    0x279d24a: xor    edx,edx
    0x279d24c: mov    rdi,rbx
    0x279d24f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d254: lea    rsi,[rip+0x76c838]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d25b: mov    rdi,rbx
    0x279d25e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d263: xor    esi,esi
    0x279d265: xor    edx,edx
    0x279d267: mov    rdi,rbx
    0x279d26a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d26f: xor    esi,esi
    0x279d271: xor    edx,edx
    0x279d273: mov    rdi,rbx
    0x279d276: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d27b: lea    rsi,[rip+0x76c81d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279d282: mov    rdi,rbx
    0x279d285: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d28a: lea    rsi,[rip+0x7c8bbd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279d291: mov    rdi,rbx
    0x279d294: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d299: mov    esi,0xfffffffd
    0x279d29e: mov    rdi,rbx
    0x279d2a1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d2a6: mov    esi,0xfffffffe
    0x279d2ab: mov    rdi,rbx
    0x279d2ae: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d2b3: mov    esi,0xfffffffd
    0x279d2b8: mov    rdi,rbx
    0x279d2bb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d2c0: lea    rsi,[rip+0x7d835d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279d2c7: mov    rdi,rbx
    0x279d2ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d2cf: call   1eb7260 <GameCore::Cache::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x279d2d4: mov    rdi,rbx
    0x279d2d7: mov    rsi,rax
    0x279d2da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d2df: mov    esi,0xfffffffd
    0x279d2e4: mov    rdi,rbx
    0x279d2e7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d2ec: mov    esi,0xffffffff
    0x279d2f1: mov    rdi,rbx
    0x279d2f4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d2f9: call   1eb7260 <GameCore::Cache::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x279d2fe: mov    rdi,rbx
    0x279d301: mov    rsi,rax
    0x279d304: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279d309: mov    rbp,QWORD PTR [rip+0x1378ba8]        # 3b15eb8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::ms_pkInitializer-0xecda8>
    0x279d310: cmp    QWORD PTR [rbp+0x0],0x0
    0x279d315: jne    279d31f
    0x279d317: mov    rdi,rbx
    0x279d31a: call   1e3bce0 <GameCore::Cache::Lua::IPlayerDistricts::Register(lua_State*)@plt>
    0x279d31f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279d323: mov    rax,QWORD PTR [rbp+0x0]
    0x279d327: mov    r15,QWORD PTR [rax]
    0x279d32a: mov    rdi,rbx
    0x279d32d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d332: mov    rdi,rbp
    0x279d335: mov    rsi,rbx
    0x279d338: mov    edx,eax
    0x279d33a: call   r15
    0x279d33d: mov    rdi,rbx
    0x279d340: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d345: mov    r15d,eax
    0x279d348: lea    rsi,[rip+0x76c744]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d34f: mov    rdi,rbx
    0x279d352: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d357: mov    esi,0xfffffffe
    0x279d35c: mov    rdi,rbx
    0x279d35f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d364: mov    rdi,rbx
    0x279d367: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d36c: mov    ebp,eax
    0x279d36e: mov    rdi,rbx
    0x279d371: mov    rsi,r14
    0x279d374: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d379: mov    esi,0xfffffffe
    0x279d37e: mov    rdi,rbx
    0x279d381: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d386: mov    esi,0xffffffff
    0x279d38b: mov    rdi,rbx
    0x279d38e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d393: test   eax,eax
    0x279d395: je     279d43b
    0x279d39b: mov    esi,0x1
    0x279d3a0: mov    rdi,rbx
    0x279d3a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d3a8: xor    esi,esi
    0x279d3aa: mov    edx,0x1
    0x279d3af: mov    rdi,rbx
    0x279d3b2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d3b7: mov    rdi,rbx
    0x279d3ba: mov    rsi,r14
    0x279d3bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d3c2: lea    rdx,[rip+0x76bf44]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279d3c9: mov    esi,0xfffffffe
    0x279d3ce: mov    rdi,rbx
    0x279d3d1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279d3d6: xor    esi,esi
    0x279d3d8: mov    edx,0x1
    0x279d3dd: mov    rdi,rbx
    0x279d3e0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d3e5: lea    rsi,[rip+0x76c6ba]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279d3ec: mov    rdi,rbx
    0x279d3ef: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d3f4: mov    rdi,rbx
    0x279d3f7: mov    esi,r15d
    0x279d3fa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d3ff: mov    esi,0xfffffffd
    0x279d404: mov    rdi,rbx
    0x279d407: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d40c: mov    esi,0xfffffffe
    0x279d411: mov    rdi,rbx
    0x279d414: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d419: mov    rdi,rbx
    0x279d41c: mov    rsi,r14
    0x279d41f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d424: mov    esi,0xfffffffe
    0x279d429: mov    rdi,rbx
    0x279d42c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d431: mov    rdi,rbx
    0x279d434: mov    esi,ebp
    0x279d436: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d43b: mov    rdi,rbx
    0x279d43e: mov    esi,ebp
    0x279d440: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d445: mov    rdi,rbx
    0x279d448: mov    esi,r15d
    0x279d44b: add    rsp,0x8
    0x279d44f: pop    rbx
    0x279d450: pop    r14
    0x279d452: pop    r15
    0x279d454: pop    rbp
    0x279d455: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d45a: mov    rdi,rbx
    0x279d45d: add    rsp,0x8
    0x279d461: pop    rbx
    0x279d462: pop    r14
    0x279d464: pop    r15
    0x279d466: pop    rbp
    0x279d467: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279d200";
}
// XP2 pending 0x27a37c0
GameCore::Cache::Player::Districts * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a37c0: push   rbp
    0x27a37c1: push   r15
    0x27a37c3: push   r14
    0x27a37c5: push   r13
    0x27a37c7: push   r12
    0x27a37c9: push   rbx
    0x27a37ca: push   rax
    0x27a37cb: mov    r14d,edx
    0x27a37ce: mov    ebp,esi
    0x27a37d0: mov    rbx,rdi
    0x27a37d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a37d8: mov    r15d,eax
    0x27a37db: call   1eb7260 <GameCore::Cache::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x27a37e0: mov    rdi,rbx
    0x27a37e3: mov    esi,ebp
    0x27a37e5: mov    rdx,rax
    0x27a37e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a37ed: test   al,al
    0x27a37ef: je     27a383f
    0x27a37f1: mov    rdi,rbx
    0x27a37f4: mov    esi,ebp
    0x27a37f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a37fb: mov    r13b,0x1
    0x27a37fe: cmp    eax,0x5
    0x27a3801: jne    27a387f
    0x27a3803: lea    rdx,[rip+0x765b03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a380a: mov    rdi,rbx
    0x27a380d: mov    esi,ebp
    0x27a380f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a3814: mov    esi,0xffffffff
    0x27a3819: mov    rdi,rbx
    0x27a381c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a3821: cmp    eax,0x2
    0x27a3824: jne    27a387f
    0x27a3826: mov    esi,0xffffffff
    0x27a382b: mov    rdi,rbx
    0x27a382e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a3833: mov    r12,rax
    0x27a3836: test   r12,r12
    0x27a3839: sete   r13b
    0x27a383d: jmp    27a3882
    0x27a383f: mov    r13b,0x1
    0x27a3842: xor    r12d,r12d
    0x27a3845: test   r13b,r13b
    0x27a3848: je     27a386d
    0x27a384a: test   r14b,r14b
    0x27a384d: je     27a386d
    0x27a384f: cmp    ebp,0x1
    0x27a3852: jne    27a3865
    0x27a3854: lea    rsi,[rip+0x765abd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a385b: xor    eax,eax
    0x27a385d: mov    rdi,rbx
    0x27a3860: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a3865: mov    rdi,rbx
    0x27a3868: call   1f33040 <GameCore::Cache::Lua::IPlayerDistricts::HandleMissingInstance(lua_State*)@plt>
    0x27a386d: mov    rax,r12
    0x27a3870: add    rsp,0x8
    0x27a3874: pop    rbx
    0x27a3875: pop    r12
    0x27a3877: pop    r13
    0x27a3879: pop    r14
    0x27a387b: pop    r15
    0x27a387d: pop    rbp
    0x27a387e: ret
    0x27a387f: xor    r12d,r12d
    0x27a3882: mov    rdi,rbx
    0x27a3885: mov    esi,r15d
    0x27a3888: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a388d: test   r13b,r13b
    0x27a3890: jne    27a384a
    0x27a3892: jmp    27a386d
    */
    throw "TODO: reconstruct 0x27a37c0";
}
// XP2 pending 0x27a37b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a37b0: lea    rsi,[rip+0x765b3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a37b7: xor    eax,eax
    0x27a37b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a37b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>
// XP2 pending 0x280ee00
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::Push(lua_State * L, GameCore::Cache::Player::Governors * pkType) {
    /* XP2 assembly
    0x280ee00: push   rbp
    0x280ee01: push   r15
    0x280ee03: push   r14
    0x280ee05: push   rbx
    0x280ee06: push   rax
    0x280ee07: mov    r14,rsi
    0x280ee0a: mov    rbx,rdi
    0x280ee0d: test   r14,r14
    0x280ee10: je     280f05a
    0x280ee16: call   1f34da0 <GameCore::Cache::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x280ee1b: mov    rdi,rbx
    0x280ee1e: mov    rsi,rax
    0x280ee21: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x280ee26: mov    esi,0xffffffff
    0x280ee2b: mov    rdi,rbx
    0x280ee2e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280ee33: test   eax,eax
    0x280ee35: je     280ef3d
    0x280ee3b: mov    esi,0x1
    0x280ee40: mov    rdi,rbx
    0x280ee43: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280ee48: xor    esi,esi
    0x280ee4a: xor    edx,edx
    0x280ee4c: mov    rdi,rbx
    0x280ee4f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280ee54: lea    rsi,[rip+0x6fac38]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280ee5b: mov    rdi,rbx
    0x280ee5e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280ee63: xor    esi,esi
    0x280ee65: xor    edx,edx
    0x280ee67: mov    rdi,rbx
    0x280ee6a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280ee6f: xor    esi,esi
    0x280ee71: xor    edx,edx
    0x280ee73: mov    rdi,rbx
    0x280ee76: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280ee7b: lea    rsi,[rip+0x6fac1d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x280ee82: mov    rdi,rbx
    0x280ee85: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280ee8a: lea    rsi,[rip+0x756fbd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x280ee91: mov    rdi,rbx
    0x280ee94: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280ee99: mov    esi,0xfffffffd
    0x280ee9e: mov    rdi,rbx
    0x280eea1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280eea6: mov    esi,0xfffffffe
    0x280eeab: mov    rdi,rbx
    0x280eeae: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280eeb3: mov    esi,0xfffffffd
    0x280eeb8: mov    rdi,rbx
    0x280eebb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280eec0: lea    rsi,[rip+0x76675d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x280eec7: mov    rdi,rbx
    0x280eeca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280eecf: call   1f34da0 <GameCore::Cache::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x280eed4: mov    rdi,rbx
    0x280eed7: mov    rsi,rax
    0x280eeda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280eedf: mov    esi,0xfffffffd
    0x280eee4: mov    rdi,rbx
    0x280eee7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280eeec: mov    esi,0xffffffff
    0x280eef1: mov    rdi,rbx
    0x280eef4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280eef9: call   1f34da0 <GameCore::Cache::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x280eefe: mov    rdi,rbx
    0x280ef01: mov    rsi,rax
    0x280ef04: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x280ef09: mov    rbp,QWORD PTR [rip+0x12f6e88]        # 3b05d98 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::ms_pkInitializer-0xfcf38>
    0x280ef10: cmp    QWORD PTR [rbp+0x0],0x0
    0x280ef15: jne    280ef1f
    0x280ef17: mov    rdi,rbx
    0x280ef1a: call   1f39b50 <GameCore::Cache::Lua::IPlayerGovernors::Register(lua_State*)@plt>
    0x280ef1f: mov    rbp,QWORD PTR [rbp+0x0]
    0x280ef23: mov    rax,QWORD PTR [rbp+0x0]
    0x280ef27: mov    r15,QWORD PTR [rax]
    0x280ef2a: mov    rdi,rbx
    0x280ef2d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280ef32: mov    rdi,rbp
    0x280ef35: mov    rsi,rbx
    0x280ef38: mov    edx,eax
    0x280ef3a: call   r15
    0x280ef3d: mov    rdi,rbx
    0x280ef40: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280ef45: mov    r15d,eax
    0x280ef48: lea    rsi,[rip+0x6fab44]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280ef4f: mov    rdi,rbx
    0x280ef52: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280ef57: mov    esi,0xfffffffe
    0x280ef5c: mov    rdi,rbx
    0x280ef5f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280ef64: mov    rdi,rbx
    0x280ef67: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280ef6c: mov    ebp,eax
    0x280ef6e: mov    rdi,rbx
    0x280ef71: mov    rsi,r14
    0x280ef74: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280ef79: mov    esi,0xfffffffe
    0x280ef7e: mov    rdi,rbx
    0x280ef81: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280ef86: mov    esi,0xffffffff
    0x280ef8b: mov    rdi,rbx
    0x280ef8e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280ef93: test   eax,eax
    0x280ef95: je     280f03b
    0x280ef9b: mov    esi,0x1
    0x280efa0: mov    rdi,rbx
    0x280efa3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280efa8: xor    esi,esi
    0x280efaa: mov    edx,0x1
    0x280efaf: mov    rdi,rbx
    0x280efb2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280efb7: mov    rdi,rbx
    0x280efba: mov    rsi,r14
    0x280efbd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280efc2: lea    rdx,[rip+0x6fa344]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x280efc9: mov    esi,0xfffffffe
    0x280efce: mov    rdi,rbx
    0x280efd1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280efd6: xor    esi,esi
    0x280efd8: mov    edx,0x1
    0x280efdd: mov    rdi,rbx
    0x280efe0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280efe5: lea    rsi,[rip+0x6faaba]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x280efec: mov    rdi,rbx
    0x280efef: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280eff4: mov    rdi,rbx
    0x280eff7: mov    esi,r15d
    0x280effa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280efff: mov    esi,0xfffffffd
    0x280f004: mov    rdi,rbx
    0x280f007: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280f00c: mov    esi,0xfffffffe
    0x280f011: mov    rdi,rbx
    0x280f014: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280f019: mov    rdi,rbx
    0x280f01c: mov    rsi,r14
    0x280f01f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280f024: mov    esi,0xfffffffe
    0x280f029: mov    rdi,rbx
    0x280f02c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280f031: mov    rdi,rbx
    0x280f034: mov    esi,ebp
    0x280f036: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280f03b: mov    rdi,rbx
    0x280f03e: mov    esi,ebp
    0x280f040: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280f045: mov    rdi,rbx
    0x280f048: mov    esi,r15d
    0x280f04b: add    rsp,0x8
    0x280f04f: pop    rbx
    0x280f050: pop    r14
    0x280f052: pop    r15
    0x280f054: pop    rbp
    0x280f055: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280f05a: mov    rdi,rbx
    0x280f05d: add    rsp,0x8
    0x280f061: pop    rbx
    0x280f062: pop    r14
    0x280f064: pop    r15
    0x280f066: pop    rbp
    0x280f067: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280ee00";
}
// XP2 pending 0x27a44c0
GameCore::Cache::Player::Governors * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a44c0: push   rbp
    0x27a44c1: push   r15
    0x27a44c3: push   r14
    0x27a44c5: push   r13
    0x27a44c7: push   r12
    0x27a44c9: push   rbx
    0x27a44ca: push   rax
    0x27a44cb: mov    r14d,edx
    0x27a44ce: mov    ebp,esi
    0x27a44d0: mov    rbx,rdi
    0x27a44d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a44d8: mov    r15d,eax
    0x27a44db: call   1f34da0 <GameCore::Cache::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x27a44e0: mov    rdi,rbx
    0x27a44e3: mov    esi,ebp
    0x27a44e5: mov    rdx,rax
    0x27a44e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a44ed: test   al,al
    0x27a44ef: je     27a453f
    0x27a44f1: mov    rdi,rbx
    0x27a44f4: mov    esi,ebp
    0x27a44f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a44fb: mov    r13b,0x1
    0x27a44fe: cmp    eax,0x5
    0x27a4501: jne    27a457f
    0x27a4503: lea    rdx,[rip+0x764e03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a450a: mov    rdi,rbx
    0x27a450d: mov    esi,ebp
    0x27a450f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a4514: mov    esi,0xffffffff
    0x27a4519: mov    rdi,rbx
    0x27a451c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a4521: cmp    eax,0x2
    0x27a4524: jne    27a457f
    0x27a4526: mov    esi,0xffffffff
    0x27a452b: mov    rdi,rbx
    0x27a452e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a4533: mov    r12,rax
    0x27a4536: test   r12,r12
    0x27a4539: sete   r13b
    0x27a453d: jmp    27a4582
    0x27a453f: mov    r13b,0x1
    0x27a4542: xor    r12d,r12d
    0x27a4545: test   r13b,r13b
    0x27a4548: je     27a456d
    0x27a454a: test   r14b,r14b
    0x27a454d: je     27a456d
    0x27a454f: cmp    ebp,0x1
    0x27a4552: jne    27a4565
    0x27a4554: lea    rsi,[rip+0x764dbd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a455b: xor    eax,eax
    0x27a455d: mov    rdi,rbx
    0x27a4560: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a4565: mov    rdi,rbx
    0x27a4568: call   1e0f310 <GameCore::Cache::Lua::IPlayerGovernors::HandleMissingInstance(lua_State*)@plt>
    0x27a456d: mov    rax,r12
    0x27a4570: add    rsp,0x8
    0x27a4574: pop    rbx
    0x27a4575: pop    r12
    0x27a4577: pop    r13
    0x27a4579: pop    r14
    0x27a457b: pop    r15
    0x27a457d: pop    rbp
    0x27a457e: ret
    0x27a457f: xor    r12d,r12d
    0x27a4582: mov    rdi,rbx
    0x27a4585: mov    esi,r15d
    0x27a4588: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a458d: test   r13b,r13b
    0x27a4590: jne    27a454a
    0x27a4592: jmp    27a456d
    */
    throw "TODO: reconstruct 0x27a44c0";
}
// XP2 pending 0x27a4a30
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a4a30: mov    eax,0x2
    0x27a4a35: ret
    */
    throw "TODO: reconstruct 0x27a4a30";
}
// XP2 pending 0x27a4420
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a4420: lea    rsi,[rip+0x764ecd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a4427: xor    eax,eax
    0x27a4429: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a4420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>
// XP2 pending 0x279d470
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::Push(lua_State * L, GameCore::Cache::Player::GreatPeoplePoints * pkType) {
    /* XP2 assembly
    0x279d470: push   rbp
    0x279d471: push   r15
    0x279d473: push   r14
    0x279d475: push   rbx
    0x279d476: push   rax
    0x279d477: mov    r14,rsi
    0x279d47a: mov    rbx,rdi
    0x279d47d: test   r14,r14
    0x279d480: je     279d6ca
    0x279d486: call   1e2a2d0 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x279d48b: mov    rdi,rbx
    0x279d48e: mov    rsi,rax
    0x279d491: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279d496: mov    esi,0xffffffff
    0x279d49b: mov    rdi,rbx
    0x279d49e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d4a3: test   eax,eax
    0x279d4a5: je     279d5ad
    0x279d4ab: mov    esi,0x1
    0x279d4b0: mov    rdi,rbx
    0x279d4b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d4b8: xor    esi,esi
    0x279d4ba: xor    edx,edx
    0x279d4bc: mov    rdi,rbx
    0x279d4bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d4c4: lea    rsi,[rip+0x76c5c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d4cb: mov    rdi,rbx
    0x279d4ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d4d3: xor    esi,esi
    0x279d4d5: xor    edx,edx
    0x279d4d7: mov    rdi,rbx
    0x279d4da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d4df: xor    esi,esi
    0x279d4e1: xor    edx,edx
    0x279d4e3: mov    rdi,rbx
    0x279d4e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d4eb: lea    rsi,[rip+0x76c5ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279d4f2: mov    rdi,rbx
    0x279d4f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d4fa: lea    rsi,[rip+0x7c894d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279d501: mov    rdi,rbx
    0x279d504: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d509: mov    esi,0xfffffffd
    0x279d50e: mov    rdi,rbx
    0x279d511: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d516: mov    esi,0xfffffffe
    0x279d51b: mov    rdi,rbx
    0x279d51e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d523: mov    esi,0xfffffffd
    0x279d528: mov    rdi,rbx
    0x279d52b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d530: lea    rsi,[rip+0x7d80ed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279d537: mov    rdi,rbx
    0x279d53a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d53f: call   1e2a2d0 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x279d544: mov    rdi,rbx
    0x279d547: mov    rsi,rax
    0x279d54a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d54f: mov    esi,0xfffffffd
    0x279d554: mov    rdi,rbx
    0x279d557: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d55c: mov    esi,0xffffffff
    0x279d561: mov    rdi,rbx
    0x279d564: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d569: call   1e2a2d0 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x279d56e: mov    rdi,rbx
    0x279d571: mov    rsi,rax
    0x279d574: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279d579: mov    rbp,QWORD PTR [rip+0x1376cc8]        # 3b14248 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::ms_pkInitializer-0xeea28>
    0x279d580: cmp    QWORD PTR [rbp+0x0],0x0
    0x279d585: jne    279d58f
    0x279d587: mov    rdi,rbx
    0x279d58a: call   1ed45a0 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::Register(lua_State*)@plt>
    0x279d58f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279d593: mov    rax,QWORD PTR [rbp+0x0]
    0x279d597: mov    r15,QWORD PTR [rax]
    0x279d59a: mov    rdi,rbx
    0x279d59d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d5a2: mov    rdi,rbp
    0x279d5a5: mov    rsi,rbx
    0x279d5a8: mov    edx,eax
    0x279d5aa: call   r15
    0x279d5ad: mov    rdi,rbx
    0x279d5b0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d5b5: mov    r15d,eax
    0x279d5b8: lea    rsi,[rip+0x76c4d4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d5bf: mov    rdi,rbx
    0x279d5c2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d5c7: mov    esi,0xfffffffe
    0x279d5cc: mov    rdi,rbx
    0x279d5cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d5d4: mov    rdi,rbx
    0x279d5d7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d5dc: mov    ebp,eax
    0x279d5de: mov    rdi,rbx
    0x279d5e1: mov    rsi,r14
    0x279d5e4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d5e9: mov    esi,0xfffffffe
    0x279d5ee: mov    rdi,rbx
    0x279d5f1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d5f6: mov    esi,0xffffffff
    0x279d5fb: mov    rdi,rbx
    0x279d5fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d603: test   eax,eax
    0x279d605: je     279d6ab
    0x279d60b: mov    esi,0x1
    0x279d610: mov    rdi,rbx
    0x279d613: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d618: xor    esi,esi
    0x279d61a: mov    edx,0x1
    0x279d61f: mov    rdi,rbx
    0x279d622: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d627: mov    rdi,rbx
    0x279d62a: mov    rsi,r14
    0x279d62d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d632: lea    rdx,[rip+0x76bcd4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279d639: mov    esi,0xfffffffe
    0x279d63e: mov    rdi,rbx
    0x279d641: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279d646: xor    esi,esi
    0x279d648: mov    edx,0x1
    0x279d64d: mov    rdi,rbx
    0x279d650: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d655: lea    rsi,[rip+0x76c44a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279d65c: mov    rdi,rbx
    0x279d65f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d664: mov    rdi,rbx
    0x279d667: mov    esi,r15d
    0x279d66a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d66f: mov    esi,0xfffffffd
    0x279d674: mov    rdi,rbx
    0x279d677: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d67c: mov    esi,0xfffffffe
    0x279d681: mov    rdi,rbx
    0x279d684: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d689: mov    rdi,rbx
    0x279d68c: mov    rsi,r14
    0x279d68f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d694: mov    esi,0xfffffffe
    0x279d699: mov    rdi,rbx
    0x279d69c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d6a1: mov    rdi,rbx
    0x279d6a4: mov    esi,ebp
    0x279d6a6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d6ab: mov    rdi,rbx
    0x279d6ae: mov    esi,ebp
    0x279d6b0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d6b5: mov    rdi,rbx
    0x279d6b8: mov    esi,r15d
    0x279d6bb: add    rsp,0x8
    0x279d6bf: pop    rbx
    0x279d6c0: pop    r14
    0x279d6c2: pop    r15
    0x279d6c4: pop    rbp
    0x279d6c5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d6ca: mov    rdi,rbx
    0x279d6cd: add    rsp,0x8
    0x279d6d1: pop    rbx
    0x279d6d2: pop    r14
    0x279d6d4: pop    r15
    0x279d6d6: pop    rbp
    0x279d6d7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279d470";
}
// XP2 pending 0x27a4d80
GameCore::Cache::Player::GreatPeoplePoints * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a4d80: push   rbp
    0x27a4d81: push   r15
    0x27a4d83: push   r14
    0x27a4d85: push   r13
    0x27a4d87: push   r12
    0x27a4d89: push   rbx
    0x27a4d8a: push   rax
    0x27a4d8b: mov    r14d,edx
    0x27a4d8e: mov    ebp,esi
    0x27a4d90: mov    rbx,rdi
    0x27a4d93: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a4d98: mov    r15d,eax
    0x27a4d9b: call   1e2a2d0 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x27a4da0: mov    rdi,rbx
    0x27a4da3: mov    esi,ebp
    0x27a4da5: mov    rdx,rax
    0x27a4da8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a4dad: test   al,al
    0x27a4daf: je     27a4dff
    0x27a4db1: mov    rdi,rbx
    0x27a4db4: mov    esi,ebp
    0x27a4db6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a4dbb: mov    r13b,0x1
    0x27a4dbe: cmp    eax,0x5
    0x27a4dc1: jne    27a4e3f
    0x27a4dc3: lea    rdx,[rip+0x764543]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a4dca: mov    rdi,rbx
    0x27a4dcd: mov    esi,ebp
    0x27a4dcf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a4dd4: mov    esi,0xffffffff
    0x27a4dd9: mov    rdi,rbx
    0x27a4ddc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a4de1: cmp    eax,0x2
    0x27a4de4: jne    27a4e3f
    0x27a4de6: mov    esi,0xffffffff
    0x27a4deb: mov    rdi,rbx
    0x27a4dee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a4df3: mov    r12,rax
    0x27a4df6: test   r12,r12
    0x27a4df9: sete   r13b
    0x27a4dfd: jmp    27a4e42
    0x27a4dff: mov    r13b,0x1
    0x27a4e02: xor    r12d,r12d
    0x27a4e05: test   r13b,r13b
    0x27a4e08: je     27a4e2d
    0x27a4e0a: test   r14b,r14b
    0x27a4e0d: je     27a4e2d
    0x27a4e0f: cmp    ebp,0x1
    0x27a4e12: jne    27a4e25
    0x27a4e14: lea    rsi,[rip+0x7644fd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a4e1b: xor    eax,eax
    0x27a4e1d: mov    rdi,rbx
    0x27a4e20: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a4e25: mov    rdi,rbx
    0x27a4e28: call   1eed910 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State*)@plt>
    0x27a4e2d: mov    rax,r12
    0x27a4e30: add    rsp,0x8
    0x27a4e34: pop    rbx
    0x27a4e35: pop    r12
    0x27a4e37: pop    r13
    0x27a4e39: pop    r14
    0x27a4e3b: pop    r15
    0x27a4e3d: pop    rbp
    0x27a4e3e: ret
    0x27a4e3f: xor    r12d,r12d
    0x27a4e42: mov    rdi,rbx
    0x27a4e45: mov    esi,r15d
    0x27a4e48: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a4e4d: test   r13b,r13b
    0x27a4e50: jne    27a4e0a
    0x27a4e52: jmp    27a4e2d
    */
    throw "TODO: reconstruct 0x27a4d80";
}
// XP2 pending 0x27a4d70
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a4d70: mov    eax,0x2
    0x27a4d75: ret
    */
    throw "TODO: reconstruct 0x27a4d70";
}
// XP2 pending 0x27a4cc0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a4cc0: lea    rsi,[rip+0x76462d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a4cc7: xor    eax,eax
    0x27a4cc9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a4cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>
// XP2 pending 0x279e0a0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::Push(lua_State * L, GameCore::Cache::Player::Improvements * pkType) {
    /* XP2 assembly
    0x279e0a0: push   rbp
    0x279e0a1: push   r15
    0x279e0a3: push   r14
    0x279e0a5: push   rbx
    0x279e0a6: push   rax
    0x279e0a7: mov    r14,rsi
    0x279e0aa: mov    rbx,rdi
    0x279e0ad: test   r14,r14
    0x279e0b0: je     279e2fa
    0x279e0b6: call   1e36c00 <GameCore::Cache::Lua::IPlayerImprovements::GetTypeName()@plt>
    0x279e0bb: mov    rdi,rbx
    0x279e0be: mov    rsi,rax
    0x279e0c1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279e0c6: mov    esi,0xffffffff
    0x279e0cb: mov    rdi,rbx
    0x279e0ce: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279e0d3: test   eax,eax
    0x279e0d5: je     279e1dd
    0x279e0db: mov    esi,0x1
    0x279e0e0: mov    rdi,rbx
    0x279e0e3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279e0e8: xor    esi,esi
    0x279e0ea: xor    edx,edx
    0x279e0ec: mov    rdi,rbx
    0x279e0ef: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e0f4: lea    rsi,[rip+0x76b998]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279e0fb: mov    rdi,rbx
    0x279e0fe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e103: xor    esi,esi
    0x279e105: xor    edx,edx
    0x279e107: mov    rdi,rbx
    0x279e10a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e10f: xor    esi,esi
    0x279e111: xor    edx,edx
    0x279e113: mov    rdi,rbx
    0x279e116: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e11b: lea    rsi,[rip+0x76b97d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279e122: mov    rdi,rbx
    0x279e125: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e12a: lea    rsi,[rip+0x7c7d1d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279e131: mov    rdi,rbx
    0x279e134: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e139: mov    esi,0xfffffffd
    0x279e13e: mov    rdi,rbx
    0x279e141: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e146: mov    esi,0xfffffffe
    0x279e14b: mov    rdi,rbx
    0x279e14e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279e153: mov    esi,0xfffffffd
    0x279e158: mov    rdi,rbx
    0x279e15b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e160: lea    rsi,[rip+0x7d74bd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279e167: mov    rdi,rbx
    0x279e16a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e16f: call   1e36c00 <GameCore::Cache::Lua::IPlayerImprovements::GetTypeName()@plt>
    0x279e174: mov    rdi,rbx
    0x279e177: mov    rsi,rax
    0x279e17a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e17f: mov    esi,0xfffffffd
    0x279e184: mov    rdi,rbx
    0x279e187: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e18c: mov    esi,0xffffffff
    0x279e191: mov    rdi,rbx
    0x279e194: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e199: call   1e36c00 <GameCore::Cache::Lua::IPlayerImprovements::GetTypeName()@plt>
    0x279e19e: mov    rdi,rbx
    0x279e1a1: mov    rsi,rax
    0x279e1a4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279e1a9: mov    rbp,QWORD PTR [rip+0x1375140]        # 3b132f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::ms_pkInitializer-0xef9c0>
    0x279e1b0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279e1b5: jne    279e1bf
    0x279e1b7: mov    rdi,rbx
    0x279e1ba: call   1e7bba0 <GameCore::Cache::Lua::IPlayerImprovements::Register(lua_State*)@plt>
    0x279e1bf: mov    rbp,QWORD PTR [rbp+0x0]
    0x279e1c3: mov    rax,QWORD PTR [rbp+0x0]
    0x279e1c7: mov    r15,QWORD PTR [rax]
    0x279e1ca: mov    rdi,rbx
    0x279e1cd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279e1d2: mov    rdi,rbp
    0x279e1d5: mov    rsi,rbx
    0x279e1d8: mov    edx,eax
    0x279e1da: call   r15
    0x279e1dd: mov    rdi,rbx
    0x279e1e0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279e1e5: mov    r15d,eax
    0x279e1e8: lea    rsi,[rip+0x76b8a4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279e1ef: mov    rdi,rbx
    0x279e1f2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e1f7: mov    esi,0xfffffffe
    0x279e1fc: mov    rdi,rbx
    0x279e1ff: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279e204: mov    rdi,rbx
    0x279e207: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279e20c: mov    ebp,eax
    0x279e20e: mov    rdi,rbx
    0x279e211: mov    rsi,r14
    0x279e214: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e219: mov    esi,0xfffffffe
    0x279e21e: mov    rdi,rbx
    0x279e221: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279e226: mov    esi,0xffffffff
    0x279e22b: mov    rdi,rbx
    0x279e22e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279e233: test   eax,eax
    0x279e235: je     279e2db
    0x279e23b: mov    esi,0x1
    0x279e240: mov    rdi,rbx
    0x279e243: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279e248: xor    esi,esi
    0x279e24a: mov    edx,0x1
    0x279e24f: mov    rdi,rbx
    0x279e252: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e257: mov    rdi,rbx
    0x279e25a: mov    rsi,r14
    0x279e25d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e262: lea    rdx,[rip+0x76b0a4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279e269: mov    esi,0xfffffffe
    0x279e26e: mov    rdi,rbx
    0x279e271: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279e276: xor    esi,esi
    0x279e278: mov    edx,0x1
    0x279e27d: mov    rdi,rbx
    0x279e280: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e285: lea    rsi,[rip+0x76b81a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279e28c: mov    rdi,rbx
    0x279e28f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e294: mov    rdi,rbx
    0x279e297: mov    esi,r15d
    0x279e29a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e29f: mov    esi,0xfffffffd
    0x279e2a4: mov    rdi,rbx
    0x279e2a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e2ac: mov    esi,0xfffffffe
    0x279e2b1: mov    rdi,rbx
    0x279e2b4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279e2b9: mov    rdi,rbx
    0x279e2bc: mov    rsi,r14
    0x279e2bf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e2c4: mov    esi,0xfffffffe
    0x279e2c9: mov    rdi,rbx
    0x279e2cc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e2d1: mov    rdi,rbx
    0x279e2d4: mov    esi,ebp
    0x279e2d6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e2db: mov    rdi,rbx
    0x279e2de: mov    esi,ebp
    0x279e2e0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279e2e5: mov    rdi,rbx
    0x279e2e8: mov    esi,r15d
    0x279e2eb: add    rsp,0x8
    0x279e2ef: pop    rbx
    0x279e2f0: pop    r14
    0x279e2f2: pop    r15
    0x279e2f4: pop    rbp
    0x279e2f5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279e2fa: mov    rdi,rbx
    0x279e2fd: add    rsp,0x8
    0x279e301: pop    rbx
    0x279e302: pop    r14
    0x279e304: pop    r15
    0x279e306: pop    rbp
    0x279e307: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279e0a0";
}
// XP2 pending 0x27a5030
GameCore::Cache::Player::Improvements * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a5030: push   rbp
    0x27a5031: push   r15
    0x27a5033: push   r14
    0x27a5035: push   r13
    0x27a5037: push   r12
    0x27a5039: push   rbx
    0x27a503a: push   rax
    0x27a503b: mov    r14d,edx
    0x27a503e: mov    ebp,esi
    0x27a5040: mov    rbx,rdi
    0x27a5043: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a5048: mov    r15d,eax
    0x27a504b: call   1e36c00 <GameCore::Cache::Lua::IPlayerImprovements::GetTypeName()@plt>
    0x27a5050: mov    rdi,rbx
    0x27a5053: mov    esi,ebp
    0x27a5055: mov    rdx,rax
    0x27a5058: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a505d: test   al,al
    0x27a505f: je     27a50af
    0x27a5061: mov    rdi,rbx
    0x27a5064: mov    esi,ebp
    0x27a5066: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a506b: mov    r13b,0x1
    0x27a506e: cmp    eax,0x5
    0x27a5071: jne    27a50ef
    0x27a5073: lea    rdx,[rip+0x764293]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a507a: mov    rdi,rbx
    0x27a507d: mov    esi,ebp
    0x27a507f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a5084: mov    esi,0xffffffff
    0x27a5089: mov    rdi,rbx
    0x27a508c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a5091: cmp    eax,0x2
    0x27a5094: jne    27a50ef
    0x27a5096: mov    esi,0xffffffff
    0x27a509b: mov    rdi,rbx
    0x27a509e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a50a3: mov    r12,rax
    0x27a50a6: test   r12,r12
    0x27a50a9: sete   r13b
    0x27a50ad: jmp    27a50f2
    0x27a50af: mov    r13b,0x1
    0x27a50b2: xor    r12d,r12d
    0x27a50b5: test   r13b,r13b
    0x27a50b8: je     27a50dd
    0x27a50ba: test   r14b,r14b
    0x27a50bd: je     27a50dd
    0x27a50bf: cmp    ebp,0x1
    0x27a50c2: jne    27a50d5
    0x27a50c4: lea    rsi,[rip+0x76424d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a50cb: xor    eax,eax
    0x27a50cd: mov    rdi,rbx
    0x27a50d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a50d5: mov    rdi,rbx
    0x27a50d8: call   1e056b0 <GameCore::Cache::Lua::IPlayerImprovements::HandleMissingInstance(lua_State*)@plt>
    0x27a50dd: mov    rax,r12
    0x27a50e0: add    rsp,0x8
    0x27a50e4: pop    rbx
    0x27a50e5: pop    r12
    0x27a50e7: pop    r13
    0x27a50e9: pop    r14
    0x27a50eb: pop    r15
    0x27a50ed: pop    rbp
    0x27a50ee: ret
    0x27a50ef: xor    r12d,r12d
    0x27a50f2: mov    rdi,rbx
    0x27a50f5: mov    esi,r15d
    0x27a50f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a50fd: test   r13b,r13b
    0x27a5100: jne    27a50ba
    0x27a5102: jmp    27a50dd
    */
    throw "TODO: reconstruct 0x27a5030";
}
// XP2 pending 0x27a5020
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a5020: lea    rsi,[rip+0x7642cd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a5027: xor    eax,eax
    0x27a5029: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a5020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>
// XP2 pending 0x279d6e0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::Push(lua_State * L, GameCore::Cache::Player::Influence * pkType) {
    /* XP2 assembly
    0x279d6e0: push   rbp
    0x279d6e1: push   r15
    0x279d6e3: push   r14
    0x279d6e5: push   rbx
    0x279d6e6: push   rax
    0x279d6e7: mov    r14,rsi
    0x279d6ea: mov    rbx,rdi
    0x279d6ed: test   r14,r14
    0x279d6f0: je     279d93a
    0x279d6f6: call   1e908a0 <GameCore::Cache::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x279d6fb: mov    rdi,rbx
    0x279d6fe: mov    rsi,rax
    0x279d701: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279d706: mov    esi,0xffffffff
    0x279d70b: mov    rdi,rbx
    0x279d70e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d713: test   eax,eax
    0x279d715: je     279d81d
    0x279d71b: mov    esi,0x1
    0x279d720: mov    rdi,rbx
    0x279d723: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d728: xor    esi,esi
    0x279d72a: xor    edx,edx
    0x279d72c: mov    rdi,rbx
    0x279d72f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d734: lea    rsi,[rip+0x76c358]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d73b: mov    rdi,rbx
    0x279d73e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d743: xor    esi,esi
    0x279d745: xor    edx,edx
    0x279d747: mov    rdi,rbx
    0x279d74a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d74f: xor    esi,esi
    0x279d751: xor    edx,edx
    0x279d753: mov    rdi,rbx
    0x279d756: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d75b: lea    rsi,[rip+0x76c33d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279d762: mov    rdi,rbx
    0x279d765: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d76a: lea    rsi,[rip+0x7c86dd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279d771: mov    rdi,rbx
    0x279d774: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d779: mov    esi,0xfffffffd
    0x279d77e: mov    rdi,rbx
    0x279d781: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d786: mov    esi,0xfffffffe
    0x279d78b: mov    rdi,rbx
    0x279d78e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d793: mov    esi,0xfffffffd
    0x279d798: mov    rdi,rbx
    0x279d79b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d7a0: lea    rsi,[rip+0x7d7e7d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279d7a7: mov    rdi,rbx
    0x279d7aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d7af: call   1e908a0 <GameCore::Cache::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x279d7b4: mov    rdi,rbx
    0x279d7b7: mov    rsi,rax
    0x279d7ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d7bf: mov    esi,0xfffffffd
    0x279d7c4: mov    rdi,rbx
    0x279d7c7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d7cc: mov    esi,0xffffffff
    0x279d7d1: mov    rdi,rbx
    0x279d7d4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d7d9: call   1e908a0 <GameCore::Cache::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x279d7de: mov    rdi,rbx
    0x279d7e1: mov    rsi,rax
    0x279d7e4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279d7e9: mov    rbp,QWORD PTR [rip+0x136b778]        # 3b08f68 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::ms_pkInitializer-0xf9d18>
    0x279d7f0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279d7f5: jne    279d7ff
    0x279d7f7: mov    rdi,rbx
    0x279d7fa: call   1e4be20 <GameCore::Cache::Lua::IPlayerInfluence::Register(lua_State*)@plt>
    0x279d7ff: mov    rbp,QWORD PTR [rbp+0x0]
    0x279d803: mov    rax,QWORD PTR [rbp+0x0]
    0x279d807: mov    r15,QWORD PTR [rax]
    0x279d80a: mov    rdi,rbx
    0x279d80d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d812: mov    rdi,rbp
    0x279d815: mov    rsi,rbx
    0x279d818: mov    edx,eax
    0x279d81a: call   r15
    0x279d81d: mov    rdi,rbx
    0x279d820: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d825: mov    r15d,eax
    0x279d828: lea    rsi,[rip+0x76c264]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279d82f: mov    rdi,rbx
    0x279d832: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d837: mov    esi,0xfffffffe
    0x279d83c: mov    rdi,rbx
    0x279d83f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d844: mov    rdi,rbx
    0x279d847: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279d84c: mov    ebp,eax
    0x279d84e: mov    rdi,rbx
    0x279d851: mov    rsi,r14
    0x279d854: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d859: mov    esi,0xfffffffe
    0x279d85e: mov    rdi,rbx
    0x279d861: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279d866: mov    esi,0xffffffff
    0x279d86b: mov    rdi,rbx
    0x279d86e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279d873: test   eax,eax
    0x279d875: je     279d91b
    0x279d87b: mov    esi,0x1
    0x279d880: mov    rdi,rbx
    0x279d883: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279d888: xor    esi,esi
    0x279d88a: mov    edx,0x1
    0x279d88f: mov    rdi,rbx
    0x279d892: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d897: mov    rdi,rbx
    0x279d89a: mov    rsi,r14
    0x279d89d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d8a2: lea    rdx,[rip+0x76ba64]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279d8a9: mov    esi,0xfffffffe
    0x279d8ae: mov    rdi,rbx
    0x279d8b1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279d8b6: xor    esi,esi
    0x279d8b8: mov    edx,0x1
    0x279d8bd: mov    rdi,rbx
    0x279d8c0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279d8c5: lea    rsi,[rip+0x76c1da]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279d8cc: mov    rdi,rbx
    0x279d8cf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279d8d4: mov    rdi,rbx
    0x279d8d7: mov    esi,r15d
    0x279d8da: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d8df: mov    esi,0xfffffffd
    0x279d8e4: mov    rdi,rbx
    0x279d8e7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d8ec: mov    esi,0xfffffffe
    0x279d8f1: mov    rdi,rbx
    0x279d8f4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279d8f9: mov    rdi,rbx
    0x279d8fc: mov    rsi,r14
    0x279d8ff: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279d904: mov    esi,0xfffffffe
    0x279d909: mov    rdi,rbx
    0x279d90c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279d911: mov    rdi,rbx
    0x279d914: mov    esi,ebp
    0x279d916: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279d91b: mov    rdi,rbx
    0x279d91e: mov    esi,ebp
    0x279d920: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d925: mov    rdi,rbx
    0x279d928: mov    esi,r15d
    0x279d92b: add    rsp,0x8
    0x279d92f: pop    rbx
    0x279d930: pop    r14
    0x279d932: pop    r15
    0x279d934: pop    rbp
    0x279d935: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279d93a: mov    rdi,rbx
    0x279d93d: add    rsp,0x8
    0x279d941: pop    rbx
    0x279d942: pop    r14
    0x279d944: pop    r15
    0x279d946: pop    rbp
    0x279d947: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279d6e0";
}
// XP2 pending 0x27a5610
GameCore::Cache::Player::Influence * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a5610: push   rbp
    0x27a5611: push   r15
    0x27a5613: push   r14
    0x27a5615: push   r13
    0x27a5617: push   r12
    0x27a5619: push   rbx
    0x27a561a: push   rax
    0x27a561b: mov    r14d,edx
    0x27a561e: mov    ebp,esi
    0x27a5620: mov    rbx,rdi
    0x27a5623: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a5628: mov    r15d,eax
    0x27a562b: call   1e908a0 <GameCore::Cache::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x27a5630: mov    rdi,rbx
    0x27a5633: mov    esi,ebp
    0x27a5635: mov    rdx,rax
    0x27a5638: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a563d: test   al,al
    0x27a563f: je     27a568f
    0x27a5641: mov    rdi,rbx
    0x27a5644: mov    esi,ebp
    0x27a5646: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a564b: mov    r13b,0x1
    0x27a564e: cmp    eax,0x5
    0x27a5651: jne    27a56cf
    0x27a5653: lea    rdx,[rip+0x763cb3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a565a: mov    rdi,rbx
    0x27a565d: mov    esi,ebp
    0x27a565f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a5664: mov    esi,0xffffffff
    0x27a5669: mov    rdi,rbx
    0x27a566c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a5671: cmp    eax,0x2
    0x27a5674: jne    27a56cf
    0x27a5676: mov    esi,0xffffffff
    0x27a567b: mov    rdi,rbx
    0x27a567e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a5683: mov    r12,rax
    0x27a5686: test   r12,r12
    0x27a5689: sete   r13b
    0x27a568d: jmp    27a56d2
    0x27a568f: mov    r13b,0x1
    0x27a5692: xor    r12d,r12d
    0x27a5695: test   r13b,r13b
    0x27a5698: je     27a56bd
    0x27a569a: test   r14b,r14b
    0x27a569d: je     27a56bd
    0x27a569f: cmp    ebp,0x1
    0x27a56a2: jne    27a56b5
    0x27a56a4: lea    rsi,[rip+0x763c6d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a56ab: xor    eax,eax
    0x27a56ad: mov    rdi,rbx
    0x27a56b0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a56b5: mov    rdi,rbx
    0x27a56b8: call   1e11680 <GameCore::Cache::Lua::IPlayerInfluence::HandleMissingInstance(lua_State*)@plt>
    0x27a56bd: mov    rax,r12
    0x27a56c0: add    rsp,0x8
    0x27a56c4: pop    rbx
    0x27a56c5: pop    r12
    0x27a56c7: pop    r13
    0x27a56c9: pop    r14
    0x27a56cb: pop    r15
    0x27a56cd: pop    rbp
    0x27a56ce: ret
    0x27a56cf: xor    r12d,r12d
    0x27a56d2: mov    rdi,rbx
    0x27a56d5: mov    esi,r15d
    0x27a56d8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a56dd: test   r13b,r13b
    0x27a56e0: jne    27a569a
    0x27a56e2: jmp    27a56bd
    */
    throw "TODO: reconstruct 0x27a5610";
}
// XP2 pending 0x27a5760
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a5760: mov    eax,0x2
    0x27a5765: ret
    */
    throw "TODO: reconstruct 0x27a5760";
}
// XP2 pending 0x27a54a0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a54a0: lea    rsi,[rip+0x763e4d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a54a7: xor    eax,eax
    0x27a54a9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a54a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>
// XP2 pending 0x279c840
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::Push(lua_State * L, GameCore::Cache::Player::Religion * pkType) {
    /* XP2 assembly
    0x279c840: push   rbp
    0x279c841: push   r15
    0x279c843: push   r14
    0x279c845: push   rbx
    0x279c846: push   rax
    0x279c847: mov    r14,rsi
    0x279c84a: mov    rbx,rdi
    0x279c84d: test   r14,r14
    0x279c850: je     279ca9a
    0x279c856: call   1f8ff90 <GameCore::Cache::Lua::IPlayerReligion::GetTypeName()@plt>
    0x279c85b: mov    rdi,rbx
    0x279c85e: mov    rsi,rax
    0x279c861: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279c866: mov    esi,0xffffffff
    0x279c86b: mov    rdi,rbx
    0x279c86e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c873: test   eax,eax
    0x279c875: je     279c97d
    0x279c87b: mov    esi,0x1
    0x279c880: mov    rdi,rbx
    0x279c883: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c888: xor    esi,esi
    0x279c88a: xor    edx,edx
    0x279c88c: mov    rdi,rbx
    0x279c88f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c894: lea    rsi,[rip+0x76d1f8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c89b: mov    rdi,rbx
    0x279c89e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c8a3: xor    esi,esi
    0x279c8a5: xor    edx,edx
    0x279c8a7: mov    rdi,rbx
    0x279c8aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c8af: xor    esi,esi
    0x279c8b1: xor    edx,edx
    0x279c8b3: mov    rdi,rbx
    0x279c8b6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c8bb: lea    rsi,[rip+0x76d1dd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279c8c2: mov    rdi,rbx
    0x279c8c5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c8ca: lea    rsi,[rip+0x7c957d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279c8d1: mov    rdi,rbx
    0x279c8d4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c8d9: mov    esi,0xfffffffd
    0x279c8de: mov    rdi,rbx
    0x279c8e1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c8e6: mov    esi,0xfffffffe
    0x279c8eb: mov    rdi,rbx
    0x279c8ee: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279c8f3: mov    esi,0xfffffffd
    0x279c8f8: mov    rdi,rbx
    0x279c8fb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c900: lea    rsi,[rip+0x7d8d1d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279c907: mov    rdi,rbx
    0x279c90a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c90f: call   1f8ff90 <GameCore::Cache::Lua::IPlayerReligion::GetTypeName()@plt>
    0x279c914: mov    rdi,rbx
    0x279c917: mov    rsi,rax
    0x279c91a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c91f: mov    esi,0xfffffffd
    0x279c924: mov    rdi,rbx
    0x279c927: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279c92c: mov    esi,0xffffffff
    0x279c931: mov    rdi,rbx
    0x279c934: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279c939: call   1f8ff90 <GameCore::Cache::Lua::IPlayerReligion::GetTypeName()@plt>
    0x279c93e: mov    rdi,rbx
    0x279c941: mov    rsi,rax
    0x279c944: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279c949: mov    rbp,QWORD PTR [rip+0x13702e0]        # 3b0cc30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::ms_pkInitializer-0xf5ff0>
    0x279c950: cmp    QWORD PTR [rbp+0x0],0x0
    0x279c955: jne    279c95f
    0x279c957: mov    rdi,rbx
    0x279c95a: call   1f59820 <GameCore::Cache::Lua::IPlayerReligion::Register(lua_State*)@plt>
    0x279c95f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279c963: mov    rax,QWORD PTR [rbp+0x0]
    0x279c967: mov    r15,QWORD PTR [rax]
    0x279c96a: mov    rdi,rbx
    0x279c96d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c972: mov    rdi,rbp
    0x279c975: mov    rsi,rbx
    0x279c978: mov    edx,eax
    0x279c97a: call   r15
    0x279c97d: mov    rdi,rbx
    0x279c980: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c985: mov    r15d,eax
    0x279c988: lea    rsi,[rip+0x76d104]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279c98f: mov    rdi,rbx
    0x279c992: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279c997: mov    esi,0xfffffffe
    0x279c99c: mov    rdi,rbx
    0x279c99f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c9a4: mov    rdi,rbx
    0x279c9a7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279c9ac: mov    ebp,eax
    0x279c9ae: mov    rdi,rbx
    0x279c9b1: mov    rsi,r14
    0x279c9b4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279c9b9: mov    esi,0xfffffffe
    0x279c9be: mov    rdi,rbx
    0x279c9c1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279c9c6: mov    esi,0xffffffff
    0x279c9cb: mov    rdi,rbx
    0x279c9ce: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279c9d3: test   eax,eax
    0x279c9d5: je     279ca7b
    0x279c9db: mov    esi,0x1
    0x279c9e0: mov    rdi,rbx
    0x279c9e3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279c9e8: xor    esi,esi
    0x279c9ea: mov    edx,0x1
    0x279c9ef: mov    rdi,rbx
    0x279c9f2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279c9f7: mov    rdi,rbx
    0x279c9fa: mov    rsi,r14
    0x279c9fd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279ca02: lea    rdx,[rip+0x76c904]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279ca09: mov    esi,0xfffffffe
    0x279ca0e: mov    rdi,rbx
    0x279ca11: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ca16: xor    esi,esi
    0x279ca18: mov    edx,0x1
    0x279ca1d: mov    rdi,rbx
    0x279ca20: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279ca25: lea    rsi,[rip+0x76d07a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279ca2c: mov    rdi,rbx
    0x279ca2f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ca34: mov    rdi,rbx
    0x279ca37: mov    esi,r15d
    0x279ca3a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ca3f: mov    esi,0xfffffffd
    0x279ca44: mov    rdi,rbx
    0x279ca47: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ca4c: mov    esi,0xfffffffe
    0x279ca51: mov    rdi,rbx
    0x279ca54: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279ca59: mov    rdi,rbx
    0x279ca5c: mov    rsi,r14
    0x279ca5f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279ca64: mov    esi,0xfffffffe
    0x279ca69: mov    rdi,rbx
    0x279ca6c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ca71: mov    rdi,rbx
    0x279ca74: mov    esi,ebp
    0x279ca76: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ca7b: mov    rdi,rbx
    0x279ca7e: mov    esi,ebp
    0x279ca80: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279ca85: mov    rdi,rbx
    0x279ca88: mov    esi,r15d
    0x279ca8b: add    rsp,0x8
    0x279ca8f: pop    rbx
    0x279ca90: pop    r14
    0x279ca92: pop    r15
    0x279ca94: pop    rbp
    0x279ca95: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279ca9a: mov    rdi,rbx
    0x279ca9d: add    rsp,0x8
    0x279caa1: pop    rbx
    0x279caa2: pop    r14
    0x279caa4: pop    r15
    0x279caa6: pop    rbp
    0x279caa7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279c840";
}
// XP2 pending 0x27a6af0
GameCore::Cache::Player::Religion * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a6af0: push   rbp
    0x27a6af1: push   r15
    0x27a6af3: push   r14
    0x27a6af5: push   r13
    0x27a6af7: push   r12
    0x27a6af9: push   rbx
    0x27a6afa: push   rax
    0x27a6afb: mov    r14d,edx
    0x27a6afe: mov    ebp,esi
    0x27a6b00: mov    rbx,rdi
    0x27a6b03: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a6b08: mov    r15d,eax
    0x27a6b0b: call   1f8ff90 <GameCore::Cache::Lua::IPlayerReligion::GetTypeName()@plt>
    0x27a6b10: mov    rdi,rbx
    0x27a6b13: mov    esi,ebp
    0x27a6b15: mov    rdx,rax
    0x27a6b18: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a6b1d: test   al,al
    0x27a6b1f: je     27a6b6f
    0x27a6b21: mov    rdi,rbx
    0x27a6b24: mov    esi,ebp
    0x27a6b26: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a6b2b: mov    r13b,0x1
    0x27a6b2e: cmp    eax,0x5
    0x27a6b31: jne    27a6baf
    0x27a6b33: lea    rdx,[rip+0x7627d3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a6b3a: mov    rdi,rbx
    0x27a6b3d: mov    esi,ebp
    0x27a6b3f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a6b44: mov    esi,0xffffffff
    0x27a6b49: mov    rdi,rbx
    0x27a6b4c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a6b51: cmp    eax,0x2
    0x27a6b54: jne    27a6baf
    0x27a6b56: mov    esi,0xffffffff
    0x27a6b5b: mov    rdi,rbx
    0x27a6b5e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a6b63: mov    r12,rax
    0x27a6b66: test   r12,r12
    0x27a6b69: sete   r13b
    0x27a6b6d: jmp    27a6bb2
    0x27a6b6f: mov    r13b,0x1
    0x27a6b72: xor    r12d,r12d
    0x27a6b75: test   r13b,r13b
    0x27a6b78: je     27a6b9d
    0x27a6b7a: test   r14b,r14b
    0x27a6b7d: je     27a6b9d
    0x27a6b7f: cmp    ebp,0x1
    0x27a6b82: jne    27a6b95
    0x27a6b84: lea    rsi,[rip+0x76278d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a6b8b: xor    eax,eax
    0x27a6b8d: mov    rdi,rbx
    0x27a6b90: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a6b95: mov    rdi,rbx
    0x27a6b98: call   1f06000 <GameCore::Cache::Lua::IPlayerReligion::HandleMissingInstance(lua_State*)@plt>
    0x27a6b9d: mov    rax,r12
    0x27a6ba0: add    rsp,0x8
    0x27a6ba4: pop    rbx
    0x27a6ba5: pop    r12
    0x27a6ba7: pop    r13
    0x27a6ba9: pop    r14
    0x27a6bab: pop    r15
    0x27a6bad: pop    rbp
    0x27a6bae: ret
    0x27a6baf: xor    r12d,r12d
    0x27a6bb2: mov    rdi,rbx
    0x27a6bb5: mov    esi,r15d
    0x27a6bb8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a6bbd: test   r13b,r13b
    0x27a6bc0: jne    27a6b7a
    0x27a6bc2: jmp    27a6b9d
    */
    throw "TODO: reconstruct 0x27a6af0";
}
// XP2 pending 0x27a6a40
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a6a40: lea    rsi,[rip+0x7628ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a6a47: xor    eax,eax
    0x27a6a49: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a6a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>
// XP2 pending 0x279bc10
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::Push(lua_State * L, GameCore::Cache::Player::Resources * pkType) {
    /* XP2 assembly
    0x279bc10: push   rbp
    0x279bc11: push   r15
    0x279bc13: push   r14
    0x279bc15: push   rbx
    0x279bc16: push   rax
    0x279bc17: mov    r14,rsi
    0x279bc1a: mov    rbx,rdi
    0x279bc1d: test   r14,r14
    0x279bc20: je     279be6a
    0x279bc26: call   1ec1a00 <GameCore::Cache::Lua::IPlayerResources::GetTypeName()@plt>
    0x279bc2b: mov    rdi,rbx
    0x279bc2e: mov    rsi,rax
    0x279bc31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279bc36: mov    esi,0xffffffff
    0x279bc3b: mov    rdi,rbx
    0x279bc3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279bc43: test   eax,eax
    0x279bc45: je     279bd4d
    0x279bc4b: mov    esi,0x1
    0x279bc50: mov    rdi,rbx
    0x279bc53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279bc58: xor    esi,esi
    0x279bc5a: xor    edx,edx
    0x279bc5c: mov    rdi,rbx
    0x279bc5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bc64: lea    rsi,[rip+0x76de28]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279bc6b: mov    rdi,rbx
    0x279bc6e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bc73: xor    esi,esi
    0x279bc75: xor    edx,edx
    0x279bc77: mov    rdi,rbx
    0x279bc7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bc7f: xor    esi,esi
    0x279bc81: xor    edx,edx
    0x279bc83: mov    rdi,rbx
    0x279bc86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bc8b: lea    rsi,[rip+0x76de0d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279bc92: mov    rdi,rbx
    0x279bc95: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bc9a: lea    rsi,[rip+0x7ca1ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279bca1: mov    rdi,rbx
    0x279bca4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bca9: mov    esi,0xfffffffd
    0x279bcae: mov    rdi,rbx
    0x279bcb1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bcb6: mov    esi,0xfffffffe
    0x279bcbb: mov    rdi,rbx
    0x279bcbe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279bcc3: mov    esi,0xfffffffd
    0x279bcc8: mov    rdi,rbx
    0x279bccb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bcd0: lea    rsi,[rip+0x7d994d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279bcd7: mov    rdi,rbx
    0x279bcda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bcdf: call   1ec1a00 <GameCore::Cache::Lua::IPlayerResources::GetTypeName()@plt>
    0x279bce4: mov    rdi,rbx
    0x279bce7: mov    rsi,rax
    0x279bcea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bcef: mov    esi,0xfffffffd
    0x279bcf4: mov    rdi,rbx
    0x279bcf7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bcfc: mov    esi,0xffffffff
    0x279bd01: mov    rdi,rbx
    0x279bd04: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279bd09: call   1ec1a00 <GameCore::Cache::Lua::IPlayerResources::GetTypeName()@plt>
    0x279bd0e: mov    rdi,rbx
    0x279bd11: mov    rsi,rax
    0x279bd14: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279bd19: mov    rbp,QWORD PTR [rip+0x13839b8]        # 3b1f6d8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::ms_pkInitializer-0xe3518>
    0x279bd20: cmp    QWORD PTR [rbp+0x0],0x0
    0x279bd25: jne    279bd2f
    0x279bd27: mov    rdi,rbx
    0x279bd2a: call   1f0cd40 <GameCore::Cache::Lua::IPlayerResources::Register(lua_State*)@plt>
    0x279bd2f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279bd33: mov    rax,QWORD PTR [rbp+0x0]
    0x279bd37: mov    r15,QWORD PTR [rax]
    0x279bd3a: mov    rdi,rbx
    0x279bd3d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bd42: mov    rdi,rbp
    0x279bd45: mov    rsi,rbx
    0x279bd48: mov    edx,eax
    0x279bd4a: call   r15
    0x279bd4d: mov    rdi,rbx
    0x279bd50: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bd55: mov    r15d,eax
    0x279bd58: lea    rsi,[rip+0x76dd34]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279bd5f: mov    rdi,rbx
    0x279bd62: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bd67: mov    esi,0xfffffffe
    0x279bd6c: mov    rdi,rbx
    0x279bd6f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279bd74: mov    rdi,rbx
    0x279bd77: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bd7c: mov    ebp,eax
    0x279bd7e: mov    rdi,rbx
    0x279bd81: mov    rsi,r14
    0x279bd84: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279bd89: mov    esi,0xfffffffe
    0x279bd8e: mov    rdi,rbx
    0x279bd91: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279bd96: mov    esi,0xffffffff
    0x279bd9b: mov    rdi,rbx
    0x279bd9e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279bda3: test   eax,eax
    0x279bda5: je     279be4b
    0x279bdab: mov    esi,0x1
    0x279bdb0: mov    rdi,rbx
    0x279bdb3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279bdb8: xor    esi,esi
    0x279bdba: mov    edx,0x1
    0x279bdbf: mov    rdi,rbx
    0x279bdc2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bdc7: mov    rdi,rbx
    0x279bdca: mov    rsi,r14
    0x279bdcd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279bdd2: lea    rdx,[rip+0x76d534]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279bdd9: mov    esi,0xfffffffe
    0x279bdde: mov    rdi,rbx
    0x279bde1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279bde6: xor    esi,esi
    0x279bde8: mov    edx,0x1
    0x279bded: mov    rdi,rbx
    0x279bdf0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bdf5: lea    rsi,[rip+0x76dcaa]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279bdfc: mov    rdi,rbx
    0x279bdff: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279be04: mov    rdi,rbx
    0x279be07: mov    esi,r15d
    0x279be0a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279be0f: mov    esi,0xfffffffd
    0x279be14: mov    rdi,rbx
    0x279be17: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279be1c: mov    esi,0xfffffffe
    0x279be21: mov    rdi,rbx
    0x279be24: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279be29: mov    rdi,rbx
    0x279be2c: mov    rsi,r14
    0x279be2f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279be34: mov    esi,0xfffffffe
    0x279be39: mov    rdi,rbx
    0x279be3c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279be41: mov    rdi,rbx
    0x279be44: mov    esi,ebp
    0x279be46: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279be4b: mov    rdi,rbx
    0x279be4e: mov    esi,ebp
    0x279be50: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279be55: mov    rdi,rbx
    0x279be58: mov    esi,r15d
    0x279be5b: add    rsp,0x8
    0x279be5f: pop    rbx
    0x279be60: pop    r14
    0x279be62: pop    r15
    0x279be64: pop    rbp
    0x279be65: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279be6a: mov    rdi,rbx
    0x279be6d: add    rsp,0x8
    0x279be71: pop    rbx
    0x279be72: pop    r14
    0x279be74: pop    r15
    0x279be76: pop    rbp
    0x279be77: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279bc10";
}
// XP2 pending 0x27a7740
GameCore::Cache::Player::Resources * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a7740: push   rbp
    0x27a7741: push   r15
    0x27a7743: push   r14
    0x27a7745: push   r13
    0x27a7747: push   r12
    0x27a7749: push   rbx
    0x27a774a: push   rax
    0x27a774b: mov    r14d,edx
    0x27a774e: mov    ebp,esi
    0x27a7750: mov    rbx,rdi
    0x27a7753: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a7758: mov    r15d,eax
    0x27a775b: call   1ec1a00 <GameCore::Cache::Lua::IPlayerResources::GetTypeName()@plt>
    0x27a7760: mov    rdi,rbx
    0x27a7763: mov    esi,ebp
    0x27a7765: mov    rdx,rax
    0x27a7768: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a776d: test   al,al
    0x27a776f: je     27a77bf
    0x27a7771: mov    rdi,rbx
    0x27a7774: mov    esi,ebp
    0x27a7776: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a777b: mov    r13b,0x1
    0x27a777e: cmp    eax,0x5
    0x27a7781: jne    27a77ff
    0x27a7783: lea    rdx,[rip+0x761b83]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a778a: mov    rdi,rbx
    0x27a778d: mov    esi,ebp
    0x27a778f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a7794: mov    esi,0xffffffff
    0x27a7799: mov    rdi,rbx
    0x27a779c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a77a1: cmp    eax,0x2
    0x27a77a4: jne    27a77ff
    0x27a77a6: mov    esi,0xffffffff
    0x27a77ab: mov    rdi,rbx
    0x27a77ae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a77b3: mov    r12,rax
    0x27a77b6: test   r12,r12
    0x27a77b9: sete   r13b
    0x27a77bd: jmp    27a7802
    0x27a77bf: mov    r13b,0x1
    0x27a77c2: xor    r12d,r12d
    0x27a77c5: test   r13b,r13b
    0x27a77c8: je     27a77ed
    0x27a77ca: test   r14b,r14b
    0x27a77cd: je     27a77ed
    0x27a77cf: cmp    ebp,0x1
    0x27a77d2: jne    27a77e5
    0x27a77d4: lea    rsi,[rip+0x761b3d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a77db: xor    eax,eax
    0x27a77dd: mov    rdi,rbx
    0x27a77e0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a77e5: mov    rdi,rbx
    0x27a77e8: call   1e54920 <GameCore::Cache::Lua::IPlayerResources::HandleMissingInstance(lua_State*)@plt>
    0x27a77ed: mov    rax,r12
    0x27a77f0: add    rsp,0x8
    0x27a77f4: pop    rbx
    0x27a77f5: pop    r12
    0x27a77f7: pop    r13
    0x27a77f9: pop    r14
    0x27a77fb: pop    r15
    0x27a77fd: pop    rbp
    0x27a77fe: ret
    0x27a77ff: xor    r12d,r12d
    0x27a7802: mov    rdi,rbx
    0x27a7805: mov    esi,r15d
    0x27a7808: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a780d: test   r13b,r13b
    0x27a7810: jne    27a77ca
    0x27a7812: jmp    27a77ed
    */
    throw "TODO: reconstruct 0x27a7740";
}
// XP2 pending 0x27a7ab0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a7ab0: mov    eax,0x2
    0x27a7ab5: ret
    */
    throw "TODO: reconstruct 0x27a7ab0";
}
// XP2 pending 0x27a7720
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a7720: lea    rsi,[rip+0x761bcd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a7727: xor    eax,eax
    0x27a7729: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a7720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>
// XP2 pending 0x279e310
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::Push(lua_State * L, GameCore::Cache::Player::Stats * pkType) {
    /* XP2 assembly
    0x279e310: push   rbp
    0x279e311: push   r15
    0x279e313: push   r14
    0x279e315: push   rbx
    0x279e316: push   rax
    0x279e317: mov    r14,rsi
    0x279e31a: mov    rbx,rdi
    0x279e31d: test   r14,r14
    0x279e320: je     279e56a
    0x279e326: call   1f896d0 <GameCore::Cache::Lua::IPlayerStats::GetTypeName()@plt>
    0x279e32b: mov    rdi,rbx
    0x279e32e: mov    rsi,rax
    0x279e331: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279e336: mov    esi,0xffffffff
    0x279e33b: mov    rdi,rbx
    0x279e33e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279e343: test   eax,eax
    0x279e345: je     279e44d
    0x279e34b: mov    esi,0x1
    0x279e350: mov    rdi,rbx
    0x279e353: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279e358: xor    esi,esi
    0x279e35a: xor    edx,edx
    0x279e35c: mov    rdi,rbx
    0x279e35f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e364: lea    rsi,[rip+0x76b728]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279e36b: mov    rdi,rbx
    0x279e36e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e373: xor    esi,esi
    0x279e375: xor    edx,edx
    0x279e377: mov    rdi,rbx
    0x279e37a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e37f: xor    esi,esi
    0x279e381: xor    edx,edx
    0x279e383: mov    rdi,rbx
    0x279e386: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e38b: lea    rsi,[rip+0x76b70d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279e392: mov    rdi,rbx
    0x279e395: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e39a: lea    rsi,[rip+0x7c7aad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279e3a1: mov    rdi,rbx
    0x279e3a4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e3a9: mov    esi,0xfffffffd
    0x279e3ae: mov    rdi,rbx
    0x279e3b1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e3b6: mov    esi,0xfffffffe
    0x279e3bb: mov    rdi,rbx
    0x279e3be: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279e3c3: mov    esi,0xfffffffd
    0x279e3c8: mov    rdi,rbx
    0x279e3cb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e3d0: lea    rsi,[rip+0x7d724d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279e3d7: mov    rdi,rbx
    0x279e3da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e3df: call   1f896d0 <GameCore::Cache::Lua::IPlayerStats::GetTypeName()@plt>
    0x279e3e4: mov    rdi,rbx
    0x279e3e7: mov    rsi,rax
    0x279e3ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e3ef: mov    esi,0xfffffffd
    0x279e3f4: mov    rdi,rbx
    0x279e3f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e3fc: mov    esi,0xffffffff
    0x279e401: mov    rdi,rbx
    0x279e404: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e409: call   1f896d0 <GameCore::Cache::Lua::IPlayerStats::GetTypeName()@plt>
    0x279e40e: mov    rdi,rbx
    0x279e411: mov    rsi,rax
    0x279e414: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279e419: mov    rbp,QWORD PTR [rip+0x137b2d8]        # 3b196f8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::ms_pkInitializer-0xe95c8>
    0x279e420: cmp    QWORD PTR [rbp+0x0],0x0
    0x279e425: jne    279e42f
    0x279e427: mov    rdi,rbx
    0x279e42a: call   1f3eba0 <GameCore::Cache::Lua::IPlayerStats::Register(lua_State*)@plt>
    0x279e42f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279e433: mov    rax,QWORD PTR [rbp+0x0]
    0x279e437: mov    r15,QWORD PTR [rax]
    0x279e43a: mov    rdi,rbx
    0x279e43d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279e442: mov    rdi,rbp
    0x279e445: mov    rsi,rbx
    0x279e448: mov    edx,eax
    0x279e44a: call   r15
    0x279e44d: mov    rdi,rbx
    0x279e450: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279e455: mov    r15d,eax
    0x279e458: lea    rsi,[rip+0x76b634]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279e45f: mov    rdi,rbx
    0x279e462: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e467: mov    esi,0xfffffffe
    0x279e46c: mov    rdi,rbx
    0x279e46f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279e474: mov    rdi,rbx
    0x279e477: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279e47c: mov    ebp,eax
    0x279e47e: mov    rdi,rbx
    0x279e481: mov    rsi,r14
    0x279e484: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e489: mov    esi,0xfffffffe
    0x279e48e: mov    rdi,rbx
    0x279e491: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279e496: mov    esi,0xffffffff
    0x279e49b: mov    rdi,rbx
    0x279e49e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279e4a3: test   eax,eax
    0x279e4a5: je     279e54b
    0x279e4ab: mov    esi,0x1
    0x279e4b0: mov    rdi,rbx
    0x279e4b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279e4b8: xor    esi,esi
    0x279e4ba: mov    edx,0x1
    0x279e4bf: mov    rdi,rbx
    0x279e4c2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e4c7: mov    rdi,rbx
    0x279e4ca: mov    rsi,r14
    0x279e4cd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e4d2: lea    rdx,[rip+0x76ae34]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279e4d9: mov    esi,0xfffffffe
    0x279e4de: mov    rdi,rbx
    0x279e4e1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279e4e6: xor    esi,esi
    0x279e4e8: mov    edx,0x1
    0x279e4ed: mov    rdi,rbx
    0x279e4f0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e4f5: lea    rsi,[rip+0x76b5aa]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279e4fc: mov    rdi,rbx
    0x279e4ff: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e504: mov    rdi,rbx
    0x279e507: mov    esi,r15d
    0x279e50a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e50f: mov    esi,0xfffffffd
    0x279e514: mov    rdi,rbx
    0x279e517: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e51c: mov    esi,0xfffffffe
    0x279e521: mov    rdi,rbx
    0x279e524: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279e529: mov    rdi,rbx
    0x279e52c: mov    rsi,r14
    0x279e52f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e534: mov    esi,0xfffffffe
    0x279e539: mov    rdi,rbx
    0x279e53c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e541: mov    rdi,rbx
    0x279e544: mov    esi,ebp
    0x279e546: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e54b: mov    rdi,rbx
    0x279e54e: mov    esi,ebp
    0x279e550: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279e555: mov    rdi,rbx
    0x279e558: mov    esi,r15d
    0x279e55b: add    rsp,0x8
    0x279e55f: pop    rbx
    0x279e560: pop    r14
    0x279e562: pop    r15
    0x279e564: pop    rbp
    0x279e565: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279e56a: mov    rdi,rbx
    0x279e56d: add    rsp,0x8
    0x279e571: pop    rbx
    0x279e572: pop    r14
    0x279e574: pop    r15
    0x279e576: pop    rbp
    0x279e577: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279e310";
}
// XP2 pending 0x27a7f20
GameCore::Cache::Player::Stats * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a7f20: push   rbp
    0x27a7f21: push   r15
    0x27a7f23: push   r14
    0x27a7f25: push   r13
    0x27a7f27: push   r12
    0x27a7f29: push   rbx
    0x27a7f2a: push   rax
    0x27a7f2b: mov    r14d,edx
    0x27a7f2e: mov    ebp,esi
    0x27a7f30: mov    rbx,rdi
    0x27a7f33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a7f38: mov    r15d,eax
    0x27a7f3b: call   1f896d0 <GameCore::Cache::Lua::IPlayerStats::GetTypeName()@plt>
    0x27a7f40: mov    rdi,rbx
    0x27a7f43: mov    esi,ebp
    0x27a7f45: mov    rdx,rax
    0x27a7f48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a7f4d: test   al,al
    0x27a7f4f: je     27a7f9f
    0x27a7f51: mov    rdi,rbx
    0x27a7f54: mov    esi,ebp
    0x27a7f56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a7f5b: mov    r13b,0x1
    0x27a7f5e: cmp    eax,0x5
    0x27a7f61: jne    27a7fdf
    0x27a7f63: lea    rdx,[rip+0x7613a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a7f6a: mov    rdi,rbx
    0x27a7f6d: mov    esi,ebp
    0x27a7f6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a7f74: mov    esi,0xffffffff
    0x27a7f79: mov    rdi,rbx
    0x27a7f7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a7f81: cmp    eax,0x2
    0x27a7f84: jne    27a7fdf
    0x27a7f86: mov    esi,0xffffffff
    0x27a7f8b: mov    rdi,rbx
    0x27a7f8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a7f93: mov    r12,rax
    0x27a7f96: test   r12,r12
    0x27a7f99: sete   r13b
    0x27a7f9d: jmp    27a7fe2
    0x27a7f9f: mov    r13b,0x1
    0x27a7fa2: xor    r12d,r12d
    0x27a7fa5: test   r13b,r13b
    0x27a7fa8: je     27a7fcd
    0x27a7faa: test   r14b,r14b
    0x27a7fad: je     27a7fcd
    0x27a7faf: cmp    ebp,0x1
    0x27a7fb2: jne    27a7fc5
    0x27a7fb4: lea    rsi,[rip+0x76135d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a7fbb: xor    eax,eax
    0x27a7fbd: mov    rdi,rbx
    0x27a7fc0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a7fc5: mov    rdi,rbx
    0x27a7fc8: call   1f62690 <GameCore::Cache::Lua::IPlayerStats::HandleMissingInstance(lua_State*)@plt>
    0x27a7fcd: mov    rax,r12
    0x27a7fd0: add    rsp,0x8
    0x27a7fd4: pop    rbx
    0x27a7fd5: pop    r12
    0x27a7fd7: pop    r13
    0x27a7fd9: pop    r14
    0x27a7fdb: pop    r15
    0x27a7fdd: pop    rbp
    0x27a7fde: ret
    0x27a7fdf: xor    r12d,r12d
    0x27a7fe2: mov    rdi,rbx
    0x27a7fe5: mov    esi,r15d
    0x27a7fe8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a7fed: test   r13b,r13b
    0x27a7ff0: jne    27a7faa
    0x27a7ff2: jmp    27a7fcd
    */
    throw "TODO: reconstruct 0x27a7f20";
}
// XP2 pending 0x27a8070
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a8070: mov    eax,0x2
    0x27a8075: ret
    */
    throw "TODO: reconstruct 0x27a8070";
}
// XP2 pending 0x27a7e30
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a7e30: lea    rsi,[rip+0x7614bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a7e37: xor    eax,eax
    0x27a7e39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a7e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>
// XP2 pending 0x279b9a0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::Push(lua_State * L, GameCore::Cache::Player::Techs * pkType) {
    /* XP2 assembly
    0x279b9a0: push   rbp
    0x279b9a1: push   r15
    0x279b9a3: push   r14
    0x279b9a5: push   rbx
    0x279b9a6: push   rax
    0x279b9a7: mov    r14,rsi
    0x279b9aa: mov    rbx,rdi
    0x279b9ad: test   r14,r14
    0x279b9b0: je     279bbfa
    0x279b9b6: call   1e855d0 <GameCore::Cache::Lua::IPlayerTechs::GetTypeName()@plt>
    0x279b9bb: mov    rdi,rbx
    0x279b9be: mov    rsi,rax
    0x279b9c1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279b9c6: mov    esi,0xffffffff
    0x279b9cb: mov    rdi,rbx
    0x279b9ce: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279b9d3: test   eax,eax
    0x279b9d5: je     279badd
    0x279b9db: mov    esi,0x1
    0x279b9e0: mov    rdi,rbx
    0x279b9e3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279b9e8: xor    esi,esi
    0x279b9ea: xor    edx,edx
    0x279b9ec: mov    rdi,rbx
    0x279b9ef: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b9f4: lea    rsi,[rip+0x76e098]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279b9fb: mov    rdi,rbx
    0x279b9fe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ba03: xor    esi,esi
    0x279ba05: xor    edx,edx
    0x279ba07: mov    rdi,rbx
    0x279ba0a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279ba0f: xor    esi,esi
    0x279ba11: xor    edx,edx
    0x279ba13: mov    rdi,rbx
    0x279ba16: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279ba1b: lea    rsi,[rip+0x76e07d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279ba22: mov    rdi,rbx
    0x279ba25: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ba2a: lea    rsi,[rip+0x7ca41d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279ba31: mov    rdi,rbx
    0x279ba34: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ba39: mov    esi,0xfffffffd
    0x279ba3e: mov    rdi,rbx
    0x279ba41: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ba46: mov    esi,0xfffffffe
    0x279ba4b: mov    rdi,rbx
    0x279ba4e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279ba53: mov    esi,0xfffffffd
    0x279ba58: mov    rdi,rbx
    0x279ba5b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ba60: lea    rsi,[rip+0x7d9bbd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279ba67: mov    rdi,rbx
    0x279ba6a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ba6f: call   1e855d0 <GameCore::Cache::Lua::IPlayerTechs::GetTypeName()@plt>
    0x279ba74: mov    rdi,rbx
    0x279ba77: mov    rsi,rax
    0x279ba7a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ba7f: mov    esi,0xfffffffd
    0x279ba84: mov    rdi,rbx
    0x279ba87: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ba8c: mov    esi,0xffffffff
    0x279ba91: mov    rdi,rbx
    0x279ba94: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ba99: call   1e855d0 <GameCore::Cache::Lua::IPlayerTechs::GetTypeName()@plt>
    0x279ba9e: mov    rdi,rbx
    0x279baa1: mov    rsi,rax
    0x279baa4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279baa9: mov    rbp,QWORD PTR [rip+0x137f330]        # 3b1ade0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::ms_pkInitializer-0xe7e00>
    0x279bab0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279bab5: jne    279babf
    0x279bab7: mov    rdi,rbx
    0x279baba: call   1e47a10 <GameCore::Cache::Lua::IPlayerTechs::Register(lua_State*)@plt>
    0x279babf: mov    rbp,QWORD PTR [rbp+0x0]
    0x279bac3: mov    rax,QWORD PTR [rbp+0x0]
    0x279bac7: mov    r15,QWORD PTR [rax]
    0x279baca: mov    rdi,rbx
    0x279bacd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bad2: mov    rdi,rbp
    0x279bad5: mov    rsi,rbx
    0x279bad8: mov    edx,eax
    0x279bada: call   r15
    0x279badd: mov    rdi,rbx
    0x279bae0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bae5: mov    r15d,eax
    0x279bae8: lea    rsi,[rip+0x76dfa4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279baef: mov    rdi,rbx
    0x279baf2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279baf7: mov    esi,0xfffffffe
    0x279bafc: mov    rdi,rbx
    0x279baff: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279bb04: mov    rdi,rbx
    0x279bb07: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279bb0c: mov    ebp,eax
    0x279bb0e: mov    rdi,rbx
    0x279bb11: mov    rsi,r14
    0x279bb14: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279bb19: mov    esi,0xfffffffe
    0x279bb1e: mov    rdi,rbx
    0x279bb21: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279bb26: mov    esi,0xffffffff
    0x279bb2b: mov    rdi,rbx
    0x279bb2e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279bb33: test   eax,eax
    0x279bb35: je     279bbdb
    0x279bb3b: mov    esi,0x1
    0x279bb40: mov    rdi,rbx
    0x279bb43: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279bb48: xor    esi,esi
    0x279bb4a: mov    edx,0x1
    0x279bb4f: mov    rdi,rbx
    0x279bb52: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bb57: mov    rdi,rbx
    0x279bb5a: mov    rsi,r14
    0x279bb5d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279bb62: lea    rdx,[rip+0x76d7a4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279bb69: mov    esi,0xfffffffe
    0x279bb6e: mov    rdi,rbx
    0x279bb71: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279bb76: xor    esi,esi
    0x279bb78: mov    edx,0x1
    0x279bb7d: mov    rdi,rbx
    0x279bb80: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279bb85: lea    rsi,[rip+0x76df1a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279bb8c: mov    rdi,rbx
    0x279bb8f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279bb94: mov    rdi,rbx
    0x279bb97: mov    esi,r15d
    0x279bb9a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279bb9f: mov    esi,0xfffffffd
    0x279bba4: mov    rdi,rbx
    0x279bba7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bbac: mov    esi,0xfffffffe
    0x279bbb1: mov    rdi,rbx
    0x279bbb4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279bbb9: mov    rdi,rbx
    0x279bbbc: mov    rsi,r14
    0x279bbbf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279bbc4: mov    esi,0xfffffffe
    0x279bbc9: mov    rdi,rbx
    0x279bbcc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279bbd1: mov    rdi,rbx
    0x279bbd4: mov    esi,ebp
    0x279bbd6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279bbdb: mov    rdi,rbx
    0x279bbde: mov    esi,ebp
    0x279bbe0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279bbe5: mov    rdi,rbx
    0x279bbe8: mov    esi,r15d
    0x279bbeb: add    rsp,0x8
    0x279bbef: pop    rbx
    0x279bbf0: pop    r14
    0x279bbf2: pop    r15
    0x279bbf4: pop    rbp
    0x279bbf5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279bbfa: mov    rdi,rbx
    0x279bbfd: add    rsp,0x8
    0x279bc01: pop    rbx
    0x279bc02: pop    r14
    0x279bc04: pop    r15
    0x279bc06: pop    rbp
    0x279bc07: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279b9a0";
}
// XP2 pending 0x27a8a20
GameCore::Cache::Player::Techs * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a8a20: push   rbp
    0x27a8a21: push   r15
    0x27a8a23: push   r14
    0x27a8a25: push   r13
    0x27a8a27: push   r12
    0x27a8a29: push   rbx
    0x27a8a2a: push   rax
    0x27a8a2b: mov    r14d,edx
    0x27a8a2e: mov    ebp,esi
    0x27a8a30: mov    rbx,rdi
    0x27a8a33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a8a38: mov    r15d,eax
    0x27a8a3b: call   1e855d0 <GameCore::Cache::Lua::IPlayerTechs::GetTypeName()@plt>
    0x27a8a40: mov    rdi,rbx
    0x27a8a43: mov    esi,ebp
    0x27a8a45: mov    rdx,rax
    0x27a8a48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a8a4d: test   al,al
    0x27a8a4f: je     27a8a9f
    0x27a8a51: mov    rdi,rbx
    0x27a8a54: mov    esi,ebp
    0x27a8a56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a8a5b: mov    r13b,0x1
    0x27a8a5e: cmp    eax,0x5
    0x27a8a61: jne    27a8adf
    0x27a8a63: lea    rdx,[rip+0x7608a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a8a6a: mov    rdi,rbx
    0x27a8a6d: mov    esi,ebp
    0x27a8a6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a8a74: mov    esi,0xffffffff
    0x27a8a79: mov    rdi,rbx
    0x27a8a7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a8a81: cmp    eax,0x2
    0x27a8a84: jne    27a8adf
    0x27a8a86: mov    esi,0xffffffff
    0x27a8a8b: mov    rdi,rbx
    0x27a8a8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a8a93: mov    r12,rax
    0x27a8a96: test   r12,r12
    0x27a8a99: sete   r13b
    0x27a8a9d: jmp    27a8ae2
    0x27a8a9f: mov    r13b,0x1
    0x27a8aa2: xor    r12d,r12d
    0x27a8aa5: test   r13b,r13b
    0x27a8aa8: je     27a8acd
    0x27a8aaa: test   r14b,r14b
    0x27a8aad: je     27a8acd
    0x27a8aaf: cmp    ebp,0x1
    0x27a8ab2: jne    27a8ac5
    0x27a8ab4: lea    rsi,[rip+0x76085d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a8abb: xor    eax,eax
    0x27a8abd: mov    rdi,rbx
    0x27a8ac0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a8ac5: mov    rdi,rbx
    0x27a8ac8: call   1e15e50 <GameCore::Cache::Lua::IPlayerTechs::HandleMissingInstance(lua_State*)@plt>
    0x27a8acd: mov    rax,r12
    0x27a8ad0: add    rsp,0x8
    0x27a8ad4: pop    rbx
    0x27a8ad5: pop    r12
    0x27a8ad7: pop    r13
    0x27a8ad9: pop    r14
    0x27a8adb: pop    r15
    0x27a8add: pop    rbp
    0x27a8ade: ret
    0x27a8adf: xor    r12d,r12d
    0x27a8ae2: mov    rdi,rbx
    0x27a8ae5: mov    esi,r15d
    0x27a8ae8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a8aed: test   r13b,r13b
    0x27a8af0: jne    27a8aaa
    0x27a8af2: jmp    27a8acd
    */
    throw "TODO: reconstruct 0x27a8a20";
}
// XP2 pending 0x27a8cf0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a8cf0: mov    eax,0x2
    0x27a8cf5: ret
    */
    throw "TODO: reconstruct 0x27a8cf0";
}
// XP2 pending 0x27a8960
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a8960: lea    rsi,[rip+0x76098d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a8967: xor    eax,eax
    0x27a8969: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a8960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>
// XP2 pending 0x279cab0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::Push(lua_State * L, GameCore::Cache::Player::Trade * pkType) {
    /* XP2 assembly
    0x279cab0: push   rbp
    0x279cab1: push   r15
    0x279cab3: push   r14
    0x279cab5: push   rbx
    0x279cab6: push   rax
    0x279cab7: mov    r14,rsi
    0x279caba: mov    rbx,rdi
    0x279cabd: test   r14,r14
    0x279cac0: je     279cd0a
    0x279cac6: call   1e80ec0 <GameCore::Cache::Lua::IPlayerTrade::GetTypeName()@plt>
    0x279cacb: mov    rdi,rbx
    0x279cace: mov    rsi,rax
    0x279cad1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279cad6: mov    esi,0xffffffff
    0x279cadb: mov    rdi,rbx
    0x279cade: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279cae3: test   eax,eax
    0x279cae5: je     279cbed
    0x279caeb: mov    esi,0x1
    0x279caf0: mov    rdi,rbx
    0x279caf3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279caf8: xor    esi,esi
    0x279cafa: xor    edx,edx
    0x279cafc: mov    rdi,rbx
    0x279caff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cb04: lea    rsi,[rip+0x76cf88]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279cb0b: mov    rdi,rbx
    0x279cb0e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cb13: xor    esi,esi
    0x279cb15: xor    edx,edx
    0x279cb17: mov    rdi,rbx
    0x279cb1a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cb1f: xor    esi,esi
    0x279cb21: xor    edx,edx
    0x279cb23: mov    rdi,rbx
    0x279cb26: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cb2b: lea    rsi,[rip+0x76cf6d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279cb32: mov    rdi,rbx
    0x279cb35: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cb3a: lea    rsi,[rip+0x7c930d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279cb41: mov    rdi,rbx
    0x279cb44: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cb49: mov    esi,0xfffffffd
    0x279cb4e: mov    rdi,rbx
    0x279cb51: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cb56: mov    esi,0xfffffffe
    0x279cb5b: mov    rdi,rbx
    0x279cb5e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279cb63: mov    esi,0xfffffffd
    0x279cb68: mov    rdi,rbx
    0x279cb6b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cb70: lea    rsi,[rip+0x7d8aad]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279cb77: mov    rdi,rbx
    0x279cb7a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cb7f: call   1e80ec0 <GameCore::Cache::Lua::IPlayerTrade::GetTypeName()@plt>
    0x279cb84: mov    rdi,rbx
    0x279cb87: mov    rsi,rax
    0x279cb8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cb8f: mov    esi,0xfffffffd
    0x279cb94: mov    rdi,rbx
    0x279cb97: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cb9c: mov    esi,0xffffffff
    0x279cba1: mov    rdi,rbx
    0x279cba4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279cba9: call   1e80ec0 <GameCore::Cache::Lua::IPlayerTrade::GetTypeName()@plt>
    0x279cbae: mov    rdi,rbx
    0x279cbb1: mov    rsi,rax
    0x279cbb4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279cbb9: mov    rbp,QWORD PTR [rip+0x1377898]        # 3b14458 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::ms_pkInitializer-0xee7d8>
    0x279cbc0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279cbc5: jne    279cbcf
    0x279cbc7: mov    rdi,rbx
    0x279cbca: call   1e17ae0 <GameCore::Cache::Lua::IPlayerTrade::Register(lua_State*)@plt>
    0x279cbcf: mov    rbp,QWORD PTR [rbp+0x0]
    0x279cbd3: mov    rax,QWORD PTR [rbp+0x0]
    0x279cbd7: mov    r15,QWORD PTR [rax]
    0x279cbda: mov    rdi,rbx
    0x279cbdd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279cbe2: mov    rdi,rbp
    0x279cbe5: mov    rsi,rbx
    0x279cbe8: mov    edx,eax
    0x279cbea: call   r15
    0x279cbed: mov    rdi,rbx
    0x279cbf0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279cbf5: mov    r15d,eax
    0x279cbf8: lea    rsi,[rip+0x76ce94]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279cbff: mov    rdi,rbx
    0x279cc02: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cc07: mov    esi,0xfffffffe
    0x279cc0c: mov    rdi,rbx
    0x279cc0f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279cc14: mov    rdi,rbx
    0x279cc17: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279cc1c: mov    ebp,eax
    0x279cc1e: mov    rdi,rbx
    0x279cc21: mov    rsi,r14
    0x279cc24: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279cc29: mov    esi,0xfffffffe
    0x279cc2e: mov    rdi,rbx
    0x279cc31: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279cc36: mov    esi,0xffffffff
    0x279cc3b: mov    rdi,rbx
    0x279cc3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279cc43: test   eax,eax
    0x279cc45: je     279cceb
    0x279cc4b: mov    esi,0x1
    0x279cc50: mov    rdi,rbx
    0x279cc53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279cc58: xor    esi,esi
    0x279cc5a: mov    edx,0x1
    0x279cc5f: mov    rdi,rbx
    0x279cc62: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cc67: mov    rdi,rbx
    0x279cc6a: mov    rsi,r14
    0x279cc6d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279cc72: lea    rdx,[rip+0x76c694]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279cc79: mov    esi,0xfffffffe
    0x279cc7e: mov    rdi,rbx
    0x279cc81: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279cc86: xor    esi,esi
    0x279cc88: mov    edx,0x1
    0x279cc8d: mov    rdi,rbx
    0x279cc90: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cc95: lea    rsi,[rip+0x76ce0a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279cc9c: mov    rdi,rbx
    0x279cc9f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cca4: mov    rdi,rbx
    0x279cca7: mov    esi,r15d
    0x279ccaa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ccaf: mov    esi,0xfffffffd
    0x279ccb4: mov    rdi,rbx
    0x279ccb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ccbc: mov    esi,0xfffffffe
    0x279ccc1: mov    rdi,rbx
    0x279ccc4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279ccc9: mov    rdi,rbx
    0x279cccc: mov    rsi,r14
    0x279cccf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279ccd4: mov    esi,0xfffffffe
    0x279ccd9: mov    rdi,rbx
    0x279ccdc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279cce1: mov    rdi,rbx
    0x279cce4: mov    esi,ebp
    0x279cce6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cceb: mov    rdi,rbx
    0x279ccee: mov    esi,ebp
    0x279ccf0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279ccf5: mov    rdi,rbx
    0x279ccf8: mov    esi,r15d
    0x279ccfb: add    rsp,0x8
    0x279ccff: pop    rbx
    0x279cd00: pop    r14
    0x279cd02: pop    r15
    0x279cd04: pop    rbp
    0x279cd05: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279cd0a: mov    rdi,rbx
    0x279cd0d: add    rsp,0x8
    0x279cd11: pop    rbx
    0x279cd12: pop    r14
    0x279cd14: pop    r15
    0x279cd16: pop    rbp
    0x279cd17: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279cab0";
}
// XP2 pending 0x27a9190
GameCore::Cache::Player::Trade * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a9190: push   rbp
    0x27a9191: push   r15
    0x27a9193: push   r14
    0x27a9195: push   r13
    0x27a9197: push   r12
    0x27a9199: push   rbx
    0x27a919a: push   rax
    0x27a919b: mov    r14d,edx
    0x27a919e: mov    ebp,esi
    0x27a91a0: mov    rbx,rdi
    0x27a91a3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a91a8: mov    r15d,eax
    0x27a91ab: call   1e80ec0 <GameCore::Cache::Lua::IPlayerTrade::GetTypeName()@plt>
    0x27a91b0: mov    rdi,rbx
    0x27a91b3: mov    esi,ebp
    0x27a91b5: mov    rdx,rax
    0x27a91b8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a91bd: test   al,al
    0x27a91bf: je     27a920f
    0x27a91c1: mov    rdi,rbx
    0x27a91c4: mov    esi,ebp
    0x27a91c6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a91cb: mov    r13b,0x1
    0x27a91ce: cmp    eax,0x5
    0x27a91d1: jne    27a924f
    0x27a91d3: lea    rdx,[rip+0x760133]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a91da: mov    rdi,rbx
    0x27a91dd: mov    esi,ebp
    0x27a91df: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a91e4: mov    esi,0xffffffff
    0x27a91e9: mov    rdi,rbx
    0x27a91ec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a91f1: cmp    eax,0x2
    0x27a91f4: jne    27a924f
    0x27a91f6: mov    esi,0xffffffff
    0x27a91fb: mov    rdi,rbx
    0x27a91fe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a9203: mov    r12,rax
    0x27a9206: test   r12,r12
    0x27a9209: sete   r13b
    0x27a920d: jmp    27a9252
    0x27a920f: mov    r13b,0x1
    0x27a9212: xor    r12d,r12d
    0x27a9215: test   r13b,r13b
    0x27a9218: je     27a923d
    0x27a921a: test   r14b,r14b
    0x27a921d: je     27a923d
    0x27a921f: cmp    ebp,0x1
    0x27a9222: jne    27a9235
    0x27a9224: lea    rsi,[rip+0x7600ed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a922b: xor    eax,eax
    0x27a922d: mov    rdi,rbx
    0x27a9230: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a9235: mov    rdi,rbx
    0x27a9238: call   1e31d00 <GameCore::Cache::Lua::IPlayerTrade::HandleMissingInstance(lua_State*)@plt>
    0x27a923d: mov    rax,r12
    0x27a9240: add    rsp,0x8
    0x27a9244: pop    rbx
    0x27a9245: pop    r12
    0x27a9247: pop    r13
    0x27a9249: pop    r14
    0x27a924b: pop    r15
    0x27a924d: pop    rbp
    0x27a924e: ret
    0x27a924f: xor    r12d,r12d
    0x27a9252: mov    rdi,rbx
    0x27a9255: mov    esi,r15d
    0x27a9258: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a925d: test   r13b,r13b
    0x27a9260: jne    27a921a
    0x27a9262: jmp    27a923d
    */
    throw "TODO: reconstruct 0x27a9190";
}
// XP2 pending 0x27a92f0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a92f0: mov    eax,0x2
    0x27a92f5: ret
    */
    throw "TODO: reconstruct 0x27a92f0";
}
// XP2 pending 0x27a90e0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a90e0: lea    rsi,[rip+0x76020d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a90e7: xor    eax,eax
    0x27a90e9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a90e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>
// XP2 pending 0x279cd20
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::Push(lua_State * L, GameCore::Cache::Player::Treasury * pkType) {
    /* XP2 assembly
    0x279cd20: push   rbp
    0x279cd21: push   r15
    0x279cd23: push   r14
    0x279cd25: push   rbx
    0x279cd26: push   rax
    0x279cd27: mov    r14,rsi
    0x279cd2a: mov    rbx,rdi
    0x279cd2d: test   r14,r14
    0x279cd30: je     279cf7a
    0x279cd36: call   1f46260 <GameCore::Cache::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x279cd3b: mov    rdi,rbx
    0x279cd3e: mov    rsi,rax
    0x279cd41: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279cd46: mov    esi,0xffffffff
    0x279cd4b: mov    rdi,rbx
    0x279cd4e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279cd53: test   eax,eax
    0x279cd55: je     279ce5d
    0x279cd5b: mov    esi,0x1
    0x279cd60: mov    rdi,rbx
    0x279cd63: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279cd68: xor    esi,esi
    0x279cd6a: xor    edx,edx
    0x279cd6c: mov    rdi,rbx
    0x279cd6f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cd74: lea    rsi,[rip+0x76cd18]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279cd7b: mov    rdi,rbx
    0x279cd7e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cd83: xor    esi,esi
    0x279cd85: xor    edx,edx
    0x279cd87: mov    rdi,rbx
    0x279cd8a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cd8f: xor    esi,esi
    0x279cd91: xor    edx,edx
    0x279cd93: mov    rdi,rbx
    0x279cd96: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cd9b: lea    rsi,[rip+0x76ccfd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279cda2: mov    rdi,rbx
    0x279cda5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cdaa: lea    rsi,[rip+0x7c909d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279cdb1: mov    rdi,rbx
    0x279cdb4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cdb9: mov    esi,0xfffffffd
    0x279cdbe: mov    rdi,rbx
    0x279cdc1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cdc6: mov    esi,0xfffffffe
    0x279cdcb: mov    rdi,rbx
    0x279cdce: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279cdd3: mov    esi,0xfffffffd
    0x279cdd8: mov    rdi,rbx
    0x279cddb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cde0: lea    rsi,[rip+0x7d883d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279cde7: mov    rdi,rbx
    0x279cdea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cdef: call   1f46260 <GameCore::Cache::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x279cdf4: mov    rdi,rbx
    0x279cdf7: mov    rsi,rax
    0x279cdfa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cdff: mov    esi,0xfffffffd
    0x279ce04: mov    rdi,rbx
    0x279ce07: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ce0c: mov    esi,0xffffffff
    0x279ce11: mov    rdi,rbx
    0x279ce14: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ce19: call   1f46260 <GameCore::Cache::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x279ce1e: mov    rdi,rbx
    0x279ce21: mov    rsi,rax
    0x279ce24: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279ce29: mov    rbp,QWORD PTR [rip+0x137ba08]        # 3b18838 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::ms_pkInitializer-0xea408>
    0x279ce30: cmp    QWORD PTR [rbp+0x0],0x0
    0x279ce35: jne    279ce3f
    0x279ce37: mov    rdi,rbx
    0x279ce3a: call   1f18700 <GameCore::Cache::Lua::IPlayerTreasury::Register(lua_State*)@plt>
    0x279ce3f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279ce43: mov    rax,QWORD PTR [rbp+0x0]
    0x279ce47: mov    r15,QWORD PTR [rax]
    0x279ce4a: mov    rdi,rbx
    0x279ce4d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279ce52: mov    rdi,rbp
    0x279ce55: mov    rsi,rbx
    0x279ce58: mov    edx,eax
    0x279ce5a: call   r15
    0x279ce5d: mov    rdi,rbx
    0x279ce60: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279ce65: mov    r15d,eax
    0x279ce68: lea    rsi,[rip+0x76cc24]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279ce6f: mov    rdi,rbx
    0x279ce72: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ce77: mov    esi,0xfffffffe
    0x279ce7c: mov    rdi,rbx
    0x279ce7f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279ce84: mov    rdi,rbx
    0x279ce87: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279ce8c: mov    ebp,eax
    0x279ce8e: mov    rdi,rbx
    0x279ce91: mov    rsi,r14
    0x279ce94: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279ce99: mov    esi,0xfffffffe
    0x279ce9e: mov    rdi,rbx
    0x279cea1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279cea6: mov    esi,0xffffffff
    0x279ceab: mov    rdi,rbx
    0x279ceae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279ceb3: test   eax,eax
    0x279ceb5: je     279cf5b
    0x279cebb: mov    esi,0x1
    0x279cec0: mov    rdi,rbx
    0x279cec3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279cec8: xor    esi,esi
    0x279ceca: mov    edx,0x1
    0x279cecf: mov    rdi,rbx
    0x279ced2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279ced7: mov    rdi,rbx
    0x279ceda: mov    rsi,r14
    0x279cedd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279cee2: lea    rdx,[rip+0x76c424]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279cee9: mov    esi,0xfffffffe
    0x279ceee: mov    rdi,rbx
    0x279cef1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279cef6: xor    esi,esi
    0x279cef8: mov    edx,0x1
    0x279cefd: mov    rdi,rbx
    0x279cf00: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279cf05: lea    rsi,[rip+0x76cb9a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279cf0c: mov    rdi,rbx
    0x279cf0f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279cf14: mov    rdi,rbx
    0x279cf17: mov    esi,r15d
    0x279cf1a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279cf1f: mov    esi,0xfffffffd
    0x279cf24: mov    rdi,rbx
    0x279cf27: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cf2c: mov    esi,0xfffffffe
    0x279cf31: mov    rdi,rbx
    0x279cf34: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279cf39: mov    rdi,rbx
    0x279cf3c: mov    rsi,r14
    0x279cf3f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279cf44: mov    esi,0xfffffffe
    0x279cf49: mov    rdi,rbx
    0x279cf4c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279cf51: mov    rdi,rbx
    0x279cf54: mov    esi,ebp
    0x279cf56: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279cf5b: mov    rdi,rbx
    0x279cf5e: mov    esi,ebp
    0x279cf60: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279cf65: mov    rdi,rbx
    0x279cf68: mov    esi,r15d
    0x279cf6b: add    rsp,0x8
    0x279cf6f: pop    rbx
    0x279cf70: pop    r14
    0x279cf72: pop    r15
    0x279cf74: pop    rbp
    0x279cf75: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279cf7a: mov    rdi,rbx
    0x279cf7d: add    rsp,0x8
    0x279cf81: pop    rbx
    0x279cf82: pop    r14
    0x279cf84: pop    r15
    0x279cf86: pop    rbp
    0x279cf87: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279cd20";
}
// XP2 pending 0x27a96d0
GameCore::Cache::Player::Treasury * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a96d0: push   rbp
    0x27a96d1: push   r15
    0x27a96d3: push   r14
    0x27a96d5: push   r13
    0x27a96d7: push   r12
    0x27a96d9: push   rbx
    0x27a96da: push   rax
    0x27a96db: mov    r14d,edx
    0x27a96de: mov    ebp,esi
    0x27a96e0: mov    rbx,rdi
    0x27a96e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a96e8: mov    r15d,eax
    0x27a96eb: call   1f46260 <GameCore::Cache::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x27a96f0: mov    rdi,rbx
    0x27a96f3: mov    esi,ebp
    0x27a96f5: mov    rdx,rax
    0x27a96f8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a96fd: test   al,al
    0x27a96ff: je     27a974f
    0x27a9701: mov    rdi,rbx
    0x27a9704: mov    esi,ebp
    0x27a9706: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a970b: mov    r13b,0x1
    0x27a970e: cmp    eax,0x5
    0x27a9711: jne    27a978f
    0x27a9713: lea    rdx,[rip+0x75fbf3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a971a: mov    rdi,rbx
    0x27a971d: mov    esi,ebp
    0x27a971f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a9724: mov    esi,0xffffffff
    0x27a9729: mov    rdi,rbx
    0x27a972c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a9731: cmp    eax,0x2
    0x27a9734: jne    27a978f
    0x27a9736: mov    esi,0xffffffff
    0x27a973b: mov    rdi,rbx
    0x27a973e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a9743: mov    r12,rax
    0x27a9746: test   r12,r12
    0x27a9749: sete   r13b
    0x27a974d: jmp    27a9792
    0x27a974f: mov    r13b,0x1
    0x27a9752: xor    r12d,r12d
    0x27a9755: test   r13b,r13b
    0x27a9758: je     27a977d
    0x27a975a: test   r14b,r14b
    0x27a975d: je     27a977d
    0x27a975f: cmp    ebp,0x1
    0x27a9762: jne    27a9775
    0x27a9764: lea    rsi,[rip+0x75fbad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a976b: xor    eax,eax
    0x27a976d: mov    rdi,rbx
    0x27a9770: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a9775: mov    rdi,rbx
    0x27a9778: call   1e4e8a0 <GameCore::Cache::Lua::IPlayerTreasury::HandleMissingInstance(lua_State*)@plt>
    0x27a977d: mov    rax,r12
    0x27a9780: add    rsp,0x8
    0x27a9784: pop    rbx
    0x27a9785: pop    r12
    0x27a9787: pop    r13
    0x27a9789: pop    r14
    0x27a978b: pop    r15
    0x27a978d: pop    rbp
    0x27a978e: ret
    0x27a978f: xor    r12d,r12d
    0x27a9792: mov    rdi,rbx
    0x27a9795: mov    esi,r15d
    0x27a9798: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a979d: test   r13b,r13b
    0x27a97a0: jne    27a975a
    0x27a97a2: jmp    27a977d
    */
    throw "TODO: reconstruct 0x27a96d0";
}
// XP2 pending 0x27a9620
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a9620: lea    rsi,[rip+0x75fccd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a9627: xor    eax,eax
    0x27a9629: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a9620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>
// XP2 pending 0x279dbc0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::Push(lua_State * L, GameCore::Cache::Player::Units * pkType) {
    /* XP2 assembly
    0x279dbc0: push   rbp
    0x279dbc1: push   r15
    0x279dbc3: push   r14
    0x279dbc5: push   rbx
    0x279dbc6: push   rax
    0x279dbc7: mov    r14,rsi
    0x279dbca: mov    rbx,rdi
    0x279dbcd: test   r14,r14
    0x279dbd0: je     279de1a
    0x279dbd6: call   1f84a80 <GameCore::Cache::Lua::IPlayerUnits::GetTypeName()@plt>
    0x279dbdb: mov    rdi,rbx
    0x279dbde: mov    rsi,rax
    0x279dbe1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279dbe6: mov    esi,0xffffffff
    0x279dbeb: mov    rdi,rbx
    0x279dbee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279dbf3: test   eax,eax
    0x279dbf5: je     279dcfd
    0x279dbfb: mov    esi,0x1
    0x279dc00: mov    rdi,rbx
    0x279dc03: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279dc08: xor    esi,esi
    0x279dc0a: xor    edx,edx
    0x279dc0c: mov    rdi,rbx
    0x279dc0f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279dc14: lea    rsi,[rip+0x76be78]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279dc1b: mov    rdi,rbx
    0x279dc1e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dc23: xor    esi,esi
    0x279dc25: xor    edx,edx
    0x279dc27: mov    rdi,rbx
    0x279dc2a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279dc2f: xor    esi,esi
    0x279dc31: xor    edx,edx
    0x279dc33: mov    rdi,rbx
    0x279dc36: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279dc3b: lea    rsi,[rip+0x76be5d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279dc42: mov    rdi,rbx
    0x279dc45: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dc4a: lea    rsi,[rip+0x7c81fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279dc51: mov    rdi,rbx
    0x279dc54: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dc59: mov    esi,0xfffffffd
    0x279dc5e: mov    rdi,rbx
    0x279dc61: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279dc66: mov    esi,0xfffffffe
    0x279dc6b: mov    rdi,rbx
    0x279dc6e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279dc73: mov    esi,0xfffffffd
    0x279dc78: mov    rdi,rbx
    0x279dc7b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279dc80: lea    rsi,[rip+0x7d799d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279dc87: mov    rdi,rbx
    0x279dc8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dc8f: call   1f84a80 <GameCore::Cache::Lua::IPlayerUnits::GetTypeName()@plt>
    0x279dc94: mov    rdi,rbx
    0x279dc97: mov    rsi,rax
    0x279dc9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dc9f: mov    esi,0xfffffffd
    0x279dca4: mov    rdi,rbx
    0x279dca7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279dcac: mov    esi,0xffffffff
    0x279dcb1: mov    rdi,rbx
    0x279dcb4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279dcb9: call   1f84a80 <GameCore::Cache::Lua::IPlayerUnits::GetTypeName()@plt>
    0x279dcbe: mov    rdi,rbx
    0x279dcc1: mov    rsi,rax
    0x279dcc4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279dcc9: mov    rbp,QWORD PTR [rip+0x1373788]        # 3b11458 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::ms_pkInitializer-0xf1838>
    0x279dcd0: cmp    QWORD PTR [rbp+0x0],0x0
    0x279dcd5: jne    279dcdf
    0x279dcd7: mov    rdi,rbx
    0x279dcda: call   1f2bc20 <GameCore::Cache::Lua::IPlayerUnits::Register(lua_State*)@plt>
    0x279dcdf: mov    rbp,QWORD PTR [rbp+0x0]
    0x279dce3: mov    rax,QWORD PTR [rbp+0x0]
    0x279dce7: mov    r15,QWORD PTR [rax]
    0x279dcea: mov    rdi,rbx
    0x279dced: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279dcf2: mov    rdi,rbp
    0x279dcf5: mov    rsi,rbx
    0x279dcf8: mov    edx,eax
    0x279dcfa: call   r15
    0x279dcfd: mov    rdi,rbx
    0x279dd00: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279dd05: mov    r15d,eax
    0x279dd08: lea    rsi,[rip+0x76bd84]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279dd0f: mov    rdi,rbx
    0x279dd12: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dd17: mov    esi,0xfffffffe
    0x279dd1c: mov    rdi,rbx
    0x279dd1f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279dd24: mov    rdi,rbx
    0x279dd27: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279dd2c: mov    ebp,eax
    0x279dd2e: mov    rdi,rbx
    0x279dd31: mov    rsi,r14
    0x279dd34: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279dd39: mov    esi,0xfffffffe
    0x279dd3e: mov    rdi,rbx
    0x279dd41: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279dd46: mov    esi,0xffffffff
    0x279dd4b: mov    rdi,rbx
    0x279dd4e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279dd53: test   eax,eax
    0x279dd55: je     279ddfb
    0x279dd5b: mov    esi,0x1
    0x279dd60: mov    rdi,rbx
    0x279dd63: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279dd68: xor    esi,esi
    0x279dd6a: mov    edx,0x1
    0x279dd6f: mov    rdi,rbx
    0x279dd72: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279dd77: mov    rdi,rbx
    0x279dd7a: mov    rsi,r14
    0x279dd7d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279dd82: lea    rdx,[rip+0x76b584]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279dd89: mov    esi,0xfffffffe
    0x279dd8e: mov    rdi,rbx
    0x279dd91: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279dd96: xor    esi,esi
    0x279dd98: mov    edx,0x1
    0x279dd9d: mov    rdi,rbx
    0x279dda0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279dda5: lea    rsi,[rip+0x76bcfa]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279ddac: mov    rdi,rbx
    0x279ddaf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279ddb4: mov    rdi,rbx
    0x279ddb7: mov    esi,r15d
    0x279ddba: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ddbf: mov    esi,0xfffffffd
    0x279ddc4: mov    rdi,rbx
    0x279ddc7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ddcc: mov    esi,0xfffffffe
    0x279ddd1: mov    rdi,rbx
    0x279ddd4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279ddd9: mov    rdi,rbx
    0x279dddc: mov    rsi,r14
    0x279dddf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279dde4: mov    esi,0xfffffffe
    0x279dde9: mov    rdi,rbx
    0x279ddec: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279ddf1: mov    rdi,rbx
    0x279ddf4: mov    esi,ebp
    0x279ddf6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ddfb: mov    rdi,rbx
    0x279ddfe: mov    esi,ebp
    0x279de00: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279de05: mov    rdi,rbx
    0x279de08: mov    esi,r15d
    0x279de0b: add    rsp,0x8
    0x279de0f: pop    rbx
    0x279de10: pop    r14
    0x279de12: pop    r15
    0x279de14: pop    rbp
    0x279de15: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279de1a: mov    rdi,rbx
    0x279de1d: add    rsp,0x8
    0x279de21: pop    rbx
    0x279de22: pop    r14
    0x279de24: pop    r15
    0x279de26: pop    rbp
    0x279de27: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279dbc0";
}
// XP2 pending 0x27a9da0
GameCore::Cache::Player::Units * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a9da0: push   rbp
    0x27a9da1: push   r15
    0x27a9da3: push   r14
    0x27a9da5: push   r13
    0x27a9da7: push   r12
    0x27a9da9: push   rbx
    0x27a9daa: push   rax
    0x27a9dab: mov    r14d,edx
    0x27a9dae: mov    ebp,esi
    0x27a9db0: mov    rbx,rdi
    0x27a9db3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a9db8: mov    r15d,eax
    0x27a9dbb: call   1f84a80 <GameCore::Cache::Lua::IPlayerUnits::GetTypeName()@plt>
    0x27a9dc0: mov    rdi,rbx
    0x27a9dc3: mov    esi,ebp
    0x27a9dc5: mov    rdx,rax
    0x27a9dc8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a9dcd: test   al,al
    0x27a9dcf: je     27a9e1f
    0x27a9dd1: mov    rdi,rbx
    0x27a9dd4: mov    esi,ebp
    0x27a9dd6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a9ddb: mov    r13b,0x1
    0x27a9dde: cmp    eax,0x5
    0x27a9de1: jne    27a9e5f
    0x27a9de3: lea    rdx,[rip+0x75f523]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a9dea: mov    rdi,rbx
    0x27a9ded: mov    esi,ebp
    0x27a9def: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a9df4: mov    esi,0xffffffff
    0x27a9df9: mov    rdi,rbx
    0x27a9dfc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a9e01: cmp    eax,0x2
    0x27a9e04: jne    27a9e5f
    0x27a9e06: mov    esi,0xffffffff
    0x27a9e0b: mov    rdi,rbx
    0x27a9e0e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a9e13: mov    r12,rax
    0x27a9e16: test   r12,r12
    0x27a9e19: sete   r13b
    0x27a9e1d: jmp    27a9e62
    0x27a9e1f: mov    r13b,0x1
    0x27a9e22: xor    r12d,r12d
    0x27a9e25: test   r13b,r13b
    0x27a9e28: je     27a9e4d
    0x27a9e2a: test   r14b,r14b
    0x27a9e2d: je     27a9e4d
    0x27a9e2f: cmp    ebp,0x1
    0x27a9e32: jne    27a9e45
    0x27a9e34: lea    rsi,[rip+0x75f4dd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a9e3b: xor    eax,eax
    0x27a9e3d: mov    rdi,rbx
    0x27a9e40: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a9e45: mov    rdi,rbx
    0x27a9e48: call   1f77080 <GameCore::Cache::Lua::IPlayerUnits::HandleMissingInstance(lua_State*)@plt>
    0x27a9e4d: mov    rax,r12
    0x27a9e50: add    rsp,0x8
    0x27a9e54: pop    rbx
    0x27a9e55: pop    r12
    0x27a9e57: pop    r13
    0x27a9e59: pop    r14
    0x27a9e5b: pop    r15
    0x27a9e5d: pop    rbp
    0x27a9e5e: ret
    0x27a9e5f: xor    r12d,r12d
    0x27a9e62: mov    rdi,rbx
    0x27a9e65: mov    esi,r15d
    0x27a9e68: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a9e6d: test   r13b,r13b
    0x27a9e70: jne    27a9e2a
    0x27a9e72: jmp    27a9e4d
    */
    throw "TODO: reconstruct 0x27a9da0";
}
// XP2 pending 0x27a9d90
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a9d90: lea    rsi,[rip+0x75f55d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27a9d97: xor    eax,eax
    0x27a9d99: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27a9d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
// XP2 pending 0x27aa4f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State * L, GameCore::Lua::PlayerReference * pkType) {
    /* XP2 assembly
    0x27aa4f0: push   rbp
    0x27aa4f1: push   r15
    0x27aa4f3: push   r14
    0x27aa4f5: push   rbx
    0x27aa4f6: push   rax
    0x27aa4f7: mov    r14,rsi
    0x27aa4fa: mov    rbx,rdi
    0x27aa4fd: test   r14,r14
    0x27aa500: je     27aa74a
    0x27aa506: call   1e45cf0 <GameCore::Cache::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x27aa50b: mov    rdi,rbx
    0x27aa50e: mov    rsi,rax
    0x27aa511: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27aa516: mov    esi,0xffffffff
    0x27aa51b: mov    rdi,rbx
    0x27aa51e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aa523: test   eax,eax
    0x27aa525: je     27aa62d
    0x27aa52b: mov    esi,0x1
    0x27aa530: mov    rdi,rbx
    0x27aa533: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aa538: xor    esi,esi
    0x27aa53a: xor    edx,edx
    0x27aa53c: mov    rdi,rbx
    0x27aa53f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aa544: lea    rsi,[rip+0x75f548]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27aa54b: mov    rdi,rbx
    0x27aa54e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa553: xor    esi,esi
    0x27aa555: xor    edx,edx
    0x27aa557: mov    rdi,rbx
    0x27aa55a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aa55f: xor    esi,esi
    0x27aa561: xor    edx,edx
    0x27aa563: mov    rdi,rbx
    0x27aa566: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aa56b: lea    rsi,[rip+0x75f52d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27aa572: mov    rdi,rbx
    0x27aa575: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa57a: lea    rsi,[rip+0x7bb8cd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27aa581: mov    rdi,rbx
    0x27aa584: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa589: mov    esi,0xfffffffd
    0x27aa58e: mov    rdi,rbx
    0x27aa591: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aa596: mov    esi,0xfffffffe
    0x27aa59b: mov    rdi,rbx
    0x27aa59e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27aa5a3: mov    esi,0xfffffffd
    0x27aa5a8: mov    rdi,rbx
    0x27aa5ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aa5b0: lea    rsi,[rip+0x7cb06d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27aa5b7: mov    rdi,rbx
    0x27aa5ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa5bf: call   1e45cf0 <GameCore::Cache::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x27aa5c4: mov    rdi,rbx
    0x27aa5c7: mov    rsi,rax
    0x27aa5ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa5cf: mov    esi,0xfffffffd
    0x27aa5d4: mov    rdi,rbx
    0x27aa5d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aa5dc: mov    esi,0xffffffff
    0x27aa5e1: mov    rdi,rbx
    0x27aa5e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aa5e9: call   1e45cf0 <GameCore::Cache::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x27aa5ee: mov    rdi,rbx
    0x27aa5f1: mov    rsi,rax
    0x27aa5f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27aa5f9: mov    rbp,QWORD PTR [rip+0x13606f8]        # 3b0acf8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xf7ff8>
    0x27aa600: cmp    QWORD PTR [rbp+0x0],0x0
    0x27aa605: jne    27aa60f
    0x27aa607: mov    rdi,rbx
    0x27aa60a: call   1e1ca90 <GameCore::Cache::Lua::IPlayerVisibility::Register(lua_State*)@plt>
    0x27aa60f: mov    rbp,QWORD PTR [rbp+0x0]
    0x27aa613: mov    rax,QWORD PTR [rbp+0x0]
    0x27aa617: mov    r15,QWORD PTR [rax]
    0x27aa61a: mov    rdi,rbx
    0x27aa61d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aa622: mov    rdi,rbp
    0x27aa625: mov    rsi,rbx
    0x27aa628: mov    edx,eax
    0x27aa62a: call   r15
    0x27aa62d: mov    rdi,rbx
    0x27aa630: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aa635: mov    r15d,eax
    0x27aa638: lea    rsi,[rip+0x75f454]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27aa63f: mov    rdi,rbx
    0x27aa642: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa647: mov    esi,0xfffffffe
    0x27aa64c: mov    rdi,rbx
    0x27aa64f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27aa654: mov    rdi,rbx
    0x27aa657: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aa65c: mov    ebp,eax
    0x27aa65e: mov    rdi,rbx
    0x27aa661: mov    rsi,r14
    0x27aa664: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aa669: mov    esi,0xfffffffe
    0x27aa66e: mov    rdi,rbx
    0x27aa671: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27aa676: mov    esi,0xffffffff
    0x27aa67b: mov    rdi,rbx
    0x27aa67e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aa683: test   eax,eax
    0x27aa685: je     27aa72b
    0x27aa68b: mov    esi,0x1
    0x27aa690: mov    rdi,rbx
    0x27aa693: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aa698: xor    esi,esi
    0x27aa69a: mov    edx,0x1
    0x27aa69f: mov    rdi,rbx
    0x27aa6a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aa6a7: mov    rdi,rbx
    0x27aa6aa: mov    rsi,r14
    0x27aa6ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aa6b2: lea    rdx,[rip+0x75ec54]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27aa6b9: mov    esi,0xfffffffe
    0x27aa6be: mov    rdi,rbx
    0x27aa6c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aa6c6: xor    esi,esi
    0x27aa6c8: mov    edx,0x1
    0x27aa6cd: mov    rdi,rbx
    0x27aa6d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aa6d5: lea    rsi,[rip+0x75f3ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27aa6dc: mov    rdi,rbx
    0x27aa6df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aa6e4: mov    rdi,rbx
    0x27aa6e7: mov    esi,r15d
    0x27aa6ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aa6ef: mov    esi,0xfffffffd
    0x27aa6f4: mov    rdi,rbx
    0x27aa6f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aa6fc: mov    esi,0xfffffffe
    0x27aa701: mov    rdi,rbx
    0x27aa704: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27aa709: mov    rdi,rbx
    0x27aa70c: mov    rsi,r14
    0x27aa70f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aa714: mov    esi,0xfffffffe
    0x27aa719: mov    rdi,rbx
    0x27aa71c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aa721: mov    rdi,rbx
    0x27aa724: mov    esi,ebp
    0x27aa726: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aa72b: mov    rdi,rbx
    0x27aa72e: mov    esi,ebp
    0x27aa730: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27aa735: mov    rdi,rbx
    0x27aa738: mov    esi,r15d
    0x27aa73b: add    rsp,0x8
    0x27aa73f: pop    rbx
    0x27aa740: pop    r14
    0x27aa742: pop    r15
    0x27aa744: pop    rbp
    0x27aa745: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27aa74a: mov    rdi,rbx
    0x27aa74d: add    rsp,0x8
    0x27aa751: pop    rbx
    0x27aa752: pop    r14
    0x27aa754: pop    r15
    0x27aa756: pop    rbp
    0x27aa757: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27aa4f0";
}
// XP2 pending 0x27aa760
GameCore::Lua::PlayerReference * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27aa760: push   rbp
    0x27aa761: push   r15
    0x27aa763: push   r14
    0x27aa765: push   r13
    0x27aa767: push   r12
    0x27aa769: push   rbx
    0x27aa76a: push   rax
    0x27aa76b: mov    r14d,edx
    0x27aa76e: mov    ebp,esi
    0x27aa770: mov    rbx,rdi
    0x27aa773: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aa778: mov    r15d,eax
    0x27aa77b: call   1e45cf0 <GameCore::Cache::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x27aa780: mov    rdi,rbx
    0x27aa783: mov    esi,ebp
    0x27aa785: mov    rdx,rax
    0x27aa788: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27aa78d: test   al,al
    0x27aa78f: je     27aa7df
    0x27aa791: mov    rdi,rbx
    0x27aa794: mov    esi,ebp
    0x27aa796: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27aa79b: mov    r13b,0x1
    0x27aa79e: cmp    eax,0x5
    0x27aa7a1: jne    27aa81f
    0x27aa7a3: lea    rdx,[rip+0x75eb63]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27aa7aa: mov    rdi,rbx
    0x27aa7ad: mov    esi,ebp
    0x27aa7af: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27aa7b4: mov    esi,0xffffffff
    0x27aa7b9: mov    rdi,rbx
    0x27aa7bc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27aa7c1: cmp    eax,0x2
    0x27aa7c4: jne    27aa81f
    0x27aa7c6: mov    esi,0xffffffff
    0x27aa7cb: mov    rdi,rbx
    0x27aa7ce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27aa7d3: mov    r12,rax
    0x27aa7d6: test   r12,r12
    0x27aa7d9: sete   r13b
    0x27aa7dd: jmp    27aa822
    0x27aa7df: mov    r13b,0x1
    0x27aa7e2: xor    r12d,r12d
    0x27aa7e5: test   r13b,r13b
    0x27aa7e8: je     27aa80d
    0x27aa7ea: test   r14b,r14b
    0x27aa7ed: je     27aa80d
    0x27aa7ef: cmp    ebp,0x1
    0x27aa7f2: jne    27aa805
    0x27aa7f4: lea    rsi,[rip+0x75eb1d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27aa7fb: xor    eax,eax
    0x27aa7fd: mov    rdi,rbx
    0x27aa800: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27aa805: mov    rdi,rbx
    0x27aa808: call   1ec21b0 <GameCore::Cache::Lua::IPlayerVisibility::HandleMissingInstance(lua_State*)@plt>
    0x27aa80d: mov    rax,r12
    0x27aa810: add    rsp,0x8
    0x27aa814: pop    rbx
    0x27aa815: pop    r12
    0x27aa817: pop    r13
    0x27aa819: pop    r14
    0x27aa81b: pop    r15
    0x27aa81d: pop    rbp
    0x27aa81e: ret
    0x27aa81f: xor    r12d,r12d
    0x27aa822: mov    rdi,rbx
    0x27aa825: mov    esi,r15d
    0x27aa828: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27aa82d: test   r13b,r13b
    0x27aa830: jne    27aa7ea
    0x27aa832: jmp    27aa80d
    */
    throw "TODO: reconstruct 0x27aa760";
}
// XP2 pending 0x27aa4d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27aa4d0: lea    rsi,[rip+0x75ee1d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27aa4d7: xor    eax,eax
    0x27aa4d9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27aa4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>
// XP2 pending 0x279de30
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::Push(lua_State * L, GameCore::Cache::Player::WMDs * pkType) {
    /* XP2 assembly
    0x279de30: push   rbp
    0x279de31: push   r15
    0x279de33: push   r14
    0x279de35: push   rbx
    0x279de36: push   rax
    0x279de37: mov    r14,rsi
    0x279de3a: mov    rbx,rdi
    0x279de3d: test   r14,r14
    0x279de40: je     279e08a
    0x279de46: call   1ef9310 <GameCore::Cache::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x279de4b: mov    rdi,rbx
    0x279de4e: mov    rsi,rax
    0x279de51: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279de56: mov    esi,0xffffffff
    0x279de5b: mov    rdi,rbx
    0x279de5e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279de63: test   eax,eax
    0x279de65: je     279df6d
    0x279de6b: mov    esi,0x1
    0x279de70: mov    rdi,rbx
    0x279de73: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279de78: xor    esi,esi
    0x279de7a: xor    edx,edx
    0x279de7c: mov    rdi,rbx
    0x279de7f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279de84: lea    rsi,[rip+0x76bc08]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279de8b: mov    rdi,rbx
    0x279de8e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279de93: xor    esi,esi
    0x279de95: xor    edx,edx
    0x279de97: mov    rdi,rbx
    0x279de9a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279de9f: xor    esi,esi
    0x279dea1: xor    edx,edx
    0x279dea3: mov    rdi,rbx
    0x279dea6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279deab: lea    rsi,[rip+0x76bbed]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x279deb2: mov    rdi,rbx
    0x279deb5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279deba: lea    rsi,[rip+0x7c7f8d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x279dec1: mov    rdi,rbx
    0x279dec4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279dec9: mov    esi,0xfffffffd
    0x279dece: mov    rdi,rbx
    0x279ded1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279ded6: mov    esi,0xfffffffe
    0x279dedb: mov    rdi,rbx
    0x279dede: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279dee3: mov    esi,0xfffffffd
    0x279dee8: mov    rdi,rbx
    0x279deeb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279def0: lea    rsi,[rip+0x7d772d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x279def7: mov    rdi,rbx
    0x279defa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279deff: call   1ef9310 <GameCore::Cache::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x279df04: mov    rdi,rbx
    0x279df07: mov    rsi,rax
    0x279df0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279df0f: mov    esi,0xfffffffd
    0x279df14: mov    rdi,rbx
    0x279df17: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279df1c: mov    esi,0xffffffff
    0x279df21: mov    rdi,rbx
    0x279df24: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279df29: call   1ef9310 <GameCore::Cache::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x279df2e: mov    rdi,rbx
    0x279df31: mov    rsi,rax
    0x279df34: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279df39: mov    rbp,QWORD PTR [rip+0x1381f50]        # 3b1fe90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::ms_pkInitializer-0xe2e10>
    0x279df40: cmp    QWORD PTR [rbp+0x0],0x0
    0x279df45: jne    279df4f
    0x279df47: mov    rdi,rbx
    0x279df4a: call   1fa50a0 <GameCore::Cache::Lua::IPlayerWMDs::Register(lua_State*)@plt>
    0x279df4f: mov    rbp,QWORD PTR [rbp+0x0]
    0x279df53: mov    rax,QWORD PTR [rbp+0x0]
    0x279df57: mov    r15,QWORD PTR [rax]
    0x279df5a: mov    rdi,rbx
    0x279df5d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279df62: mov    rdi,rbp
    0x279df65: mov    rsi,rbx
    0x279df68: mov    edx,eax
    0x279df6a: call   r15
    0x279df6d: mov    rdi,rbx
    0x279df70: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279df75: mov    r15d,eax
    0x279df78: lea    rsi,[rip+0x76bb14]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x279df7f: mov    rdi,rbx
    0x279df82: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279df87: mov    esi,0xfffffffe
    0x279df8c: mov    rdi,rbx
    0x279df8f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279df94: mov    rdi,rbx
    0x279df97: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279df9c: mov    ebp,eax
    0x279df9e: mov    rdi,rbx
    0x279dfa1: mov    rsi,r14
    0x279dfa4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279dfa9: mov    esi,0xfffffffe
    0x279dfae: mov    rdi,rbx
    0x279dfb1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x279dfb6: mov    esi,0xffffffff
    0x279dfbb: mov    rdi,rbx
    0x279dfbe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279dfc3: test   eax,eax
    0x279dfc5: je     279e06b
    0x279dfcb: mov    esi,0x1
    0x279dfd0: mov    rdi,rbx
    0x279dfd3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279dfd8: xor    esi,esi
    0x279dfda: mov    edx,0x1
    0x279dfdf: mov    rdi,rbx
    0x279dfe2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279dfe7: mov    rdi,rbx
    0x279dfea: mov    rsi,r14
    0x279dfed: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279dff2: lea    rdx,[rip+0x76b314]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x279dff9: mov    esi,0xfffffffe
    0x279dffe: mov    rdi,rbx
    0x279e001: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279e006: xor    esi,esi
    0x279e008: mov    edx,0x1
    0x279e00d: mov    rdi,rbx
    0x279e010: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279e015: lea    rsi,[rip+0x76ba8a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x279e01c: mov    rdi,rbx
    0x279e01f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279e024: mov    rdi,rbx
    0x279e027: mov    esi,r15d
    0x279e02a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e02f: mov    esi,0xfffffffd
    0x279e034: mov    rdi,rbx
    0x279e037: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e03c: mov    esi,0xfffffffe
    0x279e041: mov    rdi,rbx
    0x279e044: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x279e049: mov    rdi,rbx
    0x279e04c: mov    rsi,r14
    0x279e04f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x279e054: mov    esi,0xfffffffe
    0x279e059: mov    rdi,rbx
    0x279e05c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279e061: mov    rdi,rbx
    0x279e064: mov    esi,ebp
    0x279e066: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x279e06b: mov    rdi,rbx
    0x279e06e: mov    esi,ebp
    0x279e070: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279e075: mov    rdi,rbx
    0x279e078: mov    esi,r15d
    0x279e07b: add    rsp,0x8
    0x279e07f: pop    rbx
    0x279e080: pop    r14
    0x279e082: pop    r15
    0x279e084: pop    rbp
    0x279e085: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x279e08a: mov    rdi,rbx
    0x279e08d: add    rsp,0x8
    0x279e091: pop    rbx
    0x279e092: pop    r14
    0x279e094: pop    r15
    0x279e096: pop    rbp
    0x279e097: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279de30";
}
// XP2 pending 0x27aad40
GameCore::Cache::Player::WMDs * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27aad40: push   rbp
    0x27aad41: push   r15
    0x27aad43: push   r14
    0x27aad45: push   r13
    0x27aad47: push   r12
    0x27aad49: push   rbx
    0x27aad4a: push   rax
    0x27aad4b: mov    r14d,edx
    0x27aad4e: mov    ebp,esi
    0x27aad50: mov    rbx,rdi
    0x27aad53: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aad58: mov    r15d,eax
    0x27aad5b: call   1ef9310 <GameCore::Cache::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x27aad60: mov    rdi,rbx
    0x27aad63: mov    esi,ebp
    0x27aad65: mov    rdx,rax
    0x27aad68: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27aad6d: test   al,al
    0x27aad6f: je     27aadbf
    0x27aad71: mov    rdi,rbx
    0x27aad74: mov    esi,ebp
    0x27aad76: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27aad7b: mov    r13b,0x1
    0x27aad7e: cmp    eax,0x5
    0x27aad81: jne    27aadff
    0x27aad83: lea    rdx,[rip+0x75e583]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27aad8a: mov    rdi,rbx
    0x27aad8d: mov    esi,ebp
    0x27aad8f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27aad94: mov    esi,0xffffffff
    0x27aad99: mov    rdi,rbx
    0x27aad9c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27aada1: cmp    eax,0x2
    0x27aada4: jne    27aadff
    0x27aada6: mov    esi,0xffffffff
    0x27aadab: mov    rdi,rbx
    0x27aadae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27aadb3: mov    r12,rax
    0x27aadb6: test   r12,r12
    0x27aadb9: sete   r13b
    0x27aadbd: jmp    27aae02
    0x27aadbf: mov    r13b,0x1
    0x27aadc2: xor    r12d,r12d
    0x27aadc5: test   r13b,r13b
    0x27aadc8: je     27aaded
    0x27aadca: test   r14b,r14b
    0x27aadcd: je     27aaded
    0x27aadcf: cmp    ebp,0x1
    0x27aadd2: jne    27aade5
    0x27aadd4: lea    rsi,[rip+0x75e53d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27aaddb: xor    eax,eax
    0x27aaddd: mov    rdi,rbx
    0x27aade0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27aade5: mov    rdi,rbx
    0x27aade8: call   1f77370 <GameCore::Cache::Lua::IPlayerWMDs::HandleMissingInstance(lua_State*)@plt>
    0x27aaded: mov    rax,r12
    0x27aadf0: add    rsp,0x8
    0x27aadf4: pop    rbx
    0x27aadf5: pop    r12
    0x27aadf7: pop    r13
    0x27aadf9: pop    r14
    0x27aadfb: pop    r15
    0x27aadfd: pop    rbp
    0x27aadfe: ret
    0x27aadff: xor    r12d,r12d
    0x27aae02: mov    rdi,rbx
    0x27aae05: mov    esi,r15d
    0x27aae08: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27aae0d: test   r13b,r13b
    0x27aae10: jne    27aadca
    0x27aae12: jmp    27aaded
    */
    throw "TODO: reconstruct 0x27aad40";
}
// XP2 pending 0x27aad30
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27aad30: lea    rsi,[rip+0x75e5bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27aad37: xor    eax,eax
    0x27aad39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27aad30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>
// XP2 pending 0x2788d50
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::Push(lua_State * L, GameCore::Cache::Quests::Manager * pkType) {
    /* XP2 assembly
    0x2788d50: push   rbp
    0x2788d51: push   r15
    0x2788d53: push   r14
    0x2788d55: push   rbx
    0x2788d56: push   rax
    0x2788d57: mov    r14,rsi
    0x2788d5a: mov    rbx,rdi
    0x2788d5d: test   r14,r14
    0x2788d60: je     2788faa
    0x2788d66: call   1e1fb10 <GameCore::Cache::Lua::IQuestsManager::GetTypeName()@plt>
    0x2788d6b: mov    rdi,rbx
    0x2788d6e: mov    rsi,rax
    0x2788d71: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2788d76: mov    esi,0xffffffff
    0x2788d7b: mov    rdi,rbx
    0x2788d7e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2788d83: test   eax,eax
    0x2788d85: je     2788e8d
    0x2788d8b: mov    esi,0x1
    0x2788d90: mov    rdi,rbx
    0x2788d93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2788d98: xor    esi,esi
    0x2788d9a: xor    edx,edx
    0x2788d9c: mov    rdi,rbx
    0x2788d9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788da4: lea    rsi,[rip+0x780ce8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2788dab: mov    rdi,rbx
    0x2788dae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788db3: xor    esi,esi
    0x2788db5: xor    edx,edx
    0x2788db7: mov    rdi,rbx
    0x2788dba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788dbf: xor    esi,esi
    0x2788dc1: xor    edx,edx
    0x2788dc3: mov    rdi,rbx
    0x2788dc6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788dcb: lea    rsi,[rip+0x780ccd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2788dd2: mov    rdi,rbx
    0x2788dd5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788dda: lea    rsi,[rip+0x7dd06d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2788de1: mov    rdi,rbx
    0x2788de4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788de9: mov    esi,0xfffffffd
    0x2788dee: mov    rdi,rbx
    0x2788df1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788df6: mov    esi,0xfffffffe
    0x2788dfb: mov    rdi,rbx
    0x2788dfe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2788e03: mov    esi,0xfffffffd
    0x2788e08: mov    rdi,rbx
    0x2788e0b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788e10: lea    rsi,[rip+0x7ec80d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2788e17: mov    rdi,rbx
    0x2788e1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788e1f: call   1e1fb10 <GameCore::Cache::Lua::IQuestsManager::GetTypeName()@plt>
    0x2788e24: mov    rdi,rbx
    0x2788e27: mov    rsi,rax
    0x2788e2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788e2f: mov    esi,0xfffffffd
    0x2788e34: mov    rdi,rbx
    0x2788e37: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788e3c: mov    esi,0xffffffff
    0x2788e41: mov    rdi,rbx
    0x2788e44: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788e49: call   1e1fb10 <GameCore::Cache::Lua::IQuestsManager::GetTypeName()@plt>
    0x2788e4e: mov    rdi,rbx
    0x2788e51: mov    rsi,rax
    0x2788e54: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2788e59: mov    rbp,QWORD PTR [rip+0x1385028]        # 3b0de88 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::ms_pkInitializer-0xf4c78>
    0x2788e60: cmp    QWORD PTR [rbp+0x0],0x0
    0x2788e65: jne    2788e6f
    0x2788e67: mov    rdi,rbx
    0x2788e6a: call   1ea2e60 <GameCore::Cache::Lua::IQuestsManager::Register(lua_State*)@plt>
    0x2788e6f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2788e73: mov    rax,QWORD PTR [rbp+0x0]
    0x2788e77: mov    r15,QWORD PTR [rax]
    0x2788e7a: mov    rdi,rbx
    0x2788e7d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788e82: mov    rdi,rbp
    0x2788e85: mov    rsi,rbx
    0x2788e88: mov    edx,eax
    0x2788e8a: call   r15
    0x2788e8d: mov    rdi,rbx
    0x2788e90: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788e95: mov    r15d,eax
    0x2788e98: lea    rsi,[rip+0x780bf4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2788e9f: mov    rdi,rbx
    0x2788ea2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788ea7: mov    esi,0xfffffffe
    0x2788eac: mov    rdi,rbx
    0x2788eaf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2788eb4: mov    rdi,rbx
    0x2788eb7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788ebc: mov    ebp,eax
    0x2788ebe: mov    rdi,rbx
    0x2788ec1: mov    rsi,r14
    0x2788ec4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788ec9: mov    esi,0xfffffffe
    0x2788ece: mov    rdi,rbx
    0x2788ed1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2788ed6: mov    esi,0xffffffff
    0x2788edb: mov    rdi,rbx
    0x2788ede: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2788ee3: test   eax,eax
    0x2788ee5: je     2788f8b
    0x2788eeb: mov    esi,0x1
    0x2788ef0: mov    rdi,rbx
    0x2788ef3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2788ef8: xor    esi,esi
    0x2788efa: mov    edx,0x1
    0x2788eff: mov    rdi,rbx
    0x2788f02: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788f07: mov    rdi,rbx
    0x2788f0a: mov    rsi,r14
    0x2788f0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788f12: lea    rdx,[rip+0x7803f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2788f19: mov    esi,0xfffffffe
    0x2788f1e: mov    rdi,rbx
    0x2788f21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2788f26: xor    esi,esi
    0x2788f28: mov    edx,0x1
    0x2788f2d: mov    rdi,rbx
    0x2788f30: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788f35: lea    rsi,[rip+0x780b6a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2788f3c: mov    rdi,rbx
    0x2788f3f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788f44: mov    rdi,rbx
    0x2788f47: mov    esi,r15d
    0x2788f4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788f4f: mov    esi,0xfffffffd
    0x2788f54: mov    rdi,rbx
    0x2788f57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788f5c: mov    esi,0xfffffffe
    0x2788f61: mov    rdi,rbx
    0x2788f64: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2788f69: mov    rdi,rbx
    0x2788f6c: mov    rsi,r14
    0x2788f6f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788f74: mov    esi,0xfffffffe
    0x2788f79: mov    rdi,rbx
    0x2788f7c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788f81: mov    rdi,rbx
    0x2788f84: mov    esi,ebp
    0x2788f86: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788f8b: mov    rdi,rbx
    0x2788f8e: mov    esi,ebp
    0x2788f90: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2788f95: mov    rdi,rbx
    0x2788f98: mov    esi,r15d
    0x2788f9b: add    rsp,0x8
    0x2788f9f: pop    rbx
    0x2788fa0: pop    r14
    0x2788fa2: pop    r15
    0x2788fa4: pop    rbp
    0x2788fa5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2788faa: mov    rdi,rbx
    0x2788fad: add    rsp,0x8
    0x2788fb1: pop    rbx
    0x2788fb2: pop    r14
    0x2788fb4: pop    r15
    0x2788fb6: pop    rbp
    0x2788fb7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2788d50";
}
// XP2 pending 0x27ab1a0
GameCore::Cache::Quests::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27ab1a0: push   rbp
    0x27ab1a1: push   r15
    0x27ab1a3: push   r14
    0x27ab1a5: push   r13
    0x27ab1a7: push   r12
    0x27ab1a9: push   rbx
    0x27ab1aa: push   rax
    0x27ab1ab: mov    r14d,edx
    0x27ab1ae: mov    ebp,esi
    0x27ab1b0: mov    rbx,rdi
    0x27ab1b3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ab1b8: mov    r15d,eax
    0x27ab1bb: call   1e1fb10 <GameCore::Cache::Lua::IQuestsManager::GetTypeName()@plt>
    0x27ab1c0: mov    rdi,rbx
    0x27ab1c3: mov    esi,ebp
    0x27ab1c5: mov    rdx,rax
    0x27ab1c8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27ab1cd: test   al,al
    0x27ab1cf: je     27ab21f
    0x27ab1d1: mov    rdi,rbx
    0x27ab1d4: mov    esi,ebp
    0x27ab1d6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27ab1db: mov    r13b,0x1
    0x27ab1de: cmp    eax,0x5
    0x27ab1e1: jne    27ab25f
    0x27ab1e3: lea    rdx,[rip+0x75e123]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27ab1ea: mov    rdi,rbx
    0x27ab1ed: mov    esi,ebp
    0x27ab1ef: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27ab1f4: mov    esi,0xffffffff
    0x27ab1f9: mov    rdi,rbx
    0x27ab1fc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27ab201: cmp    eax,0x2
    0x27ab204: jne    27ab25f
    0x27ab206: mov    esi,0xffffffff
    0x27ab20b: mov    rdi,rbx
    0x27ab20e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27ab213: mov    r12,rax
    0x27ab216: test   r12,r12
    0x27ab219: sete   r13b
    0x27ab21d: jmp    27ab262
    0x27ab21f: mov    r13b,0x1
    0x27ab222: xor    r12d,r12d
    0x27ab225: test   r13b,r13b
    0x27ab228: je     27ab24d
    0x27ab22a: test   r14b,r14b
    0x27ab22d: je     27ab24d
    0x27ab22f: cmp    ebp,0x1
    0x27ab232: jne    27ab245
    0x27ab234: lea    rsi,[rip+0x75e0dd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27ab23b: xor    eax,eax
    0x27ab23d: mov    rdi,rbx
    0x27ab240: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27ab245: mov    rdi,rbx
    0x27ab248: call   1f034b0 <GameCore::Cache::Lua::IQuestsManager::HandleMissingInstance(lua_State*)@plt>
    0x27ab24d: mov    rax,r12
    0x27ab250: add    rsp,0x8
    0x27ab254: pop    rbx
    0x27ab255: pop    r12
    0x27ab257: pop    r13
    0x27ab259: pop    r14
    0x27ab25b: pop    r15
    0x27ab25d: pop    rbp
    0x27ab25e: ret
    0x27ab25f: xor    r12d,r12d
    0x27ab262: mov    rdi,rbx
    0x27ab265: mov    esi,r15d
    0x27ab268: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27ab26d: test   r13b,r13b
    0x27ab270: jne    27ab22a
    0x27ab272: jmp    27ab24d
    */
    throw "TODO: reconstruct 0x27ab1a0";
}
// XP2 pending 0x27ab320
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27ab320: mov    eax,0x2
    0x27ab325: ret
    */
    throw "TODO: reconstruct 0x27ab320";
}
// XP2 pending 0x27ab180
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ab180: lea    rsi,[rip+0x75e16d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27ab187: xor    eax,eax
    0x27ab189: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27ab180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>
// XP2 pending 0x2788850
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::Push(lua_State * L, GameCore::Cache::Trade::Manager * pkType) {
    /* XP2 assembly
    0x2788850: push   rbp
    0x2788851: push   r15
    0x2788853: push   r14
    0x2788855: push   rbx
    0x2788856: push   rax
    0x2788857: mov    r14,rsi
    0x278885a: mov    rbx,rdi
    0x278885d: test   r14,r14
    0x2788860: je     2788aaa
    0x2788866: call   1f701a0 <GameCore::Cache::Lua::ITradeManager::GetTypeName()@plt>
    0x278886b: mov    rdi,rbx
    0x278886e: mov    rsi,rax
    0x2788871: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2788876: mov    esi,0xffffffff
    0x278887b: mov    rdi,rbx
    0x278887e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2788883: test   eax,eax
    0x2788885: je     278898d
    0x278888b: mov    esi,0x1
    0x2788890: mov    rdi,rbx
    0x2788893: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2788898: xor    esi,esi
    0x278889a: xor    edx,edx
    0x278889c: mov    rdi,rbx
    0x278889f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27888a4: lea    rsi,[rip+0x7811e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27888ab: mov    rdi,rbx
    0x27888ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27888b3: xor    esi,esi
    0x27888b5: xor    edx,edx
    0x27888b7: mov    rdi,rbx
    0x27888ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27888bf: xor    esi,esi
    0x27888c1: xor    edx,edx
    0x27888c3: mov    rdi,rbx
    0x27888c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27888cb: lea    rsi,[rip+0x7811cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27888d2: mov    rdi,rbx
    0x27888d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27888da: lea    rsi,[rip+0x7dd56d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27888e1: mov    rdi,rbx
    0x27888e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27888e9: mov    esi,0xfffffffd
    0x27888ee: mov    rdi,rbx
    0x27888f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27888f6: mov    esi,0xfffffffe
    0x27888fb: mov    rdi,rbx
    0x27888fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2788903: mov    esi,0xfffffffd
    0x2788908: mov    rdi,rbx
    0x278890b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788910: lea    rsi,[rip+0x7ecd0d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2788917: mov    rdi,rbx
    0x278891a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278891f: call   1f701a0 <GameCore::Cache::Lua::ITradeManager::GetTypeName()@plt>
    0x2788924: mov    rdi,rbx
    0x2788927: mov    rsi,rax
    0x278892a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278892f: mov    esi,0xfffffffd
    0x2788934: mov    rdi,rbx
    0x2788937: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278893c: mov    esi,0xffffffff
    0x2788941: mov    rdi,rbx
    0x2788944: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788949: call   1f701a0 <GameCore::Cache::Lua::ITradeManager::GetTypeName()@plt>
    0x278894e: mov    rdi,rbx
    0x2788951: mov    rsi,rax
    0x2788954: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2788959: mov    rbp,QWORD PTR [rip+0x1383758]        # 3b0c0b8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::ms_pkInitializer-0xf6a28>
    0x2788960: cmp    QWORD PTR [rbp+0x0],0x0
    0x2788965: jne    278896f
    0x2788967: mov    rdi,rbx
    0x278896a: call   1eaa6b0 <GameCore::Cache::Lua::ITradeManager::Register(lua_State*)@plt>
    0x278896f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2788973: mov    rax,QWORD PTR [rbp+0x0]
    0x2788977: mov    r15,QWORD PTR [rax]
    0x278897a: mov    rdi,rbx
    0x278897d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788982: mov    rdi,rbp
    0x2788985: mov    rsi,rbx
    0x2788988: mov    edx,eax
    0x278898a: call   r15
    0x278898d: mov    rdi,rbx
    0x2788990: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788995: mov    r15d,eax
    0x2788998: lea    rsi,[rip+0x7810f4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278899f: mov    rdi,rbx
    0x27889a2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27889a7: mov    esi,0xfffffffe
    0x27889ac: mov    rdi,rbx
    0x27889af: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27889b4: mov    rdi,rbx
    0x27889b7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27889bc: mov    ebp,eax
    0x27889be: mov    rdi,rbx
    0x27889c1: mov    rsi,r14
    0x27889c4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27889c9: mov    esi,0xfffffffe
    0x27889ce: mov    rdi,rbx
    0x27889d1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27889d6: mov    esi,0xffffffff
    0x27889db: mov    rdi,rbx
    0x27889de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27889e3: test   eax,eax
    0x27889e5: je     2788a8b
    0x27889eb: mov    esi,0x1
    0x27889f0: mov    rdi,rbx
    0x27889f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27889f8: xor    esi,esi
    0x27889fa: mov    edx,0x1
    0x27889ff: mov    rdi,rbx
    0x2788a02: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788a07: mov    rdi,rbx
    0x2788a0a: mov    rsi,r14
    0x2788a0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788a12: lea    rdx,[rip+0x7808f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2788a19: mov    esi,0xfffffffe
    0x2788a1e: mov    rdi,rbx
    0x2788a21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2788a26: xor    esi,esi
    0x2788a28: mov    edx,0x1
    0x2788a2d: mov    rdi,rbx
    0x2788a30: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2788a35: lea    rsi,[rip+0x78106a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2788a3c: mov    rdi,rbx
    0x2788a3f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788a44: mov    rdi,rbx
    0x2788a47: mov    esi,r15d
    0x2788a4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788a4f: mov    esi,0xfffffffd
    0x2788a54: mov    rdi,rbx
    0x2788a57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788a5c: mov    esi,0xfffffffe
    0x2788a61: mov    rdi,rbx
    0x2788a64: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2788a69: mov    rdi,rbx
    0x2788a6c: mov    rsi,r14
    0x2788a6f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2788a74: mov    esi,0xfffffffe
    0x2788a79: mov    rdi,rbx
    0x2788a7c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2788a81: mov    rdi,rbx
    0x2788a84: mov    esi,ebp
    0x2788a86: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2788a8b: mov    rdi,rbx
    0x2788a8e: mov    esi,ebp
    0x2788a90: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2788a95: mov    rdi,rbx
    0x2788a98: mov    esi,r15d
    0x2788a9b: add    rsp,0x8
    0x2788a9f: pop    rbx
    0x2788aa0: pop    r14
    0x2788aa2: pop    r15
    0x2788aa4: pop    rbp
    0x2788aa5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2788aaa: mov    rdi,rbx
    0x2788aad: add    rsp,0x8
    0x2788ab1: pop    rbx
    0x2788ab2: pop    r14
    0x2788ab4: pop    r15
    0x2788ab6: pop    rbp
    0x2788ab7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2788850";
}
// XP2 pending 0x27ac690
GameCore::Cache::Trade::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27ac690: push   rbp
    0x27ac691: push   r15
    0x27ac693: push   r14
    0x27ac695: push   r13
    0x27ac697: push   r12
    0x27ac699: push   rbx
    0x27ac69a: push   rax
    0x27ac69b: mov    r14d,edx
    0x27ac69e: mov    ebp,esi
    0x27ac6a0: mov    rbx,rdi
    0x27ac6a3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ac6a8: mov    r15d,eax
    0x27ac6ab: call   1f701a0 <GameCore::Cache::Lua::ITradeManager::GetTypeName()@plt>
    0x27ac6b0: mov    rdi,rbx
    0x27ac6b3: mov    esi,ebp
    0x27ac6b5: mov    rdx,rax
    0x27ac6b8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27ac6bd: test   al,al
    0x27ac6bf: je     27ac70f
    0x27ac6c1: mov    rdi,rbx
    0x27ac6c4: mov    esi,ebp
    0x27ac6c6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27ac6cb: mov    r13b,0x1
    0x27ac6ce: cmp    eax,0x5
    0x27ac6d1: jne    27ac74f
    0x27ac6d3: lea    rdx,[rip+0x75cc33]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27ac6da: mov    rdi,rbx
    0x27ac6dd: mov    esi,ebp
    0x27ac6df: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27ac6e4: mov    esi,0xffffffff
    0x27ac6e9: mov    rdi,rbx
    0x27ac6ec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27ac6f1: cmp    eax,0x2
    0x27ac6f4: jne    27ac74f
    0x27ac6f6: mov    esi,0xffffffff
    0x27ac6fb: mov    rdi,rbx
    0x27ac6fe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27ac703: mov    r12,rax
    0x27ac706: test   r12,r12
    0x27ac709: sete   r13b
    0x27ac70d: jmp    27ac752
    0x27ac70f: mov    r13b,0x1
    0x27ac712: xor    r12d,r12d
    0x27ac715: test   r13b,r13b
    0x27ac718: je     27ac73d
    0x27ac71a: test   r14b,r14b
    0x27ac71d: je     27ac73d
    0x27ac71f: cmp    ebp,0x1
    0x27ac722: jne    27ac735
    0x27ac724: lea    rsi,[rip+0x75cbed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27ac72b: xor    eax,eax
    0x27ac72d: mov    rdi,rbx
    0x27ac730: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27ac735: mov    rdi,rbx
    0x27ac738: call   1e5db90 <GameCore::Cache::Lua::ITradeManager::HandleMissingInstance(lua_State*)@plt>
    0x27ac73d: mov    rax,r12
    0x27ac740: add    rsp,0x8
    0x27ac744: pop    rbx
    0x27ac745: pop    r12
    0x27ac747: pop    r13
    0x27ac749: pop    r14
    0x27ac74b: pop    r15
    0x27ac74d: pop    rbp
    0x27ac74e: ret
    0x27ac74f: xor    r12d,r12d
    0x27ac752: mov    rdi,rbx
    0x27ac755: mov    esi,r15d
    0x27ac758: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27ac75d: test   r13b,r13b
    0x27ac760: jne    27ac71a
    0x27ac762: jmp    27ac73d
    */
    throw "TODO: reconstruct 0x27ac690";
}
// XP2 pending 0x27ac970
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27ac970: mov    eax,0x2
    0x27ac975: ret
    */
    throw "TODO: reconstruct 0x27ac970";
}
// XP2 pending 0x27ac5b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ac5b0: lea    rsi,[rip+0x75cd3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27ac5b7: xor    eax,eax
    0x27ac5b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27ac5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>
// XP2 pending 0x276f720
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State * L, GameCore::Cache::Unit::Instance * pkType) {
    /* XP2 assembly
    0x276f720: push   rbp
    0x276f721: push   r15
    0x276f723: push   r14
    0x276f725: push   rbx
    0x276f726: push   rax
    0x276f727: mov    r14,rsi
    0x276f72a: mov    rbx,rdi
    0x276f72d: test   r14,r14
    0x276f730: je     276f97a
    0x276f736: call   1e94240 <GameCore::Cache::Lua::IUnit::GetTypeName()@plt>
    0x276f73b: mov    rdi,rbx
    0x276f73e: mov    rsi,rax
    0x276f741: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x276f746: mov    esi,0xffffffff
    0x276f74b: mov    rdi,rbx
    0x276f74e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x276f753: test   eax,eax
    0x276f755: je     276f85d
    0x276f75b: mov    esi,0x1
    0x276f760: mov    rdi,rbx
    0x276f763: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x276f768: xor    esi,esi
    0x276f76a: xor    edx,edx
    0x276f76c: mov    rdi,rbx
    0x276f76f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f774: lea    rsi,[rip+0x79a318]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x276f77b: mov    rdi,rbx
    0x276f77e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f783: xor    esi,esi
    0x276f785: xor    edx,edx
    0x276f787: mov    rdi,rbx
    0x276f78a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f78f: xor    esi,esi
    0x276f791: xor    edx,edx
    0x276f793: mov    rdi,rbx
    0x276f796: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f79b: lea    rsi,[rip+0x79a2fd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x276f7a2: mov    rdi,rbx
    0x276f7a5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f7aa: lea    rsi,[rip+0x7f669d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x276f7b1: mov    rdi,rbx
    0x276f7b4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f7b9: mov    esi,0xfffffffd
    0x276f7be: mov    rdi,rbx
    0x276f7c1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x276f7c6: mov    esi,0xfffffffe
    0x276f7cb: mov    rdi,rbx
    0x276f7ce: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x276f7d3: mov    esi,0xfffffffd
    0x276f7d8: mov    rdi,rbx
    0x276f7db: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x276f7e0: lea    rsi,[rip+0x805e3d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x276f7e7: mov    rdi,rbx
    0x276f7ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f7ef: call   1e94240 <GameCore::Cache::Lua::IUnit::GetTypeName()@plt>
    0x276f7f4: mov    rdi,rbx
    0x276f7f7: mov    rsi,rax
    0x276f7fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f7ff: mov    esi,0xfffffffd
    0x276f804: mov    rdi,rbx
    0x276f807: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x276f80c: mov    esi,0xffffffff
    0x276f811: mov    rdi,rbx
    0x276f814: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x276f819: call   1e94240 <GameCore::Cache::Lua::IUnit::GetTypeName()@plt>
    0x276f81e: mov    rdi,rbx
    0x276f821: mov    rsi,rax
    0x276f824: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x276f829: mov    rbp,QWORD PTR [rip+0x1396a78]        # 3b062a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::ms_pkInitializer-0xfc698>
    0x276f830: cmp    QWORD PTR [rbp+0x0],0x0
    0x276f835: jne    276f83f
    0x276f837: mov    rdi,rbx
    0x276f83a: call   1e15820 <GameCore::Cache::Lua::IUnit::Register(lua_State*)@plt>
    0x276f83f: mov    rbp,QWORD PTR [rbp+0x0]
    0x276f843: mov    rax,QWORD PTR [rbp+0x0]
    0x276f847: mov    r15,QWORD PTR [rax]
    0x276f84a: mov    rdi,rbx
    0x276f84d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276f852: mov    rdi,rbp
    0x276f855: mov    rsi,rbx
    0x276f858: mov    edx,eax
    0x276f85a: call   r15
    0x276f85d: mov    rdi,rbx
    0x276f860: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276f865: mov    r15d,eax
    0x276f868: lea    rsi,[rip+0x79a224]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x276f86f: mov    rdi,rbx
    0x276f872: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f877: mov    esi,0xfffffffe
    0x276f87c: mov    rdi,rbx
    0x276f87f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x276f884: mov    rdi,rbx
    0x276f887: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x276f88c: mov    ebp,eax
    0x276f88e: mov    rdi,rbx
    0x276f891: mov    rsi,r14
    0x276f894: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x276f899: mov    esi,0xfffffffe
    0x276f89e: mov    rdi,rbx
    0x276f8a1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x276f8a6: mov    esi,0xffffffff
    0x276f8ab: mov    rdi,rbx
    0x276f8ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x276f8b3: test   eax,eax
    0x276f8b5: je     276f95b
    0x276f8bb: mov    esi,0x1
    0x276f8c0: mov    rdi,rbx
    0x276f8c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x276f8c8: xor    esi,esi
    0x276f8ca: mov    edx,0x1
    0x276f8cf: mov    rdi,rbx
    0x276f8d2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f8d7: mov    rdi,rbx
    0x276f8da: mov    rsi,r14
    0x276f8dd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x276f8e2: lea    rdx,[rip+0x799a24]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x276f8e9: mov    esi,0xfffffffe
    0x276f8ee: mov    rdi,rbx
    0x276f8f1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276f8f6: xor    esi,esi
    0x276f8f8: mov    edx,0x1
    0x276f8fd: mov    rdi,rbx
    0x276f900: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f905: lea    rsi,[rip+0x79a19a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x276f90c: mov    rdi,rbx
    0x276f90f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f914: mov    rdi,rbx
    0x276f917: mov    esi,r15d
    0x276f91a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x276f91f: mov    esi,0xfffffffd
    0x276f924: mov    rdi,rbx
    0x276f927: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x276f92c: mov    esi,0xfffffffe
    0x276f931: mov    rdi,rbx
    0x276f934: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x276f939: mov    rdi,rbx
    0x276f93c: mov    rsi,r14
    0x276f93f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x276f944: mov    esi,0xfffffffe
    0x276f949: mov    rdi,rbx
    0x276f94c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x276f951: mov    rdi,rbx
    0x276f954: mov    esi,ebp
    0x276f956: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x276f95b: mov    rdi,rbx
    0x276f95e: mov    esi,ebp
    0x276f960: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x276f965: mov    rdi,rbx
    0x276f968: mov    esi,r15d
    0x276f96b: add    rsp,0x8
    0x276f96f: pop    rbx
    0x276f970: pop    r14
    0x276f972: pop    r15
    0x276f974: pop    rbp
    0x276f975: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x276f97a: mov    rdi,rbx
    0x276f97d: add    rsp,0x8
    0x276f981: pop    rbx
    0x276f982: pop    r14
    0x276f984: pop    r15
    0x276f986: pop    rbp
    0x276f987: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x276f720";
}
// XP2 pending 0x278a5c0
GameCore::Cache::Unit::Instance * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278a5c0: push   rbp
    0x278a5c1: push   r15
    0x278a5c3: push   r14
    0x278a5c5: push   r13
    0x278a5c7: push   r12
    0x278a5c9: push   rbx
    0x278a5ca: push   rax
    0x278a5cb: mov    r14d,edx
    0x278a5ce: mov    ebp,esi
    0x278a5d0: mov    rbx,rdi
    0x278a5d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a5d8: mov    r15d,eax
    0x278a5db: call   1e94240 <GameCore::Cache::Lua::IUnit::GetTypeName()@plt>
    0x278a5e0: mov    rdi,rbx
    0x278a5e3: mov    esi,ebp
    0x278a5e5: mov    rdx,rax
    0x278a5e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278a5ed: test   al,al
    0x278a5ef: je     278a63f
    0x278a5f1: mov    rdi,rbx
    0x278a5f4: mov    esi,ebp
    0x278a5f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278a5fb: mov    r13b,0x1
    0x278a5fe: cmp    eax,0x5
    0x278a601: jne    278a67f
    0x278a603: lea    rdx,[rip+0x77ed03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278a60a: mov    rdi,rbx
    0x278a60d: mov    esi,ebp
    0x278a60f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278a614: mov    esi,0xffffffff
    0x278a619: mov    rdi,rbx
    0x278a61c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278a621: cmp    eax,0x2
    0x278a624: jne    278a67f
    0x278a626: mov    esi,0xffffffff
    0x278a62b: mov    rdi,rbx
    0x278a62e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278a633: mov    r12,rax
    0x278a636: test   r12,r12
    0x278a639: sete   r13b
    0x278a63d: jmp    278a682
    0x278a63f: mov    r13b,0x1
    0x278a642: xor    r12d,r12d
    0x278a645: test   r13b,r13b
    0x278a648: je     278a66d
    0x278a64a: test   r14b,r14b
    0x278a64d: je     278a66d
    0x278a64f: cmp    ebp,0x1
    0x278a652: jne    278a665
    0x278a654: lea    rsi,[rip+0x77ecbd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278a65b: xor    eax,eax
    0x278a65d: mov    rdi,rbx
    0x278a660: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278a665: mov    rdi,rbx
    0x278a668: call   1e68060 <GameCore::Cache::Lua::IUnit::HandleMissingInstance(lua_State*)@plt>
    0x278a66d: mov    rax,r12
    0x278a670: add    rsp,0x8
    0x278a674: pop    rbx
    0x278a675: pop    r12
    0x278a677: pop    r13
    0x278a679: pop    r14
    0x278a67b: pop    r15
    0x278a67d: pop    rbp
    0x278a67e: ret
    0x278a67f: xor    r12d,r12d
    0x278a682: mov    rdi,rbx
    0x278a685: mov    esi,r15d
    0x278a688: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278a68d: test   r13b,r13b
    0x278a690: jne    278a64a
    0x278a692: jmp    278a66d
    */
    throw "TODO: reconstruct 0x278a5c0";
}
// XP2 pending 0x27ade30
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ade30: lea    rsi,[rip+0x75b4bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27ade37: xor    eax,eax
    0x27ade39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27ade30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>
// XP2 pending 0x27ae6b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::Push(lua_State * L, GameCore::Cache::Unit::Ability * pkType) {
    /* XP2 assembly
    0x27ae6b0: push   rbp
    0x27ae6b1: push   r15
    0x27ae6b3: push   r14
    0x27ae6b5: push   rbx
    0x27ae6b6: push   rax
    0x27ae6b7: mov    r14,rsi
    0x27ae6ba: mov    rbx,rdi
    0x27ae6bd: test   r14,r14
    0x27ae6c0: je     27ae90a
    0x27ae6c6: call   1e83160 <GameCore::Cache::Lua::IUnitAbility::GetTypeName()@plt>
    0x27ae6cb: mov    rdi,rbx
    0x27ae6ce: mov    rsi,rax
    0x27ae6d1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27ae6d6: mov    esi,0xffffffff
    0x27ae6db: mov    rdi,rbx
    0x27ae6de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae6e3: test   eax,eax
    0x27ae6e5: je     27ae7ed
    0x27ae6eb: mov    esi,0x1
    0x27ae6f0: mov    rdi,rbx
    0x27ae6f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae6f8: xor    esi,esi
    0x27ae6fa: xor    edx,edx
    0x27ae6fc: mov    rdi,rbx
    0x27ae6ff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae704: lea    rsi,[rip+0x75b388]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae70b: mov    rdi,rbx
    0x27ae70e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae713: xor    esi,esi
    0x27ae715: xor    edx,edx
    0x27ae717: mov    rdi,rbx
    0x27ae71a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae71f: xor    esi,esi
    0x27ae721: xor    edx,edx
    0x27ae723: mov    rdi,rbx
    0x27ae726: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae72b: lea    rsi,[rip+0x75b36d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27ae732: mov    rdi,rbx
    0x27ae735: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae73a: lea    rsi,[rip+0x7b770d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27ae741: mov    rdi,rbx
    0x27ae744: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae749: mov    esi,0xfffffffd
    0x27ae74e: mov    rdi,rbx
    0x27ae751: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae756: mov    esi,0xfffffffe
    0x27ae75b: mov    rdi,rbx
    0x27ae75e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae763: mov    esi,0xfffffffd
    0x27ae768: mov    rdi,rbx
    0x27ae76b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae770: lea    rsi,[rip+0x7c6ead]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27ae777: mov    rdi,rbx
    0x27ae77a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae77f: call   1e83160 <GameCore::Cache::Lua::IUnitAbility::GetTypeName()@plt>
    0x27ae784: mov    rdi,rbx
    0x27ae787: mov    rsi,rax
    0x27ae78a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae78f: mov    esi,0xfffffffd
    0x27ae794: mov    rdi,rbx
    0x27ae797: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae79c: mov    esi,0xffffffff
    0x27ae7a1: mov    rdi,rbx
    0x27ae7a4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae7a9: call   1e83160 <GameCore::Cache::Lua::IUnitAbility::GetTypeName()@plt>
    0x27ae7ae: mov    rdi,rbx
    0x27ae7b1: mov    rsi,rax
    0x27ae7b4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27ae7b9: mov    rbp,QWORD PTR [rip+0x13594c8]        # 3b07c88 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::ms_pkInitializer-0xfb0a8>
    0x27ae7c0: cmp    QWORD PTR [rbp+0x0],0x0
    0x27ae7c5: jne    27ae7cf
    0x27ae7c7: mov    rdi,rbx
    0x27ae7ca: call   1ed0360 <GameCore::Cache::Lua::IUnitAbility::Register(lua_State*)@plt>
    0x27ae7cf: mov    rbp,QWORD PTR [rbp+0x0]
    0x27ae7d3: mov    rax,QWORD PTR [rbp+0x0]
    0x27ae7d7: mov    r15,QWORD PTR [rax]
    0x27ae7da: mov    rdi,rbx
    0x27ae7dd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae7e2: mov    rdi,rbp
    0x27ae7e5: mov    rsi,rbx
    0x27ae7e8: mov    edx,eax
    0x27ae7ea: call   r15
    0x27ae7ed: mov    rdi,rbx
    0x27ae7f0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae7f5: mov    r15d,eax
    0x27ae7f8: lea    rsi,[rip+0x75b294]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae7ff: mov    rdi,rbx
    0x27ae802: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae807: mov    esi,0xfffffffe
    0x27ae80c: mov    rdi,rbx
    0x27ae80f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27ae814: mov    rdi,rbx
    0x27ae817: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae81c: mov    ebp,eax
    0x27ae81e: mov    rdi,rbx
    0x27ae821: mov    rsi,r14
    0x27ae824: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae829: mov    esi,0xfffffffe
    0x27ae82e: mov    rdi,rbx
    0x27ae831: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27ae836: mov    esi,0xffffffff
    0x27ae83b: mov    rdi,rbx
    0x27ae83e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae843: test   eax,eax
    0x27ae845: je     27ae8eb
    0x27ae84b: mov    esi,0x1
    0x27ae850: mov    rdi,rbx
    0x27ae853: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae858: xor    esi,esi
    0x27ae85a: mov    edx,0x1
    0x27ae85f: mov    rdi,rbx
    0x27ae862: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae867: mov    rdi,rbx
    0x27ae86a: mov    rsi,r14
    0x27ae86d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae872: lea    rdx,[rip+0x75aa94]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27ae879: mov    esi,0xfffffffe
    0x27ae87e: mov    rdi,rbx
    0x27ae881: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ae886: xor    esi,esi
    0x27ae888: mov    edx,0x1
    0x27ae88d: mov    rdi,rbx
    0x27ae890: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae895: lea    rsi,[rip+0x75b20a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27ae89c: mov    rdi,rbx
    0x27ae89f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae8a4: mov    rdi,rbx
    0x27ae8a7: mov    esi,r15d
    0x27ae8aa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae8af: mov    esi,0xfffffffd
    0x27ae8b4: mov    rdi,rbx
    0x27ae8b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae8bc: mov    esi,0xfffffffe
    0x27ae8c1: mov    rdi,rbx
    0x27ae8c4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae8c9: mov    rdi,rbx
    0x27ae8cc: mov    rsi,r14
    0x27ae8cf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae8d4: mov    esi,0xfffffffe
    0x27ae8d9: mov    rdi,rbx
    0x27ae8dc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae8e1: mov    rdi,rbx
    0x27ae8e4: mov    esi,ebp
    0x27ae8e6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae8eb: mov    rdi,rbx
    0x27ae8ee: mov    esi,ebp
    0x27ae8f0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27ae8f5: mov    rdi,rbx
    0x27ae8f8: mov    esi,r15d
    0x27ae8fb: add    rsp,0x8
    0x27ae8ff: pop    rbx
    0x27ae900: pop    r14
    0x27ae902: pop    r15
    0x27ae904: pop    rbp
    0x27ae905: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27ae90a: mov    rdi,rbx
    0x27ae90d: add    rsp,0x8
    0x27ae911: pop    rbx
    0x27ae912: pop    r14
    0x27ae914: pop    r15
    0x27ae916: pop    rbp
    0x27ae917: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ae6b0";
}
// XP2 pending 0x27af900
GameCore::Cache::Unit::Ability * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27af900: push   rbp
    0x27af901: push   r15
    0x27af903: push   r14
    0x27af905: push   r13
    0x27af907: push   r12
    0x27af909: push   rbx
    0x27af90a: push   rax
    0x27af90b: mov    r14d,edx
    0x27af90e: mov    ebp,esi
    0x27af910: mov    rbx,rdi
    0x27af913: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27af918: mov    r15d,eax
    0x27af91b: call   1e83160 <GameCore::Cache::Lua::IUnitAbility::GetTypeName()@plt>
    0x27af920: mov    rdi,rbx
    0x27af923: mov    esi,ebp
    0x27af925: mov    rdx,rax
    0x27af928: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27af92d: test   al,al
    0x27af92f: je     27af97f
    0x27af931: mov    rdi,rbx
    0x27af934: mov    esi,ebp
    0x27af936: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27af93b: mov    r13b,0x1
    0x27af93e: cmp    eax,0x5
    0x27af941: jne    27af9bf
    0x27af943: lea    rdx,[rip+0x7599c3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27af94a: mov    rdi,rbx
    0x27af94d: mov    esi,ebp
    0x27af94f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27af954: mov    esi,0xffffffff
    0x27af959: mov    rdi,rbx
    0x27af95c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27af961: cmp    eax,0x2
    0x27af964: jne    27af9bf
    0x27af966: mov    esi,0xffffffff
    0x27af96b: mov    rdi,rbx
    0x27af96e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27af973: mov    r12,rax
    0x27af976: test   r12,r12
    0x27af979: sete   r13b
    0x27af97d: jmp    27af9c2
    0x27af97f: mov    r13b,0x1
    0x27af982: xor    r12d,r12d
    0x27af985: test   r13b,r13b
    0x27af988: je     27af9ad
    0x27af98a: test   r14b,r14b
    0x27af98d: je     27af9ad
    0x27af98f: cmp    ebp,0x1
    0x27af992: jne    27af9a5
    0x27af994: lea    rsi,[rip+0x75997d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27af99b: xor    eax,eax
    0x27af99d: mov    rdi,rbx
    0x27af9a0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27af9a5: mov    rdi,rbx
    0x27af9a8: call   1e6ac80 <GameCore::Cache::Lua::IUnitAbility::HandleMissingInstance(lua_State*)@plt>
    0x27af9ad: mov    rax,r12
    0x27af9b0: add    rsp,0x8
    0x27af9b4: pop    rbx
    0x27af9b5: pop    r12
    0x27af9b7: pop    r13
    0x27af9b9: pop    r14
    0x27af9bb: pop    r15
    0x27af9bd: pop    rbp
    0x27af9be: ret
    0x27af9bf: xor    r12d,r12d
    0x27af9c2: mov    rdi,rbx
    0x27af9c5: mov    esi,r15d
    0x27af9c8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27af9cd: test   r13b,r13b
    0x27af9d0: jne    27af98a
    0x27af9d2: jmp    27af9ad
    */
    throw "TODO: reconstruct 0x27af900";
}
// XP2 pending 0x27af8f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27af8f0: lea    rsi,[rip+0x7599fd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27af8f7: xor    eax,eax
    0x27af8f9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27af8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>
// XP2 pending 0x27ae1b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::Push(lua_State * L, GameCore::Cache::Unit::Archaeology * pkType) {
    /* XP2 assembly
    0x27ae1b0: push   rbp
    0x27ae1b1: push   r15
    0x27ae1b3: push   r14
    0x27ae1b5: push   rbx
    0x27ae1b6: push   rax
    0x27ae1b7: mov    r14,rsi
    0x27ae1ba: mov    rbx,rdi
    0x27ae1bd: test   r14,r14
    0x27ae1c0: je     27ae40a
    0x27ae1c6: call   1f5f770 <GameCore::Cache::Lua::IUnitArchaeology::GetTypeName()@plt>
    0x27ae1cb: mov    rdi,rbx
    0x27ae1ce: mov    rsi,rax
    0x27ae1d1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27ae1d6: mov    esi,0xffffffff
    0x27ae1db: mov    rdi,rbx
    0x27ae1de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae1e3: test   eax,eax
    0x27ae1e5: je     27ae2ed
    0x27ae1eb: mov    esi,0x1
    0x27ae1f0: mov    rdi,rbx
    0x27ae1f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae1f8: xor    esi,esi
    0x27ae1fa: xor    edx,edx
    0x27ae1fc: mov    rdi,rbx
    0x27ae1ff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae204: lea    rsi,[rip+0x75b888]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae20b: mov    rdi,rbx
    0x27ae20e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae213: xor    esi,esi
    0x27ae215: xor    edx,edx
    0x27ae217: mov    rdi,rbx
    0x27ae21a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae21f: xor    esi,esi
    0x27ae221: xor    edx,edx
    0x27ae223: mov    rdi,rbx
    0x27ae226: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae22b: lea    rsi,[rip+0x75b86d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27ae232: mov    rdi,rbx
    0x27ae235: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae23a: lea    rsi,[rip+0x7b7c0d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27ae241: mov    rdi,rbx
    0x27ae244: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae249: mov    esi,0xfffffffd
    0x27ae24e: mov    rdi,rbx
    0x27ae251: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae256: mov    esi,0xfffffffe
    0x27ae25b: mov    rdi,rbx
    0x27ae25e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae263: mov    esi,0xfffffffd
    0x27ae268: mov    rdi,rbx
    0x27ae26b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae270: lea    rsi,[rip+0x7c73ad]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27ae277: mov    rdi,rbx
    0x27ae27a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae27f: call   1f5f770 <GameCore::Cache::Lua::IUnitArchaeology::GetTypeName()@plt>
    0x27ae284: mov    rdi,rbx
    0x27ae287: mov    rsi,rax
    0x27ae28a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae28f: mov    esi,0xfffffffd
    0x27ae294: mov    rdi,rbx
    0x27ae297: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae29c: mov    esi,0xffffffff
    0x27ae2a1: mov    rdi,rbx
    0x27ae2a4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae2a9: call   1f5f770 <GameCore::Cache::Lua::IUnitArchaeology::GetTypeName()@plt>
    0x27ae2ae: mov    rdi,rbx
    0x27ae2b1: mov    rsi,rax
    0x27ae2b4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27ae2b9: mov    rbp,QWORD PTR [rip+0x1358138]        # 3b063f8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::ms_pkInitializer-0xfc918>
    0x27ae2c0: cmp    QWORD PTR [rbp+0x0],0x0
    0x27ae2c5: jne    27ae2cf
    0x27ae2c7: mov    rdi,rbx
    0x27ae2ca: call   1e54290 <GameCore::Cache::Lua::IUnitArchaeology::Register(lua_State*)@plt>
    0x27ae2cf: mov    rbp,QWORD PTR [rbp+0x0]
    0x27ae2d3: mov    rax,QWORD PTR [rbp+0x0]
    0x27ae2d7: mov    r15,QWORD PTR [rax]
    0x27ae2da: mov    rdi,rbx
    0x27ae2dd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae2e2: mov    rdi,rbp
    0x27ae2e5: mov    rsi,rbx
    0x27ae2e8: mov    edx,eax
    0x27ae2ea: call   r15
    0x27ae2ed: mov    rdi,rbx
    0x27ae2f0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae2f5: mov    r15d,eax
    0x27ae2f8: lea    rsi,[rip+0x75b794]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae2ff: mov    rdi,rbx
    0x27ae302: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae307: mov    esi,0xfffffffe
    0x27ae30c: mov    rdi,rbx
    0x27ae30f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27ae314: mov    rdi,rbx
    0x27ae317: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae31c: mov    ebp,eax
    0x27ae31e: mov    rdi,rbx
    0x27ae321: mov    rsi,r14
    0x27ae324: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae329: mov    esi,0xfffffffe
    0x27ae32e: mov    rdi,rbx
    0x27ae331: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27ae336: mov    esi,0xffffffff
    0x27ae33b: mov    rdi,rbx
    0x27ae33e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae343: test   eax,eax
    0x27ae345: je     27ae3eb
    0x27ae34b: mov    esi,0x1
    0x27ae350: mov    rdi,rbx
    0x27ae353: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae358: xor    esi,esi
    0x27ae35a: mov    edx,0x1
    0x27ae35f: mov    rdi,rbx
    0x27ae362: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae367: mov    rdi,rbx
    0x27ae36a: mov    rsi,r14
    0x27ae36d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae372: lea    rdx,[rip+0x75af94]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27ae379: mov    esi,0xfffffffe
    0x27ae37e: mov    rdi,rbx
    0x27ae381: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ae386: xor    esi,esi
    0x27ae388: mov    edx,0x1
    0x27ae38d: mov    rdi,rbx
    0x27ae390: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae395: lea    rsi,[rip+0x75b70a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27ae39c: mov    rdi,rbx
    0x27ae39f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae3a4: mov    rdi,rbx
    0x27ae3a7: mov    esi,r15d
    0x27ae3aa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae3af: mov    esi,0xfffffffd
    0x27ae3b4: mov    rdi,rbx
    0x27ae3b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae3bc: mov    esi,0xfffffffe
    0x27ae3c1: mov    rdi,rbx
    0x27ae3c4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae3c9: mov    rdi,rbx
    0x27ae3cc: mov    rsi,r14
    0x27ae3cf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae3d4: mov    esi,0xfffffffe
    0x27ae3d9: mov    rdi,rbx
    0x27ae3dc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae3e1: mov    rdi,rbx
    0x27ae3e4: mov    esi,ebp
    0x27ae3e6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae3eb: mov    rdi,rbx
    0x27ae3ee: mov    esi,ebp
    0x27ae3f0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27ae3f5: mov    rdi,rbx
    0x27ae3f8: mov    esi,r15d
    0x27ae3fb: add    rsp,0x8
    0x27ae3ff: pop    rbx
    0x27ae400: pop    r14
    0x27ae402: pop    r15
    0x27ae404: pop    rbp
    0x27ae405: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27ae40a: mov    rdi,rbx
    0x27ae40d: add    rsp,0x8
    0x27ae411: pop    rbx
    0x27ae412: pop    r14
    0x27ae414: pop    r15
    0x27ae416: pop    rbp
    0x27ae417: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ae1b0";
}
// XP2 pending 0x27b01a0
GameCore::Cache::Unit::Archaeology * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27b01a0: push   rbp
    0x27b01a1: push   r15
    0x27b01a3: push   r14
    0x27b01a5: push   r13
    0x27b01a7: push   r12
    0x27b01a9: push   rbx
    0x27b01aa: push   rax
    0x27b01ab: mov    r14d,edx
    0x27b01ae: mov    ebp,esi
    0x27b01b0: mov    rbx,rdi
    0x27b01b3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b01b8: mov    r15d,eax
    0x27b01bb: call   1f5f770 <GameCore::Cache::Lua::IUnitArchaeology::GetTypeName()@plt>
    0x27b01c0: mov    rdi,rbx
    0x27b01c3: mov    esi,ebp
    0x27b01c5: mov    rdx,rax
    0x27b01c8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b01cd: test   al,al
    0x27b01cf: je     27b021f
    0x27b01d1: mov    rdi,rbx
    0x27b01d4: mov    esi,ebp
    0x27b01d6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b01db: mov    r13b,0x1
    0x27b01de: cmp    eax,0x5
    0x27b01e1: jne    27b025f
    0x27b01e3: lea    rdx,[rip+0x759123]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27b01ea: mov    rdi,rbx
    0x27b01ed: mov    esi,ebp
    0x27b01ef: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27b01f4: mov    esi,0xffffffff
    0x27b01f9: mov    rdi,rbx
    0x27b01fc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b0201: cmp    eax,0x2
    0x27b0204: jne    27b025f
    0x27b0206: mov    esi,0xffffffff
    0x27b020b: mov    rdi,rbx
    0x27b020e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27b0213: mov    r12,rax
    0x27b0216: test   r12,r12
    0x27b0219: sete   r13b
    0x27b021d: jmp    27b0262
    0x27b021f: mov    r13b,0x1
    0x27b0222: xor    r12d,r12d
    0x27b0225: test   r13b,r13b
    0x27b0228: je     27b024d
    0x27b022a: test   r14b,r14b
    0x27b022d: je     27b024d
    0x27b022f: cmp    ebp,0x1
    0x27b0232: jne    27b0245
    0x27b0234: lea    rsi,[rip+0x7590dd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27b023b: xor    eax,eax
    0x27b023d: mov    rdi,rbx
    0x27b0240: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27b0245: mov    rdi,rbx
    0x27b0248: call   1f65460 <GameCore::Cache::Lua::IUnitArchaeology::HandleMissingInstance(lua_State*)@plt>
    0x27b024d: mov    rax,r12
    0x27b0250: add    rsp,0x8
    0x27b0254: pop    rbx
    0x27b0255: pop    r12
    0x27b0257: pop    r13
    0x27b0259: pop    r14
    0x27b025b: pop    r15
    0x27b025d: pop    rbp
    0x27b025e: ret
    0x27b025f: xor    r12d,r12d
    0x27b0262: mov    rdi,rbx
    0x27b0265: mov    esi,r15d
    0x27b0268: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27b026d: test   r13b,r13b
    0x27b0270: jne    27b022a
    0x27b0272: jmp    27b024d
    */
    throw "TODO: reconstruct 0x27b01a0";
}
// XP2 pending 0x27b0150
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b0150: lea    rsi,[rip+0x75919d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27b0157: xor    eax,eax
    0x27b0159: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27b0150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>
// XP2 pending 0x27ae430
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::Push(lua_State * L, GameCore::Cache::Unit::Experience * pkType) {
    /* XP2 assembly
    0x27ae430: push   rbp
    0x27ae431: push   r15
    0x27ae433: push   r14
    0x27ae435: push   rbx
    0x27ae436: push   rax
    0x27ae437: mov    r14,rsi
    0x27ae43a: mov    rbx,rdi
    0x27ae43d: test   r14,r14
    0x27ae440: je     27ae68a
    0x27ae446: call   1ef6720 <GameCore::Cache::Lua::IUnitExperience::GetTypeName()@plt>
    0x27ae44b: mov    rdi,rbx
    0x27ae44e: mov    rsi,rax
    0x27ae451: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27ae456: mov    esi,0xffffffff
    0x27ae45b: mov    rdi,rbx
    0x27ae45e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae463: test   eax,eax
    0x27ae465: je     27ae56d
    0x27ae46b: mov    esi,0x1
    0x27ae470: mov    rdi,rbx
    0x27ae473: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae478: xor    esi,esi
    0x27ae47a: xor    edx,edx
    0x27ae47c: mov    rdi,rbx
    0x27ae47f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae484: lea    rsi,[rip+0x75b608]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae48b: mov    rdi,rbx
    0x27ae48e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae493: xor    esi,esi
    0x27ae495: xor    edx,edx
    0x27ae497: mov    rdi,rbx
    0x27ae49a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae49f: xor    esi,esi
    0x27ae4a1: xor    edx,edx
    0x27ae4a3: mov    rdi,rbx
    0x27ae4a6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae4ab: lea    rsi,[rip+0x75b5ed]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27ae4b2: mov    rdi,rbx
    0x27ae4b5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae4ba: lea    rsi,[rip+0x7b798d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27ae4c1: mov    rdi,rbx
    0x27ae4c4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae4c9: mov    esi,0xfffffffd
    0x27ae4ce: mov    rdi,rbx
    0x27ae4d1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae4d6: mov    esi,0xfffffffe
    0x27ae4db: mov    rdi,rbx
    0x27ae4de: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae4e3: mov    esi,0xfffffffd
    0x27ae4e8: mov    rdi,rbx
    0x27ae4eb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae4f0: lea    rsi,[rip+0x7c712d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27ae4f7: mov    rdi,rbx
    0x27ae4fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae4ff: call   1ef6720 <GameCore::Cache::Lua::IUnitExperience::GetTypeName()@plt>
    0x27ae504: mov    rdi,rbx
    0x27ae507: mov    rsi,rax
    0x27ae50a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae50f: mov    esi,0xfffffffd
    0x27ae514: mov    rdi,rbx
    0x27ae517: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae51c: mov    esi,0xffffffff
    0x27ae521: mov    rdi,rbx
    0x27ae524: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae529: call   1ef6720 <GameCore::Cache::Lua::IUnitExperience::GetTypeName()@plt>
    0x27ae52e: mov    rdi,rbx
    0x27ae531: mov    rsi,rax
    0x27ae534: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27ae539: mov    rbp,QWORD PTR [rip+0x136fb60]        # 3b1e0a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::ms_pkInitializer-0xe4c80>
    0x27ae540: cmp    QWORD PTR [rbp+0x0],0x0
    0x27ae545: jne    27ae54f
    0x27ae547: mov    rdi,rbx
    0x27ae54a: call   1e3f590 <GameCore::Cache::Lua::IUnitExperience::Register(lua_State*)@plt>
    0x27ae54f: mov    rbp,QWORD PTR [rbp+0x0]
    0x27ae553: mov    rax,QWORD PTR [rbp+0x0]
    0x27ae557: mov    r15,QWORD PTR [rax]
    0x27ae55a: mov    rdi,rbx
    0x27ae55d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae562: mov    rdi,rbp
    0x27ae565: mov    rsi,rbx
    0x27ae568: mov    edx,eax
    0x27ae56a: call   r15
    0x27ae56d: mov    rdi,rbx
    0x27ae570: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae575: mov    r15d,eax
    0x27ae578: lea    rsi,[rip+0x75b514]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae57f: mov    rdi,rbx
    0x27ae582: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae587: mov    esi,0xfffffffe
    0x27ae58c: mov    rdi,rbx
    0x27ae58f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27ae594: mov    rdi,rbx
    0x27ae597: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ae59c: mov    ebp,eax
    0x27ae59e: mov    rdi,rbx
    0x27ae5a1: mov    rsi,r14
    0x27ae5a4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae5a9: mov    esi,0xfffffffe
    0x27ae5ae: mov    rdi,rbx
    0x27ae5b1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27ae5b6: mov    esi,0xffffffff
    0x27ae5bb: mov    rdi,rbx
    0x27ae5be: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae5c3: test   eax,eax
    0x27ae5c5: je     27ae66b
    0x27ae5cb: mov    esi,0x1
    0x27ae5d0: mov    rdi,rbx
    0x27ae5d3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae5d8: xor    esi,esi
    0x27ae5da: mov    edx,0x1
    0x27ae5df: mov    rdi,rbx
    0x27ae5e2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae5e7: mov    rdi,rbx
    0x27ae5ea: mov    rsi,r14
    0x27ae5ed: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae5f2: lea    rdx,[rip+0x75ad14]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27ae5f9: mov    esi,0xfffffffe
    0x27ae5fe: mov    rdi,rbx
    0x27ae601: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ae606: xor    esi,esi
    0x27ae608: mov    edx,0x1
    0x27ae60d: mov    rdi,rbx
    0x27ae610: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae615: lea    rsi,[rip+0x75b48a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27ae61c: mov    rdi,rbx
    0x27ae61f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae624: mov    rdi,rbx
    0x27ae627: mov    esi,r15d
    0x27ae62a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae62f: mov    esi,0xfffffffd
    0x27ae634: mov    rdi,rbx
    0x27ae637: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae63c: mov    esi,0xfffffffe
    0x27ae641: mov    rdi,rbx
    0x27ae644: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae649: mov    rdi,rbx
    0x27ae64c: mov    rsi,r14
    0x27ae64f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27ae654: mov    esi,0xfffffffe
    0x27ae659: mov    rdi,rbx
    0x27ae65c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27ae661: mov    rdi,rbx
    0x27ae664: mov    esi,ebp
    0x27ae666: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae66b: mov    rdi,rbx
    0x27ae66e: mov    esi,ebp
    0x27ae670: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27ae675: mov    rdi,rbx
    0x27ae678: mov    esi,r15d
    0x27ae67b: add    rsp,0x8
    0x27ae67f: pop    rbx
    0x27ae680: pop    r14
    0x27ae682: pop    r15
    0x27ae684: pop    rbp
    0x27ae685: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27ae68a: mov    rdi,rbx
    0x27ae68d: add    rsp,0x8
    0x27ae691: pop    rbx
    0x27ae692: pop    r14
    0x27ae694: pop    r15
    0x27ae696: pop    rbp
    0x27ae697: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ae430";
}
// XP2 pending 0x27b08f0
GameCore::Cache::Unit::Experience * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27b08f0: push   rbp
    0x27b08f1: push   r15
    0x27b08f3: push   r14
    0x27b08f5: push   r13
    0x27b08f7: push   r12
    0x27b08f9: push   rbx
    0x27b08fa: push   rax
    0x27b08fb: mov    r14d,edx
    0x27b08fe: mov    ebp,esi
    0x27b0900: mov    rbx,rdi
    0x27b0903: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b0908: mov    r15d,eax
    0x27b090b: call   1ef6720 <GameCore::Cache::Lua::IUnitExperience::GetTypeName()@plt>
    0x27b0910: mov    rdi,rbx
    0x27b0913: mov    esi,ebp
    0x27b0915: mov    rdx,rax
    0x27b0918: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b091d: test   al,al
    0x27b091f: je     27b096f
    0x27b0921: mov    rdi,rbx
    0x27b0924: mov    esi,ebp
    0x27b0926: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b092b: mov    r13b,0x1
    0x27b092e: cmp    eax,0x5
    0x27b0931: jne    27b09af
    0x27b0933: lea    rdx,[rip+0x7589d3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27b093a: mov    rdi,rbx
    0x27b093d: mov    esi,ebp
    0x27b093f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27b0944: mov    esi,0xffffffff
    0x27b0949: mov    rdi,rbx
    0x27b094c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b0951: cmp    eax,0x2
    0x27b0954: jne    27b09af
    0x27b0956: mov    esi,0xffffffff
    0x27b095b: mov    rdi,rbx
    0x27b095e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27b0963: mov    r12,rax
    0x27b0966: test   r12,r12
    0x27b0969: sete   r13b
    0x27b096d: jmp    27b09b2
    0x27b096f: mov    r13b,0x1
    0x27b0972: xor    r12d,r12d
    0x27b0975: test   r13b,r13b
    0x27b0978: je     27b099d
    0x27b097a: test   r14b,r14b
    0x27b097d: je     27b099d
    0x27b097f: cmp    ebp,0x1
    0x27b0982: jne    27b0995
    0x27b0984: lea    rsi,[rip+0x75898d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27b098b: xor    eax,eax
    0x27b098d: mov    rdi,rbx
    0x27b0990: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27b0995: mov    rdi,rbx
    0x27b0998: call   1e47ed0 <GameCore::Cache::Lua::IUnitExperience::HandleMissingInstance(lua_State*)@plt>
    0x27b099d: mov    rax,r12
    0x27b09a0: add    rsp,0x8
    0x27b09a4: pop    rbx
    0x27b09a5: pop    r12
    0x27b09a7: pop    r13
    0x27b09a9: pop    r14
    0x27b09ab: pop    r15
    0x27b09ad: pop    rbp
    0x27b09ae: ret
    0x27b09af: xor    r12d,r12d
    0x27b09b2: mov    rdi,rbx
    0x27b09b5: mov    esi,r15d
    0x27b09b8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27b09bd: test   r13b,r13b
    0x27b09c0: jne    27b097a
    0x27b09c2: jmp    27b099d
    */
    throw "TODO: reconstruct 0x27b08f0";
}
// XP2 pending 0x27b08e0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b08e0: lea    rsi,[rip+0x758a0d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27b08e7: xor    eax,eax
    0x27b08e9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27b08e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>
// XP2 pending 0x27ae930
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::Push(lua_State * L, GameCore::Cache::Unit::GreatPerson * pkType) {
    /* XP2 assembly
    0x27ae930: push   rbp
    0x27ae931: push   r15
    0x27ae933: push   r14
    0x27ae935: push   rbx
    0x27ae936: push   rax
    0x27ae937: mov    r14,rsi
    0x27ae93a: mov    rbx,rdi
    0x27ae93d: test   r14,r14
    0x27ae940: je     27aeb8a
    0x27ae946: call   1f20920 <GameCore::Cache::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x27ae94b: mov    rdi,rbx
    0x27ae94e: mov    rsi,rax
    0x27ae951: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27ae956: mov    esi,0xffffffff
    0x27ae95b: mov    rdi,rbx
    0x27ae95e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27ae963: test   eax,eax
    0x27ae965: je     27aea6d
    0x27ae96b: mov    esi,0x1
    0x27ae970: mov    rdi,rbx
    0x27ae973: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27ae978: xor    esi,esi
    0x27ae97a: xor    edx,edx
    0x27ae97c: mov    rdi,rbx
    0x27ae97f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae984: lea    rsi,[rip+0x75b108]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27ae98b: mov    rdi,rbx
    0x27ae98e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae993: xor    esi,esi
    0x27ae995: xor    edx,edx
    0x27ae997: mov    rdi,rbx
    0x27ae99a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae99f: xor    esi,esi
    0x27ae9a1: xor    edx,edx
    0x27ae9a3: mov    rdi,rbx
    0x27ae9a6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ae9ab: lea    rsi,[rip+0x75b0ed]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27ae9b2: mov    rdi,rbx
    0x27ae9b5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae9ba: lea    rsi,[rip+0x7b748d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27ae9c1: mov    rdi,rbx
    0x27ae9c4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae9c9: mov    esi,0xfffffffd
    0x27ae9ce: mov    rdi,rbx
    0x27ae9d1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae9d6: mov    esi,0xfffffffe
    0x27ae9db: mov    rdi,rbx
    0x27ae9de: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27ae9e3: mov    esi,0xfffffffd
    0x27ae9e8: mov    rdi,rbx
    0x27ae9eb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27ae9f0: lea    rsi,[rip+0x7c6c2d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27ae9f7: mov    rdi,rbx
    0x27ae9fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ae9ff: call   1f20920 <GameCore::Cache::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x27aea04: mov    rdi,rbx
    0x27aea07: mov    rsi,rax
    0x27aea0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aea0f: mov    esi,0xfffffffd
    0x27aea14: mov    rdi,rbx
    0x27aea17: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aea1c: mov    esi,0xffffffff
    0x27aea21: mov    rdi,rbx
    0x27aea24: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aea29: call   1f20920 <GameCore::Cache::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x27aea2e: mov    rdi,rbx
    0x27aea31: mov    rsi,rax
    0x27aea34: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27aea39: mov    rbp,QWORD PTR [rip+0x1367cb0]        # 3b166f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::ms_pkInitializer-0xec650>
    0x27aea40: cmp    QWORD PTR [rbp+0x0],0x0
    0x27aea45: jne    27aea4f
    0x27aea47: mov    rdi,rbx
    0x27aea4a: call   1f73580 <GameCore::Cache::Lua::IUnitGreatPerson::Register(lua_State*)@plt>
    0x27aea4f: mov    rbp,QWORD PTR [rbp+0x0]
    0x27aea53: mov    rax,QWORD PTR [rbp+0x0]
    0x27aea57: mov    r15,QWORD PTR [rax]
    0x27aea5a: mov    rdi,rbx
    0x27aea5d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aea62: mov    rdi,rbp
    0x27aea65: mov    rsi,rbx
    0x27aea68: mov    edx,eax
    0x27aea6a: call   r15
    0x27aea6d: mov    rdi,rbx
    0x27aea70: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aea75: mov    r15d,eax
    0x27aea78: lea    rsi,[rip+0x75b014]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27aea7f: mov    rdi,rbx
    0x27aea82: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aea87: mov    esi,0xfffffffe
    0x27aea8c: mov    rdi,rbx
    0x27aea8f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27aea94: mov    rdi,rbx
    0x27aea97: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aea9c: mov    ebp,eax
    0x27aea9e: mov    rdi,rbx
    0x27aeaa1: mov    rsi,r14
    0x27aeaa4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aeaa9: mov    esi,0xfffffffe
    0x27aeaae: mov    rdi,rbx
    0x27aeab1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27aeab6: mov    esi,0xffffffff
    0x27aeabb: mov    rdi,rbx
    0x27aeabe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aeac3: test   eax,eax
    0x27aeac5: je     27aeb6b
    0x27aeacb: mov    esi,0x1
    0x27aead0: mov    rdi,rbx
    0x27aead3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aead8: xor    esi,esi
    0x27aeada: mov    edx,0x1
    0x27aeadf: mov    rdi,rbx
    0x27aeae2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aeae7: mov    rdi,rbx
    0x27aeaea: mov    rsi,r14
    0x27aeaed: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aeaf2: lea    rdx,[rip+0x75a814]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27aeaf9: mov    esi,0xfffffffe
    0x27aeafe: mov    rdi,rbx
    0x27aeb01: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aeb06: xor    esi,esi
    0x27aeb08: mov    edx,0x1
    0x27aeb0d: mov    rdi,rbx
    0x27aeb10: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aeb15: lea    rsi,[rip+0x75af8a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27aeb1c: mov    rdi,rbx
    0x27aeb1f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aeb24: mov    rdi,rbx
    0x27aeb27: mov    esi,r15d
    0x27aeb2a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aeb2f: mov    esi,0xfffffffd
    0x27aeb34: mov    rdi,rbx
    0x27aeb37: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aeb3c: mov    esi,0xfffffffe
    0x27aeb41: mov    rdi,rbx
    0x27aeb44: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27aeb49: mov    rdi,rbx
    0x27aeb4c: mov    rsi,r14
    0x27aeb4f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aeb54: mov    esi,0xfffffffe
    0x27aeb59: mov    rdi,rbx
    0x27aeb5c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aeb61: mov    rdi,rbx
    0x27aeb64: mov    esi,ebp
    0x27aeb66: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aeb6b: mov    rdi,rbx
    0x27aeb6e: mov    esi,ebp
    0x27aeb70: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27aeb75: mov    rdi,rbx
    0x27aeb78: mov    esi,r15d
    0x27aeb7b: add    rsp,0x8
    0x27aeb7f: pop    rbx
    0x27aeb80: pop    r14
    0x27aeb82: pop    r15
    0x27aeb84: pop    rbp
    0x27aeb85: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27aeb8a: mov    rdi,rbx
    0x27aeb8d: add    rsp,0x8
    0x27aeb91: pop    rbx
    0x27aeb92: pop    r14
    0x27aeb94: pop    r15
    0x27aeb96: pop    rbp
    0x27aeb97: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ae930";
}
// XP2 pending 0x27b0fd0
GameCore::Cache::Unit::GreatPerson * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27b0fd0: push   rbp
    0x27b0fd1: push   r15
    0x27b0fd3: push   r14
    0x27b0fd5: push   r13
    0x27b0fd7: push   r12
    0x27b0fd9: push   rbx
    0x27b0fda: push   rax
    0x27b0fdb: mov    r14d,edx
    0x27b0fde: mov    ebp,esi
    0x27b0fe0: mov    rbx,rdi
    0x27b0fe3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b0fe8: mov    r15d,eax
    0x27b0feb: call   1f20920 <GameCore::Cache::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x27b0ff0: mov    rdi,rbx
    0x27b0ff3: mov    esi,ebp
    0x27b0ff5: mov    rdx,rax
    0x27b0ff8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b0ffd: test   al,al
    0x27b0fff: je     27b104f
    0x27b1001: mov    rdi,rbx
    0x27b1004: mov    esi,ebp
    0x27b1006: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b100b: mov    r13b,0x1
    0x27b100e: cmp    eax,0x5
    0x27b1011: jne    27b108f
    0x27b1013: lea    rdx,[rip+0x7582f3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27b101a: mov    rdi,rbx
    0x27b101d: mov    esi,ebp
    0x27b101f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27b1024: mov    esi,0xffffffff
    0x27b1029: mov    rdi,rbx
    0x27b102c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b1031: cmp    eax,0x2
    0x27b1034: jne    27b108f
    0x27b1036: mov    esi,0xffffffff
    0x27b103b: mov    rdi,rbx
    0x27b103e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27b1043: mov    r12,rax
    0x27b1046: test   r12,r12
    0x27b1049: sete   r13b
    0x27b104d: jmp    27b1092
    0x27b104f: mov    r13b,0x1
    0x27b1052: xor    r12d,r12d
    0x27b1055: test   r13b,r13b
    0x27b1058: je     27b107d
    0x27b105a: test   r14b,r14b
    0x27b105d: je     27b107d
    0x27b105f: cmp    ebp,0x1
    0x27b1062: jne    27b1075
    0x27b1064: lea    rsi,[rip+0x7582ad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27b106b: xor    eax,eax
    0x27b106d: mov    rdi,rbx
    0x27b1070: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27b1075: mov    rdi,rbx
    0x27b1078: call   1f1bcc0 <GameCore::Cache::Lua::IUnitGreatPerson::HandleMissingInstance(lua_State*)@plt>
    0x27b107d: mov    rax,r12
    0x27b1080: add    rsp,0x8
    0x27b1084: pop    rbx
    0x27b1085: pop    r12
    0x27b1087: pop    r13
    0x27b1089: pop    r14
    0x27b108b: pop    r15
    0x27b108d: pop    rbp
    0x27b108e: ret
    0x27b108f: xor    r12d,r12d
    0x27b1092: mov    rdi,rbx
    0x27b1095: mov    esi,r15d
    0x27b1098: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27b109d: test   r13b,r13b
    0x27b10a0: jne    27b105a
    0x27b10a2: jmp    27b107d
    */
    throw "TODO: reconstruct 0x27b0fd0";
}
// XP2 pending 0x27b0f70
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b0f70: lea    rsi,[rip+0x75837d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27b0f77: xor    eax,eax
    0x27b0f79: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27b0f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>
// XP2 pending 0x27aebb0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::Push(lua_State * L, GameCore::Cache::Unit::Trade * pkType) {
    /* XP2 assembly
    0x27aebb0: push   rbp
    0x27aebb1: push   r15
    0x27aebb3: push   r14
    0x27aebb5: push   rbx
    0x27aebb6: push   rax
    0x27aebb7: mov    r14,rsi
    0x27aebba: mov    rbx,rdi
    0x27aebbd: test   r14,r14
    0x27aebc0: je     27aee0a
    0x27aebc6: call   1ea0070 <GameCore::Cache::Lua::IUnitTrade::GetTypeName()@plt>
    0x27aebcb: mov    rdi,rbx
    0x27aebce: mov    rsi,rax
    0x27aebd1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27aebd6: mov    esi,0xffffffff
    0x27aebdb: mov    rdi,rbx
    0x27aebde: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aebe3: test   eax,eax
    0x27aebe5: je     27aeced
    0x27aebeb: mov    esi,0x1
    0x27aebf0: mov    rdi,rbx
    0x27aebf3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aebf8: xor    esi,esi
    0x27aebfa: xor    edx,edx
    0x27aebfc: mov    rdi,rbx
    0x27aebff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aec04: lea    rsi,[rip+0x75ae88]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27aec0b: mov    rdi,rbx
    0x27aec0e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aec13: xor    esi,esi
    0x27aec15: xor    edx,edx
    0x27aec17: mov    rdi,rbx
    0x27aec1a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aec1f: xor    esi,esi
    0x27aec21: xor    edx,edx
    0x27aec23: mov    rdi,rbx
    0x27aec26: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aec2b: lea    rsi,[rip+0x75ae6d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x27aec32: mov    rdi,rbx
    0x27aec35: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aec3a: lea    rsi,[rip+0x7b720d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x27aec41: mov    rdi,rbx
    0x27aec44: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aec49: mov    esi,0xfffffffd
    0x27aec4e: mov    rdi,rbx
    0x27aec51: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aec56: mov    esi,0xfffffffe
    0x27aec5b: mov    rdi,rbx
    0x27aec5e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27aec63: mov    esi,0xfffffffd
    0x27aec68: mov    rdi,rbx
    0x27aec6b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aec70: lea    rsi,[rip+0x7c69ad]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27aec77: mov    rdi,rbx
    0x27aec7a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aec7f: call   1ea0070 <GameCore::Cache::Lua::IUnitTrade::GetTypeName()@plt>
    0x27aec84: mov    rdi,rbx
    0x27aec87: mov    rsi,rax
    0x27aec8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aec8f: mov    esi,0xfffffffd
    0x27aec94: mov    rdi,rbx
    0x27aec97: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aec9c: mov    esi,0xffffffff
    0x27aeca1: mov    rdi,rbx
    0x27aeca4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aeca9: call   1ea0070 <GameCore::Cache::Lua::IUnitTrade::GetTypeName()@plt>
    0x27aecae: mov    rdi,rbx
    0x27aecb1: mov    rsi,rax
    0x27aecb4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27aecb9: mov    rbp,QWORD PTR [rip+0x136bf48]        # 3b1ac08 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::ms_pkInitializer-0xe8148>
    0x27aecc0: cmp    QWORD PTR [rbp+0x0],0x0
    0x27aecc5: jne    27aeccf
    0x27aecc7: mov    rdi,rbx
    0x27aecca: call   1f7fa00 <GameCore::Cache::Lua::IUnitTrade::Register(lua_State*)@plt>
    0x27aeccf: mov    rbp,QWORD PTR [rbp+0x0]
    0x27aecd3: mov    rax,QWORD PTR [rbp+0x0]
    0x27aecd7: mov    r15,QWORD PTR [rax]
    0x27aecda: mov    rdi,rbx
    0x27aecdd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aece2: mov    rdi,rbp
    0x27aece5: mov    rsi,rbx
    0x27aece8: mov    edx,eax
    0x27aecea: call   r15
    0x27aeced: mov    rdi,rbx
    0x27aecf0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aecf5: mov    r15d,eax
    0x27aecf8: lea    rsi,[rip+0x75ad94]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x27aecff: mov    rdi,rbx
    0x27aed02: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aed07: mov    esi,0xfffffffe
    0x27aed0c: mov    rdi,rbx
    0x27aed0f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27aed14: mov    rdi,rbx
    0x27aed17: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27aed1c: mov    ebp,eax
    0x27aed1e: mov    rdi,rbx
    0x27aed21: mov    rsi,r14
    0x27aed24: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aed29: mov    esi,0xfffffffe
    0x27aed2e: mov    rdi,rbx
    0x27aed31: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x27aed36: mov    esi,0xffffffff
    0x27aed3b: mov    rdi,rbx
    0x27aed3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aed43: test   eax,eax
    0x27aed45: je     27aedeb
    0x27aed4b: mov    esi,0x1
    0x27aed50: mov    rdi,rbx
    0x27aed53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aed58: xor    esi,esi
    0x27aed5a: mov    edx,0x1
    0x27aed5f: mov    rdi,rbx
    0x27aed62: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aed67: mov    rdi,rbx
    0x27aed6a: mov    rsi,r14
    0x27aed6d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aed72: lea    rdx,[rip+0x75a594]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27aed79: mov    esi,0xfffffffe
    0x27aed7e: mov    rdi,rbx
    0x27aed81: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aed86: xor    esi,esi
    0x27aed88: mov    edx,0x1
    0x27aed8d: mov    rdi,rbx
    0x27aed90: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aed95: lea    rsi,[rip+0x75ad0a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x27aed9c: mov    rdi,rbx
    0x27aed9f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aeda4: mov    rdi,rbx
    0x27aeda7: mov    esi,r15d
    0x27aedaa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aedaf: mov    esi,0xfffffffd
    0x27aedb4: mov    rdi,rbx
    0x27aedb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aedbc: mov    esi,0xfffffffe
    0x27aedc1: mov    rdi,rbx
    0x27aedc4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x27aedc9: mov    rdi,rbx
    0x27aedcc: mov    rsi,r14
    0x27aedcf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x27aedd4: mov    esi,0xfffffffe
    0x27aedd9: mov    rdi,rbx
    0x27aeddc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aede1: mov    rdi,rbx
    0x27aede4: mov    esi,ebp
    0x27aede6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x27aedeb: mov    rdi,rbx
    0x27aedee: mov    esi,ebp
    0x27aedf0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27aedf5: mov    rdi,rbx
    0x27aedf8: mov    esi,r15d
    0x27aedfb: add    rsp,0x8
    0x27aedff: pop    rbx
    0x27aee00: pop    r14
    0x27aee02: pop    r15
    0x27aee04: pop    rbp
    0x27aee05: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x27aee0a: mov    rdi,rbx
    0x27aee0d: add    rsp,0x8
    0x27aee11: pop    rbx
    0x27aee12: pop    r14
    0x27aee14: pop    r15
    0x27aee16: pop    rbp
    0x27aee17: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27aebb0";
}
// XP2 pending 0x27b4a90
GameCore::Cache::Unit::Trade * GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27b4a90: push   rbp
    0x27b4a91: push   r15
    0x27b4a93: push   r14
    0x27b4a95: push   r13
    0x27b4a97: push   r12
    0x27b4a99: push   rbx
    0x27b4a9a: push   rax
    0x27b4a9b: mov    r14d,edx
    0x27b4a9e: mov    ebp,esi
    0x27b4aa0: mov    rbx,rdi
    0x27b4aa3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b4aa8: mov    r15d,eax
    0x27b4aab: call   1ea0070 <GameCore::Cache::Lua::IUnitTrade::GetTypeName()@plt>
    0x27b4ab0: mov    rdi,rbx
    0x27b4ab3: mov    esi,ebp
    0x27b4ab5: mov    rdx,rax
    0x27b4ab8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b4abd: test   al,al
    0x27b4abf: je     27b4b0f
    0x27b4ac1: mov    rdi,rbx
    0x27b4ac4: mov    esi,ebp
    0x27b4ac6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b4acb: mov    r13b,0x1
    0x27b4ace: cmp    eax,0x5
    0x27b4ad1: jne    27b4b4f
    0x27b4ad3: lea    rdx,[rip+0x754833]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27b4ada: mov    rdi,rbx
    0x27b4add: mov    esi,ebp
    0x27b4adf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27b4ae4: mov    esi,0xffffffff
    0x27b4ae9: mov    rdi,rbx
    0x27b4aec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b4af1: cmp    eax,0x2
    0x27b4af4: jne    27b4b4f
    0x27b4af6: mov    esi,0xffffffff
    0x27b4afb: mov    rdi,rbx
    0x27b4afe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27b4b03: mov    r12,rax
    0x27b4b06: test   r12,r12
    0x27b4b09: sete   r13b
    0x27b4b0d: jmp    27b4b52
    0x27b4b0f: mov    r13b,0x1
    0x27b4b12: xor    r12d,r12d
    0x27b4b15: test   r13b,r13b
    0x27b4b18: je     27b4b3d
    0x27b4b1a: test   r14b,r14b
    0x27b4b1d: je     27b4b3d
    0x27b4b1f: cmp    ebp,0x1
    0x27b4b22: jne    27b4b35
    0x27b4b24: lea    rsi,[rip+0x7547ed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27b4b2b: xor    eax,eax
    0x27b4b2d: mov    rdi,rbx
    0x27b4b30: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27b4b35: mov    rdi,rbx
    0x27b4b38: call   1e5a4f0 <GameCore::Cache::Lua::IUnitTrade::HandleMissingInstance(lua_State*)@plt>
    0x27b4b3d: mov    rax,r12
    0x27b4b40: add    rsp,0x8
    0x27b4b44: pop    rbx
    0x27b4b45: pop    r12
    0x27b4b47: pop    r13
    0x27b4b49: pop    r14
    0x27b4b4b: pop    r15
    0x27b4b4d: pop    rbp
    0x27b4b4e: ret
    0x27b4b4f: xor    r12d,r12d
    0x27b4b52: mov    rdi,rbx
    0x27b4b55: mov    esi,r15d
    0x27b4b58: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27b4b5d: test   r13b,r13b
    0x27b4b60: jne    27b4b1a
    0x27b4b62: jmp    27b4b3d
    */
    throw "TODO: reconstruct 0x27b4a90";
}
// XP2 pending 0x27b4a80
void GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b4a80: lea    rsi,[rip+0x75486d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27b4a87: xor    eax,eax
    0x27b4a89: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27b4a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>
// XP2 pending 0x2ca1070
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State * L, GameCore::City::Instance * pkType) {
    /* XP2 assembly
    0x2ca1070: push   rbp
    0x2ca1071: push   r15
    0x2ca1073: push   r14
    0x2ca1075: push   rbx
    0x2ca1076: push   rax
    0x2ca1077: mov    r14,rsi
    0x2ca107a: mov    rbx,rdi
    0x2ca107d: test   r14,r14
    0x2ca1080: je     2ca12ca
    0x2ca1086: call   1ee6c70 <GameCore::Lua::ICity::GetTypeName()@plt>
    0x2ca108b: mov    rdi,rbx
    0x2ca108e: mov    rsi,rax
    0x2ca1091: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca1096: mov    esi,0xffffffff
    0x2ca109b: mov    rdi,rbx
    0x2ca109e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca10a3: test   eax,eax
    0x2ca10a5: je     2ca11ad
    0x2ca10ab: mov    esi,0x1
    0x2ca10b0: mov    rdi,rbx
    0x2ca10b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca10b8: xor    esi,esi
    0x2ca10ba: xor    edx,edx
    0x2ca10bc: mov    rdi,rbx
    0x2ca10bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca10c4: lea    rsi,[rip+0x2689c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca10cb: mov    rdi,rbx
    0x2ca10ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca10d3: xor    esi,esi
    0x2ca10d5: xor    edx,edx
    0x2ca10d7: mov    rdi,rbx
    0x2ca10da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca10df: xor    esi,esi
    0x2ca10e1: xor    edx,edx
    0x2ca10e3: mov    rdi,rbx
    0x2ca10e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca10eb: lea    rsi,[rip+0x2689ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca10f2: mov    rdi,rbx
    0x2ca10f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca10fa: lea    rsi,[rip+0x2c4d4d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca1101: mov    rdi,rbx
    0x2ca1104: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca1109: mov    esi,0xfffffffd
    0x2ca110e: mov    rdi,rbx
    0x2ca1111: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca1116: mov    esi,0xfffffffe
    0x2ca111b: mov    rdi,rbx
    0x2ca111e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca1123: mov    esi,0xfffffffd
    0x2ca1128: mov    rdi,rbx
    0x2ca112b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca1130: lea    rsi,[rip+0x2d44ed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca1137: mov    rdi,rbx
    0x2ca113a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca113f: call   1ee6c70 <GameCore::Lua::ICity::GetTypeName()@plt>
    0x2ca1144: mov    rdi,rbx
    0x2ca1147: mov    rsi,rax
    0x2ca114a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca114f: mov    esi,0xfffffffd
    0x2ca1154: mov    rdi,rbx
    0x2ca1157: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca115c: mov    esi,0xffffffff
    0x2ca1161: mov    rdi,rbx
    0x2ca1164: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca1169: call   1ee6c70 <GameCore::Lua::ICity::GetTypeName()@plt>
    0x2ca116e: mov    rdi,rbx
    0x2ca1171: mov    rsi,rax
    0x2ca1174: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca1179: mov    rbp,QWORD PTR [rip+0xe80de0]        # 3b21f60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::ms_pkInitializer-0xe5178>
    0x2ca1180: cmp    QWORD PTR [rbp+0x0],0x0
    0x2ca1185: jne    2ca118f
    0x2ca1187: mov    rdi,rbx
    0x2ca118a: call   1e4ff80 <GameCore::Lua::ICity::Register(lua_State*)@plt>
    0x2ca118f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2ca1193: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca1197: mov    r15,QWORD PTR [rax]
    0x2ca119a: mov    rdi,rbx
    0x2ca119d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca11a2: mov    rdi,rbp
    0x2ca11a5: mov    rsi,rbx
    0x2ca11a8: mov    edx,eax
    0x2ca11aa: call   r15
    0x2ca11ad: mov    rdi,rbx
    0x2ca11b0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca11b5: mov    r15d,eax
    0x2ca11b8: lea    rsi,[rip+0x2688d4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca11bf: mov    rdi,rbx
    0x2ca11c2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca11c7: mov    esi,0xfffffffe
    0x2ca11cc: mov    rdi,rbx
    0x2ca11cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca11d4: mov    rdi,rbx
    0x2ca11d7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca11dc: mov    ebp,eax
    0x2ca11de: mov    rdi,rbx
    0x2ca11e1: mov    rsi,r14
    0x2ca11e4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca11e9: mov    esi,0xfffffffe
    0x2ca11ee: mov    rdi,rbx
    0x2ca11f1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca11f6: mov    esi,0xffffffff
    0x2ca11fb: mov    rdi,rbx
    0x2ca11fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca1203: test   eax,eax
    0x2ca1205: je     2ca12ab
    0x2ca120b: mov    esi,0x1
    0x2ca1210: mov    rdi,rbx
    0x2ca1213: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca1218: xor    esi,esi
    0x2ca121a: mov    edx,0x1
    0x2ca121f: mov    rdi,rbx
    0x2ca1222: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca1227: mov    rdi,rbx
    0x2ca122a: mov    rsi,r14
    0x2ca122d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca1232: lea    rdx,[rip+0x2680d4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca1239: mov    esi,0xfffffffe
    0x2ca123e: mov    rdi,rbx
    0x2ca1241: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1246: xor    esi,esi
    0x2ca1248: mov    edx,0x1
    0x2ca124d: mov    rdi,rbx
    0x2ca1250: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca1255: lea    rsi,[rip+0x26884a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca125c: mov    rdi,rbx
    0x2ca125f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca1264: mov    rdi,rbx
    0x2ca1267: mov    esi,r15d
    0x2ca126a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca126f: mov    esi,0xfffffffd
    0x2ca1274: mov    rdi,rbx
    0x2ca1277: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca127c: mov    esi,0xfffffffe
    0x2ca1281: mov    rdi,rbx
    0x2ca1284: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca1289: mov    rdi,rbx
    0x2ca128c: mov    rsi,r14
    0x2ca128f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca1294: mov    esi,0xfffffffe
    0x2ca1299: mov    rdi,rbx
    0x2ca129c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca12a1: mov    rdi,rbx
    0x2ca12a4: mov    esi,ebp
    0x2ca12a6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca12ab: mov    rdi,rbx
    0x2ca12ae: mov    esi,ebp
    0x2ca12b0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca12b5: mov    rdi,rbx
    0x2ca12b8: mov    esi,r15d
    0x2ca12bb: add    rsp,0x8
    0x2ca12bf: pop    rbx
    0x2ca12c0: pop    r14
    0x2ca12c2: pop    r15
    0x2ca12c4: pop    rbp
    0x2ca12c5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca12ca: mov    rdi,rbx
    0x2ca12cd: add    rsp,0x8
    0x2ca12d1: pop    rbx
    0x2ca12d2: pop    r14
    0x2ca12d4: pop    r15
    0x2ca12d6: pop    rbp
    0x2ca12d7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca1070";
}
// XP2 pending 0x2ca12f0
GameCore::City::Instance * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca12f0: push   rbp
    0x2ca12f1: push   r15
    0x2ca12f3: push   r14
    0x2ca12f5: push   r13
    0x2ca12f7: push   r12
    0x2ca12f9: push   rbx
    0x2ca12fa: push   rax
    0x2ca12fb: mov    r14d,edx
    0x2ca12fe: mov    ebp,esi
    0x2ca1300: mov    rbx,rdi
    0x2ca1303: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca1308: mov    r15d,eax
    0x2ca130b: call   1ee6c70 <GameCore::Lua::ICity::GetTypeName()@plt>
    0x2ca1310: mov    rdi,rbx
    0x2ca1313: mov    esi,ebp
    0x2ca1315: mov    rdx,rax
    0x2ca1318: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca131d: test   al,al
    0x2ca131f: je     2ca136f
    0x2ca1321: mov    rdi,rbx
    0x2ca1324: mov    esi,ebp
    0x2ca1326: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca132b: mov    r13b,0x1
    0x2ca132e: cmp    eax,0x5
    0x2ca1331: jne    2ca13af
    0x2ca1333: lea    rdx,[rip+0x267fd3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca133a: mov    rdi,rbx
    0x2ca133d: mov    esi,ebp
    0x2ca133f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca1344: mov    esi,0xffffffff
    0x2ca1349: mov    rdi,rbx
    0x2ca134c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca1351: cmp    eax,0x2
    0x2ca1354: jne    2ca13af
    0x2ca1356: mov    esi,0xffffffff
    0x2ca135b: mov    rdi,rbx
    0x2ca135e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca1363: mov    r12,rax
    0x2ca1366: test   r12,r12
    0x2ca1369: sete   r13b
    0x2ca136d: jmp    2ca13b2
    0x2ca136f: mov    r13b,0x1
    0x2ca1372: xor    r12d,r12d
    0x2ca1375: test   r13b,r13b
    0x2ca1378: je     2ca139d
    0x2ca137a: test   r14b,r14b
    0x2ca137d: je     2ca139d
    0x2ca137f: cmp    ebp,0x1
    0x2ca1382: jne    2ca1395
    0x2ca1384: lea    rsi,[rip+0x267f8d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca138b: xor    eax,eax
    0x2ca138d: mov    rdi,rbx
    0x2ca1390: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca1395: mov    rdi,rbx
    0x2ca1398: call   1e01770 <GameCore::Lua::ICity::HandleMissingInstance(lua_State*)@plt>
    0x2ca139d: mov    rax,r12
    0x2ca13a0: add    rsp,0x8
    0x2ca13a4: pop    rbx
    0x2ca13a5: pop    r12
    0x2ca13a7: pop    r13
    0x2ca13a9: pop    r14
    0x2ca13ab: pop    r15
    0x2ca13ad: pop    rbp
    0x2ca13ae: ret
    0x2ca13af: xor    r12d,r12d
    0x2ca13b2: mov    rdi,rbx
    0x2ca13b5: mov    esi,r15d
    0x2ca13b8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca13bd: test   r13b,r13b
    0x2ca13c0: jne    2ca137a
    0x2ca13c2: jmp    2ca139d
    */
    throw "TODO: reconstruct 0x2ca12f0";
}
// XP2 pending 0x2ca3010
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca3010: mov    eax,0x2
    0x2ca3015: ret
    */
    throw "TODO: reconstruct 0x2ca3010";
}
// XP2 pending 0x2ca2140
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca2140: lea    rsi,[rip+0x2671ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca2147: xor    eax,eax
    0x2ca2149: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca2140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>
// XP2 pending 0x2cb4000
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::Push(lua_State * L, GameCore::Game::DiplomaticRelations * pkType) {
    /* XP2 assembly
    0x2cb4000: push   rbp
    0x2cb4001: push   r15
    0x2cb4003: push   r14
    0x2cb4005: push   rbx
    0x2cb4006: push   rax
    0x2cb4007: mov    r14,rsi
    0x2cb400a: mov    rbx,rdi
    0x2cb400d: test   r14,r14
    0x2cb4010: je     2cb425a
    0x2cb4016: call   1faf3e0 <GameCore::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x2cb401b: mov    rdi,rbx
    0x2cb401e: mov    rsi,rax
    0x2cb4021: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb4026: mov    esi,0xffffffff
    0x2cb402b: mov    rdi,rbx
    0x2cb402e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4033: test   eax,eax
    0x2cb4035: je     2cb413d
    0x2cb403b: mov    esi,0x1
    0x2cb4040: mov    rdi,rbx
    0x2cb4043: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4048: xor    esi,esi
    0x2cb404a: xor    edx,edx
    0x2cb404c: mov    rdi,rbx
    0x2cb404f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4054: lea    rsi,[rip+0x255a38]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb405b: mov    rdi,rbx
    0x2cb405e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4063: xor    esi,esi
    0x2cb4065: xor    edx,edx
    0x2cb4067: mov    rdi,rbx
    0x2cb406a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb406f: xor    esi,esi
    0x2cb4071: xor    edx,edx
    0x2cb4073: mov    rdi,rbx
    0x2cb4076: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb407b: lea    rsi,[rip+0x255a1d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb4082: mov    rdi,rbx
    0x2cb4085: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb408a: lea    rsi,[rip+0x2b1dbd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb4091: mov    rdi,rbx
    0x2cb4094: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4099: mov    esi,0xfffffffd
    0x2cb409e: mov    rdi,rbx
    0x2cb40a1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb40a6: mov    esi,0xfffffffe
    0x2cb40ab: mov    rdi,rbx
    0x2cb40ae: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb40b3: mov    esi,0xfffffffd
    0x2cb40b8: mov    rdi,rbx
    0x2cb40bb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb40c0: lea    rsi,[rip+0x2c155d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb40c7: mov    rdi,rbx
    0x2cb40ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb40cf: call   1faf3e0 <GameCore::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x2cb40d4: mov    rdi,rbx
    0x2cb40d7: mov    rsi,rax
    0x2cb40da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb40df: mov    esi,0xfffffffd
    0x2cb40e4: mov    rdi,rbx
    0x2cb40e7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb40ec: mov    esi,0xffffffff
    0x2cb40f1: mov    rdi,rbx
    0x2cb40f4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb40f9: call   1faf3e0 <GameCore::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x2cb40fe: mov    rdi,rbx
    0x2cb4101: mov    rsi,rax
    0x2cb4104: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb4109: mov    rbp,QWORD PTR [rip+0xe69798]        # 3b1d8a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::ms_pkInitializer-0xe9870>
    0x2cb4110: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cb4115: jne    2cb411f
    0x2cb4117: mov    rdi,rbx
    0x2cb411a: call   1f8d1e0 <GameCore::Lua::IGameDiplomacy::Register(lua_State*)@plt>
    0x2cb411f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cb4123: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb4127: mov    r15,QWORD PTR [rax]
    0x2cb412a: mov    rdi,rbx
    0x2cb412d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4132: mov    rdi,rbp
    0x2cb4135: mov    rsi,rbx
    0x2cb4138: mov    edx,eax
    0x2cb413a: call   r15
    0x2cb413d: mov    rdi,rbx
    0x2cb4140: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4145: mov    r15d,eax
    0x2cb4148: lea    rsi,[rip+0x255944]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb414f: mov    rdi,rbx
    0x2cb4152: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4157: mov    esi,0xfffffffe
    0x2cb415c: mov    rdi,rbx
    0x2cb415f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4164: mov    rdi,rbx
    0x2cb4167: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb416c: mov    ebp,eax
    0x2cb416e: mov    rdi,rbx
    0x2cb4171: mov    rsi,r14
    0x2cb4174: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4179: mov    esi,0xfffffffe
    0x2cb417e: mov    rdi,rbx
    0x2cb4181: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4186: mov    esi,0xffffffff
    0x2cb418b: mov    rdi,rbx
    0x2cb418e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4193: test   eax,eax
    0x2cb4195: je     2cb423b
    0x2cb419b: mov    esi,0x1
    0x2cb41a0: mov    rdi,rbx
    0x2cb41a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb41a8: xor    esi,esi
    0x2cb41aa: mov    edx,0x1
    0x2cb41af: mov    rdi,rbx
    0x2cb41b2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb41b7: mov    rdi,rbx
    0x2cb41ba: mov    rsi,r14
    0x2cb41bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb41c2: lea    rdx,[rip+0x255144]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb41c9: mov    esi,0xfffffffe
    0x2cb41ce: mov    rdi,rbx
    0x2cb41d1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb41d6: xor    esi,esi
    0x2cb41d8: mov    edx,0x1
    0x2cb41dd: mov    rdi,rbx
    0x2cb41e0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb41e5: lea    rsi,[rip+0x2558ba]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb41ec: mov    rdi,rbx
    0x2cb41ef: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb41f4: mov    rdi,rbx
    0x2cb41f7: mov    esi,r15d
    0x2cb41fa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb41ff: mov    esi,0xfffffffd
    0x2cb4204: mov    rdi,rbx
    0x2cb4207: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb420c: mov    esi,0xfffffffe
    0x2cb4211: mov    rdi,rbx
    0x2cb4214: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4219: mov    rdi,rbx
    0x2cb421c: mov    rsi,r14
    0x2cb421f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4224: mov    esi,0xfffffffe
    0x2cb4229: mov    rdi,rbx
    0x2cb422c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4231: mov    rdi,rbx
    0x2cb4234: mov    esi,ebp
    0x2cb4236: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb423b: mov    rdi,rbx
    0x2cb423e: mov    esi,ebp
    0x2cb4240: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4245: mov    rdi,rbx
    0x2cb4248: mov    esi,r15d
    0x2cb424b: add    rsp,0x8
    0x2cb424f: pop    rbx
    0x2cb4250: pop    r14
    0x2cb4252: pop    r15
    0x2cb4254: pop    rbp
    0x2cb4255: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb425a: mov    rdi,rbx
    0x2cb425d: add    rsp,0x8
    0x2cb4261: pop    rbx
    0x2cb4262: pop    r14
    0x2cb4264: pop    r15
    0x2cb4266: pop    rbp
    0x2cb4267: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb4000";
}
// XP2 pending 0x2cb7a50
GameCore::Game::DiplomaticRelations * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cb7a50: push   rbp
    0x2cb7a51: push   r15
    0x2cb7a53: push   r14
    0x2cb7a55: push   r13
    0x2cb7a57: push   r12
    0x2cb7a59: push   rbx
    0x2cb7a5a: push   rax
    0x2cb7a5b: mov    r14d,edx
    0x2cb7a5e: mov    ebp,esi
    0x2cb7a60: mov    rbx,rdi
    0x2cb7a63: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb7a68: mov    r15d,eax
    0x2cb7a6b: call   1faf3e0 <GameCore::Lua::IGameDiplomacy::GetTypeName()@plt>
    0x2cb7a70: mov    rdi,rbx
    0x2cb7a73: mov    esi,ebp
    0x2cb7a75: mov    rdx,rax
    0x2cb7a78: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cb7a7d: test   al,al
    0x2cb7a7f: je     2cb7acf
    0x2cb7a81: mov    rdi,rbx
    0x2cb7a84: mov    esi,ebp
    0x2cb7a86: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb7a8b: mov    r13b,0x1
    0x2cb7a8e: cmp    eax,0x5
    0x2cb7a91: jne    2cb7b0f
    0x2cb7a93: lea    rdx,[rip+0x251873]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb7a9a: mov    rdi,rbx
    0x2cb7a9d: mov    esi,ebp
    0x2cb7a9f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb7aa4: mov    esi,0xffffffff
    0x2cb7aa9: mov    rdi,rbx
    0x2cb7aac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb7ab1: cmp    eax,0x2
    0x2cb7ab4: jne    2cb7b0f
    0x2cb7ab6: mov    esi,0xffffffff
    0x2cb7abb: mov    rdi,rbx
    0x2cb7abe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb7ac3: mov    r12,rax
    0x2cb7ac6: test   r12,r12
    0x2cb7ac9: sete   r13b
    0x2cb7acd: jmp    2cb7b12
    0x2cb7acf: mov    r13b,0x1
    0x2cb7ad2: xor    r12d,r12d
    0x2cb7ad5: test   r13b,r13b
    0x2cb7ad8: je     2cb7afd
    0x2cb7ada: test   r14b,r14b
    0x2cb7add: je     2cb7afd
    0x2cb7adf: cmp    ebp,0x1
    0x2cb7ae2: jne    2cb7af5
    0x2cb7ae4: lea    rsi,[rip+0x25182d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cb7aeb: xor    eax,eax
    0x2cb7aed: mov    rdi,rbx
    0x2cb7af0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb7af5: mov    rdi,rbx
    0x2cb7af8: call   1ec2270 <GameCore::Lua::IGameDiplomacy::HandleMissingInstance(lua_State*)@plt>
    0x2cb7afd: mov    rax,r12
    0x2cb7b00: add    rsp,0x8
    0x2cb7b04: pop    rbx
    0x2cb7b05: pop    r12
    0x2cb7b07: pop    r13
    0x2cb7b09: pop    r14
    0x2cb7b0b: pop    r15
    0x2cb7b0d: pop    rbp
    0x2cb7b0e: ret
    0x2cb7b0f: xor    r12d,r12d
    0x2cb7b12: mov    rdi,rbx
    0x2cb7b15: mov    esi,r15d
    0x2cb7b18: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cb7b1d: test   r13b,r13b
    0x2cb7b20: jne    2cb7ada
    0x2cb7b22: jmp    2cb7afd
    */
    throw "TODO: reconstruct 0x2cb7a50";
}
// XP2 pending 0x2cb7a40
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cb7a40: mov    eax,0x2
    0x2cb7a45: ret
    */
    throw "TODO: reconstruct 0x2cb7a40";
}
// XP2 pending 0x2cb79a0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cb79a0: lea    rsi,[rip+0x25194d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cb79a7: xor    eax,eax
    0x2cb79a9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cb79a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>
// XP2 pending 0x2cea4f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::Push(lua_State * L, GameCore::Game::Eras * pkType) {
    /* XP2 assembly
    0x2cea4f0: push   rbp
    0x2cea4f1: push   r15
    0x2cea4f3: push   r14
    0x2cea4f5: push   rbx
    0x2cea4f6: push   rax
    0x2cea4f7: mov    r14,rsi
    0x2cea4fa: mov    rbx,rdi
    0x2cea4fd: test   r14,r14
    0x2cea500: je     2cea74a
    0x2cea506: call   1f23ed0 <GameCore::Lua::IGameEras::GetTypeName()@plt>
    0x2cea50b: mov    rdi,rbx
    0x2cea50e: mov    rsi,rax
    0x2cea511: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cea516: mov    esi,0xffffffff
    0x2cea51b: mov    rdi,rbx
    0x2cea51e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cea523: test   eax,eax
    0x2cea525: je     2cea62d
    0x2cea52b: mov    esi,0x1
    0x2cea530: mov    rdi,rbx
    0x2cea533: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cea538: xor    esi,esi
    0x2cea53a: xor    edx,edx
    0x2cea53c: mov    rdi,rbx
    0x2cea53f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea544: lea    rsi,[rip+0x21f548]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cea54b: mov    rdi,rbx
    0x2cea54e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea553: xor    esi,esi
    0x2cea555: xor    edx,edx
    0x2cea557: mov    rdi,rbx
    0x2cea55a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea55f: xor    esi,esi
    0x2cea561: xor    edx,edx
    0x2cea563: mov    rdi,rbx
    0x2cea566: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea56b: lea    rsi,[rip+0x21f52d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cea572: mov    rdi,rbx
    0x2cea575: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea57a: lea    rsi,[rip+0x27b8cd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cea581: mov    rdi,rbx
    0x2cea584: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea589: mov    esi,0xfffffffd
    0x2cea58e: mov    rdi,rbx
    0x2cea591: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea596: mov    esi,0xfffffffe
    0x2cea59b: mov    rdi,rbx
    0x2cea59e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cea5a3: mov    esi,0xfffffffd
    0x2cea5a8: mov    rdi,rbx
    0x2cea5ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea5b0: lea    rsi,[rip+0x28b06d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cea5b7: mov    rdi,rbx
    0x2cea5ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea5bf: call   1f23ed0 <GameCore::Lua::IGameEras::GetTypeName()@plt>
    0x2cea5c4: mov    rdi,rbx
    0x2cea5c7: mov    rsi,rax
    0x2cea5ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea5cf: mov    esi,0xfffffffd
    0x2cea5d4: mov    rdi,rbx
    0x2cea5d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea5dc: mov    esi,0xffffffff
    0x2cea5e1: mov    rdi,rbx
    0x2cea5e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea5e9: call   1f23ed0 <GameCore::Lua::IGameEras::GetTypeName()@plt>
    0x2cea5ee: mov    rdi,rbx
    0x2cea5f1: mov    rsi,rax
    0x2cea5f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cea5f9: mov    rbp,QWORD PTR [rip+0xe28908]        # 3b12f08 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::ms_pkInitializer-0xf4250>
    0x2cea600: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cea605: jne    2cea60f
    0x2cea607: mov    rdi,rbx
    0x2cea60a: call   1ea96d0 <GameCore::Lua::IGameEras::Register(lua_State*)@plt>
    0x2cea60f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cea613: mov    rax,QWORD PTR [rbp+0x0]
    0x2cea617: mov    r15,QWORD PTR [rax]
    0x2cea61a: mov    rdi,rbx
    0x2cea61d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea622: mov    rdi,rbp
    0x2cea625: mov    rsi,rbx
    0x2cea628: mov    edx,eax
    0x2cea62a: call   r15
    0x2cea62d: mov    rdi,rbx
    0x2cea630: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea635: mov    r15d,eax
    0x2cea638: lea    rsi,[rip+0x21f454]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cea63f: mov    rdi,rbx
    0x2cea642: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea647: mov    esi,0xfffffffe
    0x2cea64c: mov    rdi,rbx
    0x2cea64f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cea654: mov    rdi,rbx
    0x2cea657: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea65c: mov    ebp,eax
    0x2cea65e: mov    rdi,rbx
    0x2cea661: mov    rsi,r14
    0x2cea664: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea669: mov    esi,0xfffffffe
    0x2cea66e: mov    rdi,rbx
    0x2cea671: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cea676: mov    esi,0xffffffff
    0x2cea67b: mov    rdi,rbx
    0x2cea67e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cea683: test   eax,eax
    0x2cea685: je     2cea72b
    0x2cea68b: mov    esi,0x1
    0x2cea690: mov    rdi,rbx
    0x2cea693: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cea698: xor    esi,esi
    0x2cea69a: mov    edx,0x1
    0x2cea69f: mov    rdi,rbx
    0x2cea6a2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea6a7: mov    rdi,rbx
    0x2cea6aa: mov    rsi,r14
    0x2cea6ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea6b2: lea    rdx,[rip+0x21ec54]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cea6b9: mov    esi,0xfffffffe
    0x2cea6be: mov    rdi,rbx
    0x2cea6c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cea6c6: xor    esi,esi
    0x2cea6c8: mov    edx,0x1
    0x2cea6cd: mov    rdi,rbx
    0x2cea6d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea6d5: lea    rsi,[rip+0x21f3ca]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cea6dc: mov    rdi,rbx
    0x2cea6df: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea6e4: mov    rdi,rbx
    0x2cea6e7: mov    esi,r15d
    0x2cea6ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea6ef: mov    esi,0xfffffffd
    0x2cea6f4: mov    rdi,rbx
    0x2cea6f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea6fc: mov    esi,0xfffffffe
    0x2cea701: mov    rdi,rbx
    0x2cea704: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cea709: mov    rdi,rbx
    0x2cea70c: mov    rsi,r14
    0x2cea70f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea714: mov    esi,0xfffffffe
    0x2cea719: mov    rdi,rbx
    0x2cea71c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea721: mov    rdi,rbx
    0x2cea724: mov    esi,ebp
    0x2cea726: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea72b: mov    rdi,rbx
    0x2cea72e: mov    esi,ebp
    0x2cea730: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cea735: mov    rdi,rbx
    0x2cea738: mov    esi,r15d
    0x2cea73b: add    rsp,0x8
    0x2cea73f: pop    rbx
    0x2cea740: pop    r14
    0x2cea742: pop    r15
    0x2cea744: pop    rbp
    0x2cea745: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cea74a: mov    rdi,rbx
    0x2cea74d: add    rsp,0x8
    0x2cea751: pop    rbx
    0x2cea752: pop    r14
    0x2cea754: pop    r15
    0x2cea756: pop    rbp
    0x2cea757: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cea4f0";
}
// XP2 pending 0x2cbd260
GameCore::Game::Eras * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cbd260: push   rbp
    0x2cbd261: push   r15
    0x2cbd263: push   r14
    0x2cbd265: push   r13
    0x2cbd267: push   r12
    0x2cbd269: push   rbx
    0x2cbd26a: push   rax
    0x2cbd26b: mov    r14d,edx
    0x2cbd26e: mov    ebp,esi
    0x2cbd270: mov    rbx,rdi
    0x2cbd273: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cbd278: mov    r15d,eax
    0x2cbd27b: call   1f23ed0 <GameCore::Lua::IGameEras::GetTypeName()@plt>
    0x2cbd280: mov    rdi,rbx
    0x2cbd283: mov    esi,ebp
    0x2cbd285: mov    rdx,rax
    0x2cbd288: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cbd28d: test   al,al
    0x2cbd28f: je     2cbd2df
    0x2cbd291: mov    rdi,rbx
    0x2cbd294: mov    esi,ebp
    0x2cbd296: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cbd29b: mov    r13b,0x1
    0x2cbd29e: cmp    eax,0x5
    0x2cbd2a1: jne    2cbd31f
    0x2cbd2a3: lea    rdx,[rip+0x24c063]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cbd2aa: mov    rdi,rbx
    0x2cbd2ad: mov    esi,ebp
    0x2cbd2af: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cbd2b4: mov    esi,0xffffffff
    0x2cbd2b9: mov    rdi,rbx
    0x2cbd2bc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cbd2c1: cmp    eax,0x2
    0x2cbd2c4: jne    2cbd31f
    0x2cbd2c6: mov    esi,0xffffffff
    0x2cbd2cb: mov    rdi,rbx
    0x2cbd2ce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cbd2d3: mov    r12,rax
    0x2cbd2d6: test   r12,r12
    0x2cbd2d9: sete   r13b
    0x2cbd2dd: jmp    2cbd322
    0x2cbd2df: mov    r13b,0x1
    0x2cbd2e2: xor    r12d,r12d
    0x2cbd2e5: test   r13b,r13b
    0x2cbd2e8: je     2cbd30d
    0x2cbd2ea: test   r14b,r14b
    0x2cbd2ed: je     2cbd30d
    0x2cbd2ef: cmp    ebp,0x1
    0x2cbd2f2: jne    2cbd305
    0x2cbd2f4: lea    rsi,[rip+0x24c01d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cbd2fb: xor    eax,eax
    0x2cbd2fd: mov    rdi,rbx
    0x2cbd300: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cbd305: mov    rdi,rbx
    0x2cbd308: call   1f6c400 <GameCore::Lua::IGameEras::HandleMissingInstance(lua_State*)@plt>
    0x2cbd30d: mov    rax,r12
    0x2cbd310: add    rsp,0x8
    0x2cbd314: pop    rbx
    0x2cbd315: pop    r12
    0x2cbd317: pop    r13
    0x2cbd319: pop    r14
    0x2cbd31b: pop    r15
    0x2cbd31d: pop    rbp
    0x2cbd31e: ret
    0x2cbd31f: xor    r12d,r12d
    0x2cbd322: mov    rdi,rbx
    0x2cbd325: mov    esi,r15d
    0x2cbd328: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cbd32d: test   r13b,r13b
    0x2cbd330: jne    2cbd2ea
    0x2cbd332: jmp    2cbd30d
    */
    throw "TODO: reconstruct 0x2cbd260";
}
// XP2 pending 0x2cbd1d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbd1d0: lea    rsi,[rip+0x24c11d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cbd1d7: xor    eax,eax
    0x2cbd1d9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cbd1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>
// XP2 pending 0x2cb4960
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::Push(lua_State * L, GameCore::Game::Fallout::Manager * pkType) {
    /* XP2 assembly
    0x2cb4960: push   rbp
    0x2cb4961: push   r15
    0x2cb4963: push   r14
    0x2cb4965: push   rbx
    0x2cb4966: push   rax
    0x2cb4967: mov    r14,rsi
    0x2cb496a: mov    rbx,rdi
    0x2cb496d: test   r14,r14
    0x2cb4970: je     2cb4bba
    0x2cb4976: call   1eaa980 <GameCore::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x2cb497b: mov    rdi,rbx
    0x2cb497e: mov    rsi,rax
    0x2cb4981: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb4986: mov    esi,0xffffffff
    0x2cb498b: mov    rdi,rbx
    0x2cb498e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4993: test   eax,eax
    0x2cb4995: je     2cb4a9d
    0x2cb499b: mov    esi,0x1
    0x2cb49a0: mov    rdi,rbx
    0x2cb49a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb49a8: xor    esi,esi
    0x2cb49aa: xor    edx,edx
    0x2cb49ac: mov    rdi,rbx
    0x2cb49af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb49b4: lea    rsi,[rip+0x2550d8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb49bb: mov    rdi,rbx
    0x2cb49be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb49c3: xor    esi,esi
    0x2cb49c5: xor    edx,edx
    0x2cb49c7: mov    rdi,rbx
    0x2cb49ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb49cf: xor    esi,esi
    0x2cb49d1: xor    edx,edx
    0x2cb49d3: mov    rdi,rbx
    0x2cb49d6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb49db: lea    rsi,[rip+0x2550bd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb49e2: mov    rdi,rbx
    0x2cb49e5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb49ea: lea    rsi,[rip+0x2b145d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb49f1: mov    rdi,rbx
    0x2cb49f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb49f9: mov    esi,0xfffffffd
    0x2cb49fe: mov    rdi,rbx
    0x2cb4a01: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4a06: mov    esi,0xfffffffe
    0x2cb4a0b: mov    rdi,rbx
    0x2cb4a0e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4a13: mov    esi,0xfffffffd
    0x2cb4a18: mov    rdi,rbx
    0x2cb4a1b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4a20: lea    rsi,[rip+0x2c0bfd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb4a27: mov    rdi,rbx
    0x2cb4a2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4a2f: call   1eaa980 <GameCore::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x2cb4a34: mov    rdi,rbx
    0x2cb4a37: mov    rsi,rax
    0x2cb4a3a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4a3f: mov    esi,0xfffffffd
    0x2cb4a44: mov    rdi,rbx
    0x2cb4a47: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4a4c: mov    esi,0xffffffff
    0x2cb4a51: mov    rdi,rbx
    0x2cb4a54: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4a59: call   1eaa980 <GameCore::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x2cb4a5e: mov    rdi,rbx
    0x2cb4a61: mov    rsi,rax
    0x2cb4a64: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb4a69: mov    rbp,QWORD PTR [rip+0xe623b0]        # 3b16e20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::ms_pkInitializer-0xf02d8>
    0x2cb4a70: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cb4a75: jne    2cb4a7f
    0x2cb4a77: mov    rdi,rbx
    0x2cb4a7a: call   1e75800 <GameCore::Lua::IGameFalloutManager::Register(lua_State*)@plt>
    0x2cb4a7f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cb4a83: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb4a87: mov    r15,QWORD PTR [rax]
    0x2cb4a8a: mov    rdi,rbx
    0x2cb4a8d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4a92: mov    rdi,rbp
    0x2cb4a95: mov    rsi,rbx
    0x2cb4a98: mov    edx,eax
    0x2cb4a9a: call   r15
    0x2cb4a9d: mov    rdi,rbx
    0x2cb4aa0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4aa5: mov    r15d,eax
    0x2cb4aa8: lea    rsi,[rip+0x254fe4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb4aaf: mov    rdi,rbx
    0x2cb4ab2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4ab7: mov    esi,0xfffffffe
    0x2cb4abc: mov    rdi,rbx
    0x2cb4abf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4ac4: mov    rdi,rbx
    0x2cb4ac7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4acc: mov    ebp,eax
    0x2cb4ace: mov    rdi,rbx
    0x2cb4ad1: mov    rsi,r14
    0x2cb4ad4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4ad9: mov    esi,0xfffffffe
    0x2cb4ade: mov    rdi,rbx
    0x2cb4ae1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4ae6: mov    esi,0xffffffff
    0x2cb4aeb: mov    rdi,rbx
    0x2cb4aee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4af3: test   eax,eax
    0x2cb4af5: je     2cb4b9b
    0x2cb4afb: mov    esi,0x1
    0x2cb4b00: mov    rdi,rbx
    0x2cb4b03: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4b08: xor    esi,esi
    0x2cb4b0a: mov    edx,0x1
    0x2cb4b0f: mov    rdi,rbx
    0x2cb4b12: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4b17: mov    rdi,rbx
    0x2cb4b1a: mov    rsi,r14
    0x2cb4b1d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4b22: lea    rdx,[rip+0x2547e4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb4b29: mov    esi,0xfffffffe
    0x2cb4b2e: mov    rdi,rbx
    0x2cb4b31: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb4b36: xor    esi,esi
    0x2cb4b38: mov    edx,0x1
    0x2cb4b3d: mov    rdi,rbx
    0x2cb4b40: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4b45: lea    rsi,[rip+0x254f5a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb4b4c: mov    rdi,rbx
    0x2cb4b4f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4b54: mov    rdi,rbx
    0x2cb4b57: mov    esi,r15d
    0x2cb4b5a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4b5f: mov    esi,0xfffffffd
    0x2cb4b64: mov    rdi,rbx
    0x2cb4b67: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4b6c: mov    esi,0xfffffffe
    0x2cb4b71: mov    rdi,rbx
    0x2cb4b74: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4b79: mov    rdi,rbx
    0x2cb4b7c: mov    rsi,r14
    0x2cb4b7f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4b84: mov    esi,0xfffffffe
    0x2cb4b89: mov    rdi,rbx
    0x2cb4b8c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4b91: mov    rdi,rbx
    0x2cb4b94: mov    esi,ebp
    0x2cb4b96: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4b9b: mov    rdi,rbx
    0x2cb4b9e: mov    esi,ebp
    0x2cb4ba0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4ba5: mov    rdi,rbx
    0x2cb4ba8: mov    esi,r15d
    0x2cb4bab: add    rsp,0x8
    0x2cb4baf: pop    rbx
    0x2cb4bb0: pop    r14
    0x2cb4bb2: pop    r15
    0x2cb4bb4: pop    rbp
    0x2cb4bb5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4bba: mov    rdi,rbx
    0x2cb4bbd: add    rsp,0x8
    0x2cb4bc1: pop    rbx
    0x2cb4bc2: pop    r14
    0x2cb4bc4: pop    r15
    0x2cb4bc6: pop    rbp
    0x2cb4bc7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb4960";
}
// XP2 pending 0x2cb1b50
GameCore::Game::Fallout::Manager * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cb1b50: push   rbp
    0x2cb1b51: push   r15
    0x2cb1b53: push   r14
    0x2cb1b55: push   r13
    0x2cb1b57: push   r12
    0x2cb1b59: push   rbx
    0x2cb1b5a: push   rax
    0x2cb1b5b: mov    r14d,edx
    0x2cb1b5e: mov    ebp,esi
    0x2cb1b60: mov    rbx,rdi
    0x2cb1b63: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb1b68: mov    r15d,eax
    0x2cb1b6b: call   1eaa980 <GameCore::Lua::IGameFalloutManager::GetTypeName()@plt>
    0x2cb1b70: mov    rdi,rbx
    0x2cb1b73: mov    esi,ebp
    0x2cb1b75: mov    rdx,rax
    0x2cb1b78: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cb1b7d: test   al,al
    0x2cb1b7f: je     2cb1bcf
    0x2cb1b81: mov    rdi,rbx
    0x2cb1b84: mov    esi,ebp
    0x2cb1b86: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb1b8b: mov    r13b,0x1
    0x2cb1b8e: cmp    eax,0x5
    0x2cb1b91: jne    2cb1c0f
    0x2cb1b93: lea    rdx,[rip+0x257773]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb1b9a: mov    rdi,rbx
    0x2cb1b9d: mov    esi,ebp
    0x2cb1b9f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb1ba4: mov    esi,0xffffffff
    0x2cb1ba9: mov    rdi,rbx
    0x2cb1bac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb1bb1: cmp    eax,0x2
    0x2cb1bb4: jne    2cb1c0f
    0x2cb1bb6: mov    esi,0xffffffff
    0x2cb1bbb: mov    rdi,rbx
    0x2cb1bbe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb1bc3: mov    r12,rax
    0x2cb1bc6: test   r12,r12
    0x2cb1bc9: sete   r13b
    0x2cb1bcd: jmp    2cb1c12
    0x2cb1bcf: mov    r13b,0x1
    0x2cb1bd2: xor    r12d,r12d
    0x2cb1bd5: test   r13b,r13b
    0x2cb1bd8: je     2cb1bfd
    0x2cb1bda: test   r14b,r14b
    0x2cb1bdd: je     2cb1bfd
    0x2cb1bdf: cmp    ebp,0x1
    0x2cb1be2: jne    2cb1bf5
    0x2cb1be4: lea    rsi,[rip+0x25772d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cb1beb: xor    eax,eax
    0x2cb1bed: mov    rdi,rbx
    0x2cb1bf0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb1bf5: mov    rdi,rbx
    0x2cb1bf8: call   1f06300 <GameCore::Lua::IGameFalloutManager::HandleMissingInstance(lua_State*)@plt>
    0x2cb1bfd: mov    rax,r12
    0x2cb1c00: add    rsp,0x8
    0x2cb1c04: pop    rbx
    0x2cb1c05: pop    r12
    0x2cb1c07: pop    r13
    0x2cb1c09: pop    r14
    0x2cb1c0b: pop    r15
    0x2cb1c0d: pop    rbp
    0x2cb1c0e: ret
    0x2cb1c0f: xor    r12d,r12d
    0x2cb1c12: mov    rdi,rbx
    0x2cb1c15: mov    esi,r15d
    0x2cb1c18: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cb1c1d: test   r13b,r13b
    0x2cb1c20: jne    2cb1bda
    0x2cb1c22: jmp    2cb1bfd
    */
    throw "TODO: reconstruct 0x2cb1b50";
}
// XP2 pending 0x2cb1b40
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cb1b40: lea    rsi,[rip+0x2577ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cb1b47: xor    eax,eax
    0x2cb1b49: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cb1b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>
// XP2 pending 0x2cb4bd0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>::Push(lua_State * L, GameCore::Game::HeroesManager * pkType) {
    /* XP2 assembly
    0x2cb4bd0: push   rbp
    0x2cb4bd1: push   r15
    0x2cb4bd3: push   r14
    0x2cb4bd5: push   rbx
    0x2cb4bd6: push   rax
    0x2cb4bd7: mov    r14,rsi
    0x2cb4bda: mov    rbx,rdi
    0x2cb4bdd: test   r14,r14
    0x2cb4be0: je     2cb4e2a
    0x2cb4be6: call   1e79d10 <GameCore::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x2cb4beb: mov    rdi,rbx
    0x2cb4bee: mov    rsi,rax
    0x2cb4bf1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb4bf6: mov    esi,0xffffffff
    0x2cb4bfb: mov    rdi,rbx
    0x2cb4bfe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4c03: test   eax,eax
    0x2cb4c05: je     2cb4d0d
    0x2cb4c0b: mov    esi,0x1
    0x2cb4c10: mov    rdi,rbx
    0x2cb4c13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4c18: xor    esi,esi
    0x2cb4c1a: xor    edx,edx
    0x2cb4c1c: mov    rdi,rbx
    0x2cb4c1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4c24: lea    rsi,[rip+0x254e68]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb4c2b: mov    rdi,rbx
    0x2cb4c2e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4c33: xor    esi,esi
    0x2cb4c35: xor    edx,edx
    0x2cb4c37: mov    rdi,rbx
    0x2cb4c3a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4c3f: xor    esi,esi
    0x2cb4c41: xor    edx,edx
    0x2cb4c43: mov    rdi,rbx
    0x2cb4c46: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4c4b: lea    rsi,[rip+0x254e4d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb4c52: mov    rdi,rbx
    0x2cb4c55: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4c5a: lea    rsi,[rip+0x2b11ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb4c61: mov    rdi,rbx
    0x2cb4c64: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4c69: mov    esi,0xfffffffd
    0x2cb4c6e: mov    rdi,rbx
    0x2cb4c71: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4c76: mov    esi,0xfffffffe
    0x2cb4c7b: mov    rdi,rbx
    0x2cb4c7e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4c83: mov    esi,0xfffffffd
    0x2cb4c88: mov    rdi,rbx
    0x2cb4c8b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4c90: lea    rsi,[rip+0x2c098d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb4c97: mov    rdi,rbx
    0x2cb4c9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4c9f: call   1e79d10 <GameCore::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x2cb4ca4: mov    rdi,rbx
    0x2cb4ca7: mov    rsi,rax
    0x2cb4caa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4caf: mov    esi,0xfffffffd
    0x2cb4cb4: mov    rdi,rbx
    0x2cb4cb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4cbc: mov    esi,0xffffffff
    0x2cb4cc1: mov    rdi,rbx
    0x2cb4cc4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4cc9: call   1e79d10 <GameCore::Lua::IGameHeroesManager::GetTypeName()@plt>
    0x2cb4cce: mov    rdi,rbx
    0x2cb4cd1: mov    rsi,rax
    0x2cb4cd4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb4cd9: mov    rbp,QWORD PTR [rip+0xe5ad10]        # 3b0f9f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>::ms_pkInitializer-0xf7738>
    0x2cb4ce0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cb4ce5: jne    2cb4cef
    0x2cb4ce7: mov    rdi,rbx
    0x2cb4cea: call   1e77e60 <GameCore::Lua::IGameHeroesManager::Register(lua_State*)@plt>
    0x2cb4cef: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cb4cf3: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb4cf7: mov    r15,QWORD PTR [rax]
    0x2cb4cfa: mov    rdi,rbx
    0x2cb4cfd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4d02: mov    rdi,rbp
    0x2cb4d05: mov    rsi,rbx
    0x2cb4d08: mov    edx,eax
    0x2cb4d0a: call   r15
    0x2cb4d0d: mov    rdi,rbx
    0x2cb4d10: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4d15: mov    r15d,eax
    0x2cb4d18: lea    rsi,[rip+0x254d74]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb4d1f: mov    rdi,rbx
    0x2cb4d22: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4d27: mov    esi,0xfffffffe
    0x2cb4d2c: mov    rdi,rbx
    0x2cb4d2f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4d34: mov    rdi,rbx
    0x2cb4d37: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4d3c: mov    ebp,eax
    0x2cb4d3e: mov    rdi,rbx
    0x2cb4d41: mov    rsi,r14
    0x2cb4d44: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4d49: mov    esi,0xfffffffe
    0x2cb4d4e: mov    rdi,rbx
    0x2cb4d51: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4d56: mov    esi,0xffffffff
    0x2cb4d5b: mov    rdi,rbx
    0x2cb4d5e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4d63: test   eax,eax
    0x2cb4d65: je     2cb4e0b
    0x2cb4d6b: mov    esi,0x1
    0x2cb4d70: mov    rdi,rbx
    0x2cb4d73: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4d78: xor    esi,esi
    0x2cb4d7a: mov    edx,0x1
    0x2cb4d7f: mov    rdi,rbx
    0x2cb4d82: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4d87: mov    rdi,rbx
    0x2cb4d8a: mov    rsi,r14
    0x2cb4d8d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4d92: lea    rdx,[rip+0x254574]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb4d99: mov    esi,0xfffffffe
    0x2cb4d9e: mov    rdi,rbx
    0x2cb4da1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb4da6: xor    esi,esi
    0x2cb4da8: mov    edx,0x1
    0x2cb4dad: mov    rdi,rbx
    0x2cb4db0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4db5: lea    rsi,[rip+0x254cea]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb4dbc: mov    rdi,rbx
    0x2cb4dbf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4dc4: mov    rdi,rbx
    0x2cb4dc7: mov    esi,r15d
    0x2cb4dca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4dcf: mov    esi,0xfffffffd
    0x2cb4dd4: mov    rdi,rbx
    0x2cb4dd7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4ddc: mov    esi,0xfffffffe
    0x2cb4de1: mov    rdi,rbx
    0x2cb4de4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4de9: mov    rdi,rbx
    0x2cb4dec: mov    rsi,r14
    0x2cb4def: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4df4: mov    esi,0xfffffffe
    0x2cb4df9: mov    rdi,rbx
    0x2cb4dfc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4e01: mov    rdi,rbx
    0x2cb4e04: mov    esi,ebp
    0x2cb4e06: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4e0b: mov    rdi,rbx
    0x2cb4e0e: mov    esi,ebp
    0x2cb4e10: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4e15: mov    rdi,rbx
    0x2cb4e18: mov    esi,r15d
    0x2cb4e1b: add    rsp,0x8
    0x2cb4e1f: pop    rbx
    0x2cb4e20: pop    r14
    0x2cb4e22: pop    r15
    0x2cb4e24: pop    rbp
    0x2cb4e25: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4e2a: mov    rdi,rbx
    0x2cb4e2d: add    rsp,0x8
    0x2cb4e31: pop    rbx
    0x2cb4e32: pop    r14
    0x2cb4e34: pop    r15
    0x2cb4e36: pop    rbp
    0x2cb4e37: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb4bd0";
}
// XP2 pending 0x2cbe0b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbe0b0: lea    rsi,[rip+0x24b23d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cbe0b7: xor    eax,eax
    0x2cbe0b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cbe0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>
// XP2 pending 0x2cb4e40
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::Push(lua_State * L, GameCore::Game::Religion * pkType) {
    /* XP2 assembly
    0x2cb4e40: push   rbp
    0x2cb4e41: push   r15
    0x2cb4e43: push   r14
    0x2cb4e45: push   rbx
    0x2cb4e46: push   rax
    0x2cb4e47: mov    r14,rsi
    0x2cb4e4a: mov    rbx,rdi
    0x2cb4e4d: test   r14,r14
    0x2cb4e50: je     2cb509a
    0x2cb4e56: call   1ef53a0 <GameCore::Lua::IGameReligion::GetTypeName()@plt>
    0x2cb4e5b: mov    rdi,rbx
    0x2cb4e5e: mov    rsi,rax
    0x2cb4e61: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb4e66: mov    esi,0xffffffff
    0x2cb4e6b: mov    rdi,rbx
    0x2cb4e6e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4e73: test   eax,eax
    0x2cb4e75: je     2cb4f7d
    0x2cb4e7b: mov    esi,0x1
    0x2cb4e80: mov    rdi,rbx
    0x2cb4e83: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4e88: xor    esi,esi
    0x2cb4e8a: xor    edx,edx
    0x2cb4e8c: mov    rdi,rbx
    0x2cb4e8f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4e94: lea    rsi,[rip+0x254bf8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb4e9b: mov    rdi,rbx
    0x2cb4e9e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4ea3: xor    esi,esi
    0x2cb4ea5: xor    edx,edx
    0x2cb4ea7: mov    rdi,rbx
    0x2cb4eaa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4eaf: xor    esi,esi
    0x2cb4eb1: xor    edx,edx
    0x2cb4eb3: mov    rdi,rbx
    0x2cb4eb6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4ebb: lea    rsi,[rip+0x254bdd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb4ec2: mov    rdi,rbx
    0x2cb4ec5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4eca: lea    rsi,[rip+0x2b0f7d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb4ed1: mov    rdi,rbx
    0x2cb4ed4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4ed9: mov    esi,0xfffffffd
    0x2cb4ede: mov    rdi,rbx
    0x2cb4ee1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4ee6: mov    esi,0xfffffffe
    0x2cb4eeb: mov    rdi,rbx
    0x2cb4eee: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4ef3: mov    esi,0xfffffffd
    0x2cb4ef8: mov    rdi,rbx
    0x2cb4efb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4f00: lea    rsi,[rip+0x2c071d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb4f07: mov    rdi,rbx
    0x2cb4f0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4f0f: call   1ef53a0 <GameCore::Lua::IGameReligion::GetTypeName()@plt>
    0x2cb4f14: mov    rdi,rbx
    0x2cb4f17: mov    rsi,rax
    0x2cb4f1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4f1f: mov    esi,0xfffffffd
    0x2cb4f24: mov    rdi,rbx
    0x2cb4f27: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4f2c: mov    esi,0xffffffff
    0x2cb4f31: mov    rdi,rbx
    0x2cb4f34: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4f39: call   1ef53a0 <GameCore::Lua::IGameReligion::GetTypeName()@plt>
    0x2cb4f3e: mov    rdi,rbx
    0x2cb4f41: mov    rsi,rax
    0x2cb4f44: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb4f49: mov    rbp,QWORD PTR [rip+0xe6af90]        # 3b1fee0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::ms_pkInitializer-0xe7258>
    0x2cb4f50: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cb4f55: jne    2cb4f5f
    0x2cb4f57: mov    rdi,rbx
    0x2cb4f5a: call   1ef4360 <GameCore::Lua::IGameReligion::Register(lua_State*)@plt>
    0x2cb4f5f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cb4f63: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb4f67: mov    r15,QWORD PTR [rax]
    0x2cb4f6a: mov    rdi,rbx
    0x2cb4f6d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4f72: mov    rdi,rbp
    0x2cb4f75: mov    rsi,rbx
    0x2cb4f78: mov    edx,eax
    0x2cb4f7a: call   r15
    0x2cb4f7d: mov    rdi,rbx
    0x2cb4f80: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4f85: mov    r15d,eax
    0x2cb4f88: lea    rsi,[rip+0x254b04]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb4f8f: mov    rdi,rbx
    0x2cb4f92: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4f97: mov    esi,0xfffffffe
    0x2cb4f9c: mov    rdi,rbx
    0x2cb4f9f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4fa4: mov    rdi,rbx
    0x2cb4fa7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4fac: mov    ebp,eax
    0x2cb4fae: mov    rdi,rbx
    0x2cb4fb1: mov    rsi,r14
    0x2cb4fb4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4fb9: mov    esi,0xfffffffe
    0x2cb4fbe: mov    rdi,rbx
    0x2cb4fc1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4fc6: mov    esi,0xffffffff
    0x2cb4fcb: mov    rdi,rbx
    0x2cb4fce: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4fd3: test   eax,eax
    0x2cb4fd5: je     2cb507b
    0x2cb4fdb: mov    esi,0x1
    0x2cb4fe0: mov    rdi,rbx
    0x2cb4fe3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4fe8: xor    esi,esi
    0x2cb4fea: mov    edx,0x1
    0x2cb4fef: mov    rdi,rbx
    0x2cb4ff2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4ff7: mov    rdi,rbx
    0x2cb4ffa: mov    rsi,r14
    0x2cb4ffd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb5002: lea    rdx,[rip+0x254304]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb5009: mov    esi,0xfffffffe
    0x2cb500e: mov    rdi,rbx
    0x2cb5011: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb5016: xor    esi,esi
    0x2cb5018: mov    edx,0x1
    0x2cb501d: mov    rdi,rbx
    0x2cb5020: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb5025: lea    rsi,[rip+0x254a7a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb502c: mov    rdi,rbx
    0x2cb502f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb5034: mov    rdi,rbx
    0x2cb5037: mov    esi,r15d
    0x2cb503a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb503f: mov    esi,0xfffffffd
    0x2cb5044: mov    rdi,rbx
    0x2cb5047: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb504c: mov    esi,0xfffffffe
    0x2cb5051: mov    rdi,rbx
    0x2cb5054: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb5059: mov    rdi,rbx
    0x2cb505c: mov    rsi,r14
    0x2cb505f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb5064: mov    esi,0xfffffffe
    0x2cb5069: mov    rdi,rbx
    0x2cb506c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb5071: mov    rdi,rbx
    0x2cb5074: mov    esi,ebp
    0x2cb5076: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb507b: mov    rdi,rbx
    0x2cb507e: mov    esi,ebp
    0x2cb5080: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb5085: mov    rdi,rbx
    0x2cb5088: mov    esi,r15d
    0x2cb508b: add    rsp,0x8
    0x2cb508f: pop    rbx
    0x2cb5090: pop    r14
    0x2cb5092: pop    r15
    0x2cb5094: pop    rbp
    0x2cb5095: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb509a: mov    rdi,rbx
    0x2cb509d: add    rsp,0x8
    0x2cb50a1: pop    rbx
    0x2cb50a2: pop    r14
    0x2cb50a4: pop    r15
    0x2cb50a6: pop    rbp
    0x2cb50a7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb4e40";
}
// XP2 pending 0x2cbf280
GameCore::Game::Religion * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cbf280: push   rbp
    0x2cbf281: push   r15
    0x2cbf283: push   r14
    0x2cbf285: push   r13
    0x2cbf287: push   r12
    0x2cbf289: push   rbx
    0x2cbf28a: push   rax
    0x2cbf28b: mov    r14d,edx
    0x2cbf28e: mov    ebp,esi
    0x2cbf290: mov    rbx,rdi
    0x2cbf293: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cbf298: mov    r15d,eax
    0x2cbf29b: call   1ef53a0 <GameCore::Lua::IGameReligion::GetTypeName()@plt>
    0x2cbf2a0: mov    rdi,rbx
    0x2cbf2a3: mov    esi,ebp
    0x2cbf2a5: mov    rdx,rax
    0x2cbf2a8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cbf2ad: test   al,al
    0x2cbf2af: je     2cbf2ff
    0x2cbf2b1: mov    rdi,rbx
    0x2cbf2b4: mov    esi,ebp
    0x2cbf2b6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cbf2bb: mov    r13b,0x1
    0x2cbf2be: cmp    eax,0x5
    0x2cbf2c1: jne    2cbf33f
    0x2cbf2c3: lea    rdx,[rip+0x24a043]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cbf2ca: mov    rdi,rbx
    0x2cbf2cd: mov    esi,ebp
    0x2cbf2cf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cbf2d4: mov    esi,0xffffffff
    0x2cbf2d9: mov    rdi,rbx
    0x2cbf2dc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cbf2e1: cmp    eax,0x2
    0x2cbf2e4: jne    2cbf33f
    0x2cbf2e6: mov    esi,0xffffffff
    0x2cbf2eb: mov    rdi,rbx
    0x2cbf2ee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cbf2f3: mov    r12,rax
    0x2cbf2f6: test   r12,r12
    0x2cbf2f9: sete   r13b
    0x2cbf2fd: jmp    2cbf342
    0x2cbf2ff: mov    r13b,0x1
    0x2cbf302: xor    r12d,r12d
    0x2cbf305: test   r13b,r13b
    0x2cbf308: je     2cbf32d
    0x2cbf30a: test   r14b,r14b
    0x2cbf30d: je     2cbf32d
    0x2cbf30f: cmp    ebp,0x1
    0x2cbf312: jne    2cbf325
    0x2cbf314: lea    rsi,[rip+0x249ffd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cbf31b: xor    eax,eax
    0x2cbf31d: mov    rdi,rbx
    0x2cbf320: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cbf325: mov    rdi,rbx
    0x2cbf328: call   1f935b0 <GameCore::Lua::IGameReligion::HandleMissingInstance(lua_State*)@plt>
    0x2cbf32d: mov    rax,r12
    0x2cbf330: add    rsp,0x8
    0x2cbf334: pop    rbx
    0x2cbf335: pop    r12
    0x2cbf337: pop    r13
    0x2cbf339: pop    r14
    0x2cbf33b: pop    r15
    0x2cbf33d: pop    rbp
    0x2cbf33e: ret
    0x2cbf33f: xor    r12d,r12d
    0x2cbf342: mov    rdi,rbx
    0x2cbf345: mov    esi,r15d
    0x2cbf348: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cbf34d: test   r13b,r13b
    0x2cbf350: jne    2cbf30a
    0x2cbf352: jmp    2cbf32d
    */
    throw "TODO: reconstruct 0x2cbf280";
}
// XP2 pending 0x2cbf3d0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cbf3d0: mov    eax,0x2
    0x2cbf3d5: ret
    */
    throw "TODO: reconstruct 0x2cbf3d0";
}
// XP2 pending 0x2cbf1d0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbf1d0: lea    rsi,[rip+0x24a11d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cbf1d7: xor    eax,eax
    0x2cbf1d9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cbf1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>
// XP2 pending 0x2cd33c0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::Push(lua_State * L, GameCore::Lua::PlayerReference * pkType) {
    /* XP2 assembly
    0x2cd33c0: push   rbp
    0x2cd33c1: push   r15
    0x2cd33c3: push   r14
    0x2cd33c5: push   rbx
    0x2cd33c6: push   rax
    0x2cd33c7: mov    r14,rsi
    0x2cd33ca: mov    rbx,rdi
    0x2cd33cd: test   r14,r14
    0x2cd33d0: je     2cd361a
    0x2cd33d6: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2cd33db: mov    rdi,rbx
    0x2cd33de: mov    rsi,rax
    0x2cd33e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd33e6: mov    esi,0xffffffff
    0x2cd33eb: mov    rdi,rbx
    0x2cd33ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd33f3: test   eax,eax
    0x2cd33f5: je     2cd34fd
    0x2cd33fb: mov    esi,0x1
    0x2cd3400: mov    rdi,rbx
    0x2cd3403: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3408: xor    esi,esi
    0x2cd340a: xor    edx,edx
    0x2cd340c: mov    rdi,rbx
    0x2cd340f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3414: lea    rsi,[rip+0x236678]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd341b: mov    rdi,rbx
    0x2cd341e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3423: xor    esi,esi
    0x2cd3425: xor    edx,edx
    0x2cd3427: mov    rdi,rbx
    0x2cd342a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd342f: xor    esi,esi
    0x2cd3431: xor    edx,edx
    0x2cd3433: mov    rdi,rbx
    0x2cd3436: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd343b: lea    rsi,[rip+0x23665d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd3442: mov    rdi,rbx
    0x2cd3445: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd344a: lea    rsi,[rip+0x2929fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd3451: mov    rdi,rbx
    0x2cd3454: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3459: mov    esi,0xfffffffd
    0x2cd345e: mov    rdi,rbx
    0x2cd3461: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3466: mov    esi,0xfffffffe
    0x2cd346b: mov    rdi,rbx
    0x2cd346e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3473: mov    esi,0xfffffffd
    0x2cd3478: mov    rdi,rbx
    0x2cd347b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3480: lea    rsi,[rip+0x2a219d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd3487: mov    rdi,rbx
    0x2cd348a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd348f: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2cd3494: mov    rdi,rbx
    0x2cd3497: mov    rsi,rax
    0x2cd349a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd349f: mov    esi,0xfffffffd
    0x2cd34a4: mov    rdi,rbx
    0x2cd34a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd34ac: mov    esi,0xffffffff
    0x2cd34b1: mov    rdi,rbx
    0x2cd34b4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd34b9: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2cd34be: mov    rdi,rbx
    0x2cd34c1: mov    rsi,rax
    0x2cd34c4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd34c9: mov    rbp,QWORD PTR [rip+0xe4a750]        # 3b1dc20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xe9548>
    0x2cd34d0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd34d5: jne    2cd34df
    0x2cd34d7: mov    rdi,rbx
    0x2cd34da: call   1f9d530 <GameCore::Lua::IPlayer::Register(lua_State*)@plt>
    0x2cd34df: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd34e3: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd34e7: mov    r15,QWORD PTR [rax]
    0x2cd34ea: mov    rdi,rbx
    0x2cd34ed: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd34f2: mov    rdi,rbp
    0x2cd34f5: mov    rsi,rbx
    0x2cd34f8: mov    edx,eax
    0x2cd34fa: call   r15
    0x2cd34fd: mov    rdi,rbx
    0x2cd3500: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3505: mov    r15d,eax
    0x2cd3508: lea    rsi,[rip+0x236584]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd350f: mov    rdi,rbx
    0x2cd3512: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3517: mov    esi,0xfffffffe
    0x2cd351c: mov    rdi,rbx
    0x2cd351f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3524: mov    rdi,rbx
    0x2cd3527: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd352c: mov    ebp,eax
    0x2cd352e: mov    rdi,rbx
    0x2cd3531: mov    rsi,r14
    0x2cd3534: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3539: mov    esi,0xfffffffe
    0x2cd353e: mov    rdi,rbx
    0x2cd3541: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3546: mov    esi,0xffffffff
    0x2cd354b: mov    rdi,rbx
    0x2cd354e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3553: test   eax,eax
    0x2cd3555: je     2cd35fb
    0x2cd355b: mov    esi,0x1
    0x2cd3560: mov    rdi,rbx
    0x2cd3563: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3568: xor    esi,esi
    0x2cd356a: mov    edx,0x1
    0x2cd356f: mov    rdi,rbx
    0x2cd3572: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3577: mov    rdi,rbx
    0x2cd357a: mov    rsi,r14
    0x2cd357d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3582: lea    rdx,[rip+0x235d84]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd3589: mov    esi,0xfffffffe
    0x2cd358e: mov    rdi,rbx
    0x2cd3591: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd3596: xor    esi,esi
    0x2cd3598: mov    edx,0x1
    0x2cd359d: mov    rdi,rbx
    0x2cd35a0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd35a5: lea    rsi,[rip+0x2364fa]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd35ac: mov    rdi,rbx
    0x2cd35af: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd35b4: mov    rdi,rbx
    0x2cd35b7: mov    esi,r15d
    0x2cd35ba: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd35bf: mov    esi,0xfffffffd
    0x2cd35c4: mov    rdi,rbx
    0x2cd35c7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd35cc: mov    esi,0xfffffffe
    0x2cd35d1: mov    rdi,rbx
    0x2cd35d4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd35d9: mov    rdi,rbx
    0x2cd35dc: mov    rsi,r14
    0x2cd35df: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd35e4: mov    esi,0xfffffffe
    0x2cd35e9: mov    rdi,rbx
    0x2cd35ec: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd35f1: mov    rdi,rbx
    0x2cd35f4: mov    esi,ebp
    0x2cd35f6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd35fb: mov    rdi,rbx
    0x2cd35fe: mov    esi,ebp
    0x2cd3600: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3605: mov    rdi,rbx
    0x2cd3608: mov    esi,r15d
    0x2cd360b: add    rsp,0x8
    0x2cd360f: pop    rbx
    0x2cd3610: pop    r14
    0x2cd3612: pop    r15
    0x2cd3614: pop    rbp
    0x2cd3615: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd361a: mov    rdi,rbx
    0x2cd361d: add    rsp,0x8
    0x2cd3621: pop    rbx
    0x2cd3622: pop    r14
    0x2cd3624: pop    r15
    0x2cd3626: pop    rbp
    0x2cd3627: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd33c0";
}
// XP2 pending 0x2cd32d0
GameCore::Lua::PlayerReference * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd32d0: push   rbp
    0x2cd32d1: push   r15
    0x2cd32d3: push   r14
    0x2cd32d5: push   r13
    0x2cd32d7: push   r12
    0x2cd32d9: push   rbx
    0x2cd32da: push   rax
    0x2cd32db: mov    r14d,edx
    0x2cd32de: mov    ebp,esi
    0x2cd32e0: mov    rbx,rdi
    0x2cd32e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd32e8: mov    r15d,eax
    0x2cd32eb: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2cd32f0: mov    rdi,rbx
    0x2cd32f3: mov    esi,ebp
    0x2cd32f5: mov    rdx,rax
    0x2cd32f8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd32fd: test   al,al
    0x2cd32ff: je     2cd334f
    0x2cd3301: mov    rdi,rbx
    0x2cd3304: mov    esi,ebp
    0x2cd3306: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd330b: mov    r13b,0x1
    0x2cd330e: cmp    eax,0x5
    0x2cd3311: jne    2cd338f
    0x2cd3313: lea    rdx,[rip+0x235ff3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd331a: mov    rdi,rbx
    0x2cd331d: mov    esi,ebp
    0x2cd331f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd3324: mov    esi,0xffffffff
    0x2cd3329: mov    rdi,rbx
    0x2cd332c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd3331: cmp    eax,0x2
    0x2cd3334: jne    2cd338f
    0x2cd3336: mov    esi,0xffffffff
    0x2cd333b: mov    rdi,rbx
    0x2cd333e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd3343: mov    r12,rax
    0x2cd3346: test   r12,r12
    0x2cd3349: sete   r13b
    0x2cd334d: jmp    2cd3392
    0x2cd334f: mov    r13b,0x1
    0x2cd3352: xor    r12d,r12d
    0x2cd3355: test   r13b,r13b
    0x2cd3358: je     2cd337d
    0x2cd335a: test   r14b,r14b
    0x2cd335d: je     2cd337d
    0x2cd335f: cmp    ebp,0x1
    0x2cd3362: jne    2cd3375
    0x2cd3364: lea    rsi,[rip+0x235fad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd336b: xor    eax,eax
    0x2cd336d: mov    rdi,rbx
    0x2cd3370: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd3375: mov    rdi,rbx
    0x2cd3378: call   1f239a0 <GameCore::Lua::IPlayer::HandleMissingInstance(lua_State*)@plt>
    0x2cd337d: mov    rax,r12
    0x2cd3380: add    rsp,0x8
    0x2cd3384: pop    rbx
    0x2cd3385: pop    r12
    0x2cd3387: pop    r13
    0x2cd3389: pop    r14
    0x2cd338b: pop    r15
    0x2cd338d: pop    rbp
    0x2cd338e: ret
    0x2cd338f: xor    r12d,r12d
    0x2cd3392: mov    rdi,rbx
    0x2cd3395: mov    esi,r15d
    0x2cd3398: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd339d: test   r13b,r13b
    0x2cd33a0: jne    2cd335a
    0x2cd33a2: jmp    2cd337d
    */
    throw "TODO: reconstruct 0x2cd32d0";
}
// XP2 pending 0x2cd32c0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd32c0: lea    rsi,[rip+0x23602d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd32c7: xor    eax,eax
    0x2cd32c9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd32c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>
// XP2 pending 0x2cd46e0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::Push(lua_State * L, GameCore::Player::Culture * pkType) {
    /* XP2 assembly
    0x2cd46e0: push   rbp
    0x2cd46e1: push   r15
    0x2cd46e3: push   r14
    0x2cd46e5: push   rbx
    0x2cd46e6: push   rax
    0x2cd46e7: mov    r14,rsi
    0x2cd46ea: mov    rbx,rdi
    0x2cd46ed: test   r14,r14
    0x2cd46f0: je     2cd493a
    0x2cd46f6: call   1f05fa0 <GameCore::Lua::IPlayerCulture::GetTypeName()@plt>
    0x2cd46fb: mov    rdi,rbx
    0x2cd46fe: mov    rsi,rax
    0x2cd4701: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd4706: mov    esi,0xffffffff
    0x2cd470b: mov    rdi,rbx
    0x2cd470e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4713: test   eax,eax
    0x2cd4715: je     2cd481d
    0x2cd471b: mov    esi,0x1
    0x2cd4720: mov    rdi,rbx
    0x2cd4723: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4728: xor    esi,esi
    0x2cd472a: xor    edx,edx
    0x2cd472c: mov    rdi,rbx
    0x2cd472f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4734: lea    rsi,[rip+0x235358]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd473b: mov    rdi,rbx
    0x2cd473e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4743: xor    esi,esi
    0x2cd4745: xor    edx,edx
    0x2cd4747: mov    rdi,rbx
    0x2cd474a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd474f: xor    esi,esi
    0x2cd4751: xor    edx,edx
    0x2cd4753: mov    rdi,rbx
    0x2cd4756: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd475b: lea    rsi,[rip+0x23533d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd4762: mov    rdi,rbx
    0x2cd4765: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd476a: lea    rsi,[rip+0x2916dd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd4771: mov    rdi,rbx
    0x2cd4774: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4779: mov    esi,0xfffffffd
    0x2cd477e: mov    rdi,rbx
    0x2cd4781: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4786: mov    esi,0xfffffffe
    0x2cd478b: mov    rdi,rbx
    0x2cd478e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4793: mov    esi,0xfffffffd
    0x2cd4798: mov    rdi,rbx
    0x2cd479b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd47a0: lea    rsi,[rip+0x2a0e7d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd47a7: mov    rdi,rbx
    0x2cd47aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd47af: call   1f05fa0 <GameCore::Lua::IPlayerCulture::GetTypeName()@plt>
    0x2cd47b4: mov    rdi,rbx
    0x2cd47b7: mov    rsi,rax
    0x2cd47ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd47bf: mov    esi,0xfffffffd
    0x2cd47c4: mov    rdi,rbx
    0x2cd47c7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd47cc: mov    esi,0xffffffff
    0x2cd47d1: mov    rdi,rbx
    0x2cd47d4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd47d9: call   1f05fa0 <GameCore::Lua::IPlayerCulture::GetTypeName()@plt>
    0x2cd47de: mov    rdi,rbx
    0x2cd47e1: mov    rsi,rax
    0x2cd47e4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd47e9: mov    rbp,QWORD PTR [rip+0xe461e8]        # 3b1a9d8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::ms_pkInitializer-0xec7d0>
    0x2cd47f0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd47f5: jne    2cd47ff
    0x2cd47f7: mov    rdi,rbx
    0x2cd47fa: call   1f81380 <GameCore::Lua::IPlayerCulture::Register(lua_State*)@plt>
    0x2cd47ff: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd4803: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd4807: mov    r15,QWORD PTR [rax]
    0x2cd480a: mov    rdi,rbx
    0x2cd480d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4812: mov    rdi,rbp
    0x2cd4815: mov    rsi,rbx
    0x2cd4818: mov    edx,eax
    0x2cd481a: call   r15
    0x2cd481d: mov    rdi,rbx
    0x2cd4820: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4825: mov    r15d,eax
    0x2cd4828: lea    rsi,[rip+0x235264]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd482f: mov    rdi,rbx
    0x2cd4832: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4837: mov    esi,0xfffffffe
    0x2cd483c: mov    rdi,rbx
    0x2cd483f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4844: mov    rdi,rbx
    0x2cd4847: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd484c: mov    ebp,eax
    0x2cd484e: mov    rdi,rbx
    0x2cd4851: mov    rsi,r14
    0x2cd4854: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4859: mov    esi,0xfffffffe
    0x2cd485e: mov    rdi,rbx
    0x2cd4861: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4866: mov    esi,0xffffffff
    0x2cd486b: mov    rdi,rbx
    0x2cd486e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4873: test   eax,eax
    0x2cd4875: je     2cd491b
    0x2cd487b: mov    esi,0x1
    0x2cd4880: mov    rdi,rbx
    0x2cd4883: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4888: xor    esi,esi
    0x2cd488a: mov    edx,0x1
    0x2cd488f: mov    rdi,rbx
    0x2cd4892: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4897: mov    rdi,rbx
    0x2cd489a: mov    rsi,r14
    0x2cd489d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd48a2: lea    rdx,[rip+0x234a64]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd48a9: mov    esi,0xfffffffe
    0x2cd48ae: mov    rdi,rbx
    0x2cd48b1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd48b6: xor    esi,esi
    0x2cd48b8: mov    edx,0x1
    0x2cd48bd: mov    rdi,rbx
    0x2cd48c0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd48c5: lea    rsi,[rip+0x2351da]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd48cc: mov    rdi,rbx
    0x2cd48cf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd48d4: mov    rdi,rbx
    0x2cd48d7: mov    esi,r15d
    0x2cd48da: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd48df: mov    esi,0xfffffffd
    0x2cd48e4: mov    rdi,rbx
    0x2cd48e7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd48ec: mov    esi,0xfffffffe
    0x2cd48f1: mov    rdi,rbx
    0x2cd48f4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd48f9: mov    rdi,rbx
    0x2cd48fc: mov    rsi,r14
    0x2cd48ff: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4904: mov    esi,0xfffffffe
    0x2cd4909: mov    rdi,rbx
    0x2cd490c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4911: mov    rdi,rbx
    0x2cd4914: mov    esi,ebp
    0x2cd4916: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd491b: mov    rdi,rbx
    0x2cd491e: mov    esi,ebp
    0x2cd4920: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd4925: mov    rdi,rbx
    0x2cd4928: mov    esi,r15d
    0x2cd492b: add    rsp,0x8
    0x2cd492f: pop    rbx
    0x2cd4930: pop    r14
    0x2cd4932: pop    r15
    0x2cd4934: pop    rbp
    0x2cd4935: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd493a: mov    rdi,rbx
    0x2cd493d: add    rsp,0x8
    0x2cd4941: pop    rbx
    0x2cd4942: pop    r14
    0x2cd4944: pop    r15
    0x2cd4946: pop    rbp
    0x2cd4947: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd46e0";
}
// XP2 pending 0x2cd7e40
GameCore::Player::Culture * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd7e40: push   rbp
    0x2cd7e41: push   r15
    0x2cd7e43: push   r14
    0x2cd7e45: push   r13
    0x2cd7e47: push   r12
    0x2cd7e49: push   rbx
    0x2cd7e4a: push   rax
    0x2cd7e4b: mov    r14d,edx
    0x2cd7e4e: mov    ebp,esi
    0x2cd7e50: mov    rbx,rdi
    0x2cd7e53: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd7e58: mov    r15d,eax
    0x2cd7e5b: call   1f05fa0 <GameCore::Lua::IPlayerCulture::GetTypeName()@plt>
    0x2cd7e60: mov    rdi,rbx
    0x2cd7e63: mov    esi,ebp
    0x2cd7e65: mov    rdx,rax
    0x2cd7e68: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd7e6d: test   al,al
    0x2cd7e6f: je     2cd7ebf
    0x2cd7e71: mov    rdi,rbx
    0x2cd7e74: mov    esi,ebp
    0x2cd7e76: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd7e7b: mov    r13b,0x1
    0x2cd7e7e: cmp    eax,0x5
    0x2cd7e81: jne    2cd7eff
    0x2cd7e83: lea    rdx,[rip+0x231483]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd7e8a: mov    rdi,rbx
    0x2cd7e8d: mov    esi,ebp
    0x2cd7e8f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd7e94: mov    esi,0xffffffff
    0x2cd7e99: mov    rdi,rbx
    0x2cd7e9c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd7ea1: cmp    eax,0x2
    0x2cd7ea4: jne    2cd7eff
    0x2cd7ea6: mov    esi,0xffffffff
    0x2cd7eab: mov    rdi,rbx
    0x2cd7eae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd7eb3: mov    r12,rax
    0x2cd7eb6: test   r12,r12
    0x2cd7eb9: sete   r13b
    0x2cd7ebd: jmp    2cd7f02
    0x2cd7ebf: mov    r13b,0x1
    0x2cd7ec2: xor    r12d,r12d
    0x2cd7ec5: test   r13b,r13b
    0x2cd7ec8: je     2cd7eed
    0x2cd7eca: test   r14b,r14b
    0x2cd7ecd: je     2cd7eed
    0x2cd7ecf: cmp    ebp,0x1
    0x2cd7ed2: jne    2cd7ee5
    0x2cd7ed4: lea    rsi,[rip+0x23143d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd7edb: xor    eax,eax
    0x2cd7edd: mov    rdi,rbx
    0x2cd7ee0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd7ee5: mov    rdi,rbx
    0x2cd7ee8: call   1e47ee0 <GameCore::Lua::IPlayerCulture::HandleMissingInstance(lua_State*)@plt>
    0x2cd7eed: mov    rax,r12
    0x2cd7ef0: add    rsp,0x8
    0x2cd7ef4: pop    rbx
    0x2cd7ef5: pop    r12
    0x2cd7ef7: pop    r13
    0x2cd7ef9: pop    r14
    0x2cd7efb: pop    r15
    0x2cd7efd: pop    rbp
    0x2cd7efe: ret
    0x2cd7eff: xor    r12d,r12d
    0x2cd7f02: mov    rdi,rbx
    0x2cd7f05: mov    esi,r15d
    0x2cd7f08: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd7f0d: test   r13b,r13b
    0x2cd7f10: jne    2cd7eca
    0x2cd7f12: jmp    2cd7eed
    */
    throw "TODO: reconstruct 0x2cd7e40";
}
// XP2 pending 0x2cd8000
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cd8000: mov    eax,0x2
    0x2cd8005: ret
    */
    throw "TODO: reconstruct 0x2cd8000";
}
// XP2 pending 0x2cd7c80
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd7c80: lea    rsi,[rip+0x23166d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd7c87: xor    eax,eax
    0x2cd7c89: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd7c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>
// XP2 pending 0x2cd4950
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::Push(lua_State * L, GameCore::Player::Diplomacy * pkType) {
    /* XP2 assembly
    0x2cd4950: push   rbp
    0x2cd4951: push   r15
    0x2cd4953: push   r14
    0x2cd4955: push   rbx
    0x2cd4956: push   rax
    0x2cd4957: mov    r14,rsi
    0x2cd495a: mov    rbx,rdi
    0x2cd495d: test   r14,r14
    0x2cd4960: je     2cd4baa
    0x2cd4966: call   1e0c0a0 <GameCore::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x2cd496b: mov    rdi,rbx
    0x2cd496e: mov    rsi,rax
    0x2cd4971: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd4976: mov    esi,0xffffffff
    0x2cd497b: mov    rdi,rbx
    0x2cd497e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4983: test   eax,eax
    0x2cd4985: je     2cd4a8d
    0x2cd498b: mov    esi,0x1
    0x2cd4990: mov    rdi,rbx
    0x2cd4993: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4998: xor    esi,esi
    0x2cd499a: xor    edx,edx
    0x2cd499c: mov    rdi,rbx
    0x2cd499f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd49a4: lea    rsi,[rip+0x2350e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd49ab: mov    rdi,rbx
    0x2cd49ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd49b3: xor    esi,esi
    0x2cd49b5: xor    edx,edx
    0x2cd49b7: mov    rdi,rbx
    0x2cd49ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd49bf: xor    esi,esi
    0x2cd49c1: xor    edx,edx
    0x2cd49c3: mov    rdi,rbx
    0x2cd49c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd49cb: lea    rsi,[rip+0x2350cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd49d2: mov    rdi,rbx
    0x2cd49d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd49da: lea    rsi,[rip+0x29146d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd49e1: mov    rdi,rbx
    0x2cd49e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd49e9: mov    esi,0xfffffffd
    0x2cd49ee: mov    rdi,rbx
    0x2cd49f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd49f6: mov    esi,0xfffffffe
    0x2cd49fb: mov    rdi,rbx
    0x2cd49fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4a03: mov    esi,0xfffffffd
    0x2cd4a08: mov    rdi,rbx
    0x2cd4a0b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4a10: lea    rsi,[rip+0x2a0c0d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd4a17: mov    rdi,rbx
    0x2cd4a1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4a1f: call   1e0c0a0 <GameCore::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x2cd4a24: mov    rdi,rbx
    0x2cd4a27: mov    rsi,rax
    0x2cd4a2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4a2f: mov    esi,0xfffffffd
    0x2cd4a34: mov    rdi,rbx
    0x2cd4a37: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4a3c: mov    esi,0xffffffff
    0x2cd4a41: mov    rdi,rbx
    0x2cd4a44: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4a49: call   1e0c0a0 <GameCore::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x2cd4a4e: mov    rdi,rbx
    0x2cd4a51: mov    rsi,rax
    0x2cd4a54: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd4a59: mov    rbp,QWORD PTR [rip+0xe37818]        # 3b0c278 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::ms_pkInitializer-0xfaf40>
    0x2cd4a60: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd4a65: jne    2cd4a6f
    0x2cd4a67: mov    rdi,rbx
    0x2cd4a6a: call   1e93a10 <GameCore::Lua::IPlayerDiplomacy::Register(lua_State*)@plt>
    0x2cd4a6f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd4a73: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd4a77: mov    r15,QWORD PTR [rax]
    0x2cd4a7a: mov    rdi,rbx
    0x2cd4a7d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4a82: mov    rdi,rbp
    0x2cd4a85: mov    rsi,rbx
    0x2cd4a88: mov    edx,eax
    0x2cd4a8a: call   r15
    0x2cd4a8d: mov    rdi,rbx
    0x2cd4a90: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4a95: mov    r15d,eax
    0x2cd4a98: lea    rsi,[rip+0x234ff4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd4a9f: mov    rdi,rbx
    0x2cd4aa2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4aa7: mov    esi,0xfffffffe
    0x2cd4aac: mov    rdi,rbx
    0x2cd4aaf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4ab4: mov    rdi,rbx
    0x2cd4ab7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4abc: mov    ebp,eax
    0x2cd4abe: mov    rdi,rbx
    0x2cd4ac1: mov    rsi,r14
    0x2cd4ac4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4ac9: mov    esi,0xfffffffe
    0x2cd4ace: mov    rdi,rbx
    0x2cd4ad1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4ad6: mov    esi,0xffffffff
    0x2cd4adb: mov    rdi,rbx
    0x2cd4ade: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4ae3: test   eax,eax
    0x2cd4ae5: je     2cd4b8b
    0x2cd4aeb: mov    esi,0x1
    0x2cd4af0: mov    rdi,rbx
    0x2cd4af3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4af8: xor    esi,esi
    0x2cd4afa: mov    edx,0x1
    0x2cd4aff: mov    rdi,rbx
    0x2cd4b02: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4b07: mov    rdi,rbx
    0x2cd4b0a: mov    rsi,r14
    0x2cd4b0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4b12: lea    rdx,[rip+0x2347f4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd4b19: mov    esi,0xfffffffe
    0x2cd4b1e: mov    rdi,rbx
    0x2cd4b21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd4b26: xor    esi,esi
    0x2cd4b28: mov    edx,0x1
    0x2cd4b2d: mov    rdi,rbx
    0x2cd4b30: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4b35: lea    rsi,[rip+0x234f6a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd4b3c: mov    rdi,rbx
    0x2cd4b3f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4b44: mov    rdi,rbx
    0x2cd4b47: mov    esi,r15d
    0x2cd4b4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4b4f: mov    esi,0xfffffffd
    0x2cd4b54: mov    rdi,rbx
    0x2cd4b57: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4b5c: mov    esi,0xfffffffe
    0x2cd4b61: mov    rdi,rbx
    0x2cd4b64: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4b69: mov    rdi,rbx
    0x2cd4b6c: mov    rsi,r14
    0x2cd4b6f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4b74: mov    esi,0xfffffffe
    0x2cd4b79: mov    rdi,rbx
    0x2cd4b7c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4b81: mov    rdi,rbx
    0x2cd4b84: mov    esi,ebp
    0x2cd4b86: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4b8b: mov    rdi,rbx
    0x2cd4b8e: mov    esi,ebp
    0x2cd4b90: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd4b95: mov    rdi,rbx
    0x2cd4b98: mov    esi,r15d
    0x2cd4b9b: add    rsp,0x8
    0x2cd4b9f: pop    rbx
    0x2cd4ba0: pop    r14
    0x2cd4ba2: pop    r15
    0x2cd4ba4: pop    rbp
    0x2cd4ba5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd4baa: mov    rdi,rbx
    0x2cd4bad: add    rsp,0x8
    0x2cd4bb1: pop    rbx
    0x2cd4bb2: pop    r14
    0x2cd4bb4: pop    r15
    0x2cd4bb6: pop    rbp
    0x2cd4bb7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd4950";
}
// XP2 pending 0x2cd9130
GameCore::Player::Diplomacy * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd9130: push   rbp
    0x2cd9131: push   r15
    0x2cd9133: push   r14
    0x2cd9135: push   r13
    0x2cd9137: push   r12
    0x2cd9139: push   rbx
    0x2cd913a: push   rax
    0x2cd913b: mov    r14d,edx
    0x2cd913e: mov    ebp,esi
    0x2cd9140: mov    rbx,rdi
    0x2cd9143: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd9148: mov    r15d,eax
    0x2cd914b: call   1e0c0a0 <GameCore::Lua::IPlayerDiplomacy::GetTypeName()@plt>
    0x2cd9150: mov    rdi,rbx
    0x2cd9153: mov    esi,ebp
    0x2cd9155: mov    rdx,rax
    0x2cd9158: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd915d: test   al,al
    0x2cd915f: je     2cd91af
    0x2cd9161: mov    rdi,rbx
    0x2cd9164: mov    esi,ebp
    0x2cd9166: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd916b: mov    r13b,0x1
    0x2cd916e: cmp    eax,0x5
    0x2cd9171: jne    2cd91ef
    0x2cd9173: lea    rdx,[rip+0x230193]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd917a: mov    rdi,rbx
    0x2cd917d: mov    esi,ebp
    0x2cd917f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd9184: mov    esi,0xffffffff
    0x2cd9189: mov    rdi,rbx
    0x2cd918c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9191: cmp    eax,0x2
    0x2cd9194: jne    2cd91ef
    0x2cd9196: mov    esi,0xffffffff
    0x2cd919b: mov    rdi,rbx
    0x2cd919e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd91a3: mov    r12,rax
    0x2cd91a6: test   r12,r12
    0x2cd91a9: sete   r13b
    0x2cd91ad: jmp    2cd91f2
    0x2cd91af: mov    r13b,0x1
    0x2cd91b2: xor    r12d,r12d
    0x2cd91b5: test   r13b,r13b
    0x2cd91b8: je     2cd91dd
    0x2cd91ba: test   r14b,r14b
    0x2cd91bd: je     2cd91dd
    0x2cd91bf: cmp    ebp,0x1
    0x2cd91c2: jne    2cd91d5
    0x2cd91c4: lea    rsi,[rip+0x23014d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd91cb: xor    eax,eax
    0x2cd91cd: mov    rdi,rbx
    0x2cd91d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd91d5: mov    rdi,rbx
    0x2cd91d8: call   1f5e170 <GameCore::Lua::IPlayerDiplomacy::HandleMissingInstance(lua_State*)@plt>
    0x2cd91dd: mov    rax,r12
    0x2cd91e0: add    rsp,0x8
    0x2cd91e4: pop    rbx
    0x2cd91e5: pop    r12
    0x2cd91e7: pop    r13
    0x2cd91e9: pop    r14
    0x2cd91eb: pop    r15
    0x2cd91ed: pop    rbp
    0x2cd91ee: ret
    0x2cd91ef: xor    r12d,r12d
    0x2cd91f2: mov    rdi,rbx
    0x2cd91f5: mov    esi,r15d
    0x2cd91f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd91fd: test   r13b,r13b
    0x2cd9200: jne    2cd91ba
    0x2cd9202: jmp    2cd91dd
    */
    throw "TODO: reconstruct 0x2cd9130";
}
// XP2 pending 0x2cd9280
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cd9280: mov    eax,0x2
    0x2cd9285: ret
    */
    throw "TODO: reconstruct 0x2cd9280";
}
// XP2 pending 0x2cd8fb0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd8fb0: lea    rsi,[rip+0x23033d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd8fb7: xor    eax,eax
    0x2cd8fb9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd8fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>
// XP2 pending 0x2cd38a0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::Push(lua_State * L, GameCore::Player::Districts * pkType) {
    /* XP2 assembly
    0x2cd38a0: push   rbp
    0x2cd38a1: push   r15
    0x2cd38a3: push   r14
    0x2cd38a5: push   rbx
    0x2cd38a6: push   rax
    0x2cd38a7: mov    r14,rsi
    0x2cd38aa: mov    rbx,rdi
    0x2cd38ad: test   r14,r14
    0x2cd38b0: je     2cd3afa
    0x2cd38b6: call   1f0a830 <GameCore::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x2cd38bb: mov    rdi,rbx
    0x2cd38be: mov    rsi,rax
    0x2cd38c1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd38c6: mov    esi,0xffffffff
    0x2cd38cb: mov    rdi,rbx
    0x2cd38ce: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd38d3: test   eax,eax
    0x2cd38d5: je     2cd39dd
    0x2cd38db: mov    esi,0x1
    0x2cd38e0: mov    rdi,rbx
    0x2cd38e3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd38e8: xor    esi,esi
    0x2cd38ea: xor    edx,edx
    0x2cd38ec: mov    rdi,rbx
    0x2cd38ef: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd38f4: lea    rsi,[rip+0x236198]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd38fb: mov    rdi,rbx
    0x2cd38fe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3903: xor    esi,esi
    0x2cd3905: xor    edx,edx
    0x2cd3907: mov    rdi,rbx
    0x2cd390a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd390f: xor    esi,esi
    0x2cd3911: xor    edx,edx
    0x2cd3913: mov    rdi,rbx
    0x2cd3916: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd391b: lea    rsi,[rip+0x23617d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd3922: mov    rdi,rbx
    0x2cd3925: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd392a: lea    rsi,[rip+0x29251d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd3931: mov    rdi,rbx
    0x2cd3934: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3939: mov    esi,0xfffffffd
    0x2cd393e: mov    rdi,rbx
    0x2cd3941: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3946: mov    esi,0xfffffffe
    0x2cd394b: mov    rdi,rbx
    0x2cd394e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3953: mov    esi,0xfffffffd
    0x2cd3958: mov    rdi,rbx
    0x2cd395b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3960: lea    rsi,[rip+0x2a1cbd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd3967: mov    rdi,rbx
    0x2cd396a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd396f: call   1f0a830 <GameCore::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x2cd3974: mov    rdi,rbx
    0x2cd3977: mov    rsi,rax
    0x2cd397a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd397f: mov    esi,0xfffffffd
    0x2cd3984: mov    rdi,rbx
    0x2cd3987: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd398c: mov    esi,0xffffffff
    0x2cd3991: mov    rdi,rbx
    0x2cd3994: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3999: call   1f0a830 <GameCore::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x2cd399e: mov    rdi,rbx
    0x2cd39a1: mov    rsi,rax
    0x2cd39a4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd39a9: mov    rbp,QWORD PTR [rip+0xe41490]        # 3b14e40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::ms_pkInitializer-0xf2338>
    0x2cd39b0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd39b5: jne    2cd39bf
    0x2cd39b7: mov    rdi,rbx
    0x2cd39ba: call   1f5d720 <GameCore::Lua::IPlayerDistricts::Register(lua_State*)@plt>
    0x2cd39bf: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd39c3: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd39c7: mov    r15,QWORD PTR [rax]
    0x2cd39ca: mov    rdi,rbx
    0x2cd39cd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd39d2: mov    rdi,rbp
    0x2cd39d5: mov    rsi,rbx
    0x2cd39d8: mov    edx,eax
    0x2cd39da: call   r15
    0x2cd39dd: mov    rdi,rbx
    0x2cd39e0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd39e5: mov    r15d,eax
    0x2cd39e8: lea    rsi,[rip+0x2360a4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd39ef: mov    rdi,rbx
    0x2cd39f2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd39f7: mov    esi,0xfffffffe
    0x2cd39fc: mov    rdi,rbx
    0x2cd39ff: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3a04: mov    rdi,rbx
    0x2cd3a07: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3a0c: mov    ebp,eax
    0x2cd3a0e: mov    rdi,rbx
    0x2cd3a11: mov    rsi,r14
    0x2cd3a14: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3a19: mov    esi,0xfffffffe
    0x2cd3a1e: mov    rdi,rbx
    0x2cd3a21: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3a26: mov    esi,0xffffffff
    0x2cd3a2b: mov    rdi,rbx
    0x2cd3a2e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3a33: test   eax,eax
    0x2cd3a35: je     2cd3adb
    0x2cd3a3b: mov    esi,0x1
    0x2cd3a40: mov    rdi,rbx
    0x2cd3a43: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3a48: xor    esi,esi
    0x2cd3a4a: mov    edx,0x1
    0x2cd3a4f: mov    rdi,rbx
    0x2cd3a52: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3a57: mov    rdi,rbx
    0x2cd3a5a: mov    rsi,r14
    0x2cd3a5d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3a62: lea    rdx,[rip+0x2358a4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd3a69: mov    esi,0xfffffffe
    0x2cd3a6e: mov    rdi,rbx
    0x2cd3a71: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd3a76: xor    esi,esi
    0x2cd3a78: mov    edx,0x1
    0x2cd3a7d: mov    rdi,rbx
    0x2cd3a80: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3a85: lea    rsi,[rip+0x23601a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd3a8c: mov    rdi,rbx
    0x2cd3a8f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3a94: mov    rdi,rbx
    0x2cd3a97: mov    esi,r15d
    0x2cd3a9a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3a9f: mov    esi,0xfffffffd
    0x2cd3aa4: mov    rdi,rbx
    0x2cd3aa7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3aac: mov    esi,0xfffffffe
    0x2cd3ab1: mov    rdi,rbx
    0x2cd3ab4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3ab9: mov    rdi,rbx
    0x2cd3abc: mov    rsi,r14
    0x2cd3abf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3ac4: mov    esi,0xfffffffe
    0x2cd3ac9: mov    rdi,rbx
    0x2cd3acc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3ad1: mov    rdi,rbx
    0x2cd3ad4: mov    esi,ebp
    0x2cd3ad6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3adb: mov    rdi,rbx
    0x2cd3ade: mov    esi,ebp
    0x2cd3ae0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3ae5: mov    rdi,rbx
    0x2cd3ae8: mov    esi,r15d
    0x2cd3aeb: add    rsp,0x8
    0x2cd3aef: pop    rbx
    0x2cd3af0: pop    r14
    0x2cd3af2: pop    r15
    0x2cd3af4: pop    rbp
    0x2cd3af5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3afa: mov    rdi,rbx
    0x2cd3afd: add    rsp,0x8
    0x2cd3b01: pop    rbx
    0x2cd3b02: pop    r14
    0x2cd3b04: pop    r15
    0x2cd3b06: pop    rbp
    0x2cd3b07: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd38a0";
}
// XP2 pending 0x2cd9a40
GameCore::Player::Districts * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd9a40: push   rbp
    0x2cd9a41: push   r15
    0x2cd9a43: push   r14
    0x2cd9a45: push   r13
    0x2cd9a47: push   r12
    0x2cd9a49: push   rbx
    0x2cd9a4a: push   rax
    0x2cd9a4b: mov    r14d,edx
    0x2cd9a4e: mov    ebp,esi
    0x2cd9a50: mov    rbx,rdi
    0x2cd9a53: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd9a58: mov    r15d,eax
    0x2cd9a5b: call   1f0a830 <GameCore::Lua::IPlayerDistricts::GetTypeName()@plt>
    0x2cd9a60: mov    rdi,rbx
    0x2cd9a63: mov    esi,ebp
    0x2cd9a65: mov    rdx,rax
    0x2cd9a68: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd9a6d: test   al,al
    0x2cd9a6f: je     2cd9abf
    0x2cd9a71: mov    rdi,rbx
    0x2cd9a74: mov    esi,ebp
    0x2cd9a76: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9a7b: mov    r13b,0x1
    0x2cd9a7e: cmp    eax,0x5
    0x2cd9a81: jne    2cd9aff
    0x2cd9a83: lea    rdx,[rip+0x22f883]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd9a8a: mov    rdi,rbx
    0x2cd9a8d: mov    esi,ebp
    0x2cd9a8f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd9a94: mov    esi,0xffffffff
    0x2cd9a99: mov    rdi,rbx
    0x2cd9a9c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9aa1: cmp    eax,0x2
    0x2cd9aa4: jne    2cd9aff
    0x2cd9aa6: mov    esi,0xffffffff
    0x2cd9aab: mov    rdi,rbx
    0x2cd9aae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd9ab3: mov    r12,rax
    0x2cd9ab6: test   r12,r12
    0x2cd9ab9: sete   r13b
    0x2cd9abd: jmp    2cd9b02
    0x2cd9abf: mov    r13b,0x1
    0x2cd9ac2: xor    r12d,r12d
    0x2cd9ac5: test   r13b,r13b
    0x2cd9ac8: je     2cd9aed
    0x2cd9aca: test   r14b,r14b
    0x2cd9acd: je     2cd9aed
    0x2cd9acf: cmp    ebp,0x1
    0x2cd9ad2: jne    2cd9ae5
    0x2cd9ad4: lea    rsi,[rip+0x22f83d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd9adb: xor    eax,eax
    0x2cd9add: mov    rdi,rbx
    0x2cd9ae0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd9ae5: mov    rdi,rbx
    0x2cd9ae8: call   1e30ca0 <GameCore::Lua::IPlayerDistricts::HandleMissingInstance(lua_State*)@plt>
    0x2cd9aed: mov    rax,r12
    0x2cd9af0: add    rsp,0x8
    0x2cd9af4: pop    rbx
    0x2cd9af5: pop    r12
    0x2cd9af7: pop    r13
    0x2cd9af9: pop    r14
    0x2cd9afb: pop    r15
    0x2cd9afd: pop    rbp
    0x2cd9afe: ret
    0x2cd9aff: xor    r12d,r12d
    0x2cd9b02: mov    rdi,rbx
    0x2cd9b05: mov    esi,r15d
    0x2cd9b08: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd9b0d: test   r13b,r13b
    0x2cd9b10: jne    2cd9aca
    0x2cd9b12: jmp    2cd9aed
    */
    throw "TODO: reconstruct 0x2cd9a40";
}
// XP2 pending 0x2cd9a30
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd9a30: lea    rsi,[rip+0x22f8bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd9a37: xor    eax,eax
    0x2cd9a39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd9a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>
// XP2 pending 0x2cea860
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::Push(lua_State * L, GameCore::Player::Governors * pkType) {
    /* XP2 assembly
    0x2cea860: push   rbp
    0x2cea861: push   r15
    0x2cea863: push   r14
    0x2cea865: push   rbx
    0x2cea866: push   rax
    0x2cea867: mov    r14,rsi
    0x2cea86a: mov    rbx,rdi
    0x2cea86d: test   r14,r14
    0x2cea870: je     2ceaaba
    0x2cea876: call   1f4ef40 <GameCore::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x2cea87b: mov    rdi,rbx
    0x2cea87e: mov    rsi,rax
    0x2cea881: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cea886: mov    esi,0xffffffff
    0x2cea88b: mov    rdi,rbx
    0x2cea88e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cea893: test   eax,eax
    0x2cea895: je     2cea99d
    0x2cea89b: mov    esi,0x1
    0x2cea8a0: mov    rdi,rbx
    0x2cea8a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cea8a8: xor    esi,esi
    0x2cea8aa: xor    edx,edx
    0x2cea8ac: mov    rdi,rbx
    0x2cea8af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea8b4: lea    rsi,[rip+0x21f1d8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cea8bb: mov    rdi,rbx
    0x2cea8be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea8c3: xor    esi,esi
    0x2cea8c5: xor    edx,edx
    0x2cea8c7: mov    rdi,rbx
    0x2cea8ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea8cf: xor    esi,esi
    0x2cea8d1: xor    edx,edx
    0x2cea8d3: mov    rdi,rbx
    0x2cea8d6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea8db: lea    rsi,[rip+0x21f1bd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cea8e2: mov    rdi,rbx
    0x2cea8e5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea8ea: lea    rsi,[rip+0x27b55d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cea8f1: mov    rdi,rbx
    0x2cea8f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea8f9: mov    esi,0xfffffffd
    0x2cea8fe: mov    rdi,rbx
    0x2cea901: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea906: mov    esi,0xfffffffe
    0x2cea90b: mov    rdi,rbx
    0x2cea90e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cea913: mov    esi,0xfffffffd
    0x2cea918: mov    rdi,rbx
    0x2cea91b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea920: lea    rsi,[rip+0x28acfd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cea927: mov    rdi,rbx
    0x2cea92a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea92f: call   1f4ef40 <GameCore::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x2cea934: mov    rdi,rbx
    0x2cea937: mov    rsi,rax
    0x2cea93a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea93f: mov    esi,0xfffffffd
    0x2cea944: mov    rdi,rbx
    0x2cea947: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea94c: mov    esi,0xffffffff
    0x2cea951: mov    rdi,rbx
    0x2cea954: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea959: call   1f4ef40 <GameCore::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x2cea95e: mov    rdi,rbx
    0x2cea961: mov    rsi,rax
    0x2cea964: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cea969: mov    rbp,QWORD PTR [rip+0xe30e60]        # 3b1b7d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::ms_pkInitializer-0xeba08>
    0x2cea970: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cea975: jne    2cea97f
    0x2cea977: mov    rdi,rbx
    0x2cea97a: call   1e0e910 <GameCore::Lua::IPlayerGovernors::Register(lua_State*)@plt>
    0x2cea97f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cea983: mov    rax,QWORD PTR [rbp+0x0]
    0x2cea987: mov    r15,QWORD PTR [rax]
    0x2cea98a: mov    rdi,rbx
    0x2cea98d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea992: mov    rdi,rbp
    0x2cea995: mov    rsi,rbx
    0x2cea998: mov    edx,eax
    0x2cea99a: call   r15
    0x2cea99d: mov    rdi,rbx
    0x2cea9a0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea9a5: mov    r15d,eax
    0x2cea9a8: lea    rsi,[rip+0x21f0e4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cea9af: mov    rdi,rbx
    0x2cea9b2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea9b7: mov    esi,0xfffffffe
    0x2cea9bc: mov    rdi,rbx
    0x2cea9bf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cea9c4: mov    rdi,rbx
    0x2cea9c7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea9cc: mov    ebp,eax
    0x2cea9ce: mov    rdi,rbx
    0x2cea9d1: mov    rsi,r14
    0x2cea9d4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea9d9: mov    esi,0xfffffffe
    0x2cea9de: mov    rdi,rbx
    0x2cea9e1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cea9e6: mov    esi,0xffffffff
    0x2cea9eb: mov    rdi,rbx
    0x2cea9ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cea9f3: test   eax,eax
    0x2cea9f5: je     2ceaa9b
    0x2cea9fb: mov    esi,0x1
    0x2ceaa00: mov    rdi,rbx
    0x2ceaa03: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ceaa08: xor    esi,esi
    0x2ceaa0a: mov    edx,0x1
    0x2ceaa0f: mov    rdi,rbx
    0x2ceaa12: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ceaa17: mov    rdi,rbx
    0x2ceaa1a: mov    rsi,r14
    0x2ceaa1d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ceaa22: lea    rdx,[rip+0x21e8e4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ceaa29: mov    esi,0xfffffffe
    0x2ceaa2e: mov    rdi,rbx
    0x2ceaa31: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ceaa36: xor    esi,esi
    0x2ceaa38: mov    edx,0x1
    0x2ceaa3d: mov    rdi,rbx
    0x2ceaa40: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ceaa45: lea    rsi,[rip+0x21f05a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ceaa4c: mov    rdi,rbx
    0x2ceaa4f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ceaa54: mov    rdi,rbx
    0x2ceaa57: mov    esi,r15d
    0x2ceaa5a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ceaa5f: mov    esi,0xfffffffd
    0x2ceaa64: mov    rdi,rbx
    0x2ceaa67: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ceaa6c: mov    esi,0xfffffffe
    0x2ceaa71: mov    rdi,rbx
    0x2ceaa74: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ceaa79: mov    rdi,rbx
    0x2ceaa7c: mov    rsi,r14
    0x2ceaa7f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ceaa84: mov    esi,0xfffffffe
    0x2ceaa89: mov    rdi,rbx
    0x2ceaa8c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ceaa91: mov    rdi,rbx
    0x2ceaa94: mov    esi,ebp
    0x2ceaa96: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ceaa9b: mov    rdi,rbx
    0x2ceaa9e: mov    esi,ebp
    0x2ceaaa0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ceaaa5: mov    rdi,rbx
    0x2ceaaa8: mov    esi,r15d
    0x2ceaaab: add    rsp,0x8
    0x2ceaaaf: pop    rbx
    0x2ceaab0: pop    r14
    0x2ceaab2: pop    r15
    0x2ceaab4: pop    rbp
    0x2ceaab5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ceaaba: mov    rdi,rbx
    0x2ceaabd: add    rsp,0x8
    0x2ceaac1: pop    rbx
    0x2ceaac2: pop    r14
    0x2ceaac4: pop    r15
    0x2ceaac6: pop    rbp
    0x2ceaac7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cea860";
}
// XP2 pending 0x2cd9f70
GameCore::Player::Governors * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd9f70: push   rbp
    0x2cd9f71: push   r15
    0x2cd9f73: push   r14
    0x2cd9f75: push   r13
    0x2cd9f77: push   r12
    0x2cd9f79: push   rbx
    0x2cd9f7a: push   rax
    0x2cd9f7b: mov    r14d,edx
    0x2cd9f7e: mov    ebp,esi
    0x2cd9f80: mov    rbx,rdi
    0x2cd9f83: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd9f88: mov    r15d,eax
    0x2cd9f8b: call   1f4ef40 <GameCore::Lua::IPlayerGovernors::GetTypeName()@plt>
    0x2cd9f90: mov    rdi,rbx
    0x2cd9f93: mov    esi,ebp
    0x2cd9f95: mov    rdx,rax
    0x2cd9f98: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd9f9d: test   al,al
    0x2cd9f9f: je     2cd9fef
    0x2cd9fa1: mov    rdi,rbx
    0x2cd9fa4: mov    esi,ebp
    0x2cd9fa6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9fab: mov    r13b,0x1
    0x2cd9fae: cmp    eax,0x5
    0x2cd9fb1: jne    2cda02f
    0x2cd9fb3: lea    rdx,[rip+0x22f353]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd9fba: mov    rdi,rbx
    0x2cd9fbd: mov    esi,ebp
    0x2cd9fbf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd9fc4: mov    esi,0xffffffff
    0x2cd9fc9: mov    rdi,rbx
    0x2cd9fcc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9fd1: cmp    eax,0x2
    0x2cd9fd4: jne    2cda02f
    0x2cd9fd6: mov    esi,0xffffffff
    0x2cd9fdb: mov    rdi,rbx
    0x2cd9fde: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd9fe3: mov    r12,rax
    0x2cd9fe6: test   r12,r12
    0x2cd9fe9: sete   r13b
    0x2cd9fed: jmp    2cda032
    0x2cd9fef: mov    r13b,0x1
    0x2cd9ff2: xor    r12d,r12d
    0x2cd9ff5: test   r13b,r13b
    0x2cd9ff8: je     2cda01d
    0x2cd9ffa: test   r14b,r14b
    0x2cd9ffd: je     2cda01d
    0x2cd9fff: cmp    ebp,0x1
    0x2cda002: jne    2cda015
    0x2cda004: lea    rsi,[rip+0x22f30d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cda00b: xor    eax,eax
    0x2cda00d: mov    rdi,rbx
    0x2cda010: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cda015: mov    rdi,rbx
    0x2cda018: call   1e36c10 <GameCore::Lua::IPlayerGovernors::HandleMissingInstance(lua_State*)@plt>
    0x2cda01d: mov    rax,r12
    0x2cda020: add    rsp,0x8
    0x2cda024: pop    rbx
    0x2cda025: pop    r12
    0x2cda027: pop    r13
    0x2cda029: pop    r14
    0x2cda02b: pop    r15
    0x2cda02d: pop    rbp
    0x2cda02e: ret
    0x2cda02f: xor    r12d,r12d
    0x2cda032: mov    rdi,rbx
    0x2cda035: mov    esi,r15d
    0x2cda038: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cda03d: test   r13b,r13b
    0x2cda040: jne    2cd9ffa
    0x2cda042: jmp    2cda01d
    */
    throw "TODO: reconstruct 0x2cd9f70";
}
// XP2 pending 0x2cda0c0
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cda0c0: mov    eax,0x2
    0x2cda0c5: ret
    */
    throw "TODO: reconstruct 0x2cda0c0";
}
// XP2 pending 0x2cd9ec0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd9ec0: lea    rsi,[rip+0x22f42d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd9ec7: xor    eax,eax
    0x2cd9ec9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd9ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>
// XP2 pending 0x2cd5060
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::Push(lua_State * L, GameCore::Player::Resources * pkType) {
    /* XP2 assembly
    0x2cd5060: push   rbp
    0x2cd5061: push   r15
    0x2cd5063: push   r14
    0x2cd5065: push   rbx
    0x2cd5066: push   rax
    0x2cd5067: mov    r14,rsi
    0x2cd506a: mov    rbx,rdi
    0x2cd506d: test   r14,r14
    0x2cd5070: je     2cd52ba
    0x2cd5076: call   1ebc7e0 <GameCore::Lua::IPlayerResources::GetTypeName()@plt>
    0x2cd507b: mov    rdi,rbx
    0x2cd507e: mov    rsi,rax
    0x2cd5081: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd5086: mov    esi,0xffffffff
    0x2cd508b: mov    rdi,rbx
    0x2cd508e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5093: test   eax,eax
    0x2cd5095: je     2cd519d
    0x2cd509b: mov    esi,0x1
    0x2cd50a0: mov    rdi,rbx
    0x2cd50a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd50a8: xor    esi,esi
    0x2cd50aa: xor    edx,edx
    0x2cd50ac: mov    rdi,rbx
    0x2cd50af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd50b4: lea    rsi,[rip+0x2349d8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd50bb: mov    rdi,rbx
    0x2cd50be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd50c3: xor    esi,esi
    0x2cd50c5: xor    edx,edx
    0x2cd50c7: mov    rdi,rbx
    0x2cd50ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd50cf: xor    esi,esi
    0x2cd50d1: xor    edx,edx
    0x2cd50d3: mov    rdi,rbx
    0x2cd50d6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd50db: lea    rsi,[rip+0x2349bd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd50e2: mov    rdi,rbx
    0x2cd50e5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd50ea: lea    rsi,[rip+0x290d5d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd50f1: mov    rdi,rbx
    0x2cd50f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd50f9: mov    esi,0xfffffffd
    0x2cd50fe: mov    rdi,rbx
    0x2cd5101: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5106: mov    esi,0xfffffffe
    0x2cd510b: mov    rdi,rbx
    0x2cd510e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5113: mov    esi,0xfffffffd
    0x2cd5118: mov    rdi,rbx
    0x2cd511b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5120: lea    rsi,[rip+0x2a04fd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd5127: mov    rdi,rbx
    0x2cd512a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd512f: call   1ebc7e0 <GameCore::Lua::IPlayerResources::GetTypeName()@plt>
    0x2cd5134: mov    rdi,rbx
    0x2cd5137: mov    rsi,rax
    0x2cd513a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd513f: mov    esi,0xfffffffd
    0x2cd5144: mov    rdi,rbx
    0x2cd5147: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd514c: mov    esi,0xffffffff
    0x2cd5151: mov    rdi,rbx
    0x2cd5154: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5159: call   1ebc7e0 <GameCore::Lua::IPlayerResources::GetTypeName()@plt>
    0x2cd515e: mov    rdi,rbx
    0x2cd5161: mov    rsi,rax
    0x2cd5164: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd5169: mov    rbp,QWORD PTR [rip+0xe45890]        # 3b1aa00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::ms_pkInitializer-0xec7c8>
    0x2cd5170: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd5175: jne    2cd517f
    0x2cd5177: mov    rdi,rbx
    0x2cd517a: call   1ed3670 <GameCore::Lua::IPlayerResources::Register(lua_State*)@plt>
    0x2cd517f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd5183: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd5187: mov    r15,QWORD PTR [rax]
    0x2cd518a: mov    rdi,rbx
    0x2cd518d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5192: mov    rdi,rbp
    0x2cd5195: mov    rsi,rbx
    0x2cd5198: mov    edx,eax
    0x2cd519a: call   r15
    0x2cd519d: mov    rdi,rbx
    0x2cd51a0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd51a5: mov    r15d,eax
    0x2cd51a8: lea    rsi,[rip+0x2348e4]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd51af: mov    rdi,rbx
    0x2cd51b2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd51b7: mov    esi,0xfffffffe
    0x2cd51bc: mov    rdi,rbx
    0x2cd51bf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd51c4: mov    rdi,rbx
    0x2cd51c7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd51cc: mov    ebp,eax
    0x2cd51ce: mov    rdi,rbx
    0x2cd51d1: mov    rsi,r14
    0x2cd51d4: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd51d9: mov    esi,0xfffffffe
    0x2cd51de: mov    rdi,rbx
    0x2cd51e1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd51e6: mov    esi,0xffffffff
    0x2cd51eb: mov    rdi,rbx
    0x2cd51ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd51f3: test   eax,eax
    0x2cd51f5: je     2cd529b
    0x2cd51fb: mov    esi,0x1
    0x2cd5200: mov    rdi,rbx
    0x2cd5203: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5208: xor    esi,esi
    0x2cd520a: mov    edx,0x1
    0x2cd520f: mov    rdi,rbx
    0x2cd5212: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5217: mov    rdi,rbx
    0x2cd521a: mov    rsi,r14
    0x2cd521d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5222: lea    rdx,[rip+0x2340e4]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd5229: mov    esi,0xfffffffe
    0x2cd522e: mov    rdi,rbx
    0x2cd5231: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd5236: xor    esi,esi
    0x2cd5238: mov    edx,0x1
    0x2cd523d: mov    rdi,rbx
    0x2cd5240: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5245: lea    rsi,[rip+0x23485a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd524c: mov    rdi,rbx
    0x2cd524f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5254: mov    rdi,rbx
    0x2cd5257: mov    esi,r15d
    0x2cd525a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd525f: mov    esi,0xfffffffd
    0x2cd5264: mov    rdi,rbx
    0x2cd5267: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd526c: mov    esi,0xfffffffe
    0x2cd5271: mov    rdi,rbx
    0x2cd5274: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5279: mov    rdi,rbx
    0x2cd527c: mov    rsi,r14
    0x2cd527f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5284: mov    esi,0xfffffffe
    0x2cd5289: mov    rdi,rbx
    0x2cd528c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5291: mov    rdi,rbx
    0x2cd5294: mov    esi,ebp
    0x2cd5296: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd529b: mov    rdi,rbx
    0x2cd529e: mov    esi,ebp
    0x2cd52a0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd52a5: mov    rdi,rbx
    0x2cd52a8: mov    esi,r15d
    0x2cd52ab: add    rsp,0x8
    0x2cd52af: pop    rbx
    0x2cd52b0: pop    r14
    0x2cd52b2: pop    r15
    0x2cd52b4: pop    rbp
    0x2cd52b5: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd52ba: mov    rdi,rbx
    0x2cd52bd: add    rsp,0x8
    0x2cd52c1: pop    rbx
    0x2cd52c2: pop    r14
    0x2cd52c4: pop    r15
    0x2cd52c6: pop    rbp
    0x2cd52c7: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd5060";
}
// XP2 pending 0x2cdc4c0
GameCore::Player::Resources * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdc4c0: push   rbp
    0x2cdc4c1: push   r15
    0x2cdc4c3: push   r14
    0x2cdc4c5: push   r13
    0x2cdc4c7: push   r12
    0x2cdc4c9: push   rbx
    0x2cdc4ca: push   rax
    0x2cdc4cb: mov    r14d,edx
    0x2cdc4ce: mov    ebp,esi
    0x2cdc4d0: mov    rbx,rdi
    0x2cdc4d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdc4d8: mov    r15d,eax
    0x2cdc4db: call   1ebc7e0 <GameCore::Lua::IPlayerResources::GetTypeName()@plt>
    0x2cdc4e0: mov    rdi,rbx
    0x2cdc4e3: mov    esi,ebp
    0x2cdc4e5: mov    rdx,rax
    0x2cdc4e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdc4ed: test   al,al
    0x2cdc4ef: je     2cdc53f
    0x2cdc4f1: mov    rdi,rbx
    0x2cdc4f4: mov    esi,ebp
    0x2cdc4f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdc4fb: mov    r13b,0x1
    0x2cdc4fe: cmp    eax,0x5
    0x2cdc501: jne    2cdc57f
    0x2cdc503: lea    rdx,[rip+0x22ce03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdc50a: mov    rdi,rbx
    0x2cdc50d: mov    esi,ebp
    0x2cdc50f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdc514: mov    esi,0xffffffff
    0x2cdc519: mov    rdi,rbx
    0x2cdc51c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdc521: cmp    eax,0x2
    0x2cdc524: jne    2cdc57f
    0x2cdc526: mov    esi,0xffffffff
    0x2cdc52b: mov    rdi,rbx
    0x2cdc52e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdc533: mov    r12,rax
    0x2cdc536: test   r12,r12
    0x2cdc539: sete   r13b
    0x2cdc53d: jmp    2cdc582
    0x2cdc53f: mov    r13b,0x1
    0x2cdc542: xor    r12d,r12d
    0x2cdc545: test   r13b,r13b
    0x2cdc548: je     2cdc56d
    0x2cdc54a: test   r14b,r14b
    0x2cdc54d: je     2cdc56d
    0x2cdc54f: cmp    ebp,0x1
    0x2cdc552: jne    2cdc565
    0x2cdc554: lea    rsi,[rip+0x22cdbd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdc55b: xor    eax,eax
    0x2cdc55d: mov    rdi,rbx
    0x2cdc560: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdc565: mov    rdi,rbx
    0x2cdc568: call   1e88400 <GameCore::Lua::IPlayerResources::HandleMissingInstance(lua_State*)@plt>
    0x2cdc56d: mov    rax,r12
    0x2cdc570: add    rsp,0x8
    0x2cdc574: pop    rbx
    0x2cdc575: pop    r12
    0x2cdc577: pop    r13
    0x2cdc579: pop    r14
    0x2cdc57b: pop    r15
    0x2cdc57d: pop    rbp
    0x2cdc57e: ret
    0x2cdc57f: xor    r12d,r12d
    0x2cdc582: mov    rdi,rbx
    0x2cdc585: mov    esi,r15d
    0x2cdc588: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdc58d: test   r13b,r13b
    0x2cdc590: jne    2cdc54a
    0x2cdc592: jmp    2cdc56d
    */
    throw "TODO: reconstruct 0x2cdc4c0";
}
// XP2 pending 0x2cdc4b0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdc4b0: lea    rsi,[rip+0x22ce3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdc4b7: xor    eax,eax
    0x2cdc4b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdc4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>
// XP2 pending 0x2cd4220
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::Push(lua_State * L, GameCore::Player::Stats * pkType) {
    /* XP2 assembly
    0x2cd4220: push   rbp
    0x2cd4221: push   r15
    0x2cd4223: push   r14
    0x2cd4225: push   rbx
    0x2cd4226: push   rax
    0x2cd4227: mov    r14,rsi
    0x2cd422a: mov    rbx,rdi
    0x2cd422d: test   r14,r14
    0x2cd4230: je     2cd447a
    0x2cd4236: call   1eda190 <GameCore::Lua::IPlayerStats::GetTypeName()@plt>
    0x2cd423b: mov    rdi,rbx
    0x2cd423e: mov    rsi,rax
    0x2cd4241: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd4246: mov    esi,0xffffffff
    0x2cd424b: mov    rdi,rbx
    0x2cd424e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4253: test   eax,eax
    0x2cd4255: je     2cd435d
    0x2cd425b: mov    esi,0x1
    0x2cd4260: mov    rdi,rbx
    0x2cd4263: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4268: xor    esi,esi
    0x2cd426a: xor    edx,edx
    0x2cd426c: mov    rdi,rbx
    0x2cd426f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4274: lea    rsi,[rip+0x235818]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd427b: mov    rdi,rbx
    0x2cd427e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4283: xor    esi,esi
    0x2cd4285: xor    edx,edx
    0x2cd4287: mov    rdi,rbx
    0x2cd428a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd428f: xor    esi,esi
    0x2cd4291: xor    edx,edx
    0x2cd4293: mov    rdi,rbx
    0x2cd4296: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd429b: lea    rsi,[rip+0x2357fd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd42a2: mov    rdi,rbx
    0x2cd42a5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd42aa: lea    rsi,[rip+0x291b9d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd42b1: mov    rdi,rbx
    0x2cd42b4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd42b9: mov    esi,0xfffffffd
    0x2cd42be: mov    rdi,rbx
    0x2cd42c1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd42c6: mov    esi,0xfffffffe
    0x2cd42cb: mov    rdi,rbx
    0x2cd42ce: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd42d3: mov    esi,0xfffffffd
    0x2cd42d8: mov    rdi,rbx
    0x2cd42db: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd42e0: lea    rsi,[rip+0x2a133d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd42e7: mov    rdi,rbx
    0x2cd42ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd42ef: call   1eda190 <GameCore::Lua::IPlayerStats::GetTypeName()@plt>
    0x2cd42f4: mov    rdi,rbx
    0x2cd42f7: mov    rsi,rax
    0x2cd42fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd42ff: mov    esi,0xfffffffd
    0x2cd4304: mov    rdi,rbx
    0x2cd4307: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd430c: mov    esi,0xffffffff
    0x2cd4311: mov    rdi,rbx
    0x2cd4314: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4319: call   1eda190 <GameCore::Lua::IPlayerStats::GetTypeName()@plt>
    0x2cd431e: mov    rdi,rbx
    0x2cd4321: mov    rsi,rax
    0x2cd4324: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd4329: mov    rbp,QWORD PTR [rip+0xe3d540]        # 3b11870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::ms_pkInitializer-0xf5928>
    0x2cd4330: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd4335: jne    2cd433f
    0x2cd4337: mov    rdi,rbx
    0x2cd433a: call   1e49cb0 <GameCore::Lua::IPlayerStats::Register(lua_State*)@plt>
    0x2cd433f: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd4343: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd4347: mov    r15,QWORD PTR [rax]
    0x2cd434a: mov    rdi,rbx
    0x2cd434d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4352: mov    rdi,rbp
    0x2cd4355: mov    rsi,rbx
    0x2cd4358: mov    edx,eax
    0x2cd435a: call   r15
    0x2cd435d: mov    rdi,rbx
    0x2cd4360: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4365: mov    r15d,eax
    0x2cd4368: lea    rsi,[rip+0x235724]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd436f: mov    rdi,rbx
    0x2cd4372: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4377: mov    esi,0xfffffffe
    0x2cd437c: mov    rdi,rbx
    0x2cd437f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4384: mov    rdi,rbx
    0x2cd4387: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd438c: mov    ebp,eax
    0x2cd438e: mov    rdi,rbx
    0x2cd4391: mov    rsi,r14
    0x2cd4394: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4399: mov    esi,0xfffffffe
    0x2cd439e: mov    rdi,rbx
    0x2cd43a1: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd43a6: mov    esi,0xffffffff
    0x2cd43ab: mov    rdi,rbx
    0x2cd43ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd43b3: test   eax,eax
    0x2cd43b5: je     2cd445b
    0x2cd43bb: mov    esi,0x1
    0x2cd43c0: mov    rdi,rbx
    0x2cd43c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd43c8: xor    esi,esi
    0x2cd43ca: mov    edx,0x1
    0x2cd43cf: mov    rdi,rbx
    0x2cd43d2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd43d7: mov    rdi,rbx
    0x2cd43da: mov    rsi,r14
    0x2cd43dd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd43e2: lea    rdx,[rip+0x234f24]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd43e9: mov    esi,0xfffffffe
    0x2cd43ee: mov    rdi,rbx
    0x2cd43f1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd43f6: xor    esi,esi
    0x2cd43f8: mov    edx,0x1
    0x2cd43fd: mov    rdi,rbx
    0x2cd4400: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4405: lea    rsi,[rip+0x23569a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd440c: mov    rdi,rbx
    0x2cd440f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4414: mov    rdi,rbx
    0x2cd4417: mov    esi,r15d
    0x2cd441a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd441f: mov    esi,0xfffffffd
    0x2cd4424: mov    rdi,rbx
    0x2cd4427: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd442c: mov    esi,0xfffffffe
    0x2cd4431: mov    rdi,rbx
    0x2cd4434: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4439: mov    rdi,rbx
    0x2cd443c: mov    rsi,r14
    0x2cd443f: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4444: mov    esi,0xfffffffe
    0x2cd4449: mov    rdi,rbx
    0x2cd444c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4451: mov    rdi,rbx
    0x2cd4454: mov    esi,ebp
    0x2cd4456: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd445b: mov    rdi,rbx
    0x2cd445e: mov    esi,ebp
    0x2cd4460: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd4465: mov    rdi,rbx
    0x2cd4468: mov    esi,r15d
    0x2cd446b: add    rsp,0x8
    0x2cd446f: pop    rbx
    0x2cd4470: pop    r14
    0x2cd4472: pop    r15
    0x2cd4474: pop    rbp
    0x2cd4475: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd447a: mov    rdi,rbx
    0x2cd447d: add    rsp,0x8
    0x2cd4481: pop    rbx
    0x2cd4482: pop    r14
    0x2cd4484: pop    r15
    0x2cd4486: pop    rbp
    0x2cd4487: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd4220";
}
// XP2 pending 0x2cdca20
GameCore::Player::Stats * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdca20: push   rbp
    0x2cdca21: push   r15
    0x2cdca23: push   r14
    0x2cdca25: push   r13
    0x2cdca27: push   r12
    0x2cdca29: push   rbx
    0x2cdca2a: push   rax
    0x2cdca2b: mov    r14d,edx
    0x2cdca2e: mov    ebp,esi
    0x2cdca30: mov    rbx,rdi
    0x2cdca33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdca38: mov    r15d,eax
    0x2cdca3b: call   1eda190 <GameCore::Lua::IPlayerStats::GetTypeName()@plt>
    0x2cdca40: mov    rdi,rbx
    0x2cdca43: mov    esi,ebp
    0x2cdca45: mov    rdx,rax
    0x2cdca48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdca4d: test   al,al
    0x2cdca4f: je     2cdca9f
    0x2cdca51: mov    rdi,rbx
    0x2cdca54: mov    esi,ebp
    0x2cdca56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdca5b: mov    r13b,0x1
    0x2cdca5e: cmp    eax,0x5
    0x2cdca61: jne    2cdcadf
    0x2cdca63: lea    rdx,[rip+0x22c8a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdca6a: mov    rdi,rbx
    0x2cdca6d: mov    esi,ebp
    0x2cdca6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdca74: mov    esi,0xffffffff
    0x2cdca79: mov    rdi,rbx
    0x2cdca7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdca81: cmp    eax,0x2
    0x2cdca84: jne    2cdcadf
    0x2cdca86: mov    esi,0xffffffff
    0x2cdca8b: mov    rdi,rbx
    0x2cdca8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdca93: mov    r12,rax
    0x2cdca96: test   r12,r12
    0x2cdca99: sete   r13b
    0x2cdca9d: jmp    2cdcae2
    0x2cdca9f: mov    r13b,0x1
    0x2cdcaa2: xor    r12d,r12d
    0x2cdcaa5: test   r13b,r13b
    0x2cdcaa8: je     2cdcacd
    0x2cdcaaa: test   r14b,r14b
    0x2cdcaad: je     2cdcacd
    0x2cdcaaf: cmp    ebp,0x1
    0x2cdcab2: jne    2cdcac5
    0x2cdcab4: lea    rsi,[rip+0x22c85d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdcabb: xor    eax,eax
    0x2cdcabd: mov    rdi,rbx
    0x2cdcac0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdcac5: mov    rdi,rbx
    0x2cdcac8: call   1e57390 <GameCore::Lua::IPlayerStats::HandleMissingInstance(lua_State*)@plt>
    0x2cdcacd: mov    rax,r12
    0x2cdcad0: add    rsp,0x8
    0x2cdcad4: pop    rbx
    0x2cdcad5: pop    r12
    0x2cdcad7: pop    r13
    0x2cdcad9: pop    r14
    0x2cdcadb: pop    r15
    0x2cdcadd: pop    rbp
    0x2cdcade: ret
    0x2cdcadf: xor    r12d,r12d
    0x2cdcae2: mov    rdi,rbx
    0x2cdcae5: mov    esi,r15d
    0x2cdcae8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdcaed: test   r13b,r13b
    0x2cdcaf0: jne    2cdcaaa
    0x2cdcaf2: jmp    2cdcacd
    */
    throw "TODO: reconstruct 0x2cdca20";
}
// XP2 pending 0x2cdcb70
const int GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cdcb70: mov    eax,0x2
    0x2cdcb75: ret
    */
    throw "TODO: reconstruct 0x2cdcb70";
}
// XP2 pending 0x2cdc9c0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdc9c0: lea    rsi,[rip+0x22c92d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdc9c7: xor    eax,eax
    0x2cdc9c9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdc9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>
// XP2 pending 0x2cd3fb0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::Push(lua_State * L, GameCore::Player::Trade * pkType) {
    /* XP2 assembly
    0x2cd3fb0: push   rbp
    0x2cd3fb1: push   r15
    0x2cd3fb3: push   r14
    0x2cd3fb5: push   rbx
    0x2cd3fb6: push   rax
    0x2cd3fb7: mov    r14,rsi
    0x2cd3fba: mov    rbx,rdi
    0x2cd3fbd: test   r14,r14
    0x2cd3fc0: je     2cd420a
    0x2cd3fc6: call   1eaee70 <GameCore::Lua::IPlayerTrade::GetTypeName()@plt>
    0x2cd3fcb: mov    rdi,rbx
    0x2cd3fce: mov    rsi,rax
    0x2cd3fd1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd3fd6: mov    esi,0xffffffff
    0x2cd3fdb: mov    rdi,rbx
    0x2cd3fde: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3fe3: test   eax,eax
    0x2cd3fe5: je     2cd40ed
    0x2cd3feb: mov    esi,0x1
    0x2cd3ff0: mov    rdi,rbx
    0x2cd3ff3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3ff8: xor    esi,esi
    0x2cd3ffa: xor    edx,edx
    0x2cd3ffc: mov    rdi,rbx
    0x2cd3fff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4004: lea    rsi,[rip+0x235a88]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd400b: mov    rdi,rbx
    0x2cd400e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4013: xor    esi,esi
    0x2cd4015: xor    edx,edx
    0x2cd4017: mov    rdi,rbx
    0x2cd401a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd401f: xor    esi,esi
    0x2cd4021: xor    edx,edx
    0x2cd4023: mov    rdi,rbx
    0x2cd4026: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd402b: lea    rsi,[rip+0x235a6d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd4032: mov    rdi,rbx
    0x2cd4035: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd403a: lea    rsi,[rip+0x291e0d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd4041: mov    rdi,rbx
    0x2cd4044: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4049: mov    esi,0xfffffffd
    0x2cd404e: mov    rdi,rbx
    0x2cd4051: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4056: mov    esi,0xfffffffe
    0x2cd405b: mov    rdi,rbx
    0x2cd405e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4063: mov    esi,0xfffffffd
    0x2cd4068: mov    rdi,rbx
    0x2cd406b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4070: lea    rsi,[rip+0x2a15ad]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd4077: mov    rdi,rbx
    0x2cd407a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd407f: call   1eaee70 <GameCore::Lua::IPlayerTrade::GetTypeName()@plt>
    0x2cd4084: mov    rdi,rbx
    0x2cd4087: mov    rsi,rax
    0x2cd408a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd408f: mov    esi,0xfffffffd
    0x2cd4094: mov    rdi,rbx
    0x2cd4097: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd409c: mov    esi,0xffffffff
    0x2cd40a1: mov    rdi,rbx
    0x2cd40a4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd40a9: call   1eaee70 <GameCore::Lua::IPlayerTrade::GetTypeName()@plt>
    0x2cd40ae: mov    rdi,rbx
    0x2cd40b1: mov    rsi,rax
    0x2cd40b4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd40b9: mov    rbp,QWORD PTR [rip+0xe3dd80]        # 3b11e40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::ms_pkInitializer-0xf5348>
    0x2cd40c0: cmp    QWORD PTR [rbp+0x0],0x0
    0x2cd40c5: jne    2cd40cf
    0x2cd40c7: mov    rdi,rbx
    0x2cd40ca: call   1ea3de0 <GameCore::Lua::IPlayerTrade::Register(lua_State*)@plt>
    0x2cd40cf: mov    rbp,QWORD PTR [rbp+0x0]
    0x2cd40d3: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd40d7: mov    r15,QWORD PTR [rax]
    0x2cd40da: mov    rdi,rbx
    0x2cd40dd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd40e2: mov    rdi,rbp
    0x2cd40e5: mov    rsi,rbx
    0x2cd40e8: mov    edx,eax
    0x2cd40ea: call   r15
    0x2cd40ed: mov    rdi,rbx
    0x2cd40f0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd40f5: mov    r15d,eax
    0x2cd40f8: lea    rsi,[rip+0x235994]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd40ff: mov    rdi,rbx
    0x2cd4102: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4107: mov    esi,0xfffffffe
    0x2cd410c: mov    rdi,rbx
    0x2cd410f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4114: mov    rdi,rbx
    0x2cd4117: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd411c: mov    ebp,eax
    0x2cd411e: mov    rdi,rbx
    0x2cd4121: mov    rsi,r14
    0x2cd4124: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4129: mov    esi,0xfffffffe
    0x2cd412e: mov    rdi,rbx
    0x2cd4131: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4136: mov    esi,0xffffffff
    0x2cd413b: mov    rdi,rbx
    0x2cd413e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4143: test   eax,eax
    0x2cd4145: je     2cd41eb
    0x2cd414b: mov    esi,0x1
    0x2cd4150: mov    rdi,rbx
    0x2cd4153: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4158: xor    esi,esi
    0x2cd415a: mov    edx,0x1
    0x2cd415f: mov    rdi,rbx
    0x2cd4162: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4167: mov    rdi,rbx
    0x2cd416a: mov    rsi,r14
    0x2cd416d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4172: lea    rdx,[rip+0x235194]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd4179: mov    esi,0xfffffffe
    0x2cd417e: mov    rdi,rbx
    0x2cd4181: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd4186: xor    esi,esi
    0x2cd4188: mov    edx,0x1
    0x2cd418d: mov    rdi,rbx
    0x2cd4190: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4195: lea    rsi,[rip+0x23590a]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd419c: mov    rdi,rbx
    0x2cd419f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd41a4: mov    rdi,rbx
    0x2cd41a7: mov    esi,r15d
    0x2cd41aa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd41af: mov    esi,0xfffffffd
    0x2cd41b4: mov    rdi,rbx
    0x2cd41b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd41bc: mov    esi,0xfffffffe
    0x2cd41c1: mov    rdi,rbx
    0x2cd41c4: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd41c9: mov    rdi,rbx
    0x2cd41cc: mov    rsi,r14
    0x2cd41cf: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd41d4: mov    esi,0xfffffffe
    0x2cd41d9: mov    rdi,rbx
    0x2cd41dc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd41e1: mov    rdi,rbx
    0x2cd41e4: mov    esi,ebp
    0x2cd41e6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd41eb: mov    rdi,rbx
    0x2cd41ee: mov    esi,ebp
    0x2cd41f0: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd41f5: mov    rdi,rbx
    0x2cd41f8: mov    esi,r15d
    0x2cd41fb: add    rsp,0x8
    0x2cd41ff: pop    rbx
    0x2cd4200: pop    r14
    0x2cd4202: pop    r15
    0x2cd4204: pop    rbp
    0x2cd4205: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd420a: mov    rdi,rbx
    0x2cd420d: add    rsp,0x8
    0x2cd4211: pop    rbx
    0x2cd4212: pop    r14
    0x2cd4214: pop    r15
    0x2cd4216: pop    rbp
    0x2cd4217: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd3fb0";
}
// XP2 pending 0x2cdda70
GameCore::Player::Trade * GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdda70: push   rbp
    0x2cdda71: push   r15
    0x2cdda73: push   r14
    0x2cdda75: push   r13
    0x2cdda77: push   r12
    0x2cdda79: push   rbx
    0x2cdda7a: push   rax
    0x2cdda7b: mov    r14d,edx
    0x2cdda7e: mov    ebp,esi
    0x2cdda80: mov    rbx,rdi
    0x2cdda83: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdda88: mov    r15d,eax
    0x2cdda8b: call   1eaee70 <GameCore::Lua::IPlayerTrade::GetTypeName()@plt>
    0x2cdda90: mov    rdi,rbx
    0x2cdda93: mov    esi,ebp
    0x2cdda95: mov    rdx,rax
    0x2cdda98: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdda9d: test   al,al
    0x2cdda9f: je     2cddaef
    0x2cddaa1: mov    rdi,rbx
    0x2cddaa4: mov    esi,ebp
    0x2cddaa6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cddaab: mov    r13b,0x1
    0x2cddaae: cmp    eax,0x5
    0x2cddab1: jne    2cddb2f
    0x2cddab3: lea    rdx,[rip+0x22b853]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cddaba: mov    rdi,rbx
    0x2cddabd: mov    esi,ebp
    0x2cddabf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cddac4: mov    esi,0xffffffff
    0x2cddac9: mov    rdi,rbx
    0x2cddacc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cddad1: cmp    eax,0x2
    0x2cddad4: jne    2cddb2f
    0x2cddad6: mov    esi,0xffffffff
    0x2cddadb: mov    rdi,rbx
    0x2cddade: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cddae3: mov    r12,rax
    0x2cddae6: test   r12,r12
    0x2cddae9: sete   r13b
    0x2cddaed: jmp    2cddb32
    0x2cddaef: mov    r13b,0x1
    0x2cddaf2: xor    r12d,r12d
    0x2cddaf5: test   r13b,r13b
    0x2cddaf8: je     2cddb1d
    0x2cddafa: test   r14b,r14b
    0x2cddafd: je     2cddb1d
    0x2cddaff: cmp    ebp,0x1
    0x2cddb02: jne    2cddb15
    0x2cddb04: lea    rsi,[rip+0x22b80d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cddb0b: xor    eax,eax
    0x2cddb0d: mov    rdi,rbx
    0x2cddb10: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cddb15: mov    rdi,rbx
    0x2cddb18: call   1f91520 <GameCore::Lua::IPlayerTrade::HandleMissingInstance(lua_State*)@plt>
    0x2cddb1d: mov    rax,r12
    0x2cddb20: add    rsp,0x8
    0x2cddb24: pop    rbx
    0x2cddb25: pop    r12
    0x2cddb27: pop    r13
    0x2cddb29: pop    r14
    0x2cddb2b: pop    r15
    0x2cddb2d: pop    rbp
    0x2cddb2e: ret
    0x2cddb2f: xor    r12d,r12d
    0x2cddb32: mov    rdi,rbx
    0x2cddb35: mov    esi,r15d
    0x2cddb38: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cddb3d: test   r13b,r13b
    0x2cddb40: jne    2cddafa
    0x2cddb42: jmp    2cddb1d
    */
    throw "TODO: reconstruct 0x2cdda70";
}
// XP2 pending 0x2cdd9f0
void GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdd9f0: lea    rsi,[rip+0x22b8fd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdd9f7: xor    eax,eax
    0x2cdd9f9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdd9f0";
}
#endif // XP2 scaffold
