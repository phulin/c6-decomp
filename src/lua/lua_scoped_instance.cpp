
#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>
// XP2 pending 0x280f870
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::Push(lua_State * L, GameCore::Cache::City::Power * pkType) {
    /* XP2 assembly
    0x280f870: push   rbp
    0x280f871: push   r15
    0x280f873: push   r14
    0x280f875: push   rbx
    0x280f876: push   rax
    0x280f877: mov    r14,rsi
    0x280f87a: mov    rbx,rdi
    0x280f87d: test   r14,r14
    0x280f880: je     280faa8
    0x280f886: call   1f43b20 <GameCore::Cache::Lua::ICityPower::GetTypeName()@plt>
    0x280f88b: mov    rdi,rbx
    0x280f88e: mov    rsi,rax
    0x280f891: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x280f896: mov    esi,0xffffffff
    0x280f89b: mov    rdi,rbx
    0x280f89e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280f8a3: test   eax,eax
    0x280f8a5: je     280f98b
    0x280f8ab: mov    esi,0x1
    0x280f8b0: mov    rdi,rbx
    0x280f8b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280f8b8: xor    esi,esi
    0x280f8ba: xor    edx,edx
    0x280f8bc: mov    rdi,rbx
    0x280f8bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280f8c4: lea    rsi,[rip+0x6fa1c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280f8cb: mov    rdi,rbx
    0x280f8ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f8d3: xor    esi,esi
    0x280f8d5: xor    edx,edx
    0x280f8d7: mov    rdi,rbx
    0x280f8da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280f8df: xor    esi,esi
    0x280f8e1: xor    edx,edx
    0x280f8e3: mov    rdi,rbx
    0x280f8e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280f8eb: lea    rsi,[rip+0x6fa1ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x280f8f2: mov    rdi,rbx
    0x280f8f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f8fa: lea    rsi,[rip+0x75654d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x280f901: mov    rdi,rbx
    0x280f904: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f909: mov    esi,0xfffffffd
    0x280f90e: mov    rdi,rbx
    0x280f911: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280f916: mov    esi,0xfffffffe
    0x280f91b: mov    rdi,rbx
    0x280f91e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280f923: mov    esi,0xfffffffd
    0x280f928: mov    rdi,rbx
    0x280f92b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280f930: lea    rsi,[rip+0x765ced]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x280f937: mov    rdi,rbx
    0x280f93a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f93f: call   1f43b20 <GameCore::Cache::Lua::ICityPower::GetTypeName()@plt>
    0x280f944: mov    rdi,rbx
    0x280f947: mov    rsi,rax
    0x280f94a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f94f: mov    esi,0xfffffffd
    0x280f954: mov    rdi,rbx
    0x280f957: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280f95c: mov    esi,0xffffffff
    0x280f961: mov    rdi,rbx
    0x280f964: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280f969: call   1f43b20 <GameCore::Cache::Lua::ICityPower::GetTypeName()@plt>
    0x280f96e: mov    rdi,rbx
    0x280f971: mov    rsi,rax
    0x280f974: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x280f979: mov    rdi,rbx
    0x280f97c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280f981: mov    rdi,rbx
    0x280f984: mov    esi,eax
    0x280f986: call   1eed4b0 <GameCore::Cache::Lua::ICityPower::PushMethods(lua_State*, int)@plt>
    0x280f98b: mov    rdi,rbx
    0x280f98e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280f993: mov    r15d,eax
    0x280f996: lea    rsi,[rip+0x6fa0f6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280f99d: mov    rdi,rbx
    0x280f9a0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f9a5: mov    esi,0xfffffffe
    0x280f9aa: mov    rdi,rbx
    0x280f9ad: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280f9b2: mov    rdi,rbx
    0x280f9b5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280f9ba: mov    ebp,eax
    0x280f9bc: mov    rdi,rbx
    0x280f9bf: mov    rsi,r14
    0x280f9c2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280f9c7: mov    esi,0xfffffffe
    0x280f9cc: mov    rdi,rbx
    0x280f9cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280f9d4: mov    esi,0xffffffff
    0x280f9d9: mov    rdi,rbx
    0x280f9dc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280f9e1: test   eax,eax
    0x280f9e3: je     280fa89
    0x280f9e9: mov    esi,0x1
    0x280f9ee: mov    rdi,rbx
    0x280f9f1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280f9f6: xor    esi,esi
    0x280f9f8: mov    edx,0x1
    0x280f9fd: mov    rdi,rbx
    0x280fa00: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280fa05: mov    rdi,rbx
    0x280fa08: mov    rsi,r14
    0x280fa0b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280fa10: lea    rdx,[rip+0x6f98f6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x280fa17: mov    esi,0xfffffffe
    0x280fa1c: mov    rdi,rbx
    0x280fa1f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fa24: xor    esi,esi
    0x280fa26: mov    edx,0x1
    0x280fa2b: mov    rdi,rbx
    0x280fa2e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280fa33: lea    rsi,[rip+0x6fa06c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x280fa3a: mov    rdi,rbx
    0x280fa3d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280fa42: mov    rdi,rbx
    0x280fa45: mov    esi,r15d
    0x280fa48: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280fa4d: mov    esi,0xfffffffd
    0x280fa52: mov    rdi,rbx
    0x280fa55: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280fa5a: mov    esi,0xfffffffe
    0x280fa5f: mov    rdi,rbx
    0x280fa62: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280fa67: mov    rdi,rbx
    0x280fa6a: mov    rsi,r14
    0x280fa6d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280fa72: mov    esi,0xfffffffe
    0x280fa77: mov    rdi,rbx
    0x280fa7a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280fa7f: mov    rdi,rbx
    0x280fa82: mov    esi,ebp
    0x280fa84: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280fa89: mov    rdi,rbx
    0x280fa8c: mov    esi,ebp
    0x280fa8e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280fa93: mov    rdi,rbx
    0x280fa96: mov    esi,r15d
    0x280fa99: add    rsp,0x8
    0x280fa9d: pop    rbx
    0x280fa9e: pop    r14
    0x280faa0: pop    r15
    0x280faa2: pop    rbp
    0x280faa3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280faa8: mov    rdi,rbx
    0x280faab: add    rsp,0x8
    0x280faaf: pop    rbx
    0x280fab0: pop    r14
    0x280fab2: pop    r15
    0x280fab4: pop    rbp
    0x280fab5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280f870";
}
// XP2 pending 0x277e890
GameCore::Cache::City::Power * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x277e890: push   rbp
    0x277e891: push   r15
    0x277e893: push   r14
    0x277e895: push   r13
    0x277e897: push   r12
    0x277e899: push   rbx
    0x277e89a: push   rax
    0x277e89b: mov    r14d,edx
    0x277e89e: mov    ebp,esi
    0x277e8a0: mov    rbx,rdi
    0x277e8a3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277e8a8: mov    r15d,eax
    0x277e8ab: call   1f43b20 <GameCore::Cache::Lua::ICityPower::GetTypeName()@plt>
    0x277e8b0: mov    rdi,rbx
    0x277e8b3: mov    esi,ebp
    0x277e8b5: mov    rdx,rax
    0x277e8b8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277e8bd: test   al,al
    0x277e8bf: je     277e90f
    0x277e8c1: mov    rdi,rbx
    0x277e8c4: mov    esi,ebp
    0x277e8c6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277e8cb: mov    r13b,0x1
    0x277e8ce: cmp    eax,0x5
    0x277e8d1: jne    277e94f
    0x277e8d3: lea    rdx,[rip+0x78aa33]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x277e8da: mov    rdi,rbx
    0x277e8dd: mov    esi,ebp
    0x277e8df: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x277e8e4: mov    esi,0xffffffff
    0x277e8e9: mov    rdi,rbx
    0x277e8ec: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x277e8f1: cmp    eax,0x2
    0x277e8f4: jne    277e94f
    0x277e8f6: mov    esi,0xffffffff
    0x277e8fb: mov    rdi,rbx
    0x277e8fe: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x277e903: mov    r12,rax
    0x277e906: test   r12,r12
    0x277e909: sete   r13b
    0x277e90d: jmp    277e952
    0x277e90f: mov    r13b,0x1
    0x277e912: xor    r12d,r12d
    0x277e915: test   r13b,r13b
    0x277e918: je     277e93d
    0x277e91a: test   r14b,r14b
    0x277e91d: je     277e93d
    0x277e91f: cmp    ebp,0x1
    0x277e922: jne    277e935
    0x277e924: lea    rsi,[rip+0x78a9ed]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x277e92b: xor    eax,eax
    0x277e92d: mov    rdi,rbx
    0x277e930: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x277e935: mov    rdi,rbx
    0x277e938: call   1e42560 <GameCore::Cache::Lua::ICityPower::HandleMissingInstance(lua_State*)@plt>
    0x277e93d: mov    rax,r12
    0x277e940: add    rsp,0x8
    0x277e944: pop    rbx
    0x277e945: pop    r12
    0x277e947: pop    r13
    0x277e949: pop    r14
    0x277e94b: pop    r15
    0x277e94d: pop    rbp
    0x277e94e: ret
    0x277e94f: xor    r12d,r12d
    0x277e952: mov    rdi,rbx
    0x277e955: mov    esi,r15d
    0x277e958: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x277e95d: test   r13b,r13b
    0x277e960: jne    277e91a
    0x277e962: jmp    277e93d
    */
    throw "TODO: reconstruct 0x277e890";
}
// XP2 pending 0x277e880
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277e880: lea    rsi,[rip+0x78aa6d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x277e887: xor    eax,eax
    0x277e889: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x277e880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>
// XP2 pending 0x280e090
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::Push(lua_State * L, GameCore::Cache::Emergency::Manager * pkType) {
    /* XP2 assembly
    0x280e090: push   rbp
    0x280e091: push   r15
    0x280e093: push   r14
    0x280e095: push   rbx
    0x280e096: push   rax
    0x280e097: mov    r14,rsi
    0x280e09a: mov    rbx,rdi
    0x280e09d: test   r14,r14
    0x280e0a0: je     280e2c8
    0x280e0a6: call   1f3cb00 <GameCore::Cache::Lua::IEmergencyManager::GetTypeName()@plt>
    0x280e0ab: mov    rdi,rbx
    0x280e0ae: mov    rsi,rax
    0x280e0b1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x280e0b6: mov    esi,0xffffffff
    0x280e0bb: mov    rdi,rbx
    0x280e0be: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280e0c3: test   eax,eax
    0x280e0c5: je     280e1ab
    0x280e0cb: mov    esi,0x1
    0x280e0d0: mov    rdi,rbx
    0x280e0d3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280e0d8: xor    esi,esi
    0x280e0da: xor    edx,edx
    0x280e0dc: mov    rdi,rbx
    0x280e0df: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e0e4: lea    rsi,[rip+0x6fb9a8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280e0eb: mov    rdi,rbx
    0x280e0ee: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e0f3: xor    esi,esi
    0x280e0f5: xor    edx,edx
    0x280e0f7: mov    rdi,rbx
    0x280e0fa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e0ff: xor    esi,esi
    0x280e101: xor    edx,edx
    0x280e103: mov    rdi,rbx
    0x280e106: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e10b: lea    rsi,[rip+0x6fb98d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x280e112: mov    rdi,rbx
    0x280e115: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e11a: lea    rsi,[rip+0x757d2d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x280e121: mov    rdi,rbx
    0x280e124: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e129: mov    esi,0xfffffffd
    0x280e12e: mov    rdi,rbx
    0x280e131: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e136: mov    esi,0xfffffffe
    0x280e13b: mov    rdi,rbx
    0x280e13e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280e143: mov    esi,0xfffffffd
    0x280e148: mov    rdi,rbx
    0x280e14b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e150: lea    rsi,[rip+0x7674cd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x280e157: mov    rdi,rbx
    0x280e15a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e15f: call   1f3cb00 <GameCore::Cache::Lua::IEmergencyManager::GetTypeName()@plt>
    0x280e164: mov    rdi,rbx
    0x280e167: mov    rsi,rax
    0x280e16a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e16f: mov    esi,0xfffffffd
    0x280e174: mov    rdi,rbx
    0x280e177: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e17c: mov    esi,0xffffffff
    0x280e181: mov    rdi,rbx
    0x280e184: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e189: call   1f3cb00 <GameCore::Cache::Lua::IEmergencyManager::GetTypeName()@plt>
    0x280e18e: mov    rdi,rbx
    0x280e191: mov    rsi,rax
    0x280e194: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x280e199: mov    rdi,rbx
    0x280e19c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e1a1: mov    rdi,rbx
    0x280e1a4: mov    esi,eax
    0x280e1a6: call   1e55910 <GameCore::Cache::Lua::IEmergencyManager::PushMethods(lua_State*, int)@plt>
    0x280e1ab: mov    rdi,rbx
    0x280e1ae: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e1b3: mov    r15d,eax
    0x280e1b6: lea    rsi,[rip+0x6fb8d6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280e1bd: mov    rdi,rbx
    0x280e1c0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e1c5: mov    esi,0xfffffffe
    0x280e1ca: mov    rdi,rbx
    0x280e1cd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280e1d2: mov    rdi,rbx
    0x280e1d5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e1da: mov    ebp,eax
    0x280e1dc: mov    rdi,rbx
    0x280e1df: mov    rsi,r14
    0x280e1e2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e1e7: mov    esi,0xfffffffe
    0x280e1ec: mov    rdi,rbx
    0x280e1ef: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280e1f4: mov    esi,0xffffffff
    0x280e1f9: mov    rdi,rbx
    0x280e1fc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280e201: test   eax,eax
    0x280e203: je     280e2a9
    0x280e209: mov    esi,0x1
    0x280e20e: mov    rdi,rbx
    0x280e211: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280e216: xor    esi,esi
    0x280e218: mov    edx,0x1
    0x280e21d: mov    rdi,rbx
    0x280e220: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e225: mov    rdi,rbx
    0x280e228: mov    rsi,r14
    0x280e22b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e230: lea    rdx,[rip+0x6fb0d6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x280e237: mov    esi,0xfffffffe
    0x280e23c: mov    rdi,rbx
    0x280e23f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280e244: xor    esi,esi
    0x280e246: mov    edx,0x1
    0x280e24b: mov    rdi,rbx
    0x280e24e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e253: lea    rsi,[rip+0x6fb84c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x280e25a: mov    rdi,rbx
    0x280e25d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e262: mov    rdi,rbx
    0x280e265: mov    esi,r15d
    0x280e268: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e26d: mov    esi,0xfffffffd
    0x280e272: mov    rdi,rbx
    0x280e275: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e27a: mov    esi,0xfffffffe
    0x280e27f: mov    rdi,rbx
    0x280e282: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280e287: mov    rdi,rbx
    0x280e28a: mov    rsi,r14
    0x280e28d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e292: mov    esi,0xfffffffe
    0x280e297: mov    rdi,rbx
    0x280e29a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e29f: mov    rdi,rbx
    0x280e2a2: mov    esi,ebp
    0x280e2a4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e2a9: mov    rdi,rbx
    0x280e2ac: mov    esi,ebp
    0x280e2ae: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280e2b3: mov    rdi,rbx
    0x280e2b6: mov    esi,r15d
    0x280e2b9: add    rsp,0x8
    0x280e2bd: pop    rbx
    0x280e2be: pop    r14
    0x280e2c0: pop    r15
    0x280e2c2: pop    rbp
    0x280e2c3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280e2c8: mov    rdi,rbx
    0x280e2cb: add    rsp,0x8
    0x280e2cf: pop    rbx
    0x280e2d0: pop    r14
    0x280e2d2: pop    r15
    0x280e2d4: pop    rbp
    0x280e2d5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280e090";
}
// XP2 pending 0x2785db0
GameCore::Cache::Emergency::Manager * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2785db0: push   rbp
    0x2785db1: push   r15
    0x2785db3: push   r14
    0x2785db5: push   r13
    0x2785db7: push   r12
    0x2785db9: push   rbx
    0x2785dba: push   rax
    0x2785dbb: mov    r14d,edx
    0x2785dbe: mov    ebp,esi
    0x2785dc0: mov    rbx,rdi
    0x2785dc3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2785dc8: mov    r15d,eax
    0x2785dcb: call   1f3cb00 <GameCore::Cache::Lua::IEmergencyManager::GetTypeName()@plt>
    0x2785dd0: mov    rdi,rbx
    0x2785dd3: mov    esi,ebp
    0x2785dd5: mov    rdx,rax
    0x2785dd8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2785ddd: test   al,al
    0x2785ddf: je     2785e2f
    0x2785de1: mov    rdi,rbx
    0x2785de4: mov    esi,ebp
    0x2785de6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2785deb: mov    r13b,0x1
    0x2785dee: cmp    eax,0x5
    0x2785df1: jne    2785e6f
    0x2785df3: lea    rdx,[rip+0x783513]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2785dfa: mov    rdi,rbx
    0x2785dfd: mov    esi,ebp
    0x2785dff: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2785e04: mov    esi,0xffffffff
    0x2785e09: mov    rdi,rbx
    0x2785e0c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2785e11: cmp    eax,0x2
    0x2785e14: jne    2785e6f
    0x2785e16: mov    esi,0xffffffff
    0x2785e1b: mov    rdi,rbx
    0x2785e1e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2785e23: mov    r12,rax
    0x2785e26: test   r12,r12
    0x2785e29: sete   r13b
    0x2785e2d: jmp    2785e72
    0x2785e2f: mov    r13b,0x1
    0x2785e32: xor    r12d,r12d
    0x2785e35: test   r13b,r13b
    0x2785e38: je     2785e5d
    0x2785e3a: test   r14b,r14b
    0x2785e3d: je     2785e5d
    0x2785e3f: cmp    ebp,0x1
    0x2785e42: jne    2785e55
    0x2785e44: lea    rsi,[rip+0x7834cd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2785e4b: xor    eax,eax
    0x2785e4d: mov    rdi,rbx
    0x2785e50: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2785e55: mov    rdi,rbx
    0x2785e58: call   1ee4f30 <GameCore::Cache::Lua::IEmergencyManager::HandleMissingInstance(lua_State*)@plt>
    0x2785e5d: mov    rax,r12
    0x2785e60: add    rsp,0x8
    0x2785e64: pop    rbx
    0x2785e65: pop    r12
    0x2785e67: pop    r13
    0x2785e69: pop    r14
    0x2785e6b: pop    r15
    0x2785e6d: pop    rbp
    0x2785e6e: ret
    0x2785e6f: xor    r12d,r12d
    0x2785e72: mov    rdi,rbx
    0x2785e75: mov    esi,r15d
    0x2785e78: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2785e7d: test   r13b,r13b
    0x2785e80: jne    2785e3a
    0x2785e82: jmp    2785e5d
    */
    throw "TODO: reconstruct 0x2785db0";
}
// XP2 pending 0x2785da0
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2785da0: lea    rsi,[rip+0x78354d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2785da7: xor    eax,eax
    0x2785da9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2785da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>
// XP2 pending 0x278a940
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>::Push(lua_State * L, GameCore::Cache::Game::Culture * pkType) {
    /* XP2 assembly
    0x278a940: push   rbp
    0x278a941: push   r15
    0x278a943: push   r14
    0x278a945: push   rbx
    0x278a946: push   rax
    0x278a947: mov    r14,rsi
    0x278a94a: mov    rbx,rdi
    0x278a94d: test   r14,r14
    0x278a950: je     278ab78
    0x278a956: call   1f257a0 <GameCore::Cache::Lua::IGameCulture::GetTypeName()@plt>
    0x278a95b: mov    rdi,rbx
    0x278a95e: mov    rsi,rax
    0x278a961: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x278a966: mov    esi,0xffffffff
    0x278a96b: mov    rdi,rbx
    0x278a96e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278a973: test   eax,eax
    0x278a975: je     278aa5b
    0x278a97b: mov    esi,0x1
    0x278a980: mov    rdi,rbx
    0x278a983: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278a988: xor    esi,esi
    0x278a98a: xor    edx,edx
    0x278a98c: mov    rdi,rbx
    0x278a98f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a994: lea    rsi,[rip+0x77f0f8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278a99b: mov    rdi,rbx
    0x278a99e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a9a3: xor    esi,esi
    0x278a9a5: xor    edx,edx
    0x278a9a7: mov    rdi,rbx
    0x278a9aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a9af: xor    esi,esi
    0x278a9b1: xor    edx,edx
    0x278a9b3: mov    rdi,rbx
    0x278a9b6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a9bb: lea    rsi,[rip+0x77f0dd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x278a9c2: mov    rdi,rbx
    0x278a9c5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a9ca: lea    rsi,[rip+0x7db47d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x278a9d1: mov    rdi,rbx
    0x278a9d4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a9d9: mov    esi,0xfffffffd
    0x278a9de: mov    rdi,rbx
    0x278a9e1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a9e6: mov    esi,0xfffffffe
    0x278a9eb: mov    rdi,rbx
    0x278a9ee: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278a9f3: mov    esi,0xfffffffd
    0x278a9f8: mov    rdi,rbx
    0x278a9fb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278aa00: lea    rsi,[rip+0x7eac1d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x278aa07: mov    rdi,rbx
    0x278aa0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278aa0f: call   1f257a0 <GameCore::Cache::Lua::IGameCulture::GetTypeName()@plt>
    0x278aa14: mov    rdi,rbx
    0x278aa17: mov    rsi,rax
    0x278aa1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278aa1f: mov    esi,0xfffffffd
    0x278aa24: mov    rdi,rbx
    0x278aa27: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278aa2c: mov    esi,0xffffffff
    0x278aa31: mov    rdi,rbx
    0x278aa34: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278aa39: call   1f257a0 <GameCore::Cache::Lua::IGameCulture::GetTypeName()@plt>
    0x278aa3e: mov    rdi,rbx
    0x278aa41: mov    rsi,rax
    0x278aa44: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x278aa49: mov    rdi,rbx
    0x278aa4c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278aa51: mov    rdi,rbx
    0x278aa54: mov    esi,eax
    0x278aa56: call   1e3b1f0 <GameCore::Cache::Lua::IGameCulture::PushMethods(lua_State*, int)@plt>
    0x278aa5b: mov    rdi,rbx
    0x278aa5e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278aa63: mov    r15d,eax
    0x278aa66: lea    rsi,[rip+0x77f026]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278aa6d: mov    rdi,rbx
    0x278aa70: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278aa75: mov    esi,0xfffffffe
    0x278aa7a: mov    rdi,rbx
    0x278aa7d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278aa82: mov    rdi,rbx
    0x278aa85: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278aa8a: mov    ebp,eax
    0x278aa8c: mov    rdi,rbx
    0x278aa8f: mov    rsi,r14
    0x278aa92: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278aa97: mov    esi,0xfffffffe
    0x278aa9c: mov    rdi,rbx
    0x278aa9f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278aaa4: mov    esi,0xffffffff
    0x278aaa9: mov    rdi,rbx
    0x278aaac: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278aab1: test   eax,eax
    0x278aab3: je     278ab59
    0x278aab9: mov    esi,0x1
    0x278aabe: mov    rdi,rbx
    0x278aac1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278aac6: xor    esi,esi
    0x278aac8: mov    edx,0x1
    0x278aacd: mov    rdi,rbx
    0x278aad0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278aad5: mov    rdi,rbx
    0x278aad8: mov    rsi,r14
    0x278aadb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278aae0: lea    rdx,[rip+0x77e826]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278aae7: mov    esi,0xfffffffe
    0x278aaec: mov    rdi,rbx
    0x278aaef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278aaf4: xor    esi,esi
    0x278aaf6: mov    edx,0x1
    0x278aafb: mov    rdi,rbx
    0x278aafe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278ab03: lea    rsi,[rip+0x77ef9c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x278ab0a: mov    rdi,rbx
    0x278ab0d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278ab12: mov    rdi,rbx
    0x278ab15: mov    esi,r15d
    0x278ab18: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278ab1d: mov    esi,0xfffffffd
    0x278ab22: mov    rdi,rbx
    0x278ab25: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278ab2a: mov    esi,0xfffffffe
    0x278ab2f: mov    rdi,rbx
    0x278ab32: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278ab37: mov    rdi,rbx
    0x278ab3a: mov    rsi,r14
    0x278ab3d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278ab42: mov    esi,0xfffffffe
    0x278ab47: mov    rdi,rbx
    0x278ab4a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278ab4f: mov    rdi,rbx
    0x278ab52: mov    esi,ebp
    0x278ab54: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278ab59: mov    rdi,rbx
    0x278ab5c: mov    esi,ebp
    0x278ab5e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278ab63: mov    rdi,rbx
    0x278ab66: mov    esi,r15d
    0x278ab69: add    rsp,0x8
    0x278ab6d: pop    rbx
    0x278ab6e: pop    r14
    0x278ab70: pop    r15
    0x278ab72: pop    rbp
    0x278ab73: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278ab78: mov    rdi,rbx
    0x278ab7b: add    rsp,0x8
    0x278ab7f: pop    rbx
    0x278ab80: pop    r14
    0x278ab82: pop    r15
    0x278ab84: pop    rbp
    0x278ab85: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278a940";
}
// XP2 pending 0x278b730
GameCore::Cache::Game::Culture * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278b730: push   rbp
    0x278b731: push   r15
    0x278b733: push   r14
    0x278b735: push   r13
    0x278b737: push   r12
    0x278b739: push   rbx
    0x278b73a: push   rax
    0x278b73b: mov    r14d,edx
    0x278b73e: mov    ebp,esi
    0x278b740: mov    rbx,rdi
    0x278b743: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278b748: mov    r15d,eax
    0x278b74b: call   1f257a0 <GameCore::Cache::Lua::IGameCulture::GetTypeName()@plt>
    0x278b750: mov    rdi,rbx
    0x278b753: mov    esi,ebp
    0x278b755: mov    rdx,rax
    0x278b758: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278b75d: test   al,al
    0x278b75f: je     278b7af
    0x278b761: mov    rdi,rbx
    0x278b764: mov    esi,ebp
    0x278b766: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278b76b: mov    r13b,0x1
    0x278b76e: cmp    eax,0x5
    0x278b771: jne    278b7ef
    0x278b773: lea    rdx,[rip+0x77db93]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278b77a: mov    rdi,rbx
    0x278b77d: mov    esi,ebp
    0x278b77f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278b784: mov    esi,0xffffffff
    0x278b789: mov    rdi,rbx
    0x278b78c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278b791: cmp    eax,0x2
    0x278b794: jne    278b7ef
    0x278b796: mov    esi,0xffffffff
    0x278b79b: mov    rdi,rbx
    0x278b79e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278b7a3: mov    r12,rax
    0x278b7a6: test   r12,r12
    0x278b7a9: sete   r13b
    0x278b7ad: jmp    278b7f2
    0x278b7af: mov    r13b,0x1
    0x278b7b2: xor    r12d,r12d
    0x278b7b5: test   r13b,r13b
    0x278b7b8: je     278b7dd
    0x278b7ba: test   r14b,r14b
    0x278b7bd: je     278b7dd
    0x278b7bf: cmp    ebp,0x1
    0x278b7c2: jne    278b7d5
    0x278b7c4: lea    rsi,[rip+0x77db4d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278b7cb: xor    eax,eax
    0x278b7cd: mov    rdi,rbx
    0x278b7d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278b7d5: mov    rdi,rbx
    0x278b7d8: call   1e9f610 <GameCore::Cache::Lua::IGameCulture::HandleMissingInstance(lua_State*)@plt>
    0x278b7dd: mov    rax,r12
    0x278b7e0: add    rsp,0x8
    0x278b7e4: pop    rbx
    0x278b7e5: pop    r12
    0x278b7e7: pop    r13
    0x278b7e9: pop    r14
    0x278b7eb: pop    r15
    0x278b7ed: pop    rbp
    0x278b7ee: ret
    0x278b7ef: xor    r12d,r12d
    0x278b7f2: mov    rdi,rbx
    0x278b7f5: mov    esi,r15d
    0x278b7f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278b7fd: test   r13b,r13b
    0x278b800: jne    278b7ba
    0x278b802: jmp    278b7dd
    */
    throw "TODO: reconstruct 0x278b730";
}
// XP2 pending 0x278b720
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278b720: lea    rsi,[rip+0x77dbcd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278b727: xor    eax,eax
    0x278b729: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278b720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>
// XP2 pending 0x280e570
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::Push(lua_State * L, GameCore::Cache::Game::Eras * pkType) {
    /* XP2 assembly
    0x280e570: push   rbp
    0x280e571: push   r15
    0x280e573: push   r14
    0x280e575: push   rbx
    0x280e576: push   rax
    0x280e577: mov    r14,rsi
    0x280e57a: mov    rbx,rdi
    0x280e57d: test   r14,r14
    0x280e580: je     280e7a8
    0x280e586: call   1ecdd00 <GameCore::Cache::Lua::IGameEras::GetTypeName()@plt>
    0x280e58b: mov    rdi,rbx
    0x280e58e: mov    rsi,rax
    0x280e591: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x280e596: mov    esi,0xffffffff
    0x280e59b: mov    rdi,rbx
    0x280e59e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280e5a3: test   eax,eax
    0x280e5a5: je     280e68b
    0x280e5ab: mov    esi,0x1
    0x280e5b0: mov    rdi,rbx
    0x280e5b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280e5b8: xor    esi,esi
    0x280e5ba: xor    edx,edx
    0x280e5bc: mov    rdi,rbx
    0x280e5bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e5c4: lea    rsi,[rip+0x6fb4c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280e5cb: mov    rdi,rbx
    0x280e5ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e5d3: xor    esi,esi
    0x280e5d5: xor    edx,edx
    0x280e5d7: mov    rdi,rbx
    0x280e5da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e5df: xor    esi,esi
    0x280e5e1: xor    edx,edx
    0x280e5e3: mov    rdi,rbx
    0x280e5e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e5eb: lea    rsi,[rip+0x6fb4ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x280e5f2: mov    rdi,rbx
    0x280e5f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e5fa: lea    rsi,[rip+0x75784d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x280e601: mov    rdi,rbx
    0x280e604: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e609: mov    esi,0xfffffffd
    0x280e60e: mov    rdi,rbx
    0x280e611: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e616: mov    esi,0xfffffffe
    0x280e61b: mov    rdi,rbx
    0x280e61e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280e623: mov    esi,0xfffffffd
    0x280e628: mov    rdi,rbx
    0x280e62b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e630: lea    rsi,[rip+0x766fed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x280e637: mov    rdi,rbx
    0x280e63a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e63f: call   1ecdd00 <GameCore::Cache::Lua::IGameEras::GetTypeName()@plt>
    0x280e644: mov    rdi,rbx
    0x280e647: mov    rsi,rax
    0x280e64a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e64f: mov    esi,0xfffffffd
    0x280e654: mov    rdi,rbx
    0x280e657: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e65c: mov    esi,0xffffffff
    0x280e661: mov    rdi,rbx
    0x280e664: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e669: call   1ecdd00 <GameCore::Cache::Lua::IGameEras::GetTypeName()@plt>
    0x280e66e: mov    rdi,rbx
    0x280e671: mov    rsi,rax
    0x280e674: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x280e679: mov    rdi,rbx
    0x280e67c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e681: mov    rdi,rbx
    0x280e684: mov    esi,eax
    0x280e686: call   1f8ec50 <GameCore::Cache::Lua::IGameEras::PushMethods(lua_State*, int)@plt>
    0x280e68b: mov    rdi,rbx
    0x280e68e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e693: mov    r15d,eax
    0x280e696: lea    rsi,[rip+0x6fb3f6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x280e69d: mov    rdi,rbx
    0x280e6a0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e6a5: mov    esi,0xfffffffe
    0x280e6aa: mov    rdi,rbx
    0x280e6ad: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280e6b2: mov    rdi,rbx
    0x280e6b5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x280e6ba: mov    ebp,eax
    0x280e6bc: mov    rdi,rbx
    0x280e6bf: mov    rsi,r14
    0x280e6c2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e6c7: mov    esi,0xfffffffe
    0x280e6cc: mov    rdi,rbx
    0x280e6cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x280e6d4: mov    esi,0xffffffff
    0x280e6d9: mov    rdi,rbx
    0x280e6dc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x280e6e1: test   eax,eax
    0x280e6e3: je     280e789
    0x280e6e9: mov    esi,0x1
    0x280e6ee: mov    rdi,rbx
    0x280e6f1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x280e6f6: xor    esi,esi
    0x280e6f8: mov    edx,0x1
    0x280e6fd: mov    rdi,rbx
    0x280e700: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e705: mov    rdi,rbx
    0x280e708: mov    rsi,r14
    0x280e70b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e710: lea    rdx,[rip+0x6fabf6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x280e717: mov    esi,0xfffffffe
    0x280e71c: mov    rdi,rbx
    0x280e71f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280e724: xor    esi,esi
    0x280e726: mov    edx,0x1
    0x280e72b: mov    rdi,rbx
    0x280e72e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280e733: lea    rsi,[rip+0x6fb36c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x280e73a: mov    rdi,rbx
    0x280e73d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e742: mov    rdi,rbx
    0x280e745: mov    esi,r15d
    0x280e748: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e74d: mov    esi,0xfffffffd
    0x280e752: mov    rdi,rbx
    0x280e755: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e75a: mov    esi,0xfffffffe
    0x280e75f: mov    rdi,rbx
    0x280e762: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x280e767: mov    rdi,rbx
    0x280e76a: mov    rsi,r14
    0x280e76d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x280e772: mov    esi,0xfffffffe
    0x280e777: mov    rdi,rbx
    0x280e77a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x280e77f: mov    rdi,rbx
    0x280e782: mov    esi,ebp
    0x280e784: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x280e789: mov    rdi,rbx
    0x280e78c: mov    esi,ebp
    0x280e78e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280e793: mov    rdi,rbx
    0x280e796: mov    esi,r15d
    0x280e799: add    rsp,0x8
    0x280e79d: pop    rbx
    0x280e79e: pop    r14
    0x280e7a0: pop    r15
    0x280e7a2: pop    rbp
    0x280e7a3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x280e7a8: mov    rdi,rbx
    0x280e7ab: add    rsp,0x8
    0x280e7af: pop    rbx
    0x280e7b0: pop    r14
    0x280e7b2: pop    r15
    0x280e7b4: pop    rbp
    0x280e7b5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280e570";
}
// XP2 pending 0x278e8c0
GameCore::Cache::Game::Eras * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x278e8c0: push   rbp
    0x278e8c1: push   r15
    0x278e8c3: push   r14
    0x278e8c5: push   r13
    0x278e8c7: push   r12
    0x278e8c9: push   rbx
    0x278e8ca: push   rax
    0x278e8cb: mov    r14d,edx
    0x278e8ce: mov    ebp,esi
    0x278e8d0: mov    rbx,rdi
    0x278e8d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278e8d8: mov    r15d,eax
    0x278e8db: call   1ecdd00 <GameCore::Cache::Lua::IGameEras::GetTypeName()@plt>
    0x278e8e0: mov    rdi,rbx
    0x278e8e3: mov    esi,ebp
    0x278e8e5: mov    rdx,rax
    0x278e8e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x278e8ed: test   al,al
    0x278e8ef: je     278e93f
    0x278e8f1: mov    rdi,rbx
    0x278e8f4: mov    esi,ebp
    0x278e8f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278e8fb: mov    r13b,0x1
    0x278e8fe: cmp    eax,0x5
    0x278e901: jne    278e97f
    0x278e903: lea    rdx,[rip+0x77aa03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278e90a: mov    rdi,rbx
    0x278e90d: mov    esi,ebp
    0x278e90f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x278e914: mov    esi,0xffffffff
    0x278e919: mov    rdi,rbx
    0x278e91c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x278e921: cmp    eax,0x2
    0x278e924: jne    278e97f
    0x278e926: mov    esi,0xffffffff
    0x278e92b: mov    rdi,rbx
    0x278e92e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x278e933: mov    r12,rax
    0x278e936: test   r12,r12
    0x278e939: sete   r13b
    0x278e93d: jmp    278e982
    0x278e93f: mov    r13b,0x1
    0x278e942: xor    r12d,r12d
    0x278e945: test   r13b,r13b
    0x278e948: je     278e96d
    0x278e94a: test   r14b,r14b
    0x278e94d: je     278e96d
    0x278e94f: cmp    ebp,0x1
    0x278e952: jne    278e965
    0x278e954: lea    rsi,[rip+0x77a9bd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x278e95b: xor    eax,eax
    0x278e95d: mov    rdi,rbx
    0x278e960: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x278e965: mov    rdi,rbx
    0x278e968: call   1f85d10 <GameCore::Cache::Lua::IGameEras::HandleMissingInstance(lua_State*)@plt>
    0x278e96d: mov    rax,r12
    0x278e970: add    rsp,0x8
    0x278e974: pop    rbx
    0x278e975: pop    r12
    0x278e977: pop    r13
    0x278e979: pop    r14
    0x278e97b: pop    r15
    0x278e97d: pop    rbp
    0x278e97e: ret
    0x278e97f: xor    r12d,r12d
    0x278e982: mov    rdi,rbx
    0x278e985: mov    esi,r15d
    0x278e988: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x278e98d: test   r13b,r13b
    0x278e990: jne    278e94a
    0x278e992: jmp    278e96d
    */
    throw "TODO: reconstruct 0x278e8c0";
}
// XP2 pending 0x278eb00
const int GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetStartingArgIndex() {
    /* XP2 assembly
    0x278eb00: mov    eax,0x2
    0x278eb05: ret
    */
    throw "TODO: reconstruct 0x278eb00";
}
// XP2 pending 0x278e8b0
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278e8b0: lea    rsi,[rip+0x77aa3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x278e8b7: xor    eax,eax
    0x278e8b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x278e8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>
// XP2 pending 0x278a6e0
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>::Push(lua_State * L, GameCore::Cache::Game::Techs * pkType) {
    /* XP2 assembly
    0x278a6e0: push   rbp
    0x278a6e1: push   r15
    0x278a6e3: push   r14
    0x278a6e5: push   rbx
    0x278a6e6: push   rax
    0x278a6e7: mov    r14,rsi
    0x278a6ea: mov    rbx,rdi
    0x278a6ed: test   r14,r14
    0x278a6f0: je     278a918
    0x278a6f6: call   1ee8e10 <GameCore::Cache::Lua::IGameTechs::GetTypeName()@plt>
    0x278a6fb: mov    rdi,rbx
    0x278a6fe: mov    rsi,rax
    0x278a701: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x278a706: mov    esi,0xffffffff
    0x278a70b: mov    rdi,rbx
    0x278a70e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278a713: test   eax,eax
    0x278a715: je     278a7fb
    0x278a71b: mov    esi,0x1
    0x278a720: mov    rdi,rbx
    0x278a723: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278a728: xor    esi,esi
    0x278a72a: xor    edx,edx
    0x278a72c: mov    rdi,rbx
    0x278a72f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a734: lea    rsi,[rip+0x77f358]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278a73b: mov    rdi,rbx
    0x278a73e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a743: xor    esi,esi
    0x278a745: xor    edx,edx
    0x278a747: mov    rdi,rbx
    0x278a74a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a74f: xor    esi,esi
    0x278a751: xor    edx,edx
    0x278a753: mov    rdi,rbx
    0x278a756: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a75b: lea    rsi,[rip+0x77f33d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x278a762: mov    rdi,rbx
    0x278a765: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a76a: lea    rsi,[rip+0x7db6dd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x278a771: mov    rdi,rbx
    0x278a774: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a779: mov    esi,0xfffffffd
    0x278a77e: mov    rdi,rbx
    0x278a781: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a786: mov    esi,0xfffffffe
    0x278a78b: mov    rdi,rbx
    0x278a78e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278a793: mov    esi,0xfffffffd
    0x278a798: mov    rdi,rbx
    0x278a79b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a7a0: lea    rsi,[rip+0x7eae7d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x278a7a7: mov    rdi,rbx
    0x278a7aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a7af: call   1ee8e10 <GameCore::Cache::Lua::IGameTechs::GetTypeName()@plt>
    0x278a7b4: mov    rdi,rbx
    0x278a7b7: mov    rsi,rax
    0x278a7ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a7bf: mov    esi,0xfffffffd
    0x278a7c4: mov    rdi,rbx
    0x278a7c7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a7cc: mov    esi,0xffffffff
    0x278a7d1: mov    rdi,rbx
    0x278a7d4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a7d9: call   1ee8e10 <GameCore::Cache::Lua::IGameTechs::GetTypeName()@plt>
    0x278a7de: mov    rdi,rbx
    0x278a7e1: mov    rsi,rax
    0x278a7e4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x278a7e9: mov    rdi,rbx
    0x278a7ec: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a7f1: mov    rdi,rbx
    0x278a7f4: mov    esi,eax
    0x278a7f6: call   1f460b0 <GameCore::Cache::Lua::IGameTechs::PushMethods(lua_State*, int)@plt>
    0x278a7fb: mov    rdi,rbx
    0x278a7fe: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a803: mov    r15d,eax
    0x278a806: lea    rsi,[rip+0x77f286]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x278a80d: mov    rdi,rbx
    0x278a810: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a815: mov    esi,0xfffffffe
    0x278a81a: mov    rdi,rbx
    0x278a81d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278a822: mov    rdi,rbx
    0x278a825: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278a82a: mov    ebp,eax
    0x278a82c: mov    rdi,rbx
    0x278a82f: mov    rsi,r14
    0x278a832: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a837: mov    esi,0xfffffffe
    0x278a83c: mov    rdi,rbx
    0x278a83f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x278a844: mov    esi,0xffffffff
    0x278a849: mov    rdi,rbx
    0x278a84c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278a851: test   eax,eax
    0x278a853: je     278a8f9
    0x278a859: mov    esi,0x1
    0x278a85e: mov    rdi,rbx
    0x278a861: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278a866: xor    esi,esi
    0x278a868: mov    edx,0x1
    0x278a86d: mov    rdi,rbx
    0x278a870: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a875: mov    rdi,rbx
    0x278a878: mov    rsi,r14
    0x278a87b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a880: lea    rdx,[rip+0x77ea86]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x278a887: mov    esi,0xfffffffe
    0x278a88c: mov    rdi,rbx
    0x278a88f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278a894: xor    esi,esi
    0x278a896: mov    edx,0x1
    0x278a89b: mov    rdi,rbx
    0x278a89e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278a8a3: lea    rsi,[rip+0x77f1fc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x278a8aa: mov    rdi,rbx
    0x278a8ad: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278a8b2: mov    rdi,rbx
    0x278a8b5: mov    esi,r15d
    0x278a8b8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a8bd: mov    esi,0xfffffffd
    0x278a8c2: mov    rdi,rbx
    0x278a8c5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a8ca: mov    esi,0xfffffffe
    0x278a8cf: mov    rdi,rbx
    0x278a8d2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x278a8d7: mov    rdi,rbx
    0x278a8da: mov    rsi,r14
    0x278a8dd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x278a8e2: mov    esi,0xfffffffe
    0x278a8e7: mov    rdi,rbx
    0x278a8ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278a8ef: mov    rdi,rbx
    0x278a8f2: mov    esi,ebp
    0x278a8f4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x278a8f9: mov    rdi,rbx
    0x278a8fc: mov    esi,ebp
    0x278a8fe: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278a903: mov    rdi,rbx
    0x278a906: mov    esi,r15d
    0x278a909: add    rsp,0x8
    0x278a90d: pop    rbx
    0x278a90e: pop    r14
    0x278a910: pop    r15
    0x278a912: pop    rbp
    0x278a913: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x278a918: mov    rdi,rbx
    0x278a91b: add    rsp,0x8
    0x278a91f: pop    rbx
    0x278a920: pop    r14
    0x278a922: pop    r15
    0x278a924: pop    rbp
    0x278a925: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278a6e0";
}
// XP2 pending 0x2796d20
GameCore::Cache::Game::Techs * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2796d20: push   rbp
    0x2796d21: push   r15
    0x2796d23: push   r14
    0x2796d25: push   r13
    0x2796d27: push   r12
    0x2796d29: push   rbx
    0x2796d2a: push   rax
    0x2796d2b: mov    r14d,edx
    0x2796d2e: mov    ebp,esi
    0x2796d30: mov    rbx,rdi
    0x2796d33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2796d38: mov    r15d,eax
    0x2796d3b: call   1ee8e10 <GameCore::Cache::Lua::IGameTechs::GetTypeName()@plt>
    0x2796d40: mov    rdi,rbx
    0x2796d43: mov    esi,ebp
    0x2796d45: mov    rdx,rax
    0x2796d48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2796d4d: test   al,al
    0x2796d4f: je     2796d9f
    0x2796d51: mov    rdi,rbx
    0x2796d54: mov    esi,ebp
    0x2796d56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2796d5b: mov    r13b,0x1
    0x2796d5e: cmp    eax,0x5
    0x2796d61: jne    2796ddf
    0x2796d63: lea    rdx,[rip+0x7725a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2796d6a: mov    rdi,rbx
    0x2796d6d: mov    esi,ebp
    0x2796d6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2796d74: mov    esi,0xffffffff
    0x2796d79: mov    rdi,rbx
    0x2796d7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2796d81: cmp    eax,0x2
    0x2796d84: jne    2796ddf
    0x2796d86: mov    esi,0xffffffff
    0x2796d8b: mov    rdi,rbx
    0x2796d8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2796d93: mov    r12,rax
    0x2796d96: test   r12,r12
    0x2796d99: sete   r13b
    0x2796d9d: jmp    2796de2
    0x2796d9f: mov    r13b,0x1
    0x2796da2: xor    r12d,r12d
    0x2796da5: test   r13b,r13b
    0x2796da8: je     2796dcd
    0x2796daa: test   r14b,r14b
    0x2796dad: je     2796dcd
    0x2796daf: cmp    ebp,0x1
    0x2796db2: jne    2796dc5
    0x2796db4: lea    rsi,[rip+0x77255d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2796dbb: xor    eax,eax
    0x2796dbd: mov    rdi,rbx
    0x2796dc0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2796dc5: mov    rdi,rbx
    0x2796dc8: call   1f1cb70 <GameCore::Cache::Lua::IGameTechs::HandleMissingInstance(lua_State*)@plt>
    0x2796dcd: mov    rax,r12
    0x2796dd0: add    rsp,0x8
    0x2796dd4: pop    rbx
    0x2796dd5: pop    r12
    0x2796dd7: pop    r13
    0x2796dd9: pop    r14
    0x2796ddb: pop    r15
    0x2796ddd: pop    rbp
    0x2796dde: ret
    0x2796ddf: xor    r12d,r12d
    0x2796de2: mov    rdi,rbx
    0x2796de5: mov    esi,r15d
    0x2796de8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2796ded: test   r13b,r13b
    0x2796df0: jne    2796daa
    0x2796df2: jmp    2796dcd
    */
    throw "TODO: reconstruct 0x2796d20";
}
// XP2 pending 0x2796d10
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2796d10: lea    rsi,[rip+0x7725dd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2796d17: xor    eax,eax
    0x2796d19: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2796d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>
// XP2 pending 0x2814710
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::Push(lua_State * L, GameCore::Cache::Unit::RockBand * pkType) {
    /* XP2 assembly
    0x2814710: push   rbp
    0x2814711: push   r15
    0x2814713: push   r14
    0x2814715: push   rbx
    0x2814716: push   rax
    0x2814717: mov    r14,rsi
    0x281471a: mov    rbx,rdi
    0x281471d: test   r14,r14
    0x2814720: je     2814948
    0x2814726: call   1e7e150 <GameCore::Cache::Lua::IUnitRockBand::GetTypeName()@plt>
    0x281472b: mov    rdi,rbx
    0x281472e: mov    rsi,rax
    0x2814731: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2814736: mov    esi,0xffffffff
    0x281473b: mov    rdi,rbx
    0x281473e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2814743: test   eax,eax
    0x2814745: je     281482b
    0x281474b: mov    esi,0x1
    0x2814750: mov    rdi,rbx
    0x2814753: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2814758: xor    esi,esi
    0x281475a: xor    edx,edx
    0x281475c: mov    rdi,rbx
    0x281475f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2814764: lea    rsi,[rip+0x6f5328]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x281476b: mov    rdi,rbx
    0x281476e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2814773: xor    esi,esi
    0x2814775: xor    edx,edx
    0x2814777: mov    rdi,rbx
    0x281477a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281477f: xor    esi,esi
    0x2814781: xor    edx,edx
    0x2814783: mov    rdi,rbx
    0x2814786: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281478b: lea    rsi,[rip+0x6f530d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2814792: mov    rdi,rbx
    0x2814795: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x281479a: lea    rsi,[rip+0x7516ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x28147a1: mov    rdi,rbx
    0x28147a4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28147a9: mov    esi,0xfffffffd
    0x28147ae: mov    rdi,rbx
    0x28147b1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x28147b6: mov    esi,0xfffffffe
    0x28147bb: mov    rdi,rbx
    0x28147be: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x28147c3: mov    esi,0xfffffffd
    0x28147c8: mov    rdi,rbx
    0x28147cb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x28147d0: lea    rsi,[rip+0x760e4d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x28147d7: mov    rdi,rbx
    0x28147da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28147df: call   1e7e150 <GameCore::Cache::Lua::IUnitRockBand::GetTypeName()@plt>
    0x28147e4: mov    rdi,rbx
    0x28147e7: mov    rsi,rax
    0x28147ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28147ef: mov    esi,0xfffffffd
    0x28147f4: mov    rdi,rbx
    0x28147f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x28147fc: mov    esi,0xffffffff
    0x2814801: mov    rdi,rbx
    0x2814804: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2814809: call   1e7e150 <GameCore::Cache::Lua::IUnitRockBand::GetTypeName()@plt>
    0x281480e: mov    rdi,rbx
    0x2814811: mov    rsi,rax
    0x2814814: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2814819: mov    rdi,rbx
    0x281481c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2814821: mov    rdi,rbx
    0x2814824: mov    esi,eax
    0x2814826: call   1e1d970 <GameCore::Cache::Lua::IUnitRockBand::PushMethods(lua_State*, int)@plt>
    0x281482b: mov    rdi,rbx
    0x281482e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2814833: mov    r15d,eax
    0x2814836: lea    rsi,[rip+0x6f5256]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x281483d: mov    rdi,rbx
    0x2814840: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2814845: mov    esi,0xfffffffe
    0x281484a: mov    rdi,rbx
    0x281484d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2814852: mov    rdi,rbx
    0x2814855: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x281485a: mov    ebp,eax
    0x281485c: mov    rdi,rbx
    0x281485f: mov    rsi,r14
    0x2814862: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2814867: mov    esi,0xfffffffe
    0x281486c: mov    rdi,rbx
    0x281486f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2814874: mov    esi,0xffffffff
    0x2814879: mov    rdi,rbx
    0x281487c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2814881: test   eax,eax
    0x2814883: je     2814929
    0x2814889: mov    esi,0x1
    0x281488e: mov    rdi,rbx
    0x2814891: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2814896: xor    esi,esi
    0x2814898: mov    edx,0x1
    0x281489d: mov    rdi,rbx
    0x28148a0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28148a5: mov    rdi,rbx
    0x28148a8: mov    rsi,r14
    0x28148ab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x28148b0: lea    rdx,[rip+0x6f4a56]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x28148b7: mov    esi,0xfffffffe
    0x28148bc: mov    rdi,rbx
    0x28148bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28148c4: xor    esi,esi
    0x28148c6: mov    edx,0x1
    0x28148cb: mov    rdi,rbx
    0x28148ce: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28148d3: lea    rsi,[rip+0x6f51cc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x28148da: mov    rdi,rbx
    0x28148dd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28148e2: mov    rdi,rbx
    0x28148e5: mov    esi,r15d
    0x28148e8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x28148ed: mov    esi,0xfffffffd
    0x28148f2: mov    rdi,rbx
    0x28148f5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x28148fa: mov    esi,0xfffffffe
    0x28148ff: mov    rdi,rbx
    0x2814902: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2814907: mov    rdi,rbx
    0x281490a: mov    rsi,r14
    0x281490d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2814912: mov    esi,0xfffffffe
    0x2814917: mov    rdi,rbx
    0x281491a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x281491f: mov    rdi,rbx
    0x2814922: mov    esi,ebp
    0x2814924: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2814929: mov    rdi,rbx
    0x281492c: mov    esi,ebp
    0x281492e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2814933: mov    rdi,rbx
    0x2814936: mov    esi,r15d
    0x2814939: add    rsp,0x8
    0x281493d: pop    rbx
    0x281493e: pop    r14
    0x2814940: pop    r15
    0x2814942: pop    rbp
    0x2814943: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2814948: mov    rdi,rbx
    0x281494b: add    rsp,0x8
    0x281494f: pop    rbx
    0x2814950: pop    r14
    0x2814952: pop    r15
    0x2814954: pop    rbp
    0x2814955: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2814710";
}
// XP2 pending 0x27b4770
GameCore::Cache::Unit::RockBand * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27b4770: push   rbp
    0x27b4771: push   r15
    0x27b4773: push   r14
    0x27b4775: push   r13
    0x27b4777: push   r12
    0x27b4779: push   rbx
    0x27b477a: push   rax
    0x27b477b: mov    r14d,edx
    0x27b477e: mov    ebp,esi
    0x27b4780: mov    rbx,rdi
    0x27b4783: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b4788: mov    r15d,eax
    0x27b478b: call   1e7e150 <GameCore::Cache::Lua::IUnitRockBand::GetTypeName()@plt>
    0x27b4790: mov    rdi,rbx
    0x27b4793: mov    esi,ebp
    0x27b4795: mov    rdx,rax
    0x27b4798: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b479d: test   al,al
    0x27b479f: je     27b47ef
    0x27b47a1: mov    rdi,rbx
    0x27b47a4: mov    esi,ebp
    0x27b47a6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b47ab: mov    r13b,0x1
    0x27b47ae: cmp    eax,0x5
    0x27b47b1: jne    27b482f
    0x27b47b3: lea    rdx,[rip+0x754b53]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27b47ba: mov    rdi,rbx
    0x27b47bd: mov    esi,ebp
    0x27b47bf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27b47c4: mov    esi,0xffffffff
    0x27b47c9: mov    rdi,rbx
    0x27b47cc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b47d1: cmp    eax,0x2
    0x27b47d4: jne    27b482f
    0x27b47d6: mov    esi,0xffffffff
    0x27b47db: mov    rdi,rbx
    0x27b47de: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27b47e3: mov    r12,rax
    0x27b47e6: test   r12,r12
    0x27b47e9: sete   r13b
    0x27b47ed: jmp    27b4832
    0x27b47ef: mov    r13b,0x1
    0x27b47f2: xor    r12d,r12d
    0x27b47f5: test   r13b,r13b
    0x27b47f8: je     27b481d
    0x27b47fa: test   r14b,r14b
    0x27b47fd: je     27b481d
    0x27b47ff: cmp    ebp,0x1
    0x27b4802: jne    27b4815
    0x27b4804: lea    rsi,[rip+0x754b0d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27b480b: xor    eax,eax
    0x27b480d: mov    rdi,rbx
    0x27b4810: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27b4815: mov    rdi,rbx
    0x27b4818: call   1ec8df0 <GameCore::Cache::Lua::IUnitRockBand::HandleMissingInstance(lua_State*)@plt>
    0x27b481d: mov    rax,r12
    0x27b4820: add    rsp,0x8
    0x27b4824: pop    rbx
    0x27b4825: pop    r12
    0x27b4827: pop    r13
    0x27b4829: pop    r14
    0x27b482b: pop    r15
    0x27b482d: pop    rbp
    0x27b482e: ret
    0x27b482f: xor    r12d,r12d
    0x27b4832: mov    rdi,rbx
    0x27b4835: mov    esi,r15d
    0x27b4838: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27b483d: test   r13b,r13b
    0x27b4840: jne    27b47fa
    0x27b4842: jmp    27b481d
    */
    throw "TODO: reconstruct 0x27b4770";
}
// XP2 pending 0x27b4760
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b4760: lea    rsi,[rip+0x754b8d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27b4767: xor    eax,eax
    0x27b4769: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27b4760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>
// XP2 pending 0x2812760
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::Push(lua_State * L, GameCore::Cache::Congress::Manager * pkType) {
    /* XP2 assembly
    0x2812760: push   rbp
    0x2812761: push   r15
    0x2812763: push   r14
    0x2812765: push   rbx
    0x2812766: push   rax
    0x2812767: mov    r14,rsi
    0x281276a: mov    rbx,rdi
    0x281276d: test   r14,r14
    0x2812770: je     2812998
    0x2812776: call   1e52740 <GameCore::Cache::Lua::IWorldCongress::GetTypeName()@plt>
    0x281277b: mov    rdi,rbx
    0x281277e: mov    rsi,rax
    0x2812781: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2812786: mov    esi,0xffffffff
    0x281278b: mov    rdi,rbx
    0x281278e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2812793: test   eax,eax
    0x2812795: je     281287b
    0x281279b: mov    esi,0x1
    0x28127a0: mov    rdi,rbx
    0x28127a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28127a8: xor    esi,esi
    0x28127aa: xor    edx,edx
    0x28127ac: mov    rdi,rbx
    0x28127af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28127b4: lea    rsi,[rip+0x6f72d8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x28127bb: mov    rdi,rbx
    0x28127be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28127c3: xor    esi,esi
    0x28127c5: xor    edx,edx
    0x28127c7: mov    rdi,rbx
    0x28127ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28127cf: xor    esi,esi
    0x28127d1: xor    edx,edx
    0x28127d3: mov    rdi,rbx
    0x28127d6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28127db: lea    rsi,[rip+0x6f72bd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x28127e2: mov    rdi,rbx
    0x28127e5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28127ea: lea    rsi,[rip+0x75365d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x28127f1: mov    rdi,rbx
    0x28127f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x28127f9: mov    esi,0xfffffffd
    0x28127fe: mov    rdi,rbx
    0x2812801: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2812806: mov    esi,0xfffffffe
    0x281280b: mov    rdi,rbx
    0x281280e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2812813: mov    esi,0xfffffffd
    0x2812818: mov    rdi,rbx
    0x281281b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2812820: lea    rsi,[rip+0x762dfd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2812827: mov    rdi,rbx
    0x281282a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x281282f: call   1e52740 <GameCore::Cache::Lua::IWorldCongress::GetTypeName()@plt>
    0x2812834: mov    rdi,rbx
    0x2812837: mov    rsi,rax
    0x281283a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x281283f: mov    esi,0xfffffffd
    0x2812844: mov    rdi,rbx
    0x2812847: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x281284c: mov    esi,0xffffffff
    0x2812851: mov    rdi,rbx
    0x2812854: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2812859: call   1e52740 <GameCore::Cache::Lua::IWorldCongress::GetTypeName()@plt>
    0x281285e: mov    rdi,rbx
    0x2812861: mov    rsi,rax
    0x2812864: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2812869: mov    rdi,rbx
    0x281286c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2812871: mov    rdi,rbx
    0x2812874: mov    esi,eax
    0x2812876: call   1e446a0 <GameCore::Cache::Lua::IWorldCongress::PushMethods(lua_State*, int)@plt>
    0x281287b: mov    rdi,rbx
    0x281287e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2812883: mov    r15d,eax
    0x2812886: lea    rsi,[rip+0x6f7206]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x281288d: mov    rdi,rbx
    0x2812890: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2812895: mov    esi,0xfffffffe
    0x281289a: mov    rdi,rbx
    0x281289d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x28128a2: mov    rdi,rbx
    0x28128a5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x28128aa: mov    ebp,eax
    0x28128ac: mov    rdi,rbx
    0x28128af: mov    rsi,r14
    0x28128b2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x28128b7: mov    esi,0xfffffffe
    0x28128bc: mov    rdi,rbx
    0x28128bf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x28128c4: mov    esi,0xffffffff
    0x28128c9: mov    rdi,rbx
    0x28128cc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x28128d1: test   eax,eax
    0x28128d3: je     2812979
    0x28128d9: mov    esi,0x1
    0x28128de: mov    rdi,rbx
    0x28128e1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28128e6: xor    esi,esi
    0x28128e8: mov    edx,0x1
    0x28128ed: mov    rdi,rbx
    0x28128f0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28128f5: mov    rdi,rbx
    0x28128f8: mov    rsi,r14
    0x28128fb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2812900: lea    rdx,[rip+0x6f6a06]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2812907: mov    esi,0xfffffffe
    0x281290c: mov    rdi,rbx
    0x281290f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2812914: xor    esi,esi
    0x2812916: mov    edx,0x1
    0x281291b: mov    rdi,rbx
    0x281291e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2812923: lea    rsi,[rip+0x6f717c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x281292a: mov    rdi,rbx
    0x281292d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2812932: mov    rdi,rbx
    0x2812935: mov    esi,r15d
    0x2812938: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x281293d: mov    esi,0xfffffffd
    0x2812942: mov    rdi,rbx
    0x2812945: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x281294a: mov    esi,0xfffffffe
    0x281294f: mov    rdi,rbx
    0x2812952: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2812957: mov    rdi,rbx
    0x281295a: mov    rsi,r14
    0x281295d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2812962: mov    esi,0xfffffffe
    0x2812967: mov    rdi,rbx
    0x281296a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x281296f: mov    rdi,rbx
    0x2812972: mov    esi,ebp
    0x2812974: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2812979: mov    rdi,rbx
    0x281297c: mov    esi,ebp
    0x281297e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2812983: mov    rdi,rbx
    0x2812986: mov    esi,r15d
    0x2812989: add    rsp,0x8
    0x281298d: pop    rbx
    0x281298e: pop    r14
    0x2812990: pop    r15
    0x2812992: pop    rbp
    0x2812993: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2812998: mov    rdi,rbx
    0x281299b: add    rsp,0x8
    0x281299f: pop    rbx
    0x28129a0: pop    r14
    0x28129a2: pop    r15
    0x28129a4: pop    rbp
    0x28129a5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2812760";
}
// XP2 pending 0x27ba700
GameCore::Cache::Congress::Manager * GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27ba700: push   rbp
    0x27ba701: push   r15
    0x27ba703: push   r14
    0x27ba705: push   r13
    0x27ba707: push   r12
    0x27ba709: push   rbx
    0x27ba70a: push   rax
    0x27ba70b: mov    r14d,edx
    0x27ba70e: mov    ebp,esi
    0x27ba710: mov    rbx,rdi
    0x27ba713: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ba718: mov    r15d,eax
    0x27ba71b: call   1e52740 <GameCore::Cache::Lua::IWorldCongress::GetTypeName()@plt>
    0x27ba720: mov    rdi,rbx
    0x27ba723: mov    esi,ebp
    0x27ba725: mov    rdx,rax
    0x27ba728: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27ba72d: test   al,al
    0x27ba72f: je     27ba77f
    0x27ba731: mov    rdi,rbx
    0x27ba734: mov    esi,ebp
    0x27ba736: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27ba73b: mov    r13b,0x1
    0x27ba73e: cmp    eax,0x5
    0x27ba741: jne    27ba7bf
    0x27ba743: lea    rdx,[rip+0x74ebc3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27ba74a: mov    rdi,rbx
    0x27ba74d: mov    esi,ebp
    0x27ba74f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27ba754: mov    esi,0xffffffff
    0x27ba759: mov    rdi,rbx
    0x27ba75c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27ba761: cmp    eax,0x2
    0x27ba764: jne    27ba7bf
    0x27ba766: mov    esi,0xffffffff
    0x27ba76b: mov    rdi,rbx
    0x27ba76e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27ba773: mov    r12,rax
    0x27ba776: test   r12,r12
    0x27ba779: sete   r13b
    0x27ba77d: jmp    27ba7c2
    0x27ba77f: mov    r13b,0x1
    0x27ba782: xor    r12d,r12d
    0x27ba785: test   r13b,r13b
    0x27ba788: je     27ba7ad
    0x27ba78a: test   r14b,r14b
    0x27ba78d: je     27ba7ad
    0x27ba78f: cmp    ebp,0x1
    0x27ba792: jne    27ba7a5
    0x27ba794: lea    rsi,[rip+0x74eb7d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27ba79b: xor    eax,eax
    0x27ba79d: mov    rdi,rbx
    0x27ba7a0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27ba7a5: mov    rdi,rbx
    0x27ba7a8: call   1e74400 <GameCore::Cache::Lua::IWorldCongress::HandleMissingInstance(lua_State*)@plt>
    0x27ba7ad: mov    rax,r12
    0x27ba7b0: add    rsp,0x8
    0x27ba7b4: pop    rbx
    0x27ba7b5: pop    r12
    0x27ba7b7: pop    r13
    0x27ba7b9: pop    r14
    0x27ba7bb: pop    r15
    0x27ba7bd: pop    rbp
    0x27ba7be: ret
    0x27ba7bf: xor    r12d,r12d
    0x27ba7c2: mov    rdi,rbx
    0x27ba7c5: mov    esi,r15d
    0x27ba7c8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27ba7cd: test   r13b,r13b
    0x27ba7d0: jne    27ba78a
    0x27ba7d2: jmp    27ba7ad
    */
    throw "TODO: reconstruct 0x27ba700";
}
// XP2 pending 0x27ba6f0
void GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ba6f0: lea    rsi,[rip+0x74ebfd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x27ba6f7: xor    eax,eax
    0x27ba6f9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x27ba6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>
// XP2 pending 0x2cd59c0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::Push(lua_State * L, GameCore::AI::Diplomatic * pkType) {
    /* XP2 assembly
    0x2cd59c0: push   rbp
    0x2cd59c1: push   r15
    0x2cd59c3: push   r14
    0x2cd59c5: push   rbx
    0x2cd59c6: push   rax
    0x2cd59c7: mov    r14,rsi
    0x2cd59ca: mov    rbx,rdi
    0x2cd59cd: test   r14,r14
    0x2cd59d0: je     2cd5bf8
    0x2cd59d6: call   1e944b0 <GameCore::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x2cd59db: mov    rdi,rbx
    0x2cd59de: mov    rsi,rax
    0x2cd59e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd59e6: mov    esi,0xffffffff
    0x2cd59eb: mov    rdi,rbx
    0x2cd59ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd59f3: test   eax,eax
    0x2cd59f5: je     2cd5adb
    0x2cd59fb: mov    esi,0x1
    0x2cd5a00: mov    rdi,rbx
    0x2cd5a03: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5a08: xor    esi,esi
    0x2cd5a0a: xor    edx,edx
    0x2cd5a0c: mov    rdi,rbx
    0x2cd5a0f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5a14: lea    rsi,[rip+0x234078]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd5a1b: mov    rdi,rbx
    0x2cd5a1e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5a23: xor    esi,esi
    0x2cd5a25: xor    edx,edx
    0x2cd5a27: mov    rdi,rbx
    0x2cd5a2a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5a2f: xor    esi,esi
    0x2cd5a31: xor    edx,edx
    0x2cd5a33: mov    rdi,rbx
    0x2cd5a36: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5a3b: lea    rsi,[rip+0x23405d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd5a42: mov    rdi,rbx
    0x2cd5a45: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5a4a: lea    rsi,[rip+0x2903fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd5a51: mov    rdi,rbx
    0x2cd5a54: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5a59: mov    esi,0xfffffffd
    0x2cd5a5e: mov    rdi,rbx
    0x2cd5a61: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5a66: mov    esi,0xfffffffe
    0x2cd5a6b: mov    rdi,rbx
    0x2cd5a6e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5a73: mov    esi,0xfffffffd
    0x2cd5a78: mov    rdi,rbx
    0x2cd5a7b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5a80: lea    rsi,[rip+0x29fb9d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd5a87: mov    rdi,rbx
    0x2cd5a8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5a8f: call   1e944b0 <GameCore::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x2cd5a94: mov    rdi,rbx
    0x2cd5a97: mov    rsi,rax
    0x2cd5a9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5a9f: mov    esi,0xfffffffd
    0x2cd5aa4: mov    rdi,rbx
    0x2cd5aa7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5aac: mov    esi,0xffffffff
    0x2cd5ab1: mov    rdi,rbx
    0x2cd5ab4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5ab9: call   1e944b0 <GameCore::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x2cd5abe: mov    rdi,rbx
    0x2cd5ac1: mov    rsi,rax
    0x2cd5ac4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd5ac9: mov    rdi,rbx
    0x2cd5acc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5ad1: mov    rdi,rbx
    0x2cd5ad4: mov    esi,eax
    0x2cd5ad6: call   1eda2e0 <GameCore::Lua::IAiDiplomacy::PushMethods(lua_State*, int)@plt>
    0x2cd5adb: mov    rdi,rbx
    0x2cd5ade: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5ae3: mov    r15d,eax
    0x2cd5ae6: lea    rsi,[rip+0x233fa6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd5aed: mov    rdi,rbx
    0x2cd5af0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5af5: mov    esi,0xfffffffe
    0x2cd5afa: mov    rdi,rbx
    0x2cd5afd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5b02: mov    rdi,rbx
    0x2cd5b05: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5b0a: mov    ebp,eax
    0x2cd5b0c: mov    rdi,rbx
    0x2cd5b0f: mov    rsi,r14
    0x2cd5b12: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5b17: mov    esi,0xfffffffe
    0x2cd5b1c: mov    rdi,rbx
    0x2cd5b1f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5b24: mov    esi,0xffffffff
    0x2cd5b29: mov    rdi,rbx
    0x2cd5b2c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5b31: test   eax,eax
    0x2cd5b33: je     2cd5bd9
    0x2cd5b39: mov    esi,0x1
    0x2cd5b3e: mov    rdi,rbx
    0x2cd5b41: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5b46: xor    esi,esi
    0x2cd5b48: mov    edx,0x1
    0x2cd5b4d: mov    rdi,rbx
    0x2cd5b50: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5b55: mov    rdi,rbx
    0x2cd5b58: mov    rsi,r14
    0x2cd5b5b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5b60: lea    rdx,[rip+0x2337a6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd5b67: mov    esi,0xfffffffe
    0x2cd5b6c: mov    rdi,rbx
    0x2cd5b6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd5b74: xor    esi,esi
    0x2cd5b76: mov    edx,0x1
    0x2cd5b7b: mov    rdi,rbx
    0x2cd5b7e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5b83: lea    rsi,[rip+0x233f1c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd5b8a: mov    rdi,rbx
    0x2cd5b8d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5b92: mov    rdi,rbx
    0x2cd5b95: mov    esi,r15d
    0x2cd5b98: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5b9d: mov    esi,0xfffffffd
    0x2cd5ba2: mov    rdi,rbx
    0x2cd5ba5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5baa: mov    esi,0xfffffffe
    0x2cd5baf: mov    rdi,rbx
    0x2cd5bb2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5bb7: mov    rdi,rbx
    0x2cd5bba: mov    rsi,r14
    0x2cd5bbd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5bc2: mov    esi,0xfffffffe
    0x2cd5bc7: mov    rdi,rbx
    0x2cd5bca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5bcf: mov    rdi,rbx
    0x2cd5bd2: mov    esi,ebp
    0x2cd5bd4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5bd9: mov    rdi,rbx
    0x2cd5bdc: mov    esi,ebp
    0x2cd5bde: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5be3: mov    rdi,rbx
    0x2cd5be6: mov    esi,r15d
    0x2cd5be9: add    rsp,0x8
    0x2cd5bed: pop    rbx
    0x2cd5bee: pop    r14
    0x2cd5bf0: pop    r15
    0x2cd5bf2: pop    rbp
    0x2cd5bf3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5bf8: mov    rdi,rbx
    0x2cd5bfb: add    rsp,0x8
    0x2cd5bff: pop    rbx
    0x2cd5c00: pop    r14
    0x2cd5c02: pop    r15
    0x2cd5c04: pop    rbp
    0x2cd5c05: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd59c0";
}
// XP2 pending 0x2c9f6b0
GameCore::AI::Diplomatic * GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2c9f6b0: push   rbp
    0x2c9f6b1: push   r15
    0x2c9f6b3: push   r14
    0x2c9f6b5: push   r13
    0x2c9f6b7: push   r12
    0x2c9f6b9: push   rbx
    0x2c9f6ba: push   rax
    0x2c9f6bb: mov    r14d,edx
    0x2c9f6be: mov    ebp,esi
    0x2c9f6c0: mov    rbx,rdi
    0x2c9f6c3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2c9f6c8: mov    r15d,eax
    0x2c9f6cb: call   1e944b0 <GameCore::Lua::IAiDiplomacy::GetTypeName()@plt>
    0x2c9f6d0: mov    rdi,rbx
    0x2c9f6d3: mov    esi,ebp
    0x2c9f6d5: mov    rdx,rax
    0x2c9f6d8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2c9f6dd: test   al,al
    0x2c9f6df: je     2c9f72f
    0x2c9f6e1: mov    rdi,rbx
    0x2c9f6e4: mov    esi,ebp
    0x2c9f6e6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2c9f6eb: mov    r13b,0x1
    0x2c9f6ee: cmp    eax,0x5
    0x2c9f6f1: jne    2c9f76f
    0x2c9f6f3: lea    rdx,[rip+0x269c13]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2c9f6fa: mov    rdi,rbx
    0x2c9f6fd: mov    esi,ebp
    0x2c9f6ff: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2c9f704: mov    esi,0xffffffff
    0x2c9f709: mov    rdi,rbx
    0x2c9f70c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2c9f711: cmp    eax,0x2
    0x2c9f714: jne    2c9f76f
    0x2c9f716: mov    esi,0xffffffff
    0x2c9f71b: mov    rdi,rbx
    0x2c9f71e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2c9f723: mov    r12,rax
    0x2c9f726: test   r12,r12
    0x2c9f729: sete   r13b
    0x2c9f72d: jmp    2c9f772
    0x2c9f72f: mov    r13b,0x1
    0x2c9f732: xor    r12d,r12d
    0x2c9f735: test   r13b,r13b
    0x2c9f738: je     2c9f75d
    0x2c9f73a: test   r14b,r14b
    0x2c9f73d: je     2c9f75d
    0x2c9f73f: cmp    ebp,0x1
    0x2c9f742: jne    2c9f755
    0x2c9f744: lea    rsi,[rip+0x269bcd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2c9f74b: xor    eax,eax
    0x2c9f74d: mov    rdi,rbx
    0x2c9f750: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2c9f755: mov    rdi,rbx
    0x2c9f758: call   1fb0fc0 <GameCore::Lua::IAiDiplomacy::HandleMissingInstance(lua_State*)@plt>
    0x2c9f75d: mov    rax,r12
    0x2c9f760: add    rsp,0x8
    0x2c9f764: pop    rbx
    0x2c9f765: pop    r12
    0x2c9f767: pop    r13
    0x2c9f769: pop    r14
    0x2c9f76b: pop    r15
    0x2c9f76d: pop    rbp
    0x2c9f76e: ret
    0x2c9f76f: xor    r12d,r12d
    0x2c9f772: mov    rdi,rbx
    0x2c9f775: mov    esi,r15d
    0x2c9f778: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2c9f77d: test   r13b,r13b
    0x2c9f780: jne    2c9f73a
    0x2c9f782: jmp    2c9f75d
    */
    throw "TODO: reconstruct 0x2c9f6b0";
}
// XP2 pending 0x2c9f800
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2c9f800: mov    eax,0x2
    0x2c9f805: ret
    */
    throw "TODO: reconstruct 0x2c9f800";
}
// XP2 pending 0x2c9f6a0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2c9f6a0: lea    rsi,[rip+0x269c4d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2c9f6a7: xor    eax,eax
    0x2c9f6a9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2c9f6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>
// XP2 pending 0x2cd5c10
void GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::Push(lua_State * L, GameCore::AI::Military * pkType) {
    /* XP2 assembly
    0x2cd5c10: push   rbp
    0x2cd5c11: push   r15
    0x2cd5c13: push   r14
    0x2cd5c15: push   rbx
    0x2cd5c16: push   rax
    0x2cd5c17: mov    r14,rsi
    0x2cd5c1a: mov    rbx,rdi
    0x2cd5c1d: test   r14,r14
    0x2cd5c20: je     2cd5e48
    0x2cd5c26: call   1eda160 <GameCore::Lua::IAiMilitary::GetTypeName()@plt>
    0x2cd5c2b: mov    rdi,rbx
    0x2cd5c2e: mov    rsi,rax
    0x2cd5c31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd5c36: mov    esi,0xffffffff
    0x2cd5c3b: mov    rdi,rbx
    0x2cd5c3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5c43: test   eax,eax
    0x2cd5c45: je     2cd5d2b
    0x2cd5c4b: mov    esi,0x1
    0x2cd5c50: mov    rdi,rbx
    0x2cd5c53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5c58: xor    esi,esi
    0x2cd5c5a: xor    edx,edx
    0x2cd5c5c: mov    rdi,rbx
    0x2cd5c5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5c64: lea    rsi,[rip+0x233e28]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd5c6b: mov    rdi,rbx
    0x2cd5c6e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5c73: xor    esi,esi
    0x2cd5c75: xor    edx,edx
    0x2cd5c77: mov    rdi,rbx
    0x2cd5c7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5c7f: xor    esi,esi
    0x2cd5c81: xor    edx,edx
    0x2cd5c83: mov    rdi,rbx
    0x2cd5c86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5c8b: lea    rsi,[rip+0x233e0d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd5c92: mov    rdi,rbx
    0x2cd5c95: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5c9a: lea    rsi,[rip+0x2901ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd5ca1: mov    rdi,rbx
    0x2cd5ca4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5ca9: mov    esi,0xfffffffd
    0x2cd5cae: mov    rdi,rbx
    0x2cd5cb1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5cb6: mov    esi,0xfffffffe
    0x2cd5cbb: mov    rdi,rbx
    0x2cd5cbe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5cc3: mov    esi,0xfffffffd
    0x2cd5cc8: mov    rdi,rbx
    0x2cd5ccb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5cd0: lea    rsi,[rip+0x29f94d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd5cd7: mov    rdi,rbx
    0x2cd5cda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5cdf: call   1eda160 <GameCore::Lua::IAiMilitary::GetTypeName()@plt>
    0x2cd5ce4: mov    rdi,rbx
    0x2cd5ce7: mov    rsi,rax
    0x2cd5cea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5cef: mov    esi,0xfffffffd
    0x2cd5cf4: mov    rdi,rbx
    0x2cd5cf7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5cfc: mov    esi,0xffffffff
    0x2cd5d01: mov    rdi,rbx
    0x2cd5d04: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5d09: call   1eda160 <GameCore::Lua::IAiMilitary::GetTypeName()@plt>
    0x2cd5d0e: mov    rdi,rbx
    0x2cd5d11: mov    rsi,rax
    0x2cd5d14: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd5d19: mov    rdi,rbx
    0x2cd5d1c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5d21: mov    rdi,rbx
    0x2cd5d24: mov    esi,eax
    0x2cd5d26: call   1f83820 <GameCore::Lua::IAiMilitary::PushMethods(lua_State*, int)@plt>
    0x2cd5d2b: mov    rdi,rbx
    0x2cd5d2e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5d33: mov    r15d,eax
    0x2cd5d36: lea    rsi,[rip+0x233d56]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd5d3d: mov    rdi,rbx
    0x2cd5d40: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5d45: mov    esi,0xfffffffe
    0x2cd5d4a: mov    rdi,rbx
    0x2cd5d4d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5d52: mov    rdi,rbx
    0x2cd5d55: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5d5a: mov    ebp,eax
    0x2cd5d5c: mov    rdi,rbx
    0x2cd5d5f: mov    rsi,r14
    0x2cd5d62: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5d67: mov    esi,0xfffffffe
    0x2cd5d6c: mov    rdi,rbx
    0x2cd5d6f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5d74: mov    esi,0xffffffff
    0x2cd5d79: mov    rdi,rbx
    0x2cd5d7c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5d81: test   eax,eax
    0x2cd5d83: je     2cd5e29
    0x2cd5d89: mov    esi,0x1
    0x2cd5d8e: mov    rdi,rbx
    0x2cd5d91: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5d96: xor    esi,esi
    0x2cd5d98: mov    edx,0x1
    0x2cd5d9d: mov    rdi,rbx
    0x2cd5da0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5da5: mov    rdi,rbx
    0x2cd5da8: mov    rsi,r14
    0x2cd5dab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5db0: lea    rdx,[rip+0x233556]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd5db7: mov    esi,0xfffffffe
    0x2cd5dbc: mov    rdi,rbx
    0x2cd5dbf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd5dc4: xor    esi,esi
    0x2cd5dc6: mov    edx,0x1
    0x2cd5dcb: mov    rdi,rbx
    0x2cd5dce: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5dd3: lea    rsi,[rip+0x233ccc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd5dda: mov    rdi,rbx
    0x2cd5ddd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5de2: mov    rdi,rbx
    0x2cd5de5: mov    esi,r15d
    0x2cd5de8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5ded: mov    esi,0xfffffffd
    0x2cd5df2: mov    rdi,rbx
    0x2cd5df5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5dfa: mov    esi,0xfffffffe
    0x2cd5dff: mov    rdi,rbx
    0x2cd5e02: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5e07: mov    rdi,rbx
    0x2cd5e0a: mov    rsi,r14
    0x2cd5e0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5e12: mov    esi,0xfffffffe
    0x2cd5e17: mov    rdi,rbx
    0x2cd5e1a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5e1f: mov    rdi,rbx
    0x2cd5e22: mov    esi,ebp
    0x2cd5e24: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5e29: mov    rdi,rbx
    0x2cd5e2c: mov    esi,ebp
    0x2cd5e2e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5e33: mov    rdi,rbx
    0x2cd5e36: mov    esi,r15d
    0x2cd5e39: add    rsp,0x8
    0x2cd5e3d: pop    rbx
    0x2cd5e3e: pop    r14
    0x2cd5e40: pop    r15
    0x2cd5e42: pop    rbp
    0x2cd5e43: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5e48: mov    rdi,rbx
    0x2cd5e4b: add    rsp,0x8
    0x2cd5e4f: pop    rbx
    0x2cd5e50: pop    r14
    0x2cd5e52: pop    r15
    0x2cd5e54: pop    rbp
    0x2cd5e55: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd5c10";
}
// XP2 pending 0x2c9fd30
GameCore::AI::Military * GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2c9fd30: push   rbp
    0x2c9fd31: push   r15
    0x2c9fd33: push   r14
    0x2c9fd35: push   r13
    0x2c9fd37: push   r12
    0x2c9fd39: push   rbx
    0x2c9fd3a: push   rax
    0x2c9fd3b: mov    r14d,edx
    0x2c9fd3e: mov    ebp,esi
    0x2c9fd40: mov    rbx,rdi
    0x2c9fd43: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2c9fd48: mov    r15d,eax
    0x2c9fd4b: call   1eda160 <GameCore::Lua::IAiMilitary::GetTypeName()@plt>
    0x2c9fd50: mov    rdi,rbx
    0x2c9fd53: mov    esi,ebp
    0x2c9fd55: mov    rdx,rax
    0x2c9fd58: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2c9fd5d: test   al,al
    0x2c9fd5f: je     2c9fdaf
    0x2c9fd61: mov    rdi,rbx
    0x2c9fd64: mov    esi,ebp
    0x2c9fd66: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2c9fd6b: mov    r13b,0x1
    0x2c9fd6e: cmp    eax,0x5
    0x2c9fd71: jne    2c9fdef
    0x2c9fd73: lea    rdx,[rip+0x269593]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2c9fd7a: mov    rdi,rbx
    0x2c9fd7d: mov    esi,ebp
    0x2c9fd7f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2c9fd84: mov    esi,0xffffffff
    0x2c9fd89: mov    rdi,rbx
    0x2c9fd8c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2c9fd91: cmp    eax,0x2
    0x2c9fd94: jne    2c9fdef
    0x2c9fd96: mov    esi,0xffffffff
    0x2c9fd9b: mov    rdi,rbx
    0x2c9fd9e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2c9fda3: mov    r12,rax
    0x2c9fda6: test   r12,r12
    0x2c9fda9: sete   r13b
    0x2c9fdad: jmp    2c9fdf2
    0x2c9fdaf: mov    r13b,0x1
    0x2c9fdb2: xor    r12d,r12d
    0x2c9fdb5: test   r13b,r13b
    0x2c9fdb8: je     2c9fddd
    0x2c9fdba: test   r14b,r14b
    0x2c9fdbd: je     2c9fddd
    0x2c9fdbf: cmp    ebp,0x1
    0x2c9fdc2: jne    2c9fdd5
    0x2c9fdc4: lea    rsi,[rip+0x26954d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2c9fdcb: xor    eax,eax
    0x2c9fdcd: mov    rdi,rbx
    0x2c9fdd0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2c9fdd5: mov    rdi,rbx
    0x2c9fdd8: call   1f20f90 <GameCore::Lua::IAiMilitary::HandleMissingInstance(lua_State*)@plt>
    0x2c9fddd: mov    rax,r12
    0x2c9fde0: add    rsp,0x8
    0x2c9fde4: pop    rbx
    0x2c9fde5: pop    r12
    0x2c9fde7: pop    r13
    0x2c9fde9: pop    r14
    0x2c9fdeb: pop    r15
    0x2c9fded: pop    rbp
    0x2c9fdee: ret
    0x2c9fdef: xor    r12d,r12d
    0x2c9fdf2: mov    rdi,rbx
    0x2c9fdf5: mov    esi,r15d
    0x2c9fdf8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2c9fdfd: test   r13b,r13b
    0x2c9fe00: jne    2c9fdba
    0x2c9fe02: jmp    2c9fddd
    */
    throw "TODO: reconstruct 0x2c9fd30";
}
// XP2 pending 0x2c9fd20
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2c9fd20: mov    eax,0x2
    0x2c9fd25: ret
    */
    throw "TODO: reconstruct 0x2c9fd20";
}
// XP2 pending 0x2c9fc60
void GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2c9fc60: lea    rsi,[rip+0x26968d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2c9fc67: xor    eax,eax
    0x2c9fc69: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2c9fc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>
// XP2 pending 0x2cd5e60
void GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::Push(lua_State * L, GameCore::AI::Religious * pkType) {
    /* XP2 assembly
    0x2cd5e60: push   rbp
    0x2cd5e61: push   r15
    0x2cd5e63: push   r14
    0x2cd5e65: push   rbx
    0x2cd5e66: push   rax
    0x2cd5e67: mov    r14,rsi
    0x2cd5e6a: mov    rbx,rdi
    0x2cd5e6d: test   r14,r14
    0x2cd5e70: je     2cd6098
    0x2cd5e76: call   1e16d90 <GameCore::Lua::IAiReligious::GetTypeName()@plt>
    0x2cd5e7b: mov    rdi,rbx
    0x2cd5e7e: mov    rsi,rax
    0x2cd5e81: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd5e86: mov    esi,0xffffffff
    0x2cd5e8b: mov    rdi,rbx
    0x2cd5e8e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5e93: test   eax,eax
    0x2cd5e95: je     2cd5f7b
    0x2cd5e9b: mov    esi,0x1
    0x2cd5ea0: mov    rdi,rbx
    0x2cd5ea3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5ea8: xor    esi,esi
    0x2cd5eaa: xor    edx,edx
    0x2cd5eac: mov    rdi,rbx
    0x2cd5eaf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5eb4: lea    rsi,[rip+0x233bd8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd5ebb: mov    rdi,rbx
    0x2cd5ebe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5ec3: xor    esi,esi
    0x2cd5ec5: xor    edx,edx
    0x2cd5ec7: mov    rdi,rbx
    0x2cd5eca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5ecf: xor    esi,esi
    0x2cd5ed1: xor    edx,edx
    0x2cd5ed3: mov    rdi,rbx
    0x2cd5ed6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5edb: lea    rsi,[rip+0x233bbd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd5ee2: mov    rdi,rbx
    0x2cd5ee5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5eea: lea    rsi,[rip+0x28ff5d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd5ef1: mov    rdi,rbx
    0x2cd5ef4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5ef9: mov    esi,0xfffffffd
    0x2cd5efe: mov    rdi,rbx
    0x2cd5f01: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5f06: mov    esi,0xfffffffe
    0x2cd5f0b: mov    rdi,rbx
    0x2cd5f0e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5f13: mov    esi,0xfffffffd
    0x2cd5f18: mov    rdi,rbx
    0x2cd5f1b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5f20: lea    rsi,[rip+0x29f6fd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd5f27: mov    rdi,rbx
    0x2cd5f2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5f2f: call   1e16d90 <GameCore::Lua::IAiReligious::GetTypeName()@plt>
    0x2cd5f34: mov    rdi,rbx
    0x2cd5f37: mov    rsi,rax
    0x2cd5f3a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5f3f: mov    esi,0xfffffffd
    0x2cd5f44: mov    rdi,rbx
    0x2cd5f47: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5f4c: mov    esi,0xffffffff
    0x2cd5f51: mov    rdi,rbx
    0x2cd5f54: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5f59: call   1e16d90 <GameCore::Lua::IAiReligious::GetTypeName()@plt>
    0x2cd5f5e: mov    rdi,rbx
    0x2cd5f61: mov    rsi,rax
    0x2cd5f64: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd5f69: mov    rdi,rbx
    0x2cd5f6c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5f71: mov    rdi,rbx
    0x2cd5f74: mov    esi,eax
    0x2cd5f76: call   1f17c60 <GameCore::Lua::IAiReligious::PushMethods(lua_State*, int)@plt>
    0x2cd5f7b: mov    rdi,rbx
    0x2cd5f7e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5f83: mov    r15d,eax
    0x2cd5f86: lea    rsi,[rip+0x233b06]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd5f8d: mov    rdi,rbx
    0x2cd5f90: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5f95: mov    esi,0xfffffffe
    0x2cd5f9a: mov    rdi,rbx
    0x2cd5f9d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5fa2: mov    rdi,rbx
    0x2cd5fa5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5faa: mov    ebp,eax
    0x2cd5fac: mov    rdi,rbx
    0x2cd5faf: mov    rsi,r14
    0x2cd5fb2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5fb7: mov    esi,0xfffffffe
    0x2cd5fbc: mov    rdi,rbx
    0x2cd5fbf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5fc4: mov    esi,0xffffffff
    0x2cd5fc9: mov    rdi,rbx
    0x2cd5fcc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5fd1: test   eax,eax
    0x2cd5fd3: je     2cd6079
    0x2cd5fd9: mov    esi,0x1
    0x2cd5fde: mov    rdi,rbx
    0x2cd5fe1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5fe6: xor    esi,esi
    0x2cd5fe8: mov    edx,0x1
    0x2cd5fed: mov    rdi,rbx
    0x2cd5ff0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5ff5: mov    rdi,rbx
    0x2cd5ff8: mov    rsi,r14
    0x2cd5ffb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd6000: lea    rdx,[rip+0x233306]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd6007: mov    esi,0xfffffffe
    0x2cd600c: mov    rdi,rbx
    0x2cd600f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6014: xor    esi,esi
    0x2cd6016: mov    edx,0x1
    0x2cd601b: mov    rdi,rbx
    0x2cd601e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6023: lea    rsi,[rip+0x233a7c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd602a: mov    rdi,rbx
    0x2cd602d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd6032: mov    rdi,rbx
    0x2cd6035: mov    esi,r15d
    0x2cd6038: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd603d: mov    esi,0xfffffffd
    0x2cd6042: mov    rdi,rbx
    0x2cd6045: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd604a: mov    esi,0xfffffffe
    0x2cd604f: mov    rdi,rbx
    0x2cd6052: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd6057: mov    rdi,rbx
    0x2cd605a: mov    rsi,r14
    0x2cd605d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd6062: mov    esi,0xfffffffe
    0x2cd6067: mov    rdi,rbx
    0x2cd606a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd606f: mov    rdi,rbx
    0x2cd6072: mov    esi,ebp
    0x2cd6074: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd6079: mov    rdi,rbx
    0x2cd607c: mov    esi,ebp
    0x2cd607e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd6083: mov    rdi,rbx
    0x2cd6086: mov    esi,r15d
    0x2cd6089: add    rsp,0x8
    0x2cd608d: pop    rbx
    0x2cd608e: pop    r14
    0x2cd6090: pop    r15
    0x2cd6092: pop    rbp
    0x2cd6093: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd6098: mov    rdi,rbx
    0x2cd609b: add    rsp,0x8
    0x2cd609f: pop    rbx
    0x2cd60a0: pop    r14
    0x2cd60a2: pop    r15
    0x2cd60a4: pop    rbp
    0x2cd60a5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd5e60";
}
// XP2 pending 0x2ca0410
GameCore::AI::Religious * GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca0410: push   rbp
    0x2ca0411: push   r15
    0x2ca0413: push   r14
    0x2ca0415: push   r13
    0x2ca0417: push   r12
    0x2ca0419: push   rbx
    0x2ca041a: push   rax
    0x2ca041b: mov    r14d,edx
    0x2ca041e: mov    ebp,esi
    0x2ca0420: mov    rbx,rdi
    0x2ca0423: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca0428: mov    r15d,eax
    0x2ca042b: call   1e16d90 <GameCore::Lua::IAiReligious::GetTypeName()@plt>
    0x2ca0430: mov    rdi,rbx
    0x2ca0433: mov    esi,ebp
    0x2ca0435: mov    rdx,rax
    0x2ca0438: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca043d: test   al,al
    0x2ca043f: je     2ca048f
    0x2ca0441: mov    rdi,rbx
    0x2ca0444: mov    esi,ebp
    0x2ca0446: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca044b: mov    r13b,0x1
    0x2ca044e: cmp    eax,0x5
    0x2ca0451: jne    2ca04cf
    0x2ca0453: lea    rdx,[rip+0x268eb3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca045a: mov    rdi,rbx
    0x2ca045d: mov    esi,ebp
    0x2ca045f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca0464: mov    esi,0xffffffff
    0x2ca0469: mov    rdi,rbx
    0x2ca046c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca0471: cmp    eax,0x2
    0x2ca0474: jne    2ca04cf
    0x2ca0476: mov    esi,0xffffffff
    0x2ca047b: mov    rdi,rbx
    0x2ca047e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca0483: mov    r12,rax
    0x2ca0486: test   r12,r12
    0x2ca0489: sete   r13b
    0x2ca048d: jmp    2ca04d2
    0x2ca048f: mov    r13b,0x1
    0x2ca0492: xor    r12d,r12d
    0x2ca0495: test   r13b,r13b
    0x2ca0498: je     2ca04bd
    0x2ca049a: test   r14b,r14b
    0x2ca049d: je     2ca04bd
    0x2ca049f: cmp    ebp,0x1
    0x2ca04a2: jne    2ca04b5
    0x2ca04a4: lea    rsi,[rip+0x268e6d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca04ab: xor    eax,eax
    0x2ca04ad: mov    rdi,rbx
    0x2ca04b0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca04b5: mov    rdi,rbx
    0x2ca04b8: call   1edb820 <GameCore::Lua::IAiReligious::HandleMissingInstance(lua_State*)@plt>
    0x2ca04bd: mov    rax,r12
    0x2ca04c0: add    rsp,0x8
    0x2ca04c4: pop    rbx
    0x2ca04c5: pop    r12
    0x2ca04c7: pop    r13
    0x2ca04c9: pop    r14
    0x2ca04cb: pop    r15
    0x2ca04cd: pop    rbp
    0x2ca04ce: ret
    0x2ca04cf: xor    r12d,r12d
    0x2ca04d2: mov    rdi,rbx
    0x2ca04d5: mov    esi,r15d
    0x2ca04d8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca04dd: test   r13b,r13b
    0x2ca04e0: jne    2ca049a
    0x2ca04e2: jmp    2ca04bd
    */
    throw "TODO: reconstruct 0x2ca0410";
}
// XP2 pending 0x2ca0400
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca0400: mov    eax,0x2
    0x2ca0405: ret
    */
    throw "TODO: reconstruct 0x2ca0400";
}
// XP2 pending 0x2ca0370
void GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca0370: lea    rsi,[rip+0x268f7d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca0377: xor    eax,eax
    0x2ca0379: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca0370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>
// XP2 pending 0x2cb4710
void GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::Push(lua_State * L, GameCore::Barbarian::Manager * pkType) {
    /* XP2 assembly
    0x2cb4710: push   rbp
    0x2cb4711: push   r15
    0x2cb4713: push   r14
    0x2cb4715: push   rbx
    0x2cb4716: push   rax
    0x2cb4717: mov    r14,rsi
    0x2cb471a: mov    rbx,rdi
    0x2cb471d: test   r14,r14
    0x2cb4720: je     2cb4948
    0x2cb4726: call   1f05660 <GameCore::Lua::IBarbarianTribes::GetTypeName()@plt>
    0x2cb472b: mov    rdi,rbx
    0x2cb472e: mov    rsi,rax
    0x2cb4731: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb4736: mov    esi,0xffffffff
    0x2cb473b: mov    rdi,rbx
    0x2cb473e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4743: test   eax,eax
    0x2cb4745: je     2cb482b
    0x2cb474b: mov    esi,0x1
    0x2cb4750: mov    rdi,rbx
    0x2cb4753: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4758: xor    esi,esi
    0x2cb475a: xor    edx,edx
    0x2cb475c: mov    rdi,rbx
    0x2cb475f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4764: lea    rsi,[rip+0x255328]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb476b: mov    rdi,rbx
    0x2cb476e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4773: xor    esi,esi
    0x2cb4775: xor    edx,edx
    0x2cb4777: mov    rdi,rbx
    0x2cb477a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb477f: xor    esi,esi
    0x2cb4781: xor    edx,edx
    0x2cb4783: mov    rdi,rbx
    0x2cb4786: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb478b: lea    rsi,[rip+0x25530d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb4792: mov    rdi,rbx
    0x2cb4795: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb479a: lea    rsi,[rip+0x2b16ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb47a1: mov    rdi,rbx
    0x2cb47a4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb47a9: mov    esi,0xfffffffd
    0x2cb47ae: mov    rdi,rbx
    0x2cb47b1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb47b6: mov    esi,0xfffffffe
    0x2cb47bb: mov    rdi,rbx
    0x2cb47be: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb47c3: mov    esi,0xfffffffd
    0x2cb47c8: mov    rdi,rbx
    0x2cb47cb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb47d0: lea    rsi,[rip+0x2c0e4d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb47d7: mov    rdi,rbx
    0x2cb47da: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb47df: call   1f05660 <GameCore::Lua::IBarbarianTribes::GetTypeName()@plt>
    0x2cb47e4: mov    rdi,rbx
    0x2cb47e7: mov    rsi,rax
    0x2cb47ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb47ef: mov    esi,0xfffffffd
    0x2cb47f4: mov    rdi,rbx
    0x2cb47f7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb47fc: mov    esi,0xffffffff
    0x2cb4801: mov    rdi,rbx
    0x2cb4804: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4809: call   1f05660 <GameCore::Lua::IBarbarianTribes::GetTypeName()@plt>
    0x2cb480e: mov    rdi,rbx
    0x2cb4811: mov    rsi,rax
    0x2cb4814: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb4819: mov    rdi,rbx
    0x2cb481c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4821: mov    rdi,rbx
    0x2cb4824: mov    esi,eax
    0x2cb4826: call   1f55850 <GameCore::Lua::IBarbarianTribes::PushMethods(lua_State*, int)@plt>
    0x2cb482b: mov    rdi,rbx
    0x2cb482e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4833: mov    r15d,eax
    0x2cb4836: lea    rsi,[rip+0x255256]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb483d: mov    rdi,rbx
    0x2cb4840: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4845: mov    esi,0xfffffffe
    0x2cb484a: mov    rdi,rbx
    0x2cb484d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4852: mov    rdi,rbx
    0x2cb4855: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb485a: mov    ebp,eax
    0x2cb485c: mov    rdi,rbx
    0x2cb485f: mov    rsi,r14
    0x2cb4862: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4867: mov    esi,0xfffffffe
    0x2cb486c: mov    rdi,rbx
    0x2cb486f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4874: mov    esi,0xffffffff
    0x2cb4879: mov    rdi,rbx
    0x2cb487c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4881: test   eax,eax
    0x2cb4883: je     2cb4929
    0x2cb4889: mov    esi,0x1
    0x2cb488e: mov    rdi,rbx
    0x2cb4891: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4896: xor    esi,esi
    0x2cb4898: mov    edx,0x1
    0x2cb489d: mov    rdi,rbx
    0x2cb48a0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb48a5: mov    rdi,rbx
    0x2cb48a8: mov    rsi,r14
    0x2cb48ab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb48b0: lea    rdx,[rip+0x254a56]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb48b7: mov    esi,0xfffffffe
    0x2cb48bc: mov    rdi,rbx
    0x2cb48bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb48c4: xor    esi,esi
    0x2cb48c6: mov    edx,0x1
    0x2cb48cb: mov    rdi,rbx
    0x2cb48ce: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb48d3: lea    rsi,[rip+0x2551cc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb48da: mov    rdi,rbx
    0x2cb48dd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb48e2: mov    rdi,rbx
    0x2cb48e5: mov    esi,r15d
    0x2cb48e8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb48ed: mov    esi,0xfffffffd
    0x2cb48f2: mov    rdi,rbx
    0x2cb48f5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb48fa: mov    esi,0xfffffffe
    0x2cb48ff: mov    rdi,rbx
    0x2cb4902: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4907: mov    rdi,rbx
    0x2cb490a: mov    rsi,r14
    0x2cb490d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4912: mov    esi,0xfffffffe
    0x2cb4917: mov    rdi,rbx
    0x2cb491a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb491f: mov    rdi,rbx
    0x2cb4922: mov    esi,ebp
    0x2cb4924: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4929: mov    rdi,rbx
    0x2cb492c: mov    esi,ebp
    0x2cb492e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4933: mov    rdi,rbx
    0x2cb4936: mov    esi,r15d
    0x2cb4939: add    rsp,0x8
    0x2cb493d: pop    rbx
    0x2cb493e: pop    r14
    0x2cb4940: pop    r15
    0x2cb4942: pop    rbp
    0x2cb4943: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4948: mov    rdi,rbx
    0x2cb494b: add    rsp,0x8
    0x2cb494f: pop    rbx
    0x2cb4950: pop    r14
    0x2cb4952: pop    r15
    0x2cb4954: pop    rbp
    0x2cb4955: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb4710";
}
// XP2 pending 0x2ca09a0
GameCore::Barbarian::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca09a0: push   rbp
    0x2ca09a1: push   r15
    0x2ca09a3: push   r14
    0x2ca09a5: push   r13
    0x2ca09a7: push   r12
    0x2ca09a9: push   rbx
    0x2ca09aa: push   rax
    0x2ca09ab: mov    r14d,edx
    0x2ca09ae: mov    ebp,esi
    0x2ca09b0: mov    rbx,rdi
    0x2ca09b3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca09b8: mov    r15d,eax
    0x2ca09bb: call   1f05660 <GameCore::Lua::IBarbarianTribes::GetTypeName()@plt>
    0x2ca09c0: mov    rdi,rbx
    0x2ca09c3: mov    esi,ebp
    0x2ca09c5: mov    rdx,rax
    0x2ca09c8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca09cd: test   al,al
    0x2ca09cf: je     2ca0a1f
    0x2ca09d1: mov    rdi,rbx
    0x2ca09d4: mov    esi,ebp
    0x2ca09d6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca09db: mov    r13b,0x1
    0x2ca09de: cmp    eax,0x5
    0x2ca09e1: jne    2ca0a5f
    0x2ca09e3: lea    rdx,[rip+0x268923]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca09ea: mov    rdi,rbx
    0x2ca09ed: mov    esi,ebp
    0x2ca09ef: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca09f4: mov    esi,0xffffffff
    0x2ca09f9: mov    rdi,rbx
    0x2ca09fc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca0a01: cmp    eax,0x2
    0x2ca0a04: jne    2ca0a5f
    0x2ca0a06: mov    esi,0xffffffff
    0x2ca0a0b: mov    rdi,rbx
    0x2ca0a0e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca0a13: mov    r12,rax
    0x2ca0a16: test   r12,r12
    0x2ca0a19: sete   r13b
    0x2ca0a1d: jmp    2ca0a62
    0x2ca0a1f: mov    r13b,0x1
    0x2ca0a22: xor    r12d,r12d
    0x2ca0a25: test   r13b,r13b
    0x2ca0a28: je     2ca0a4d
    0x2ca0a2a: test   r14b,r14b
    0x2ca0a2d: je     2ca0a4d
    0x2ca0a2f: cmp    ebp,0x1
    0x2ca0a32: jne    2ca0a45
    0x2ca0a34: lea    rsi,[rip+0x2688dd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca0a3b: xor    eax,eax
    0x2ca0a3d: mov    rdi,rbx
    0x2ca0a40: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca0a45: mov    rdi,rbx
    0x2ca0a48: call   1e98230 <GameCore::Lua::IBarbarianTribes::HandleMissingInstance(lua_State*)@plt>
    0x2ca0a4d: mov    rax,r12
    0x2ca0a50: add    rsp,0x8
    0x2ca0a54: pop    rbx
    0x2ca0a55: pop    r12
    0x2ca0a57: pop    r13
    0x2ca0a59: pop    r14
    0x2ca0a5b: pop    r15
    0x2ca0a5d: pop    rbp
    0x2ca0a5e: ret
    0x2ca0a5f: xor    r12d,r12d
    0x2ca0a62: mov    rdi,rbx
    0x2ca0a65: mov    esi,r15d
    0x2ca0a68: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca0a6d: test   r13b,r13b
    0x2ca0a70: jne    2ca0a2a
    0x2ca0a72: jmp    2ca0a4d
    */
    throw "TODO: reconstruct 0x2ca09a0";
}
// XP2 pending 0x2ca0990
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca0990: mov    eax,0x2
    0x2ca0995: ret
    */
    throw "TODO: reconstruct 0x2ca0990";
}
// XP2 pending 0x2ca0900
void GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca0900: lea    rsi,[rip+0x2689ed]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca0907: xor    eax,eax
    0x2ca0909: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca0900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>
// XP2 pending 0x2ca2870
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::Push(lua_State * L, GameCore::City::BuildQueue * pkType) {
    /* XP2 assembly
    0x2ca2870: push   rbp
    0x2ca2871: push   r15
    0x2ca2873: push   r14
    0x2ca2875: push   rbx
    0x2ca2876: push   rax
    0x2ca2877: mov    r14,rsi
    0x2ca287a: mov    rbx,rdi
    0x2ca287d: test   r14,r14
    0x2ca2880: je     2ca2aa8
    0x2ca2886: call   1f52ca0 <GameCore::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x2ca288b: mov    rdi,rbx
    0x2ca288e: mov    rsi,rax
    0x2ca2891: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca2896: mov    esi,0xffffffff
    0x2ca289b: mov    rdi,rbx
    0x2ca289e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca28a3: test   eax,eax
    0x2ca28a5: je     2ca298b
    0x2ca28ab: mov    esi,0x1
    0x2ca28b0: mov    rdi,rbx
    0x2ca28b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca28b8: xor    esi,esi
    0x2ca28ba: xor    edx,edx
    0x2ca28bc: mov    rdi,rbx
    0x2ca28bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca28c4: lea    rsi,[rip+0x2671c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca28cb: mov    rdi,rbx
    0x2ca28ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca28d3: xor    esi,esi
    0x2ca28d5: xor    edx,edx
    0x2ca28d7: mov    rdi,rbx
    0x2ca28da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca28df: xor    esi,esi
    0x2ca28e1: xor    edx,edx
    0x2ca28e3: mov    rdi,rbx
    0x2ca28e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca28eb: lea    rsi,[rip+0x2671ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca28f2: mov    rdi,rbx
    0x2ca28f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca28fa: lea    rsi,[rip+0x2c354d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca2901: mov    rdi,rbx
    0x2ca2904: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2909: mov    esi,0xfffffffd
    0x2ca290e: mov    rdi,rbx
    0x2ca2911: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2916: mov    esi,0xfffffffe
    0x2ca291b: mov    rdi,rbx
    0x2ca291e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2923: mov    esi,0xfffffffd
    0x2ca2928: mov    rdi,rbx
    0x2ca292b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2930: lea    rsi,[rip+0x2d2ced]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca2937: mov    rdi,rbx
    0x2ca293a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca293f: call   1f52ca0 <GameCore::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x2ca2944: mov    rdi,rbx
    0x2ca2947: mov    rsi,rax
    0x2ca294a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca294f: mov    esi,0xfffffffd
    0x2ca2954: mov    rdi,rbx
    0x2ca2957: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca295c: mov    esi,0xffffffff
    0x2ca2961: mov    rdi,rbx
    0x2ca2964: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2969: call   1f52ca0 <GameCore::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x2ca296e: mov    rdi,rbx
    0x2ca2971: mov    rsi,rax
    0x2ca2974: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca2979: mov    rdi,rbx
    0x2ca297c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2981: mov    rdi,rbx
    0x2ca2984: mov    esi,eax
    0x2ca2986: call   1e81620 <GameCore::Lua::ICityBuildQueue::PushMethods(lua_State*, int)@plt>
    0x2ca298b: mov    rdi,rbx
    0x2ca298e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2993: mov    r15d,eax
    0x2ca2996: lea    rsi,[rip+0x2670f6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca299d: mov    rdi,rbx
    0x2ca29a0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca29a5: mov    esi,0xfffffffe
    0x2ca29aa: mov    rdi,rbx
    0x2ca29ad: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca29b2: mov    rdi,rbx
    0x2ca29b5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca29ba: mov    ebp,eax
    0x2ca29bc: mov    rdi,rbx
    0x2ca29bf: mov    rsi,r14
    0x2ca29c2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca29c7: mov    esi,0xfffffffe
    0x2ca29cc: mov    rdi,rbx
    0x2ca29cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca29d4: mov    esi,0xffffffff
    0x2ca29d9: mov    rdi,rbx
    0x2ca29dc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca29e1: test   eax,eax
    0x2ca29e3: je     2ca2a89
    0x2ca29e9: mov    esi,0x1
    0x2ca29ee: mov    rdi,rbx
    0x2ca29f1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca29f6: xor    esi,esi
    0x2ca29f8: mov    edx,0x1
    0x2ca29fd: mov    rdi,rbx
    0x2ca2a00: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2a05: mov    rdi,rbx
    0x2ca2a08: mov    rsi,r14
    0x2ca2a0b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2a10: lea    rdx,[rip+0x2668f6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca2a17: mov    esi,0xfffffffe
    0x2ca2a1c: mov    rdi,rbx
    0x2ca2a1f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca2a24: xor    esi,esi
    0x2ca2a26: mov    edx,0x1
    0x2ca2a2b: mov    rdi,rbx
    0x2ca2a2e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2a33: lea    rsi,[rip+0x26706c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca2a3a: mov    rdi,rbx
    0x2ca2a3d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2a42: mov    rdi,rbx
    0x2ca2a45: mov    esi,r15d
    0x2ca2a48: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2a4d: mov    esi,0xfffffffd
    0x2ca2a52: mov    rdi,rbx
    0x2ca2a55: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2a5a: mov    esi,0xfffffffe
    0x2ca2a5f: mov    rdi,rbx
    0x2ca2a62: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2a67: mov    rdi,rbx
    0x2ca2a6a: mov    rsi,r14
    0x2ca2a6d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2a72: mov    esi,0xfffffffe
    0x2ca2a77: mov    rdi,rbx
    0x2ca2a7a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2a7f: mov    rdi,rbx
    0x2ca2a82: mov    esi,ebp
    0x2ca2a84: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2a89: mov    rdi,rbx
    0x2ca2a8c: mov    esi,ebp
    0x2ca2a8e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2a93: mov    rdi,rbx
    0x2ca2a96: mov    esi,r15d
    0x2ca2a99: add    rsp,0x8
    0x2ca2a9d: pop    rbx
    0x2ca2a9e: pop    r14
    0x2ca2aa0: pop    r15
    0x2ca2aa2: pop    rbp
    0x2ca2aa3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2aa8: mov    rdi,rbx
    0x2ca2aab: add    rsp,0x8
    0x2ca2aaf: pop    rbx
    0x2ca2ab0: pop    r14
    0x2ca2ab2: pop    r15
    0x2ca2ab4: pop    rbp
    0x2ca2ab5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca2870";
}
// XP2 pending 0x2ca3c20
GameCore::City::BuildQueue * GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca3c20: push   rbp
    0x2ca3c21: push   r15
    0x2ca3c23: push   r14
    0x2ca3c25: push   r13
    0x2ca3c27: push   r12
    0x2ca3c29: push   rbx
    0x2ca3c2a: push   rax
    0x2ca3c2b: mov    r14d,edx
    0x2ca3c2e: mov    ebp,esi
    0x2ca3c30: mov    rbx,rdi
    0x2ca3c33: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca3c38: mov    r15d,eax
    0x2ca3c3b: call   1f52ca0 <GameCore::Lua::ICityBuildQueue::GetTypeName()@plt>
    0x2ca3c40: mov    rdi,rbx
    0x2ca3c43: mov    esi,ebp
    0x2ca3c45: mov    rdx,rax
    0x2ca3c48: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca3c4d: test   al,al
    0x2ca3c4f: je     2ca3c9f
    0x2ca3c51: mov    rdi,rbx
    0x2ca3c54: mov    esi,ebp
    0x2ca3c56: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca3c5b: mov    r13b,0x1
    0x2ca3c5e: cmp    eax,0x5
    0x2ca3c61: jne    2ca3cdf
    0x2ca3c63: lea    rdx,[rip+0x2656a3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca3c6a: mov    rdi,rbx
    0x2ca3c6d: mov    esi,ebp
    0x2ca3c6f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca3c74: mov    esi,0xffffffff
    0x2ca3c79: mov    rdi,rbx
    0x2ca3c7c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca3c81: cmp    eax,0x2
    0x2ca3c84: jne    2ca3cdf
    0x2ca3c86: mov    esi,0xffffffff
    0x2ca3c8b: mov    rdi,rbx
    0x2ca3c8e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca3c93: mov    r12,rax
    0x2ca3c96: test   r12,r12
    0x2ca3c99: sete   r13b
    0x2ca3c9d: jmp    2ca3ce2
    0x2ca3c9f: mov    r13b,0x1
    0x2ca3ca2: xor    r12d,r12d
    0x2ca3ca5: test   r13b,r13b
    0x2ca3ca8: je     2ca3ccd
    0x2ca3caa: test   r14b,r14b
    0x2ca3cad: je     2ca3ccd
    0x2ca3caf: cmp    ebp,0x1
    0x2ca3cb2: jne    2ca3cc5
    0x2ca3cb4: lea    rsi,[rip+0x26565d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca3cbb: xor    eax,eax
    0x2ca3cbd: mov    rdi,rbx
    0x2ca3cc0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca3cc5: mov    rdi,rbx
    0x2ca3cc8: call   1e83250 <GameCore::Lua::ICityBuildQueue::HandleMissingInstance(lua_State*)@plt>
    0x2ca3ccd: mov    rax,r12
    0x2ca3cd0: add    rsp,0x8
    0x2ca3cd4: pop    rbx
    0x2ca3cd5: pop    r12
    0x2ca3cd7: pop    r13
    0x2ca3cd9: pop    r14
    0x2ca3cdb: pop    r15
    0x2ca3cdd: pop    rbp
    0x2ca3cde: ret
    0x2ca3cdf: xor    r12d,r12d
    0x2ca3ce2: mov    rdi,rbx
    0x2ca3ce5: mov    esi,r15d
    0x2ca3ce8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca3ced: test   r13b,r13b
    0x2ca3cf0: jne    2ca3caa
    0x2ca3cf2: jmp    2ca3ccd
    */
    throw "TODO: reconstruct 0x2ca3c20";
}
// XP2 pending 0x2ca3c10
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca3c10: lea    rsi,[rip+0x2656dd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca3c17: xor    eax,eax
    0x2ca3c19: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca3c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>
// XP2 pending 0x2ca2180
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::Push(lua_State * L, GameCore::City::Buildings * pkType) {
    /* XP2 assembly
    0x2ca2180: push   rbp
    0x2ca2181: push   r15
    0x2ca2183: push   r14
    0x2ca2185: push   rbx
    0x2ca2186: push   rax
    0x2ca2187: mov    r14,rsi
    0x2ca218a: mov    rbx,rdi
    0x2ca218d: test   r14,r14
    0x2ca2190: je     2ca23b8
    0x2ca2196: call   1f358d0 <GameCore::Lua::ICityBuildings::GetTypeName()@plt>
    0x2ca219b: mov    rdi,rbx
    0x2ca219e: mov    rsi,rax
    0x2ca21a1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca21a6: mov    esi,0xffffffff
    0x2ca21ab: mov    rdi,rbx
    0x2ca21ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca21b3: test   eax,eax
    0x2ca21b5: je     2ca229b
    0x2ca21bb: mov    esi,0x1
    0x2ca21c0: mov    rdi,rbx
    0x2ca21c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca21c8: xor    esi,esi
    0x2ca21ca: xor    edx,edx
    0x2ca21cc: mov    rdi,rbx
    0x2ca21cf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca21d4: lea    rsi,[rip+0x2678b8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca21db: mov    rdi,rbx
    0x2ca21de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca21e3: xor    esi,esi
    0x2ca21e5: xor    edx,edx
    0x2ca21e7: mov    rdi,rbx
    0x2ca21ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca21ef: xor    esi,esi
    0x2ca21f1: xor    edx,edx
    0x2ca21f3: mov    rdi,rbx
    0x2ca21f6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca21fb: lea    rsi,[rip+0x26789d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca2202: mov    rdi,rbx
    0x2ca2205: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca220a: lea    rsi,[rip+0x2c3c3d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca2211: mov    rdi,rbx
    0x2ca2214: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2219: mov    esi,0xfffffffd
    0x2ca221e: mov    rdi,rbx
    0x2ca2221: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2226: mov    esi,0xfffffffe
    0x2ca222b: mov    rdi,rbx
    0x2ca222e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2233: mov    esi,0xfffffffd
    0x2ca2238: mov    rdi,rbx
    0x2ca223b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2240: lea    rsi,[rip+0x2d33dd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca2247: mov    rdi,rbx
    0x2ca224a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca224f: call   1f358d0 <GameCore::Lua::ICityBuildings::GetTypeName()@plt>
    0x2ca2254: mov    rdi,rbx
    0x2ca2257: mov    rsi,rax
    0x2ca225a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca225f: mov    esi,0xfffffffd
    0x2ca2264: mov    rdi,rbx
    0x2ca2267: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca226c: mov    esi,0xffffffff
    0x2ca2271: mov    rdi,rbx
    0x2ca2274: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2279: call   1f358d0 <GameCore::Lua::ICityBuildings::GetTypeName()@plt>
    0x2ca227e: mov    rdi,rbx
    0x2ca2281: mov    rsi,rax
    0x2ca2284: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca2289: mov    rdi,rbx
    0x2ca228c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2291: mov    rdi,rbx
    0x2ca2294: mov    esi,eax
    0x2ca2296: call   1ee94a0 <GameCore::Lua::ICityBuildings::PushMethods(lua_State*, int)@plt>
    0x2ca229b: mov    rdi,rbx
    0x2ca229e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca22a3: mov    r15d,eax
    0x2ca22a6: lea    rsi,[rip+0x2677e6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca22ad: mov    rdi,rbx
    0x2ca22b0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca22b5: mov    esi,0xfffffffe
    0x2ca22ba: mov    rdi,rbx
    0x2ca22bd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca22c2: mov    rdi,rbx
    0x2ca22c5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca22ca: mov    ebp,eax
    0x2ca22cc: mov    rdi,rbx
    0x2ca22cf: mov    rsi,r14
    0x2ca22d2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca22d7: mov    esi,0xfffffffe
    0x2ca22dc: mov    rdi,rbx
    0x2ca22df: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca22e4: mov    esi,0xffffffff
    0x2ca22e9: mov    rdi,rbx
    0x2ca22ec: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca22f1: test   eax,eax
    0x2ca22f3: je     2ca2399
    0x2ca22f9: mov    esi,0x1
    0x2ca22fe: mov    rdi,rbx
    0x2ca2301: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2306: xor    esi,esi
    0x2ca2308: mov    edx,0x1
    0x2ca230d: mov    rdi,rbx
    0x2ca2310: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2315: mov    rdi,rbx
    0x2ca2318: mov    rsi,r14
    0x2ca231b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2320: lea    rdx,[rip+0x266fe6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca2327: mov    esi,0xfffffffe
    0x2ca232c: mov    rdi,rbx
    0x2ca232f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca2334: xor    esi,esi
    0x2ca2336: mov    edx,0x1
    0x2ca233b: mov    rdi,rbx
    0x2ca233e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2343: lea    rsi,[rip+0x26775c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca234a: mov    rdi,rbx
    0x2ca234d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2352: mov    rdi,rbx
    0x2ca2355: mov    esi,r15d
    0x2ca2358: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca235d: mov    esi,0xfffffffd
    0x2ca2362: mov    rdi,rbx
    0x2ca2365: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca236a: mov    esi,0xfffffffe
    0x2ca236f: mov    rdi,rbx
    0x2ca2372: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2377: mov    rdi,rbx
    0x2ca237a: mov    rsi,r14
    0x2ca237d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2382: mov    esi,0xfffffffe
    0x2ca2387: mov    rdi,rbx
    0x2ca238a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca238f: mov    rdi,rbx
    0x2ca2392: mov    esi,ebp
    0x2ca2394: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2399: mov    rdi,rbx
    0x2ca239c: mov    esi,ebp
    0x2ca239e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca23a3: mov    rdi,rbx
    0x2ca23a6: mov    esi,r15d
    0x2ca23a9: add    rsp,0x8
    0x2ca23ad: pop    rbx
    0x2ca23ae: pop    r14
    0x2ca23b0: pop    r15
    0x2ca23b2: pop    rbp
    0x2ca23b3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca23b8: mov    rdi,rbx
    0x2ca23bb: add    rsp,0x8
    0x2ca23bf: pop    rbx
    0x2ca23c0: pop    r14
    0x2ca23c2: pop    r15
    0x2ca23c4: pop    rbp
    0x2ca23c5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca2180";
}
// XP2 pending 0x2ca4160
GameCore::City::Buildings * GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca4160: push   rbp
    0x2ca4161: push   r15
    0x2ca4163: push   r14
    0x2ca4165: push   r13
    0x2ca4167: push   r12
    0x2ca4169: push   rbx
    0x2ca416a: push   rax
    0x2ca416b: mov    r14d,edx
    0x2ca416e: mov    ebp,esi
    0x2ca4170: mov    rbx,rdi
    0x2ca4173: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4178: mov    r15d,eax
    0x2ca417b: call   1f358d0 <GameCore::Lua::ICityBuildings::GetTypeName()@plt>
    0x2ca4180: mov    rdi,rbx
    0x2ca4183: mov    esi,ebp
    0x2ca4185: mov    rdx,rax
    0x2ca4188: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca418d: test   al,al
    0x2ca418f: je     2ca41df
    0x2ca4191: mov    rdi,rbx
    0x2ca4194: mov    esi,ebp
    0x2ca4196: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca419b: mov    r13b,0x1
    0x2ca419e: cmp    eax,0x5
    0x2ca41a1: jne    2ca421f
    0x2ca41a3: lea    rdx,[rip+0x265163]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca41aa: mov    rdi,rbx
    0x2ca41ad: mov    esi,ebp
    0x2ca41af: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca41b4: mov    esi,0xffffffff
    0x2ca41b9: mov    rdi,rbx
    0x2ca41bc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca41c1: cmp    eax,0x2
    0x2ca41c4: jne    2ca421f
    0x2ca41c6: mov    esi,0xffffffff
    0x2ca41cb: mov    rdi,rbx
    0x2ca41ce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca41d3: mov    r12,rax
    0x2ca41d6: test   r12,r12
    0x2ca41d9: sete   r13b
    0x2ca41dd: jmp    2ca4222
    0x2ca41df: mov    r13b,0x1
    0x2ca41e2: xor    r12d,r12d
    0x2ca41e5: test   r13b,r13b
    0x2ca41e8: je     2ca420d
    0x2ca41ea: test   r14b,r14b
    0x2ca41ed: je     2ca420d
    0x2ca41ef: cmp    ebp,0x1
    0x2ca41f2: jne    2ca4205
    0x2ca41f4: lea    rsi,[rip+0x26511d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca41fb: xor    eax,eax
    0x2ca41fd: mov    rdi,rbx
    0x2ca4200: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca4205: mov    rdi,rbx
    0x2ca4208: call   1e8fd00 <GameCore::Lua::ICityBuildings::HandleMissingInstance(lua_State*)@plt>
    0x2ca420d: mov    rax,r12
    0x2ca4210: add    rsp,0x8
    0x2ca4214: pop    rbx
    0x2ca4215: pop    r12
    0x2ca4217: pop    r13
    0x2ca4219: pop    r14
    0x2ca421b: pop    r15
    0x2ca421d: pop    rbp
    0x2ca421e: ret
    0x2ca421f: xor    r12d,r12d
    0x2ca4222: mov    rdi,rbx
    0x2ca4225: mov    esi,r15d
    0x2ca4228: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca422d: test   r13b,r13b
    0x2ca4230: jne    2ca41ea
    0x2ca4232: jmp    2ca420d
    */
    throw "TODO: reconstruct 0x2ca4160";
}
// XP2 pending 0x2ca42b0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca42b0: mov    eax,0x2
    0x2ca42b5: ret
    */
    throw "TODO: reconstruct 0x2ca42b0";
}
// XP2 pending 0x2ca4150
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca4150: lea    rsi,[rip+0x26519d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca4157: xor    eax,eax
    0x2ca4159: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca4150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>
// XP2 pending 0x2ca23d0
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::Push(lua_State * L, GameCore::City::Citizens * pkType) {
    /* XP2 assembly
    0x2ca23d0: push   rbp
    0x2ca23d1: push   r15
    0x2ca23d3: push   r14
    0x2ca23d5: push   rbx
    0x2ca23d6: push   rax
    0x2ca23d7: mov    r14,rsi
    0x2ca23da: mov    rbx,rdi
    0x2ca23dd: test   r14,r14
    0x2ca23e0: je     2ca2608
    0x2ca23e6: call   1eb6780 <GameCore::Lua::ICityCitizens::GetTypeName()@plt>
    0x2ca23eb: mov    rdi,rbx
    0x2ca23ee: mov    rsi,rax
    0x2ca23f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca23f6: mov    esi,0xffffffff
    0x2ca23fb: mov    rdi,rbx
    0x2ca23fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2403: test   eax,eax
    0x2ca2405: je     2ca24eb
    0x2ca240b: mov    esi,0x1
    0x2ca2410: mov    rdi,rbx
    0x2ca2413: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2418: xor    esi,esi
    0x2ca241a: xor    edx,edx
    0x2ca241c: mov    rdi,rbx
    0x2ca241f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2424: lea    rsi,[rip+0x267668]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca242b: mov    rdi,rbx
    0x2ca242e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2433: xor    esi,esi
    0x2ca2435: xor    edx,edx
    0x2ca2437: mov    rdi,rbx
    0x2ca243a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca243f: xor    esi,esi
    0x2ca2441: xor    edx,edx
    0x2ca2443: mov    rdi,rbx
    0x2ca2446: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca244b: lea    rsi,[rip+0x26764d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca2452: mov    rdi,rbx
    0x2ca2455: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca245a: lea    rsi,[rip+0x2c39ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca2461: mov    rdi,rbx
    0x2ca2464: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2469: mov    esi,0xfffffffd
    0x2ca246e: mov    rdi,rbx
    0x2ca2471: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2476: mov    esi,0xfffffffe
    0x2ca247b: mov    rdi,rbx
    0x2ca247e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2483: mov    esi,0xfffffffd
    0x2ca2488: mov    rdi,rbx
    0x2ca248b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2490: lea    rsi,[rip+0x2d318d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca2497: mov    rdi,rbx
    0x2ca249a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca249f: call   1eb6780 <GameCore::Lua::ICityCitizens::GetTypeName()@plt>
    0x2ca24a4: mov    rdi,rbx
    0x2ca24a7: mov    rsi,rax
    0x2ca24aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca24af: mov    esi,0xfffffffd
    0x2ca24b4: mov    rdi,rbx
    0x2ca24b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca24bc: mov    esi,0xffffffff
    0x2ca24c1: mov    rdi,rbx
    0x2ca24c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca24c9: call   1eb6780 <GameCore::Lua::ICityCitizens::GetTypeName()@plt>
    0x2ca24ce: mov    rdi,rbx
    0x2ca24d1: mov    rsi,rax
    0x2ca24d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca24d9: mov    rdi,rbx
    0x2ca24dc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca24e1: mov    rdi,rbx
    0x2ca24e4: mov    esi,eax
    0x2ca24e6: call   1e45390 <GameCore::Lua::ICityCitizens::PushMethods(lua_State*, int)@plt>
    0x2ca24eb: mov    rdi,rbx
    0x2ca24ee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca24f3: mov    r15d,eax
    0x2ca24f6: lea    rsi,[rip+0x267596]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca24fd: mov    rdi,rbx
    0x2ca2500: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2505: mov    esi,0xfffffffe
    0x2ca250a: mov    rdi,rbx
    0x2ca250d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2512: mov    rdi,rbx
    0x2ca2515: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca251a: mov    ebp,eax
    0x2ca251c: mov    rdi,rbx
    0x2ca251f: mov    rsi,r14
    0x2ca2522: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2527: mov    esi,0xfffffffe
    0x2ca252c: mov    rdi,rbx
    0x2ca252f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2534: mov    esi,0xffffffff
    0x2ca2539: mov    rdi,rbx
    0x2ca253c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2541: test   eax,eax
    0x2ca2543: je     2ca25e9
    0x2ca2549: mov    esi,0x1
    0x2ca254e: mov    rdi,rbx
    0x2ca2551: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2556: xor    esi,esi
    0x2ca2558: mov    edx,0x1
    0x2ca255d: mov    rdi,rbx
    0x2ca2560: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2565: mov    rdi,rbx
    0x2ca2568: mov    rsi,r14
    0x2ca256b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2570: lea    rdx,[rip+0x266d96]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca2577: mov    esi,0xfffffffe
    0x2ca257c: mov    rdi,rbx
    0x2ca257f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca2584: xor    esi,esi
    0x2ca2586: mov    edx,0x1
    0x2ca258b: mov    rdi,rbx
    0x2ca258e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2593: lea    rsi,[rip+0x26750c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca259a: mov    rdi,rbx
    0x2ca259d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca25a2: mov    rdi,rbx
    0x2ca25a5: mov    esi,r15d
    0x2ca25a8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca25ad: mov    esi,0xfffffffd
    0x2ca25b2: mov    rdi,rbx
    0x2ca25b5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca25ba: mov    esi,0xfffffffe
    0x2ca25bf: mov    rdi,rbx
    0x2ca25c2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca25c7: mov    rdi,rbx
    0x2ca25ca: mov    rsi,r14
    0x2ca25cd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca25d2: mov    esi,0xfffffffe
    0x2ca25d7: mov    rdi,rbx
    0x2ca25da: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca25df: mov    rdi,rbx
    0x2ca25e2: mov    esi,ebp
    0x2ca25e4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca25e9: mov    rdi,rbx
    0x2ca25ec: mov    esi,ebp
    0x2ca25ee: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca25f3: mov    rdi,rbx
    0x2ca25f6: mov    esi,r15d
    0x2ca25f9: add    rsp,0x8
    0x2ca25fd: pop    rbx
    0x2ca25fe: pop    r14
    0x2ca2600: pop    r15
    0x2ca2602: pop    rbp
    0x2ca2603: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2608: mov    rdi,rbx
    0x2ca260b: add    rsp,0x8
    0x2ca260f: pop    rbx
    0x2ca2610: pop    r14
    0x2ca2612: pop    r15
    0x2ca2614: pop    rbp
    0x2ca2615: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca23d0";
}
// XP2 pending 0x2ca45d0
GameCore::City::Citizens * GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca45d0: push   rbp
    0x2ca45d1: push   r15
    0x2ca45d3: push   r14
    0x2ca45d5: push   r13
    0x2ca45d7: push   r12
    0x2ca45d9: push   rbx
    0x2ca45da: push   rax
    0x2ca45db: mov    r14d,edx
    0x2ca45de: mov    ebp,esi
    0x2ca45e0: mov    rbx,rdi
    0x2ca45e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca45e8: mov    r15d,eax
    0x2ca45eb: call   1eb6780 <GameCore::Lua::ICityCitizens::GetTypeName()@plt>
    0x2ca45f0: mov    rdi,rbx
    0x2ca45f3: mov    esi,ebp
    0x2ca45f5: mov    rdx,rax
    0x2ca45f8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca45fd: test   al,al
    0x2ca45ff: je     2ca464f
    0x2ca4601: mov    rdi,rbx
    0x2ca4604: mov    esi,ebp
    0x2ca4606: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca460b: mov    r13b,0x1
    0x2ca460e: cmp    eax,0x5
    0x2ca4611: jne    2ca468f
    0x2ca4613: lea    rdx,[rip+0x264cf3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca461a: mov    rdi,rbx
    0x2ca461d: mov    esi,ebp
    0x2ca461f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca4624: mov    esi,0xffffffff
    0x2ca4629: mov    rdi,rbx
    0x2ca462c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca4631: cmp    eax,0x2
    0x2ca4634: jne    2ca468f
    0x2ca4636: mov    esi,0xffffffff
    0x2ca463b: mov    rdi,rbx
    0x2ca463e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca4643: mov    r12,rax
    0x2ca4646: test   r12,r12
    0x2ca4649: sete   r13b
    0x2ca464d: jmp    2ca4692
    0x2ca464f: mov    r13b,0x1
    0x2ca4652: xor    r12d,r12d
    0x2ca4655: test   r13b,r13b
    0x2ca4658: je     2ca467d
    0x2ca465a: test   r14b,r14b
    0x2ca465d: je     2ca467d
    0x2ca465f: cmp    ebp,0x1
    0x2ca4662: jne    2ca4675
    0x2ca4664: lea    rsi,[rip+0x264cad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca466b: xor    eax,eax
    0x2ca466d: mov    rdi,rbx
    0x2ca4670: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca4675: mov    rdi,rbx
    0x2ca4678: call   1ef70e0 <GameCore::Lua::ICityCitizens::HandleMissingInstance(lua_State*)@plt>
    0x2ca467d: mov    rax,r12
    0x2ca4680: add    rsp,0x8
    0x2ca4684: pop    rbx
    0x2ca4685: pop    r12
    0x2ca4687: pop    r13
    0x2ca4689: pop    r14
    0x2ca468b: pop    r15
    0x2ca468d: pop    rbp
    0x2ca468e: ret
    0x2ca468f: xor    r12d,r12d
    0x2ca4692: mov    rdi,rbx
    0x2ca4695: mov    esi,r15d
    0x2ca4698: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca469d: test   r13b,r13b
    0x2ca46a0: jne    2ca465a
    0x2ca46a2: jmp    2ca467d
    */
    throw "TODO: reconstruct 0x2ca45d0";
}
// XP2 pending 0x2ca45c0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca45c0: mov    eax,0x2
    0x2ca45c5: ret
    */
    throw "TODO: reconstruct 0x2ca45c0";
}
// XP2 pending 0x2ca4540
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca4540: lea    rsi,[rip+0x264dad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca4547: xor    eax,eax
    0x2ca4549: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca4540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>
// XP2 pending 0x2ca2ac0
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::Push(lua_State * L, GameCore::City::Districts * pkType) {
    /* XP2 assembly
    0x2ca2ac0: push   rbp
    0x2ca2ac1: push   r15
    0x2ca2ac3: push   r14
    0x2ca2ac5: push   rbx
    0x2ca2ac6: push   rax
    0x2ca2ac7: mov    r14,rsi
    0x2ca2aca: mov    rbx,rdi
    0x2ca2acd: test   r14,r14
    0x2ca2ad0: je     2ca2cf8
    0x2ca2ad6: call   1e5fc10 <GameCore::Lua::ICityDistricts::GetTypeName()@plt>
    0x2ca2adb: mov    rdi,rbx
    0x2ca2ade: mov    rsi,rax
    0x2ca2ae1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca2ae6: mov    esi,0xffffffff
    0x2ca2aeb: mov    rdi,rbx
    0x2ca2aee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2af3: test   eax,eax
    0x2ca2af5: je     2ca2bdb
    0x2ca2afb: mov    esi,0x1
    0x2ca2b00: mov    rdi,rbx
    0x2ca2b03: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2b08: xor    esi,esi
    0x2ca2b0a: xor    edx,edx
    0x2ca2b0c: mov    rdi,rbx
    0x2ca2b0f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2b14: lea    rsi,[rip+0x266f78]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca2b1b: mov    rdi,rbx
    0x2ca2b1e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2b23: xor    esi,esi
    0x2ca2b25: xor    edx,edx
    0x2ca2b27: mov    rdi,rbx
    0x2ca2b2a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2b2f: xor    esi,esi
    0x2ca2b31: xor    edx,edx
    0x2ca2b33: mov    rdi,rbx
    0x2ca2b36: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2b3b: lea    rsi,[rip+0x266f5d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca2b42: mov    rdi,rbx
    0x2ca2b45: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2b4a: lea    rsi,[rip+0x2c32fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca2b51: mov    rdi,rbx
    0x2ca2b54: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2b59: mov    esi,0xfffffffd
    0x2ca2b5e: mov    rdi,rbx
    0x2ca2b61: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2b66: mov    esi,0xfffffffe
    0x2ca2b6b: mov    rdi,rbx
    0x2ca2b6e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2b73: mov    esi,0xfffffffd
    0x2ca2b78: mov    rdi,rbx
    0x2ca2b7b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2b80: lea    rsi,[rip+0x2d2a9d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca2b87: mov    rdi,rbx
    0x2ca2b8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2b8f: call   1e5fc10 <GameCore::Lua::ICityDistricts::GetTypeName()@plt>
    0x2ca2b94: mov    rdi,rbx
    0x2ca2b97: mov    rsi,rax
    0x2ca2b9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2b9f: mov    esi,0xfffffffd
    0x2ca2ba4: mov    rdi,rbx
    0x2ca2ba7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2bac: mov    esi,0xffffffff
    0x2ca2bb1: mov    rdi,rbx
    0x2ca2bb4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2bb9: call   1e5fc10 <GameCore::Lua::ICityDistricts::GetTypeName()@plt>
    0x2ca2bbe: mov    rdi,rbx
    0x2ca2bc1: mov    rsi,rax
    0x2ca2bc4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca2bc9: mov    rdi,rbx
    0x2ca2bcc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2bd1: mov    rdi,rbx
    0x2ca2bd4: mov    esi,eax
    0x2ca2bd6: call   1f712e0 <GameCore::Lua::ICityDistricts::PushMethods(lua_State*, int)@plt>
    0x2ca2bdb: mov    rdi,rbx
    0x2ca2bde: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2be3: mov    r15d,eax
    0x2ca2be6: lea    rsi,[rip+0x266ea6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca2bed: mov    rdi,rbx
    0x2ca2bf0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2bf5: mov    esi,0xfffffffe
    0x2ca2bfa: mov    rdi,rbx
    0x2ca2bfd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2c02: mov    rdi,rbx
    0x2ca2c05: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2c0a: mov    ebp,eax
    0x2ca2c0c: mov    rdi,rbx
    0x2ca2c0f: mov    rsi,r14
    0x2ca2c12: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2c17: mov    esi,0xfffffffe
    0x2ca2c1c: mov    rdi,rbx
    0x2ca2c1f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2c24: mov    esi,0xffffffff
    0x2ca2c29: mov    rdi,rbx
    0x2ca2c2c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2c31: test   eax,eax
    0x2ca2c33: je     2ca2cd9
    0x2ca2c39: mov    esi,0x1
    0x2ca2c3e: mov    rdi,rbx
    0x2ca2c41: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2c46: xor    esi,esi
    0x2ca2c48: mov    edx,0x1
    0x2ca2c4d: mov    rdi,rbx
    0x2ca2c50: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2c55: mov    rdi,rbx
    0x2ca2c58: mov    rsi,r14
    0x2ca2c5b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2c60: lea    rdx,[rip+0x2666a6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca2c67: mov    esi,0xfffffffe
    0x2ca2c6c: mov    rdi,rbx
    0x2ca2c6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca2c74: xor    esi,esi
    0x2ca2c76: mov    edx,0x1
    0x2ca2c7b: mov    rdi,rbx
    0x2ca2c7e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2c83: lea    rsi,[rip+0x266e1c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca2c8a: mov    rdi,rbx
    0x2ca2c8d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2c92: mov    rdi,rbx
    0x2ca2c95: mov    esi,r15d
    0x2ca2c98: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2c9d: mov    esi,0xfffffffd
    0x2ca2ca2: mov    rdi,rbx
    0x2ca2ca5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2caa: mov    esi,0xfffffffe
    0x2ca2caf: mov    rdi,rbx
    0x2ca2cb2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2cb7: mov    rdi,rbx
    0x2ca2cba: mov    rsi,r14
    0x2ca2cbd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2cc2: mov    esi,0xfffffffe
    0x2ca2cc7: mov    rdi,rbx
    0x2ca2cca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2ccf: mov    rdi,rbx
    0x2ca2cd2: mov    esi,ebp
    0x2ca2cd4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2cd9: mov    rdi,rbx
    0x2ca2cdc: mov    esi,ebp
    0x2ca2cde: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2ce3: mov    rdi,rbx
    0x2ca2ce6: mov    esi,r15d
    0x2ca2ce9: add    rsp,0x8
    0x2ca2ced: pop    rbx
    0x2ca2cee: pop    r14
    0x2ca2cf0: pop    r15
    0x2ca2cf2: pop    rbp
    0x2ca2cf3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2cf8: mov    rdi,rbx
    0x2ca2cfb: add    rsp,0x8
    0x2ca2cff: pop    rbx
    0x2ca2d00: pop    r14
    0x2ca2d02: pop    r15
    0x2ca2d04: pop    rbp
    0x2ca2d05: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca2ac0";
}
// XP2 pending 0x2ca4cf0
GameCore::City::Districts * GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca4cf0: push   rbp
    0x2ca4cf1: push   r15
    0x2ca4cf3: push   r14
    0x2ca4cf5: push   r13
    0x2ca4cf7: push   r12
    0x2ca4cf9: push   rbx
    0x2ca4cfa: push   rax
    0x2ca4cfb: mov    r14d,edx
    0x2ca4cfe: mov    ebp,esi
    0x2ca4d00: mov    rbx,rdi
    0x2ca4d03: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4d08: mov    r15d,eax
    0x2ca4d0b: call   1e5fc10 <GameCore::Lua::ICityDistricts::GetTypeName()@plt>
    0x2ca4d10: mov    rdi,rbx
    0x2ca4d13: mov    esi,ebp
    0x2ca4d15: mov    rdx,rax
    0x2ca4d18: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca4d1d: test   al,al
    0x2ca4d1f: je     2ca4d6f
    0x2ca4d21: mov    rdi,rbx
    0x2ca4d24: mov    esi,ebp
    0x2ca4d26: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca4d2b: mov    r13b,0x1
    0x2ca4d2e: cmp    eax,0x5
    0x2ca4d31: jne    2ca4daf
    0x2ca4d33: lea    rdx,[rip+0x2645d3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca4d3a: mov    rdi,rbx
    0x2ca4d3d: mov    esi,ebp
    0x2ca4d3f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca4d44: mov    esi,0xffffffff
    0x2ca4d49: mov    rdi,rbx
    0x2ca4d4c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca4d51: cmp    eax,0x2
    0x2ca4d54: jne    2ca4daf
    0x2ca4d56: mov    esi,0xffffffff
    0x2ca4d5b: mov    rdi,rbx
    0x2ca4d5e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca4d63: mov    r12,rax
    0x2ca4d66: test   r12,r12
    0x2ca4d69: sete   r13b
    0x2ca4d6d: jmp    2ca4db2
    0x2ca4d6f: mov    r13b,0x1
    0x2ca4d72: xor    r12d,r12d
    0x2ca4d75: test   r13b,r13b
    0x2ca4d78: je     2ca4d9d
    0x2ca4d7a: test   r14b,r14b
    0x2ca4d7d: je     2ca4d9d
    0x2ca4d7f: cmp    ebp,0x1
    0x2ca4d82: jne    2ca4d95
    0x2ca4d84: lea    rsi,[rip+0x26458d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca4d8b: xor    eax,eax
    0x2ca4d8d: mov    rdi,rbx
    0x2ca4d90: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca4d95: mov    rdi,rbx
    0x2ca4d98: call   1f2cf60 <GameCore::Lua::ICityDistricts::HandleMissingInstance(lua_State*)@plt>
    0x2ca4d9d: mov    rax,r12
    0x2ca4da0: add    rsp,0x8
    0x2ca4da4: pop    rbx
    0x2ca4da5: pop    r12
    0x2ca4da7: pop    r13
    0x2ca4da9: pop    r14
    0x2ca4dab: pop    r15
    0x2ca4dad: pop    rbp
    0x2ca4dae: ret
    0x2ca4daf: xor    r12d,r12d
    0x2ca4db2: mov    rdi,rbx
    0x2ca4db5: mov    esi,r15d
    0x2ca4db8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca4dbd: test   r13b,r13b
    0x2ca4dc0: jne    2ca4d7a
    0x2ca4dc2: jmp    2ca4d9d
    */
    throw "TODO: reconstruct 0x2ca4cf0";
}
// XP2 pending 0x2ca5090
const int GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca5090: mov    eax,0x2
    0x2ca5095: ret
    */
    throw "TODO: reconstruct 0x2ca5090";
}
// XP2 pending 0x2ca4ce0
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca4ce0: lea    rsi,[rip+0x26460d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca4ce7: xor    eax,eax
    0x2ca4ce9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca4ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>
// XP2 pending 0x2ca2620
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::Push(lua_State * L, GameCore::City::Growth * pkType) {
    /* XP2 assembly
    0x2ca2620: push   rbp
    0x2ca2621: push   r15
    0x2ca2623: push   r14
    0x2ca2625: push   rbx
    0x2ca2626: push   rax
    0x2ca2627: mov    r14,rsi
    0x2ca262a: mov    rbx,rdi
    0x2ca262d: test   r14,r14
    0x2ca2630: je     2ca2858
    0x2ca2636: call   1e45580 <GameCore::Lua::ICityGrowth::GetTypeName()@plt>
    0x2ca263b: mov    rdi,rbx
    0x2ca263e: mov    rsi,rax
    0x2ca2641: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca2646: mov    esi,0xffffffff
    0x2ca264b: mov    rdi,rbx
    0x2ca264e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2653: test   eax,eax
    0x2ca2655: je     2ca273b
    0x2ca265b: mov    esi,0x1
    0x2ca2660: mov    rdi,rbx
    0x2ca2663: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2668: xor    esi,esi
    0x2ca266a: xor    edx,edx
    0x2ca266c: mov    rdi,rbx
    0x2ca266f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2674: lea    rsi,[rip+0x267418]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca267b: mov    rdi,rbx
    0x2ca267e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2683: xor    esi,esi
    0x2ca2685: xor    edx,edx
    0x2ca2687: mov    rdi,rbx
    0x2ca268a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca268f: xor    esi,esi
    0x2ca2691: xor    edx,edx
    0x2ca2693: mov    rdi,rbx
    0x2ca2696: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca269b: lea    rsi,[rip+0x2673fd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca26a2: mov    rdi,rbx
    0x2ca26a5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca26aa: lea    rsi,[rip+0x2c379d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca26b1: mov    rdi,rbx
    0x2ca26b4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca26b9: mov    esi,0xfffffffd
    0x2ca26be: mov    rdi,rbx
    0x2ca26c1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca26c6: mov    esi,0xfffffffe
    0x2ca26cb: mov    rdi,rbx
    0x2ca26ce: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca26d3: mov    esi,0xfffffffd
    0x2ca26d8: mov    rdi,rbx
    0x2ca26db: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca26e0: lea    rsi,[rip+0x2d2f3d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca26e7: mov    rdi,rbx
    0x2ca26ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca26ef: call   1e45580 <GameCore::Lua::ICityGrowth::GetTypeName()@plt>
    0x2ca26f4: mov    rdi,rbx
    0x2ca26f7: mov    rsi,rax
    0x2ca26fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca26ff: mov    esi,0xfffffffd
    0x2ca2704: mov    rdi,rbx
    0x2ca2707: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca270c: mov    esi,0xffffffff
    0x2ca2711: mov    rdi,rbx
    0x2ca2714: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2719: call   1e45580 <GameCore::Lua::ICityGrowth::GetTypeName()@plt>
    0x2ca271e: mov    rdi,rbx
    0x2ca2721: mov    rsi,rax
    0x2ca2724: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca2729: mov    rdi,rbx
    0x2ca272c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2731: mov    rdi,rbx
    0x2ca2734: mov    esi,eax
    0x2ca2736: call   1e71170 <GameCore::Lua::ICityGrowth::PushMethods(lua_State*, int)@plt>
    0x2ca273b: mov    rdi,rbx
    0x2ca273e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2743: mov    r15d,eax
    0x2ca2746: lea    rsi,[rip+0x267346]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca274d: mov    rdi,rbx
    0x2ca2750: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2755: mov    esi,0xfffffffe
    0x2ca275a: mov    rdi,rbx
    0x2ca275d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2762: mov    rdi,rbx
    0x2ca2765: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca276a: mov    ebp,eax
    0x2ca276c: mov    rdi,rbx
    0x2ca276f: mov    rsi,r14
    0x2ca2772: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2777: mov    esi,0xfffffffe
    0x2ca277c: mov    rdi,rbx
    0x2ca277f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2784: mov    esi,0xffffffff
    0x2ca2789: mov    rdi,rbx
    0x2ca278c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2791: test   eax,eax
    0x2ca2793: je     2ca2839
    0x2ca2799: mov    esi,0x1
    0x2ca279e: mov    rdi,rbx
    0x2ca27a1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca27a6: xor    esi,esi
    0x2ca27a8: mov    edx,0x1
    0x2ca27ad: mov    rdi,rbx
    0x2ca27b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca27b5: mov    rdi,rbx
    0x2ca27b8: mov    rsi,r14
    0x2ca27bb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca27c0: lea    rdx,[rip+0x266b46]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca27c7: mov    esi,0xfffffffe
    0x2ca27cc: mov    rdi,rbx
    0x2ca27cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca27d4: xor    esi,esi
    0x2ca27d6: mov    edx,0x1
    0x2ca27db: mov    rdi,rbx
    0x2ca27de: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca27e3: lea    rsi,[rip+0x2672bc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca27ea: mov    rdi,rbx
    0x2ca27ed: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca27f2: mov    rdi,rbx
    0x2ca27f5: mov    esi,r15d
    0x2ca27f8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca27fd: mov    esi,0xfffffffd
    0x2ca2802: mov    rdi,rbx
    0x2ca2805: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca280a: mov    esi,0xfffffffe
    0x2ca280f: mov    rdi,rbx
    0x2ca2812: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2817: mov    rdi,rbx
    0x2ca281a: mov    rsi,r14
    0x2ca281d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2822: mov    esi,0xfffffffe
    0x2ca2827: mov    rdi,rbx
    0x2ca282a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca282f: mov    rdi,rbx
    0x2ca2832: mov    esi,ebp
    0x2ca2834: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2839: mov    rdi,rbx
    0x2ca283c: mov    esi,ebp
    0x2ca283e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2843: mov    rdi,rbx
    0x2ca2846: mov    esi,r15d
    0x2ca2849: add    rsp,0x8
    0x2ca284d: pop    rbx
    0x2ca284e: pop    r14
    0x2ca2850: pop    r15
    0x2ca2852: pop    rbp
    0x2ca2853: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2858: mov    rdi,rbx
    0x2ca285b: add    rsp,0x8
    0x2ca285f: pop    rbx
    0x2ca2860: pop    r14
    0x2ca2862: pop    r15
    0x2ca2864: pop    rbp
    0x2ca2865: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca2620";
}
// XP2 pending 0x2ca5650
GameCore::City::Growth * GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca5650: push   rbp
    0x2ca5651: push   r15
    0x2ca5653: push   r14
    0x2ca5655: push   r13
    0x2ca5657: push   r12
    0x2ca5659: push   rbx
    0x2ca565a: push   rax
    0x2ca565b: mov    r14d,edx
    0x2ca565e: mov    ebp,esi
    0x2ca5660: mov    rbx,rdi
    0x2ca5663: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca5668: mov    r15d,eax
    0x2ca566b: lea    rdx,[rip+0x26498b]        # 2f09ffd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2ed>
    0x2ca5672: mov    rdi,rbx
    0x2ca5675: mov    esi,ebp
    0x2ca5677: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca567c: test   al,al
    0x2ca567e: je     2ca56ce
    0x2ca5680: mov    rdi,rbx
    0x2ca5683: mov    esi,ebp
    0x2ca5685: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca568a: mov    r13b,0x1
    0x2ca568d: cmp    eax,0x5
    0x2ca5690: jne    2ca570e
    0x2ca5692: lea    rdx,[rip+0x263c74]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca5699: mov    rdi,rbx
    0x2ca569c: mov    esi,ebp
    0x2ca569e: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca56a3: mov    esi,0xffffffff
    0x2ca56a8: mov    rdi,rbx
    0x2ca56ab: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca56b0: cmp    eax,0x2
    0x2ca56b3: jne    2ca570e
    0x2ca56b5: mov    esi,0xffffffff
    0x2ca56ba: mov    rdi,rbx
    0x2ca56bd: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca56c2: mov    r12,rax
    0x2ca56c5: test   r12,r12
    0x2ca56c8: sete   r13b
    0x2ca56cc: jmp    2ca5711
    0x2ca56ce: mov    r13b,0x1
    0x2ca56d1: xor    r12d,r12d
    0x2ca56d4: test   r13b,r13b
    0x2ca56d7: je     2ca56fc
    0x2ca56d9: test   r14b,r14b
    0x2ca56dc: je     2ca56fc
    0x2ca56de: cmp    ebp,0x1
    0x2ca56e1: jne    2ca56f4
    0x2ca56e3: lea    rsi,[rip+0x263c2e]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca56ea: xor    eax,eax
    0x2ca56ec: mov    rdi,rbx
    0x2ca56ef: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca56f4: mov    rdi,rbx
    0x2ca56f7: call   1f05880 <GameCore::Lua::ICityGrowth::HandleMissingInstance(lua_State*)@plt>
    0x2ca56fc: mov    rax,r12
    0x2ca56ff: add    rsp,0x8
    0x2ca5703: pop    rbx
    0x2ca5704: pop    r12
    0x2ca5706: pop    r13
    0x2ca5708: pop    r14
    0x2ca570a: pop    r15
    0x2ca570c: pop    rbp
    0x2ca570d: ret
    0x2ca570e: xor    r12d,r12d
    0x2ca5711: mov    rdi,rbx
    0x2ca5714: mov    esi,r15d
    0x2ca5717: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca571c: test   r13b,r13b
    0x2ca571f: jne    2ca56d9
    0x2ca5721: jmp    2ca56fc
    */
    throw "TODO: reconstruct 0x2ca5650";
}
// XP2 pending 0x2ca55f0
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca55f0: lea    rsi,[rip+0x263cfd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca55f7: xor    eax,eax
    0x2ca55f9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca55f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>
// XP2 pending 0x2ca2d10
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::Push(lua_State * L, GameCore::City::Religion * pkType) {
    /* XP2 assembly
    0x2ca2d10: push   rbp
    0x2ca2d11: push   r15
    0x2ca2d13: push   r14
    0x2ca2d15: push   rbx
    0x2ca2d16: push   rax
    0x2ca2d17: mov    r14,rsi
    0x2ca2d1a: mov    rbx,rdi
    0x2ca2d1d: test   r14,r14
    0x2ca2d20: je     2ca2f48
    0x2ca2d26: call   1fafa30 <GameCore::Lua::ICityReligion::GetTypeName()@plt>
    0x2ca2d2b: mov    rdi,rbx
    0x2ca2d2e: mov    rsi,rax
    0x2ca2d31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca2d36: mov    esi,0xffffffff
    0x2ca2d3b: mov    rdi,rbx
    0x2ca2d3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2d43: test   eax,eax
    0x2ca2d45: je     2ca2e2b
    0x2ca2d4b: mov    esi,0x1
    0x2ca2d50: mov    rdi,rbx
    0x2ca2d53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2d58: xor    esi,esi
    0x2ca2d5a: xor    edx,edx
    0x2ca2d5c: mov    rdi,rbx
    0x2ca2d5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2d64: lea    rsi,[rip+0x266d28]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca2d6b: mov    rdi,rbx
    0x2ca2d6e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2d73: xor    esi,esi
    0x2ca2d75: xor    edx,edx
    0x2ca2d77: mov    rdi,rbx
    0x2ca2d7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2d7f: xor    esi,esi
    0x2ca2d81: xor    edx,edx
    0x2ca2d83: mov    rdi,rbx
    0x2ca2d86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2d8b: lea    rsi,[rip+0x266d0d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca2d92: mov    rdi,rbx
    0x2ca2d95: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2d9a: lea    rsi,[rip+0x2c30ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca2da1: mov    rdi,rbx
    0x2ca2da4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2da9: mov    esi,0xfffffffd
    0x2ca2dae: mov    rdi,rbx
    0x2ca2db1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2db6: mov    esi,0xfffffffe
    0x2ca2dbb: mov    rdi,rbx
    0x2ca2dbe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2dc3: mov    esi,0xfffffffd
    0x2ca2dc8: mov    rdi,rbx
    0x2ca2dcb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2dd0: lea    rsi,[rip+0x2d284d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca2dd7: mov    rdi,rbx
    0x2ca2dda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2ddf: call   1fafa30 <GameCore::Lua::ICityReligion::GetTypeName()@plt>
    0x2ca2de4: mov    rdi,rbx
    0x2ca2de7: mov    rsi,rax
    0x2ca2dea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2def: mov    esi,0xfffffffd
    0x2ca2df4: mov    rdi,rbx
    0x2ca2df7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2dfc: mov    esi,0xffffffff
    0x2ca2e01: mov    rdi,rbx
    0x2ca2e04: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2e09: call   1fafa30 <GameCore::Lua::ICityReligion::GetTypeName()@plt>
    0x2ca2e0e: mov    rdi,rbx
    0x2ca2e11: mov    rsi,rax
    0x2ca2e14: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca2e19: mov    rdi,rbx
    0x2ca2e1c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2e21: mov    rdi,rbx
    0x2ca2e24: mov    esi,eax
    0x2ca2e26: call   1e17b10 <GameCore::Lua::ICityReligion::PushMethods(lua_State*, int)@plt>
    0x2ca2e2b: mov    rdi,rbx
    0x2ca2e2e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2e33: mov    r15d,eax
    0x2ca2e36: lea    rsi,[rip+0x266c56]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca2e3d: mov    rdi,rbx
    0x2ca2e40: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2e45: mov    esi,0xfffffffe
    0x2ca2e4a: mov    rdi,rbx
    0x2ca2e4d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2e52: mov    rdi,rbx
    0x2ca2e55: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca2e5a: mov    ebp,eax
    0x2ca2e5c: mov    rdi,rbx
    0x2ca2e5f: mov    rsi,r14
    0x2ca2e62: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2e67: mov    esi,0xfffffffe
    0x2ca2e6c: mov    rdi,rbx
    0x2ca2e6f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca2e74: mov    esi,0xffffffff
    0x2ca2e79: mov    rdi,rbx
    0x2ca2e7c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca2e81: test   eax,eax
    0x2ca2e83: je     2ca2f29
    0x2ca2e89: mov    esi,0x1
    0x2ca2e8e: mov    rdi,rbx
    0x2ca2e91: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca2e96: xor    esi,esi
    0x2ca2e98: mov    edx,0x1
    0x2ca2e9d: mov    rdi,rbx
    0x2ca2ea0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2ea5: mov    rdi,rbx
    0x2ca2ea8: mov    rsi,r14
    0x2ca2eab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2eb0: lea    rdx,[rip+0x266456]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca2eb7: mov    esi,0xfffffffe
    0x2ca2ebc: mov    rdi,rbx
    0x2ca2ebf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca2ec4: xor    esi,esi
    0x2ca2ec6: mov    edx,0x1
    0x2ca2ecb: mov    rdi,rbx
    0x2ca2ece: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca2ed3: lea    rsi,[rip+0x266bcc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca2eda: mov    rdi,rbx
    0x2ca2edd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca2ee2: mov    rdi,rbx
    0x2ca2ee5: mov    esi,r15d
    0x2ca2ee8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2eed: mov    esi,0xfffffffd
    0x2ca2ef2: mov    rdi,rbx
    0x2ca2ef5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2efa: mov    esi,0xfffffffe
    0x2ca2eff: mov    rdi,rbx
    0x2ca2f02: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca2f07: mov    rdi,rbx
    0x2ca2f0a: mov    rsi,r14
    0x2ca2f0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca2f12: mov    esi,0xfffffffe
    0x2ca2f17: mov    rdi,rbx
    0x2ca2f1a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca2f1f: mov    rdi,rbx
    0x2ca2f22: mov    esi,ebp
    0x2ca2f24: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca2f29: mov    rdi,rbx
    0x2ca2f2c: mov    esi,ebp
    0x2ca2f2e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2f33: mov    rdi,rbx
    0x2ca2f36: mov    esi,r15d
    0x2ca2f39: add    rsp,0x8
    0x2ca2f3d: pop    rbx
    0x2ca2f3e: pop    r14
    0x2ca2f40: pop    r15
    0x2ca2f42: pop    rbp
    0x2ca2f43: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca2f48: mov    rdi,rbx
    0x2ca2f4b: add    rsp,0x8
    0x2ca2f4f: pop    rbx
    0x2ca2f50: pop    r14
    0x2ca2f52: pop    r15
    0x2ca2f54: pop    rbp
    0x2ca2f55: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca2d10";
}
// XP2 pending 0x2ca6370
GameCore::City::Religion * GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca6370: push   rbp
    0x2ca6371: push   r15
    0x2ca6373: push   r14
    0x2ca6375: push   r13
    0x2ca6377: push   r12
    0x2ca6379: push   rbx
    0x2ca637a: push   rax
    0x2ca637b: mov    r14d,edx
    0x2ca637e: mov    ebp,esi
    0x2ca6380: mov    rbx,rdi
    0x2ca6383: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca6388: mov    r15d,eax
    0x2ca638b: lea    rdx,[rip+0x263c8c]        # 2f0a01e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x30e>
    0x2ca6392: mov    rdi,rbx
    0x2ca6395: mov    esi,ebp
    0x2ca6397: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca639c: test   al,al
    0x2ca639e: je     2ca63ee
    0x2ca63a0: mov    rdi,rbx
    0x2ca63a3: mov    esi,ebp
    0x2ca63a5: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca63aa: mov    r13b,0x1
    0x2ca63ad: cmp    eax,0x5
    0x2ca63b0: jne    2ca642e
    0x2ca63b2: lea    rdx,[rip+0x262f54]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca63b9: mov    rdi,rbx
    0x2ca63bc: mov    esi,ebp
    0x2ca63be: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca63c3: mov    esi,0xffffffff
    0x2ca63c8: mov    rdi,rbx
    0x2ca63cb: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca63d0: cmp    eax,0x2
    0x2ca63d3: jne    2ca642e
    0x2ca63d5: mov    esi,0xffffffff
    0x2ca63da: mov    rdi,rbx
    0x2ca63dd: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca63e2: mov    r12,rax
    0x2ca63e5: test   r12,r12
    0x2ca63e8: sete   r13b
    0x2ca63ec: jmp    2ca6431
    0x2ca63ee: mov    r13b,0x1
    0x2ca63f1: xor    r12d,r12d
    0x2ca63f4: test   r13b,r13b
    0x2ca63f7: je     2ca641c
    0x2ca63f9: test   r14b,r14b
    0x2ca63fc: je     2ca641c
    0x2ca63fe: cmp    ebp,0x1
    0x2ca6401: jne    2ca6414
    0x2ca6403: lea    rsi,[rip+0x262f0e]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca640a: xor    eax,eax
    0x2ca640c: mov    rdi,rbx
    0x2ca640f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca6414: mov    rdi,rbx
    0x2ca6417: call   1f44350 <GameCore::Lua::ICityReligion::HandleMissingInstance(lua_State*)@plt>
    0x2ca641c: mov    rax,r12
    0x2ca641f: add    rsp,0x8
    0x2ca6423: pop    rbx
    0x2ca6424: pop    r12
    0x2ca6426: pop    r13
    0x2ca6428: pop    r14
    0x2ca642a: pop    r15
    0x2ca642c: pop    rbp
    0x2ca642d: ret
    0x2ca642e: xor    r12d,r12d
    0x2ca6431: mov    rdi,rbx
    0x2ca6434: mov    esi,r15d
    0x2ca6437: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca643c: test   r13b,r13b
    0x2ca643f: jne    2ca63f9
    0x2ca6441: jmp    2ca641c
    */
    throw "TODO: reconstruct 0x2ca6370";
}
// XP2 pending 0x2ca6360
void GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca6360: lea    rsi,[rip+0x262f8d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca6367: xor    eax,eax
    0x2ca6369: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca6360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>
// XP2 pending 0x2cab7c0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::Push(lua_State * L, GameCore::Diplomacy::Deal::Instance * pkType) {
    /* XP2 assembly
    0x2cab7c0: push   rbp
    0x2cab7c1: push   r15
    0x2cab7c3: push   r14
    0x2cab7c5: push   rbx
    0x2cab7c6: push   rax
    0x2cab7c7: mov    r14,rsi
    0x2cab7ca: mov    rbx,rdi
    0x2cab7cd: test   r14,r14
    0x2cab7d0: je     2cab9f8
    0x2cab7d6: call   1e64190 <GameCore::Lua::IDeal::GetTypeName()@plt>
    0x2cab7db: mov    rdi,rbx
    0x2cab7de: mov    rsi,rax
    0x2cab7e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cab7e6: mov    esi,0xffffffff
    0x2cab7eb: mov    rdi,rbx
    0x2cab7ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cab7f3: test   eax,eax
    0x2cab7f5: je     2cab8db
    0x2cab7fb: mov    esi,0x1
    0x2cab800: mov    rdi,rbx
    0x2cab803: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cab808: xor    esi,esi
    0x2cab80a: xor    edx,edx
    0x2cab80c: mov    rdi,rbx
    0x2cab80f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab814: lea    rsi,[rip+0x25e278]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cab81b: mov    rdi,rbx
    0x2cab81e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab823: xor    esi,esi
    0x2cab825: xor    edx,edx
    0x2cab827: mov    rdi,rbx
    0x2cab82a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab82f: xor    esi,esi
    0x2cab831: xor    edx,edx
    0x2cab833: mov    rdi,rbx
    0x2cab836: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab83b: lea    rsi,[rip+0x25e25d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cab842: mov    rdi,rbx
    0x2cab845: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab84a: lea    rsi,[rip+0x2ba5fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cab851: mov    rdi,rbx
    0x2cab854: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab859: mov    esi,0xfffffffd
    0x2cab85e: mov    rdi,rbx
    0x2cab861: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cab866: mov    esi,0xfffffffe
    0x2cab86b: mov    rdi,rbx
    0x2cab86e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cab873: mov    esi,0xfffffffd
    0x2cab878: mov    rdi,rbx
    0x2cab87b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cab880: lea    rsi,[rip+0x2c9d9d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cab887: mov    rdi,rbx
    0x2cab88a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab88f: call   1e64190 <GameCore::Lua::IDeal::GetTypeName()@plt>
    0x2cab894: mov    rdi,rbx
    0x2cab897: mov    rsi,rax
    0x2cab89a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab89f: mov    esi,0xfffffffd
    0x2cab8a4: mov    rdi,rbx
    0x2cab8a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cab8ac: mov    esi,0xffffffff
    0x2cab8b1: mov    rdi,rbx
    0x2cab8b4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cab8b9: call   1e64190 <GameCore::Lua::IDeal::GetTypeName()@plt>
    0x2cab8be: mov    rdi,rbx
    0x2cab8c1: mov    rsi,rax
    0x2cab8c4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cab8c9: mov    rdi,rbx
    0x2cab8cc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cab8d1: mov    rdi,rbx
    0x2cab8d4: mov    esi,eax
    0x2cab8d6: call   1eb2990 <GameCore::Lua::IDeal::PushMethods(lua_State*, int)@plt>
    0x2cab8db: mov    rdi,rbx
    0x2cab8de: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cab8e3: mov    r15d,eax
    0x2cab8e6: lea    rsi,[rip+0x25e1a6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cab8ed: mov    rdi,rbx
    0x2cab8f0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab8f5: mov    esi,0xfffffffe
    0x2cab8fa: mov    rdi,rbx
    0x2cab8fd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cab902: mov    rdi,rbx
    0x2cab905: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cab90a: mov    ebp,eax
    0x2cab90c: mov    rdi,rbx
    0x2cab90f: mov    rsi,r14
    0x2cab912: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cab917: mov    esi,0xfffffffe
    0x2cab91c: mov    rdi,rbx
    0x2cab91f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cab924: mov    esi,0xffffffff
    0x2cab929: mov    rdi,rbx
    0x2cab92c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cab931: test   eax,eax
    0x2cab933: je     2cab9d9
    0x2cab939: mov    esi,0x1
    0x2cab93e: mov    rdi,rbx
    0x2cab941: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cab946: xor    esi,esi
    0x2cab948: mov    edx,0x1
    0x2cab94d: mov    rdi,rbx
    0x2cab950: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab955: mov    rdi,rbx
    0x2cab958: mov    rsi,r14
    0x2cab95b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cab960: lea    rdx,[rip+0x25d9a6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cab967: mov    esi,0xfffffffe
    0x2cab96c: mov    rdi,rbx
    0x2cab96f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cab974: xor    esi,esi
    0x2cab976: mov    edx,0x1
    0x2cab97b: mov    rdi,rbx
    0x2cab97e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab983: lea    rsi,[rip+0x25e11c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cab98a: mov    rdi,rbx
    0x2cab98d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cab992: mov    rdi,rbx
    0x2cab995: mov    esi,r15d
    0x2cab998: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cab99d: mov    esi,0xfffffffd
    0x2cab9a2: mov    rdi,rbx
    0x2cab9a5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cab9aa: mov    esi,0xfffffffe
    0x2cab9af: mov    rdi,rbx
    0x2cab9b2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cab9b7: mov    rdi,rbx
    0x2cab9ba: mov    rsi,r14
    0x2cab9bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cab9c2: mov    esi,0xfffffffe
    0x2cab9c7: mov    rdi,rbx
    0x2cab9ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cab9cf: mov    rdi,rbx
    0x2cab9d2: mov    esi,ebp
    0x2cab9d4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cab9d9: mov    rdi,rbx
    0x2cab9dc: mov    esi,ebp
    0x2cab9de: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cab9e3: mov    rdi,rbx
    0x2cab9e6: mov    esi,r15d
    0x2cab9e9: add    rsp,0x8
    0x2cab9ed: pop    rbx
    0x2cab9ee: pop    r14
    0x2cab9f0: pop    r15
    0x2cab9f2: pop    rbp
    0x2cab9f3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cab9f8: mov    rdi,rbx
    0x2cab9fb: add    rsp,0x8
    0x2cab9ff: pop    rbx
    0x2caba00: pop    r14
    0x2caba02: pop    r15
    0x2caba04: pop    rbp
    0x2caba05: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cab7c0";
}
// XP2 pending 0x2ca95d0
GameCore::Diplomacy::Deal::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca95d0: push   rbp
    0x2ca95d1: push   r15
    0x2ca95d3: push   r14
    0x2ca95d5: push   r13
    0x2ca95d7: push   r12
    0x2ca95d9: push   rbx
    0x2ca95da: push   rax
    0x2ca95db: mov    r14d,edx
    0x2ca95de: mov    ebp,esi
    0x2ca95e0: mov    rbx,rdi
    0x2ca95e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca95e8: mov    r15d,eax
    0x2ca95eb: call   1e64190 <GameCore::Lua::IDeal::GetTypeName()@plt>
    0x2ca95f0: mov    rdi,rbx
    0x2ca95f3: mov    esi,ebp
    0x2ca95f5: mov    rdx,rax
    0x2ca95f8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca95fd: test   al,al
    0x2ca95ff: je     2ca964f
    0x2ca9601: mov    rdi,rbx
    0x2ca9604: mov    esi,ebp
    0x2ca9606: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca960b: mov    r13b,0x1
    0x2ca960e: cmp    eax,0x5
    0x2ca9611: jne    2ca968f
    0x2ca9613: lea    rdx,[rip+0x25fcf3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca961a: mov    rdi,rbx
    0x2ca961d: mov    esi,ebp
    0x2ca961f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca9624: mov    esi,0xffffffff
    0x2ca9629: mov    rdi,rbx
    0x2ca962c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca9631: cmp    eax,0x2
    0x2ca9634: jne    2ca968f
    0x2ca9636: mov    esi,0xffffffff
    0x2ca963b: mov    rdi,rbx
    0x2ca963e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca9643: mov    r12,rax
    0x2ca9646: test   r12,r12
    0x2ca9649: sete   r13b
    0x2ca964d: jmp    2ca9692
    0x2ca964f: mov    r13b,0x1
    0x2ca9652: xor    r12d,r12d
    0x2ca9655: test   r13b,r13b
    0x2ca9658: je     2ca967d
    0x2ca965a: test   r14b,r14b
    0x2ca965d: je     2ca967d
    0x2ca965f: cmp    ebp,0x1
    0x2ca9662: jne    2ca9675
    0x2ca9664: lea    rsi,[rip+0x25fcad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca966b: xor    eax,eax
    0x2ca966d: mov    rdi,rbx
    0x2ca9670: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca9675: mov    rdi,rbx
    0x2ca9678: call   1f3bd00 <GameCore::Lua::IDeal::HandleMissingInstance(lua_State*)@plt>
    0x2ca967d: mov    rax,r12
    0x2ca9680: add    rsp,0x8
    0x2ca9684: pop    rbx
    0x2ca9685: pop    r12
    0x2ca9687: pop    r13
    0x2ca9689: pop    r14
    0x2ca968b: pop    r15
    0x2ca968d: pop    rbp
    0x2ca968e: ret
    0x2ca968f: xor    r12d,r12d
    0x2ca9692: mov    rdi,rbx
    0x2ca9695: mov    esi,r15d
    0x2ca9698: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca969d: test   r13b,r13b
    0x2ca96a0: jne    2ca965a
    0x2ca96a2: jmp    2ca967d
    */
    throw "TODO: reconstruct 0x2ca95d0";
}
// XP2 pending 0x2ca9aa0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ca9aa0: mov    eax,0x2
    0x2ca9aa5: ret
    */
    throw "TODO: reconstruct 0x2ca9aa0";
}
// XP2 pending 0x2ca95c0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca95c0: lea    rsi,[rip+0x25fd2d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ca95c7: xor    eax,eax
    0x2ca95c9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ca95c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>
// XP2 pending 0x2ca96c0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State * L, GameCore::Diplomacy::Deal::Item::Instance * pkType) {
    /* XP2 assembly
    0x2ca96c0: push   rbp
    0x2ca96c1: push   r15
    0x2ca96c3: push   r14
    0x2ca96c5: push   rbx
    0x2ca96c6: push   rax
    0x2ca96c7: mov    r14,rsi
    0x2ca96ca: mov    rbx,rdi
    0x2ca96cd: test   r14,r14
    0x2ca96d0: je     2ca98f8
    0x2ca96d6: call   1f21660 <GameCore::Lua::IDealItem::GetTypeName()@plt>
    0x2ca96db: mov    rdi,rbx
    0x2ca96de: mov    rsi,rax
    0x2ca96e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca96e6: mov    esi,0xffffffff
    0x2ca96eb: mov    rdi,rbx
    0x2ca96ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca96f3: test   eax,eax
    0x2ca96f5: je     2ca97db
    0x2ca96fb: mov    esi,0x1
    0x2ca9700: mov    rdi,rbx
    0x2ca9703: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca9708: xor    esi,esi
    0x2ca970a: xor    edx,edx
    0x2ca970c: mov    rdi,rbx
    0x2ca970f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca9714: lea    rsi,[rip+0x260378]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca971b: mov    rdi,rbx
    0x2ca971e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca9723: xor    esi,esi
    0x2ca9725: xor    edx,edx
    0x2ca9727: mov    rdi,rbx
    0x2ca972a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca972f: xor    esi,esi
    0x2ca9731: xor    edx,edx
    0x2ca9733: mov    rdi,rbx
    0x2ca9736: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca973b: lea    rsi,[rip+0x26035d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca9742: mov    rdi,rbx
    0x2ca9745: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca974a: lea    rsi,[rip+0x2bc6fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca9751: mov    rdi,rbx
    0x2ca9754: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca9759: mov    esi,0xfffffffd
    0x2ca975e: mov    rdi,rbx
    0x2ca9761: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca9766: mov    esi,0xfffffffe
    0x2ca976b: mov    rdi,rbx
    0x2ca976e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca9773: mov    esi,0xfffffffd
    0x2ca9778: mov    rdi,rbx
    0x2ca977b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca9780: lea    rsi,[rip+0x2cbe9d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca9787: mov    rdi,rbx
    0x2ca978a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca978f: call   1f21660 <GameCore::Lua::IDealItem::GetTypeName()@plt>
    0x2ca9794: mov    rdi,rbx
    0x2ca9797: mov    rsi,rax
    0x2ca979a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca979f: mov    esi,0xfffffffd
    0x2ca97a4: mov    rdi,rbx
    0x2ca97a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca97ac: mov    esi,0xffffffff
    0x2ca97b1: mov    rdi,rbx
    0x2ca97b4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca97b9: call   1f21660 <GameCore::Lua::IDealItem::GetTypeName()@plt>
    0x2ca97be: mov    rdi,rbx
    0x2ca97c1: mov    rsi,rax
    0x2ca97c4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca97c9: mov    rdi,rbx
    0x2ca97cc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca97d1: mov    rdi,rbx
    0x2ca97d4: mov    esi,eax
    0x2ca97d6: call   1f25150 <GameCore::Lua::IDealItem::PushMethods(lua_State*, int)@plt>
    0x2ca97db: mov    rdi,rbx
    0x2ca97de: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca97e3: mov    r15d,eax
    0x2ca97e6: lea    rsi,[rip+0x2602a6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca97ed: mov    rdi,rbx
    0x2ca97f0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca97f5: mov    esi,0xfffffffe
    0x2ca97fa: mov    rdi,rbx
    0x2ca97fd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca9802: mov    rdi,rbx
    0x2ca9805: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca980a: mov    ebp,eax
    0x2ca980c: mov    rdi,rbx
    0x2ca980f: mov    rsi,r14
    0x2ca9812: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca9817: mov    esi,0xfffffffe
    0x2ca981c: mov    rdi,rbx
    0x2ca981f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca9824: mov    esi,0xffffffff
    0x2ca9829: mov    rdi,rbx
    0x2ca982c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca9831: test   eax,eax
    0x2ca9833: je     2ca98d9
    0x2ca9839: mov    esi,0x1
    0x2ca983e: mov    rdi,rbx
    0x2ca9841: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca9846: xor    esi,esi
    0x2ca9848: mov    edx,0x1
    0x2ca984d: mov    rdi,rbx
    0x2ca9850: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca9855: mov    rdi,rbx
    0x2ca9858: mov    rsi,r14
    0x2ca985b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca9860: lea    rdx,[rip+0x25faa6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca9867: mov    esi,0xfffffffe
    0x2ca986c: mov    rdi,rbx
    0x2ca986f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca9874: xor    esi,esi
    0x2ca9876: mov    edx,0x1
    0x2ca987b: mov    rdi,rbx
    0x2ca987e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca9883: lea    rsi,[rip+0x26021c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca988a: mov    rdi,rbx
    0x2ca988d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca9892: mov    rdi,rbx
    0x2ca9895: mov    esi,r15d
    0x2ca9898: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca989d: mov    esi,0xfffffffd
    0x2ca98a2: mov    rdi,rbx
    0x2ca98a5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca98aa: mov    esi,0xfffffffe
    0x2ca98af: mov    rdi,rbx
    0x2ca98b2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca98b7: mov    rdi,rbx
    0x2ca98ba: mov    rsi,r14
    0x2ca98bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca98c2: mov    esi,0xfffffffe
    0x2ca98c7: mov    rdi,rbx
    0x2ca98ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca98cf: mov    rdi,rbx
    0x2ca98d2: mov    esi,ebp
    0x2ca98d4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca98d9: mov    rdi,rbx
    0x2ca98dc: mov    esi,ebp
    0x2ca98de: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca98e3: mov    rdi,rbx
    0x2ca98e6: mov    esi,r15d
    0x2ca98e9: add    rsp,0x8
    0x2ca98ed: pop    rbx
    0x2ca98ee: pop    r14
    0x2ca98f0: pop    r15
    0x2ca98f2: pop    rbp
    0x2ca98f3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca98f8: mov    rdi,rbx
    0x2ca98fb: add    rsp,0x8
    0x2ca98ff: pop    rbx
    0x2ca9900: pop    r14
    0x2ca9902: pop    r15
    0x2ca9904: pop    rbp
    0x2ca9905: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca96c0";
}
// XP2 pending 0x2ca9950
GameCore::Diplomacy::Deal::Item::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca9950: push   rbp
    0x2ca9951: push   r15
    0x2ca9953: push   r14
    0x2ca9955: push   r13
    0x2ca9957: push   r12
    0x2ca9959: push   rbx
    0x2ca995a: push   rax
    0x2ca995b: mov    r14d,edx
    0x2ca995e: mov    ebp,esi
    0x2ca9960: mov    rbx,rdi
    0x2ca9963: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca9968: mov    r15d,eax
    0x2ca996b: call   1f21660 <GameCore::Lua::IDealItem::GetTypeName()@plt>
    0x2ca9970: mov    rdi,rbx
    0x2ca9973: mov    esi,ebp
    0x2ca9975: mov    rdx,rax
    0x2ca9978: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca997d: test   al,al
    0x2ca997f: je     2ca99cf
    0x2ca9981: mov    rdi,rbx
    0x2ca9984: mov    esi,ebp
    0x2ca9986: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca998b: mov    r13b,0x1
    0x2ca998e: cmp    eax,0x5
    0x2ca9991: jne    2ca9a0f
    0x2ca9993: lea    rdx,[rip+0x25f973]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca999a: mov    rdi,rbx
    0x2ca999d: mov    esi,ebp
    0x2ca999f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca99a4: mov    esi,0xffffffff
    0x2ca99a9: mov    rdi,rbx
    0x2ca99ac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca99b1: cmp    eax,0x2
    0x2ca99b4: jne    2ca9a0f
    0x2ca99b6: mov    esi,0xffffffff
    0x2ca99bb: mov    rdi,rbx
    0x2ca99be: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca99c3: mov    r12,rax
    0x2ca99c6: test   r12,r12
    0x2ca99c9: sete   r13b
    0x2ca99cd: jmp    2ca9a12
    0x2ca99cf: mov    r13b,0x1
    0x2ca99d2: xor    r12d,r12d
    0x2ca99d5: test   r13b,r13b
    0x2ca99d8: je     2ca99fd
    0x2ca99da: test   r14b,r14b
    0x2ca99dd: je     2ca99fd
    0x2ca99df: cmp    ebp,0x1
    0x2ca99e2: jne    2ca99f5
    0x2ca99e4: lea    rsi,[rip+0x25f92d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca99eb: xor    eax,eax
    0x2ca99ed: mov    rdi,rbx
    0x2ca99f0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca99f5: mov    rdi,rbx
    0x2ca99f8: call   1f77af0 <GameCore::Lua::IDealItem::HandleMissingInstance(lua_State*)@plt>
    0x2ca99fd: mov    rax,r12
    0x2ca9a00: add    rsp,0x8
    0x2ca9a04: pop    rbx
    0x2ca9a05: pop    r12
    0x2ca9a07: pop    r13
    0x2ca9a09: pop    r14
    0x2ca9a0b: pop    r15
    0x2ca9a0d: pop    rbp
    0x2ca9a0e: ret
    0x2ca9a0f: xor    r12d,r12d
    0x2ca9a12: mov    rdi,rbx
    0x2ca9a15: mov    esi,r15d
    0x2ca9a18: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca9a1d: test   r13b,r13b
    0x2ca9a20: jne    2ca99da
    0x2ca9a22: jmp    2ca99fd
    */
    throw "TODO: reconstruct 0x2ca9950";
}
// XP2 pending 0x2caae90
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2caae90: mov    eax,0x2
    0x2caae95: ret
    */
    throw "TODO: reconstruct 0x2caae90";
}
// XP2 pending 0x2caad80
void GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2caad80: lea    rsi,[rip+0x25e56d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2caad87: xor    eax,eax
    0x2caad89: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2caad80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>
// XP2 pending 0x2ca4dd0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State * L, GameCore::District::Instance * pkType) {
    /* XP2 assembly
    0x2ca4dd0: push   rbp
    0x2ca4dd1: push   r15
    0x2ca4dd3: push   r14
    0x2ca4dd5: push   rbx
    0x2ca4dd6: push   rax
    0x2ca4dd7: mov    r14,rsi
    0x2ca4dda: mov    rbx,rdi
    0x2ca4ddd: test   r14,r14
    0x2ca4de0: je     2ca5008
    0x2ca4de6: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca4deb: mov    rdi,rbx
    0x2ca4dee: mov    rsi,rax
    0x2ca4df1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca4df6: mov    esi,0xffffffff
    0x2ca4dfb: mov    rdi,rbx
    0x2ca4dfe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca4e03: test   eax,eax
    0x2ca4e05: je     2ca4eeb
    0x2ca4e0b: mov    esi,0x1
    0x2ca4e10: mov    rdi,rbx
    0x2ca4e13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca4e18: xor    esi,esi
    0x2ca4e1a: xor    edx,edx
    0x2ca4e1c: mov    rdi,rbx
    0x2ca4e1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca4e24: lea    rsi,[rip+0x264c68]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca4e2b: mov    rdi,rbx
    0x2ca4e2e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4e33: xor    esi,esi
    0x2ca4e35: xor    edx,edx
    0x2ca4e37: mov    rdi,rbx
    0x2ca4e3a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca4e3f: xor    esi,esi
    0x2ca4e41: xor    edx,edx
    0x2ca4e43: mov    rdi,rbx
    0x2ca4e46: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca4e4b: lea    rsi,[rip+0x264c4d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ca4e52: mov    rdi,rbx
    0x2ca4e55: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4e5a: lea    rsi,[rip+0x2c0fed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ca4e61: mov    rdi,rbx
    0x2ca4e64: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4e69: mov    esi,0xfffffffd
    0x2ca4e6e: mov    rdi,rbx
    0x2ca4e71: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca4e76: mov    esi,0xfffffffe
    0x2ca4e7b: mov    rdi,rbx
    0x2ca4e7e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca4e83: mov    esi,0xfffffffd
    0x2ca4e88: mov    rdi,rbx
    0x2ca4e8b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca4e90: lea    rsi,[rip+0x2d078d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ca4e97: mov    rdi,rbx
    0x2ca4e9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4e9f: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca4ea4: mov    rdi,rbx
    0x2ca4ea7: mov    rsi,rax
    0x2ca4eaa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4eaf: mov    esi,0xfffffffd
    0x2ca4eb4: mov    rdi,rbx
    0x2ca4eb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca4ebc: mov    esi,0xffffffff
    0x2ca4ec1: mov    rdi,rbx
    0x2ca4ec4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca4ec9: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca4ece: mov    rdi,rbx
    0x2ca4ed1: mov    rsi,rax
    0x2ca4ed4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca4ed9: mov    rdi,rbx
    0x2ca4edc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4ee1: mov    rdi,rbx
    0x2ca4ee4: mov    esi,eax
    0x2ca4ee6: call   1ee70c0 <GameCore::Lua::IDistrict::PushMethods(lua_State*, int)@plt>
    0x2ca4eeb: mov    rdi,rbx
    0x2ca4eee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4ef3: mov    r15d,eax
    0x2ca4ef6: lea    rsi,[rip+0x264b96]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ca4efd: mov    rdi,rbx
    0x2ca4f00: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4f05: mov    esi,0xfffffffe
    0x2ca4f0a: mov    rdi,rbx
    0x2ca4f0d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca4f12: mov    rdi,rbx
    0x2ca4f15: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4f1a: mov    ebp,eax
    0x2ca4f1c: mov    rdi,rbx
    0x2ca4f1f: mov    rsi,r14
    0x2ca4f22: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca4f27: mov    esi,0xfffffffe
    0x2ca4f2c: mov    rdi,rbx
    0x2ca4f2f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ca4f34: mov    esi,0xffffffff
    0x2ca4f39: mov    rdi,rbx
    0x2ca4f3c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca4f41: test   eax,eax
    0x2ca4f43: je     2ca4fe9
    0x2ca4f49: mov    esi,0x1
    0x2ca4f4e: mov    rdi,rbx
    0x2ca4f51: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca4f56: xor    esi,esi
    0x2ca4f58: mov    edx,0x1
    0x2ca4f5d: mov    rdi,rbx
    0x2ca4f60: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca4f65: mov    rdi,rbx
    0x2ca4f68: mov    rsi,r14
    0x2ca4f6b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca4f70: lea    rdx,[rip+0x264396]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca4f77: mov    esi,0xfffffffe
    0x2ca4f7c: mov    rdi,rbx
    0x2ca4f7f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4f84: xor    esi,esi
    0x2ca4f86: mov    edx,0x1
    0x2ca4f8b: mov    rdi,rbx
    0x2ca4f8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca4f93: lea    rsi,[rip+0x264b0c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ca4f9a: mov    rdi,rbx
    0x2ca4f9d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca4fa2: mov    rdi,rbx
    0x2ca4fa5: mov    esi,r15d
    0x2ca4fa8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca4fad: mov    esi,0xfffffffd
    0x2ca4fb2: mov    rdi,rbx
    0x2ca4fb5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca4fba: mov    esi,0xfffffffe
    0x2ca4fbf: mov    rdi,rbx
    0x2ca4fc2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ca4fc7: mov    rdi,rbx
    0x2ca4fca: mov    rsi,r14
    0x2ca4fcd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ca4fd2: mov    esi,0xfffffffe
    0x2ca4fd7: mov    rdi,rbx
    0x2ca4fda: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca4fdf: mov    rdi,rbx
    0x2ca4fe2: mov    esi,ebp
    0x2ca4fe4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ca4fe9: mov    rdi,rbx
    0x2ca4fec: mov    esi,ebp
    0x2ca4fee: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca4ff3: mov    rdi,rbx
    0x2ca4ff6: mov    esi,r15d
    0x2ca4ff9: add    rsp,0x8
    0x2ca4ffd: pop    rbx
    0x2ca4ffe: pop    r14
    0x2ca5000: pop    r15
    0x2ca5002: pop    rbp
    0x2ca5003: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ca5008: mov    rdi,rbx
    0x2ca500b: add    rsp,0x8
    0x2ca500f: pop    rbx
    0x2ca5010: pop    r14
    0x2ca5012: pop    r15
    0x2ca5014: pop    rbp
    0x2ca5015: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca4dd0";
}
// XP2 pending 0x2ca3d10
GameCore::District::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ca3d10: push   rbp
    0x2ca3d11: push   r15
    0x2ca3d13: push   r14
    0x2ca3d15: push   r13
    0x2ca3d17: push   r12
    0x2ca3d19: push   rbx
    0x2ca3d1a: push   rax
    0x2ca3d1b: mov    r14d,edx
    0x2ca3d1e: mov    ebp,esi
    0x2ca3d20: mov    rbx,rdi
    0x2ca3d23: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca3d28: mov    r15d,eax
    0x2ca3d2b: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca3d30: mov    rdi,rbx
    0x2ca3d33: mov    esi,ebp
    0x2ca3d35: mov    rdx,rax
    0x2ca3d38: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca3d3d: test   al,al
    0x2ca3d3f: je     2ca3d8f
    0x2ca3d41: mov    rdi,rbx
    0x2ca3d44: mov    esi,ebp
    0x2ca3d46: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca3d4b: mov    r13b,0x1
    0x2ca3d4e: cmp    eax,0x5
    0x2ca3d51: jne    2ca3dcf
    0x2ca3d53: lea    rdx,[rip+0x2655b3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ca3d5a: mov    rdi,rbx
    0x2ca3d5d: mov    esi,ebp
    0x2ca3d5f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ca3d64: mov    esi,0xffffffff
    0x2ca3d69: mov    rdi,rbx
    0x2ca3d6c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca3d71: cmp    eax,0x2
    0x2ca3d74: jne    2ca3dcf
    0x2ca3d76: mov    esi,0xffffffff
    0x2ca3d7b: mov    rdi,rbx
    0x2ca3d7e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ca3d83: mov    r12,rax
    0x2ca3d86: test   r12,r12
    0x2ca3d89: sete   r13b
    0x2ca3d8d: jmp    2ca3dd2
    0x2ca3d8f: mov    r13b,0x1
    0x2ca3d92: xor    r12d,r12d
    0x2ca3d95: test   r13b,r13b
    0x2ca3d98: je     2ca3dbd
    0x2ca3d9a: test   r14b,r14b
    0x2ca3d9d: je     2ca3dbd
    0x2ca3d9f: cmp    ebp,0x1
    0x2ca3da2: jne    2ca3db5
    0x2ca3da4: lea    rsi,[rip+0x26556d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ca3dab: xor    eax,eax
    0x2ca3dad: mov    rdi,rbx
    0x2ca3db0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca3db5: mov    rdi,rbx
    0x2ca3db8: call   1e54990 <GameCore::Lua::IDistrict::HandleMissingInstance(lua_State*)@plt>
    0x2ca3dbd: mov    rax,r12
    0x2ca3dc0: add    rsp,0x8
    0x2ca3dc4: pop    rbx
    0x2ca3dc5: pop    r12
    0x2ca3dc7: pop    r13
    0x2ca3dc9: pop    r14
    0x2ca3dcb: pop    r15
    0x2ca3dcd: pop    rbp
    0x2ca3dce: ret
    0x2ca3dcf: xor    r12d,r12d
    0x2ca3dd2: mov    rdi,rbx
    0x2ca3dd5: mov    esi,r15d
    0x2ca3dd8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ca3ddd: test   r13b,r13b
    0x2ca3de0: jne    2ca3d9a
    0x2ca3de2: jmp    2ca3dbd
    */
    throw "TODO: reconstruct 0x2ca3d10";
}
// XP2 pending 0x2cac220
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cac220: mov    eax,0x2
    0x2cac225: ret
    */
    throw "TODO: reconstruct 0x2cac220";
}
// XP2 pending 0x2cac000
void GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cac000: lea    rsi,[rip+0x25d2ed]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cac007: xor    eax,eax
    0x2cac009: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cac000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>
// XP2 pending 0x2cea1b0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::Push(lua_State * L, GameCore::FreeCities::Instance * pkType) {
    /* XP2 assembly
    0x2cea1b0: push   rbp
    0x2cea1b1: push   r15
    0x2cea1b3: push   r14
    0x2cea1b5: push   rbx
    0x2cea1b6: push   rax
    0x2cea1b7: mov    r14,rsi
    0x2cea1ba: mov    rbx,rdi
    0x2cea1bd: test   r14,r14
    0x2cea1c0: je     2cea3e8
    0x2cea1c6: call   1e4d520 <GameCore::Lua::IFreeCities::GetTypeName()@plt>
    0x2cea1cb: mov    rdi,rbx
    0x2cea1ce: mov    rsi,rax
    0x2cea1d1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cea1d6: mov    esi,0xffffffff
    0x2cea1db: mov    rdi,rbx
    0x2cea1de: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cea1e3: test   eax,eax
    0x2cea1e5: je     2cea2cb
    0x2cea1eb: mov    esi,0x1
    0x2cea1f0: mov    rdi,rbx
    0x2cea1f3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cea1f8: xor    esi,esi
    0x2cea1fa: xor    edx,edx
    0x2cea1fc: mov    rdi,rbx
    0x2cea1ff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea204: lea    rsi,[rip+0x21f888]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cea20b: mov    rdi,rbx
    0x2cea20e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea213: xor    esi,esi
    0x2cea215: xor    edx,edx
    0x2cea217: mov    rdi,rbx
    0x2cea21a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea21f: xor    esi,esi
    0x2cea221: xor    edx,edx
    0x2cea223: mov    rdi,rbx
    0x2cea226: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea22b: lea    rsi,[rip+0x21f86d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cea232: mov    rdi,rbx
    0x2cea235: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea23a: lea    rsi,[rip+0x27bc0d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cea241: mov    rdi,rbx
    0x2cea244: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea249: mov    esi,0xfffffffd
    0x2cea24e: mov    rdi,rbx
    0x2cea251: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea256: mov    esi,0xfffffffe
    0x2cea25b: mov    rdi,rbx
    0x2cea25e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cea263: mov    esi,0xfffffffd
    0x2cea268: mov    rdi,rbx
    0x2cea26b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea270: lea    rsi,[rip+0x28b3ad]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cea277: mov    rdi,rbx
    0x2cea27a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea27f: call   1e4d520 <GameCore::Lua::IFreeCities::GetTypeName()@plt>
    0x2cea284: mov    rdi,rbx
    0x2cea287: mov    rsi,rax
    0x2cea28a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea28f: mov    esi,0xfffffffd
    0x2cea294: mov    rdi,rbx
    0x2cea297: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea29c: mov    esi,0xffffffff
    0x2cea2a1: mov    rdi,rbx
    0x2cea2a4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea2a9: call   1e4d520 <GameCore::Lua::IFreeCities::GetTypeName()@plt>
    0x2cea2ae: mov    rdi,rbx
    0x2cea2b1: mov    rsi,rax
    0x2cea2b4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cea2b9: mov    rdi,rbx
    0x2cea2bc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea2c1: mov    rdi,rbx
    0x2cea2c4: mov    esi,eax
    0x2cea2c6: call   1f5ee90 <GameCore::Lua::IFreeCities::PushMethods(lua_State*, int)@plt>
    0x2cea2cb: mov    rdi,rbx
    0x2cea2ce: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea2d3: mov    r15d,eax
    0x2cea2d6: lea    rsi,[rip+0x21f7b6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cea2dd: mov    rdi,rbx
    0x2cea2e0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea2e5: mov    esi,0xfffffffe
    0x2cea2ea: mov    rdi,rbx
    0x2cea2ed: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cea2f2: mov    rdi,rbx
    0x2cea2f5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cea2fa: mov    ebp,eax
    0x2cea2fc: mov    rdi,rbx
    0x2cea2ff: mov    rsi,r14
    0x2cea302: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea307: mov    esi,0xfffffffe
    0x2cea30c: mov    rdi,rbx
    0x2cea30f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cea314: mov    esi,0xffffffff
    0x2cea319: mov    rdi,rbx
    0x2cea31c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cea321: test   eax,eax
    0x2cea323: je     2cea3c9
    0x2cea329: mov    esi,0x1
    0x2cea32e: mov    rdi,rbx
    0x2cea331: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cea336: xor    esi,esi
    0x2cea338: mov    edx,0x1
    0x2cea33d: mov    rdi,rbx
    0x2cea340: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea345: mov    rdi,rbx
    0x2cea348: mov    rsi,r14
    0x2cea34b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea350: lea    rdx,[rip+0x21efb6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cea357: mov    esi,0xfffffffe
    0x2cea35c: mov    rdi,rbx
    0x2cea35f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cea364: xor    esi,esi
    0x2cea366: mov    edx,0x1
    0x2cea36b: mov    rdi,rbx
    0x2cea36e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cea373: lea    rsi,[rip+0x21f72c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cea37a: mov    rdi,rbx
    0x2cea37d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cea382: mov    rdi,rbx
    0x2cea385: mov    esi,r15d
    0x2cea388: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea38d: mov    esi,0xfffffffd
    0x2cea392: mov    rdi,rbx
    0x2cea395: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea39a: mov    esi,0xfffffffe
    0x2cea39f: mov    rdi,rbx
    0x2cea3a2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cea3a7: mov    rdi,rbx
    0x2cea3aa: mov    rsi,r14
    0x2cea3ad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cea3b2: mov    esi,0xfffffffe
    0x2cea3b7: mov    rdi,rbx
    0x2cea3ba: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cea3bf: mov    rdi,rbx
    0x2cea3c2: mov    esi,ebp
    0x2cea3c4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cea3c9: mov    rdi,rbx
    0x2cea3cc: mov    esi,ebp
    0x2cea3ce: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cea3d3: mov    rdi,rbx
    0x2cea3d6: mov    esi,r15d
    0x2cea3d9: add    rsp,0x8
    0x2cea3dd: pop    rbx
    0x2cea3de: pop    r14
    0x2cea3e0: pop    r15
    0x2cea3e2: pop    rbp
    0x2cea3e3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cea3e8: mov    rdi,rbx
    0x2cea3eb: add    rsp,0x8
    0x2cea3ef: pop    rbx
    0x2cea3f0: pop    r14
    0x2cea3f2: pop    r15
    0x2cea3f4: pop    rbp
    0x2cea3f5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cea1b0";
}
// XP2 pending 0x2cb2550
GameCore::FreeCities::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cb2550: push   rbp
    0x2cb2551: push   r15
    0x2cb2553: push   r14
    0x2cb2555: push   r13
    0x2cb2557: push   r12
    0x2cb2559: push   rbx
    0x2cb255a: push   rax
    0x2cb255b: mov    r14d,edx
    0x2cb255e: mov    ebp,esi
    0x2cb2560: mov    rbx,rdi
    0x2cb2563: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb2568: mov    r15d,eax
    0x2cb256b: call   1e4d520 <GameCore::Lua::IFreeCities::GetTypeName()@plt>
    0x2cb2570: mov    rdi,rbx
    0x2cb2573: mov    esi,ebp
    0x2cb2575: mov    rdx,rax
    0x2cb2578: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cb257d: test   al,al
    0x2cb257f: je     2cb25cf
    0x2cb2581: mov    rdi,rbx
    0x2cb2584: mov    esi,ebp
    0x2cb2586: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb258b: mov    r13b,0x1
    0x2cb258e: cmp    eax,0x5
    0x2cb2591: jne    2cb260f
    0x2cb2593: lea    rdx,[rip+0x256d73]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb259a: mov    rdi,rbx
    0x2cb259d: mov    esi,ebp
    0x2cb259f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb25a4: mov    esi,0xffffffff
    0x2cb25a9: mov    rdi,rbx
    0x2cb25ac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb25b1: cmp    eax,0x2
    0x2cb25b4: jne    2cb260f
    0x2cb25b6: mov    esi,0xffffffff
    0x2cb25bb: mov    rdi,rbx
    0x2cb25be: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb25c3: mov    r12,rax
    0x2cb25c6: test   r12,r12
    0x2cb25c9: sete   r13b
    0x2cb25cd: jmp    2cb2612
    0x2cb25cf: mov    r13b,0x1
    0x2cb25d2: xor    r12d,r12d
    0x2cb25d5: test   r13b,r13b
    0x2cb25d8: je     2cb25fd
    0x2cb25da: test   r14b,r14b
    0x2cb25dd: je     2cb25fd
    0x2cb25df: cmp    ebp,0x1
    0x2cb25e2: jne    2cb25f5
    0x2cb25e4: lea    rsi,[rip+0x256d2d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cb25eb: xor    eax,eax
    0x2cb25ed: mov    rdi,rbx
    0x2cb25f0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb25f5: mov    rdi,rbx
    0x2cb25f8: call   1e80ab0 <GameCore::Lua::IFreeCities::HandleMissingInstance(lua_State*)@plt>
    0x2cb25fd: mov    rax,r12
    0x2cb2600: add    rsp,0x8
    0x2cb2604: pop    rbx
    0x2cb2605: pop    r12
    0x2cb2607: pop    r13
    0x2cb2609: pop    r14
    0x2cb260b: pop    r15
    0x2cb260d: pop    rbp
    0x2cb260e: ret
    0x2cb260f: xor    r12d,r12d
    0x2cb2612: mov    rdi,rbx
    0x2cb2615: mov    esi,r15d
    0x2cb2618: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cb261d: test   r13b,r13b
    0x2cb2620: jne    2cb25da
    0x2cb2622: jmp    2cb25fd
    */
    throw "TODO: reconstruct 0x2cb2550";
}
// XP2 pending 0x2cb2540
void GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cb2540: lea    rsi,[rip+0x256dad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cb2547: xor    eax,eax
    0x2cb2549: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cb2540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>
// XP2 pending 0x2cb4270
void GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::Push(lua_State * L, GameCore::Game::GreatPeople * pkType) {
    /* XP2 assembly
    0x2cb4270: push   rbp
    0x2cb4271: push   r15
    0x2cb4273: push   r14
    0x2cb4275: push   rbx
    0x2cb4276: push   rax
    0x2cb4277: mov    r14,rsi
    0x2cb427a: mov    rbx,rdi
    0x2cb427d: test   r14,r14
    0x2cb4280: je     2cb44a8
    0x2cb4286: call   1f8e350 <GameCore::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2cb428b: mov    rdi,rbx
    0x2cb428e: mov    rsi,rax
    0x2cb4291: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb4296: mov    esi,0xffffffff
    0x2cb429b: mov    rdi,rbx
    0x2cb429e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb42a3: test   eax,eax
    0x2cb42a5: je     2cb438b
    0x2cb42ab: mov    esi,0x1
    0x2cb42b0: mov    rdi,rbx
    0x2cb42b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb42b8: xor    esi,esi
    0x2cb42ba: xor    edx,edx
    0x2cb42bc: mov    rdi,rbx
    0x2cb42bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb42c4: lea    rsi,[rip+0x2557c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb42cb: mov    rdi,rbx
    0x2cb42ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb42d3: xor    esi,esi
    0x2cb42d5: xor    edx,edx
    0x2cb42d7: mov    rdi,rbx
    0x2cb42da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb42df: xor    esi,esi
    0x2cb42e1: xor    edx,edx
    0x2cb42e3: mov    rdi,rbx
    0x2cb42e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb42eb: lea    rsi,[rip+0x2557ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb42f2: mov    rdi,rbx
    0x2cb42f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb42fa: lea    rsi,[rip+0x2b1b4d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb4301: mov    rdi,rbx
    0x2cb4304: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4309: mov    esi,0xfffffffd
    0x2cb430e: mov    rdi,rbx
    0x2cb4311: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4316: mov    esi,0xfffffffe
    0x2cb431b: mov    rdi,rbx
    0x2cb431e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4323: mov    esi,0xfffffffd
    0x2cb4328: mov    rdi,rbx
    0x2cb432b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4330: lea    rsi,[rip+0x2c12ed]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb4337: mov    rdi,rbx
    0x2cb433a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb433f: call   1f8e350 <GameCore::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2cb4344: mov    rdi,rbx
    0x2cb4347: mov    rsi,rax
    0x2cb434a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb434f: mov    esi,0xfffffffd
    0x2cb4354: mov    rdi,rbx
    0x2cb4357: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb435c: mov    esi,0xffffffff
    0x2cb4361: mov    rdi,rbx
    0x2cb4364: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb4369: call   1f8e350 <GameCore::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2cb436e: mov    rdi,rbx
    0x2cb4371: mov    rsi,rax
    0x2cb4374: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb4379: mov    rdi,rbx
    0x2cb437c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4381: mov    rdi,rbx
    0x2cb4384: mov    esi,eax
    0x2cb4386: call   1ed7b90 <GameCore::Lua::IGameGreatPeople::PushMethods(lua_State*, int)@plt>
    0x2cb438b: mov    rdi,rbx
    0x2cb438e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb4393: mov    r15d,eax
    0x2cb4396: lea    rsi,[rip+0x2556f6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb439d: mov    rdi,rbx
    0x2cb43a0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb43a5: mov    esi,0xfffffffe
    0x2cb43aa: mov    rdi,rbx
    0x2cb43ad: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb43b2: mov    rdi,rbx
    0x2cb43b5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb43ba: mov    ebp,eax
    0x2cb43bc: mov    rdi,rbx
    0x2cb43bf: mov    rsi,r14
    0x2cb43c2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb43c7: mov    esi,0xfffffffe
    0x2cb43cc: mov    rdi,rbx
    0x2cb43cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb43d4: mov    esi,0xffffffff
    0x2cb43d9: mov    rdi,rbx
    0x2cb43dc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb43e1: test   eax,eax
    0x2cb43e3: je     2cb4489
    0x2cb43e9: mov    esi,0x1
    0x2cb43ee: mov    rdi,rbx
    0x2cb43f1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb43f6: xor    esi,esi
    0x2cb43f8: mov    edx,0x1
    0x2cb43fd: mov    rdi,rbx
    0x2cb4400: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4405: mov    rdi,rbx
    0x2cb4408: mov    rsi,r14
    0x2cb440b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4410: lea    rdx,[rip+0x254ef6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb4417: mov    esi,0xfffffffe
    0x2cb441c: mov    rdi,rbx
    0x2cb441f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb4424: xor    esi,esi
    0x2cb4426: mov    edx,0x1
    0x2cb442b: mov    rdi,rbx
    0x2cb442e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4433: lea    rsi,[rip+0x25566c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb443a: mov    rdi,rbx
    0x2cb443d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4442: mov    rdi,rbx
    0x2cb4445: mov    esi,r15d
    0x2cb4448: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb444d: mov    esi,0xfffffffd
    0x2cb4452: mov    rdi,rbx
    0x2cb4455: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb445a: mov    esi,0xfffffffe
    0x2cb445f: mov    rdi,rbx
    0x2cb4462: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4467: mov    rdi,rbx
    0x2cb446a: mov    rsi,r14
    0x2cb446d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4472: mov    esi,0xfffffffe
    0x2cb4477: mov    rdi,rbx
    0x2cb447a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb447f: mov    rdi,rbx
    0x2cb4482: mov    esi,ebp
    0x2cb4484: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4489: mov    rdi,rbx
    0x2cb448c: mov    esi,ebp
    0x2cb448e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb4493: mov    rdi,rbx
    0x2cb4496: mov    esi,r15d
    0x2cb4499: add    rsp,0x8
    0x2cb449d: pop    rbx
    0x2cb449e: pop    r14
    0x2cb44a0: pop    r15
    0x2cb44a2: pop    rbp
    0x2cb44a3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb44a8: mov    rdi,rbx
    0x2cb44ab: add    rsp,0x8
    0x2cb44af: pop    rbx
    0x2cb44b0: pop    r14
    0x2cb44b2: pop    r15
    0x2cb44b4: pop    rbp
    0x2cb44b5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb4270";
}
// XP2 pending 0x2cbd910
GameCore::Game::GreatPeople * GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cbd910: push   rbp
    0x2cbd911: push   r15
    0x2cbd913: push   r14
    0x2cbd915: push   r13
    0x2cbd917: push   r12
    0x2cbd919: push   rbx
    0x2cbd91a: push   rax
    0x2cbd91b: mov    r14d,edx
    0x2cbd91e: mov    ebp,esi
    0x2cbd920: mov    rbx,rdi
    0x2cbd923: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cbd928: mov    r15d,eax
    0x2cbd92b: call   1f8e350 <GameCore::Lua::IGameGreatPeople::GetTypeName()@plt>
    0x2cbd930: mov    rdi,rbx
    0x2cbd933: mov    esi,ebp
    0x2cbd935: mov    rdx,rax
    0x2cbd938: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cbd93d: test   al,al
    0x2cbd93f: je     2cbd98f
    0x2cbd941: mov    rdi,rbx
    0x2cbd944: mov    esi,ebp
    0x2cbd946: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cbd94b: mov    r13b,0x1
    0x2cbd94e: cmp    eax,0x5
    0x2cbd951: jne    2cbd9cf
    0x2cbd953: lea    rdx,[rip+0x24b9b3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cbd95a: mov    rdi,rbx
    0x2cbd95d: mov    esi,ebp
    0x2cbd95f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cbd964: mov    esi,0xffffffff
    0x2cbd969: mov    rdi,rbx
    0x2cbd96c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cbd971: cmp    eax,0x2
    0x2cbd974: jne    2cbd9cf
    0x2cbd976: mov    esi,0xffffffff
    0x2cbd97b: mov    rdi,rbx
    0x2cbd97e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cbd983: mov    r12,rax
    0x2cbd986: test   r12,r12
    0x2cbd989: sete   r13b
    0x2cbd98d: jmp    2cbd9d2
    0x2cbd98f: mov    r13b,0x1
    0x2cbd992: xor    r12d,r12d
    0x2cbd995: test   r13b,r13b
    0x2cbd998: je     2cbd9bd
    0x2cbd99a: test   r14b,r14b
    0x2cbd99d: je     2cbd9bd
    0x2cbd99f: cmp    ebp,0x1
    0x2cbd9a2: jne    2cbd9b5
    0x2cbd9a4: lea    rsi,[rip+0x24b96d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cbd9ab: xor    eax,eax
    0x2cbd9ad: mov    rdi,rbx
    0x2cbd9b0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cbd9b5: mov    rdi,rbx
    0x2cbd9b8: call   1e44680 <GameCore::Lua::IGameGreatPeople::HandleMissingInstance(lua_State*)@plt>
    0x2cbd9bd: mov    rax,r12
    0x2cbd9c0: add    rsp,0x8
    0x2cbd9c4: pop    rbx
    0x2cbd9c5: pop    r12
    0x2cbd9c7: pop    r13
    0x2cbd9c9: pop    r14
    0x2cbd9cb: pop    r15
    0x2cbd9cd: pop    rbp
    0x2cbd9ce: ret
    0x2cbd9cf: xor    r12d,r12d
    0x2cbd9d2: mov    rdi,rbx
    0x2cbd9d5: mov    esi,r15d
    0x2cbd9d8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cbd9dd: test   r13b,r13b
    0x2cbd9e0: jne    2cbd99a
    0x2cbd9e2: jmp    2cbd9bd
    */
    throw "TODO: reconstruct 0x2cbd910";
}
// XP2 pending 0x2cbda60
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cbda60: mov    eax,0x2
    0x2cbda65: ret
    */
    throw "TODO: reconstruct 0x2cbda60";
}
// XP2 pending 0x2cbd900
void GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbd900: lea    rsi,[rip+0x24b9ed]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cbd907: xor    eax,eax
    0x2cbd909: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cbd900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>
// XP2 pending 0x2cc58d0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State * L, GameCore::Map::Area::Instance * pkType) {
    /* XP2 assembly
    0x2cc58d0: push   rbp
    0x2cc58d1: push   r15
    0x2cc58d3: push   r14
    0x2cc58d5: push   rbx
    0x2cc58d6: push   rax
    0x2cc58d7: mov    r14,rsi
    0x2cc58da: mov    rbx,rdi
    0x2cc58dd: test   r14,r14
    0x2cc58e0: je     2cc5b08
    0x2cc58e6: call   1fb3b50 <GameCore::Lua::IMapArea::GetTypeName()@plt>
    0x2cc58eb: mov    rdi,rbx
    0x2cc58ee: mov    rsi,rax
    0x2cc58f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cc58f6: mov    esi,0xffffffff
    0x2cc58fb: mov    rdi,rbx
    0x2cc58fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cc5903: test   eax,eax
    0x2cc5905: je     2cc59eb
    0x2cc590b: mov    esi,0x1
    0x2cc5910: mov    rdi,rbx
    0x2cc5913: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc5918: xor    esi,esi
    0x2cc591a: xor    edx,edx
    0x2cc591c: mov    rdi,rbx
    0x2cc591f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc5924: lea    rsi,[rip+0x244168]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cc592b: mov    rdi,rbx
    0x2cc592e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc5933: xor    esi,esi
    0x2cc5935: xor    edx,edx
    0x2cc5937: mov    rdi,rbx
    0x2cc593a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc593f: xor    esi,esi
    0x2cc5941: xor    edx,edx
    0x2cc5943: mov    rdi,rbx
    0x2cc5946: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc594b: lea    rsi,[rip+0x24414d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cc5952: mov    rdi,rbx
    0x2cc5955: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc595a: lea    rsi,[rip+0x2a04ed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cc5961: mov    rdi,rbx
    0x2cc5964: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc5969: mov    esi,0xfffffffd
    0x2cc596e: mov    rdi,rbx
    0x2cc5971: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc5976: mov    esi,0xfffffffe
    0x2cc597b: mov    rdi,rbx
    0x2cc597e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cc5983: mov    esi,0xfffffffd
    0x2cc5988: mov    rdi,rbx
    0x2cc598b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc5990: lea    rsi,[rip+0x2afc8d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cc5997: mov    rdi,rbx
    0x2cc599a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc599f: call   1fb3b50 <GameCore::Lua::IMapArea::GetTypeName()@plt>
    0x2cc59a4: mov    rdi,rbx
    0x2cc59a7: mov    rsi,rax
    0x2cc59aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc59af: mov    esi,0xfffffffd
    0x2cc59b4: mov    rdi,rbx
    0x2cc59b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc59bc: mov    esi,0xffffffff
    0x2cc59c1: mov    rdi,rbx
    0x2cc59c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc59c9: call   1fb3b50 <GameCore::Lua::IMapArea::GetTypeName()@plt>
    0x2cc59ce: mov    rdi,rbx
    0x2cc59d1: mov    rsi,rax
    0x2cc59d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cc59d9: mov    rdi,rbx
    0x2cc59dc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc59e1: mov    rdi,rbx
    0x2cc59e4: mov    esi,eax
    0x2cc59e6: call   1e0bb30 <GameCore::Lua::IMapArea::PushMethods(lua_State*, int)@plt>
    0x2cc59eb: mov    rdi,rbx
    0x2cc59ee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc59f3: mov    r15d,eax
    0x2cc59f6: lea    rsi,[rip+0x244096]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cc59fd: mov    rdi,rbx
    0x2cc5a00: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc5a05: mov    esi,0xfffffffe
    0x2cc5a0a: mov    rdi,rbx
    0x2cc5a0d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cc5a12: mov    rdi,rbx
    0x2cc5a15: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc5a1a: mov    ebp,eax
    0x2cc5a1c: mov    rdi,rbx
    0x2cc5a1f: mov    rsi,r14
    0x2cc5a22: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc5a27: mov    esi,0xfffffffe
    0x2cc5a2c: mov    rdi,rbx
    0x2cc5a2f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cc5a34: mov    esi,0xffffffff
    0x2cc5a39: mov    rdi,rbx
    0x2cc5a3c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cc5a41: test   eax,eax
    0x2cc5a43: je     2cc5ae9
    0x2cc5a49: mov    esi,0x1
    0x2cc5a4e: mov    rdi,rbx
    0x2cc5a51: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc5a56: xor    esi,esi
    0x2cc5a58: mov    edx,0x1
    0x2cc5a5d: mov    rdi,rbx
    0x2cc5a60: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc5a65: mov    rdi,rbx
    0x2cc5a68: mov    rsi,r14
    0x2cc5a6b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc5a70: lea    rdx,[rip+0x243896]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cc5a77: mov    esi,0xfffffffe
    0x2cc5a7c: mov    rdi,rbx
    0x2cc5a7f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc5a84: xor    esi,esi
    0x2cc5a86: mov    edx,0x1
    0x2cc5a8b: mov    rdi,rbx
    0x2cc5a8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc5a93: lea    rsi,[rip+0x24400c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cc5a9a: mov    rdi,rbx
    0x2cc5a9d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc5aa2: mov    rdi,rbx
    0x2cc5aa5: mov    esi,r15d
    0x2cc5aa8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc5aad: mov    esi,0xfffffffd
    0x2cc5ab2: mov    rdi,rbx
    0x2cc5ab5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc5aba: mov    esi,0xfffffffe
    0x2cc5abf: mov    rdi,rbx
    0x2cc5ac2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cc5ac7: mov    rdi,rbx
    0x2cc5aca: mov    rsi,r14
    0x2cc5acd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc5ad2: mov    esi,0xfffffffe
    0x2cc5ad7: mov    rdi,rbx
    0x2cc5ada: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc5adf: mov    rdi,rbx
    0x2cc5ae2: mov    esi,ebp
    0x2cc5ae4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc5ae9: mov    rdi,rbx
    0x2cc5aec: mov    esi,ebp
    0x2cc5aee: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cc5af3: mov    rdi,rbx
    0x2cc5af6: mov    esi,r15d
    0x2cc5af9: add    rsp,0x8
    0x2cc5afd: pop    rbx
    0x2cc5afe: pop    r14
    0x2cc5b00: pop    r15
    0x2cc5b02: pop    rbp
    0x2cc5b03: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cc5b08: mov    rdi,rbx
    0x2cc5b0b: add    rsp,0x8
    0x2cc5b0f: pop    rbx
    0x2cc5b10: pop    r14
    0x2cc5b12: pop    r15
    0x2cc5b14: pop    rbp
    0x2cc5b15: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cc58d0";
}
// XP2 pending 0x2cc5380
GameCore::Map::Area::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cc5380: push   rbp
    0x2cc5381: push   r15
    0x2cc5383: push   r14
    0x2cc5385: push   r13
    0x2cc5387: push   r12
    0x2cc5389: push   rbx
    0x2cc538a: push   rax
    0x2cc538b: mov    r14d,edx
    0x2cc538e: mov    ebp,esi
    0x2cc5390: mov    rbx,rdi
    0x2cc5393: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc5398: mov    r15d,eax
    0x2cc539b: call   1fb3b50 <GameCore::Lua::IMapArea::GetTypeName()@plt>
    0x2cc53a0: mov    rdi,rbx
    0x2cc53a3: mov    esi,ebp
    0x2cc53a5: mov    rdx,rax
    0x2cc53a8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc53ad: test   al,al
    0x2cc53af: je     2cc53ff
    0x2cc53b1: mov    rdi,rbx
    0x2cc53b4: mov    esi,ebp
    0x2cc53b6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc53bb: mov    r13b,0x1
    0x2cc53be: cmp    eax,0x5
    0x2cc53c1: jne    2cc543f
    0x2cc53c3: lea    rdx,[rip+0x243f43]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cc53ca: mov    rdi,rbx
    0x2cc53cd: mov    esi,ebp
    0x2cc53cf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc53d4: mov    esi,0xffffffff
    0x2cc53d9: mov    rdi,rbx
    0x2cc53dc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc53e1: cmp    eax,0x2
    0x2cc53e4: jne    2cc543f
    0x2cc53e6: mov    esi,0xffffffff
    0x2cc53eb: mov    rdi,rbx
    0x2cc53ee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cc53f3: mov    r12,rax
    0x2cc53f6: test   r12,r12
    0x2cc53f9: sete   r13b
    0x2cc53fd: jmp    2cc5442
    0x2cc53ff: mov    r13b,0x1
    0x2cc5402: xor    r12d,r12d
    0x2cc5405: test   r13b,r13b
    0x2cc5408: je     2cc542d
    0x2cc540a: test   r14b,r14b
    0x2cc540d: je     2cc542d
    0x2cc540f: cmp    ebp,0x1
    0x2cc5412: jne    2cc5425
    0x2cc5414: lea    rsi,[rip+0x243efd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cc541b: xor    eax,eax
    0x2cc541d: mov    rdi,rbx
    0x2cc5420: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cc5425: mov    rdi,rbx
    0x2cc5428: call   1fa93b0 <GameCore::Lua::IMapArea::HandleMissingInstance(lua_State*)@plt>
    0x2cc542d: mov    rax,r12
    0x2cc5430: add    rsp,0x8
    0x2cc5434: pop    rbx
    0x2cc5435: pop    r12
    0x2cc5437: pop    r13
    0x2cc5439: pop    r14
    0x2cc543b: pop    r15
    0x2cc543d: pop    rbp
    0x2cc543e: ret
    0x2cc543f: xor    r12d,r12d
    0x2cc5442: mov    rdi,rbx
    0x2cc5445: mov    esi,r15d
    0x2cc5448: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cc544d: test   r13b,r13b
    0x2cc5450: jne    2cc540a
    0x2cc5452: jmp    2cc542d
    */
    throw "TODO: reconstruct 0x2cc5380";
}
// XP2 pending 0x2cc5370
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cc5370: lea    rsi,[rip+0x243f7d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cc5377: xor    eax,eax
    0x2cc5379: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cc5370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>
// XP2 pending 0x2ccc7f0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::Push(lua_State * L, GameCore::Map::Route::Portal::AreaInstance * pkType) {
    /* XP2 assembly
    0x2ccc7f0: push   rbp
    0x2ccc7f1: push   r15
    0x2ccc7f3: push   r14
    0x2ccc7f5: push   rbx
    0x2ccc7f6: push   rax
    0x2ccc7f7: mov    r14,rsi
    0x2ccc7fa: mov    rbx,rdi
    0x2ccc7fd: test   r14,r14
    0x2ccc800: je     2ccca28
    0x2ccc806: call   1ec3910 <GameCore::Lua::IMapAreaPortal::GetTypeName()@plt>
    0x2ccc80b: mov    rdi,rbx
    0x2ccc80e: mov    rsi,rax
    0x2ccc811: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ccc816: mov    esi,0xffffffff
    0x2ccc81b: mov    rdi,rbx
    0x2ccc81e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ccc823: test   eax,eax
    0x2ccc825: je     2ccc90b
    0x2ccc82b: mov    esi,0x1
    0x2ccc830: mov    rdi,rbx
    0x2ccc833: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ccc838: xor    esi,esi
    0x2ccc83a: xor    edx,edx
    0x2ccc83c: mov    rdi,rbx
    0x2ccc83f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccc844: lea    rsi,[rip+0x23d248]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ccc84b: mov    rdi,rbx
    0x2ccc84e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc853: xor    esi,esi
    0x2ccc855: xor    edx,edx
    0x2ccc857: mov    rdi,rbx
    0x2ccc85a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccc85f: xor    esi,esi
    0x2ccc861: xor    edx,edx
    0x2ccc863: mov    rdi,rbx
    0x2ccc866: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccc86b: lea    rsi,[rip+0x23d22d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ccc872: mov    rdi,rbx
    0x2ccc875: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc87a: lea    rsi,[rip+0x2995cd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ccc881: mov    rdi,rbx
    0x2ccc884: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc889: mov    esi,0xfffffffd
    0x2ccc88e: mov    rdi,rbx
    0x2ccc891: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccc896: mov    esi,0xfffffffe
    0x2ccc89b: mov    rdi,rbx
    0x2ccc89e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ccc8a3: mov    esi,0xfffffffd
    0x2ccc8a8: mov    rdi,rbx
    0x2ccc8ab: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccc8b0: lea    rsi,[rip+0x2a8d6d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ccc8b7: mov    rdi,rbx
    0x2ccc8ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc8bf: call   1ec3910 <GameCore::Lua::IMapAreaPortal::GetTypeName()@plt>
    0x2ccc8c4: mov    rdi,rbx
    0x2ccc8c7: mov    rsi,rax
    0x2ccc8ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc8cf: mov    esi,0xfffffffd
    0x2ccc8d4: mov    rdi,rbx
    0x2ccc8d7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccc8dc: mov    esi,0xffffffff
    0x2ccc8e1: mov    rdi,rbx
    0x2ccc8e4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ccc8e9: call   1ec3910 <GameCore::Lua::IMapAreaPortal::GetTypeName()@plt>
    0x2ccc8ee: mov    rdi,rbx
    0x2ccc8f1: mov    rsi,rax
    0x2ccc8f4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ccc8f9: mov    rdi,rbx
    0x2ccc8fc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccc901: mov    rdi,rbx
    0x2ccc904: mov    esi,eax
    0x2ccc906: call   1e43db0 <GameCore::Lua::IMapAreaPortal::PushMethods(lua_State*, int)@plt>
    0x2ccc90b: mov    rdi,rbx
    0x2ccc90e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccc913: mov    r15d,eax
    0x2ccc916: lea    rsi,[rip+0x23d176]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ccc91d: mov    rdi,rbx
    0x2ccc920: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc925: mov    esi,0xfffffffe
    0x2ccc92a: mov    rdi,rbx
    0x2ccc92d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ccc932: mov    rdi,rbx
    0x2ccc935: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccc93a: mov    ebp,eax
    0x2ccc93c: mov    rdi,rbx
    0x2ccc93f: mov    rsi,r14
    0x2ccc942: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ccc947: mov    esi,0xfffffffe
    0x2ccc94c: mov    rdi,rbx
    0x2ccc94f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ccc954: mov    esi,0xffffffff
    0x2ccc959: mov    rdi,rbx
    0x2ccc95c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ccc961: test   eax,eax
    0x2ccc963: je     2ccca09
    0x2ccc969: mov    esi,0x1
    0x2ccc96e: mov    rdi,rbx
    0x2ccc971: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ccc976: xor    esi,esi
    0x2ccc978: mov    edx,0x1
    0x2ccc97d: mov    rdi,rbx
    0x2ccc980: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccc985: mov    rdi,rbx
    0x2ccc988: mov    rsi,r14
    0x2ccc98b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ccc990: lea    rdx,[rip+0x23c976]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ccc997: mov    esi,0xfffffffe
    0x2ccc99c: mov    rdi,rbx
    0x2ccc99f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccc9a4: xor    esi,esi
    0x2ccc9a6: mov    edx,0x1
    0x2ccc9ab: mov    rdi,rbx
    0x2ccc9ae: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccc9b3: lea    rsi,[rip+0x23d0ec]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ccc9ba: mov    rdi,rbx
    0x2ccc9bd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccc9c2: mov    rdi,rbx
    0x2ccc9c5: mov    esi,r15d
    0x2ccc9c8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ccc9cd: mov    esi,0xfffffffd
    0x2ccc9d2: mov    rdi,rbx
    0x2ccc9d5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccc9da: mov    esi,0xfffffffe
    0x2ccc9df: mov    rdi,rbx
    0x2ccc9e2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ccc9e7: mov    rdi,rbx
    0x2ccc9ea: mov    rsi,r14
    0x2ccc9ed: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ccc9f2: mov    esi,0xfffffffe
    0x2ccc9f7: mov    rdi,rbx
    0x2ccc9fa: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ccc9ff: mov    rdi,rbx
    0x2ccca02: mov    esi,ebp
    0x2ccca04: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccca09: mov    rdi,rbx
    0x2ccca0c: mov    esi,ebp
    0x2ccca0e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ccca13: mov    rdi,rbx
    0x2ccca16: mov    esi,r15d
    0x2ccca19: add    rsp,0x8
    0x2ccca1d: pop    rbx
    0x2ccca1e: pop    r14
    0x2ccca20: pop    r15
    0x2ccca22: pop    rbp
    0x2ccca23: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ccca28: mov    rdi,rbx
    0x2ccca2b: add    rsp,0x8
    0x2ccca2f: pop    rbx
    0x2ccca30: pop    r14
    0x2ccca32: pop    r15
    0x2ccca34: pop    rbp
    0x2ccca35: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ccc7f0";
}
// XP2 pending 0x2ccaab0
GameCore::Map::Route::Portal::AreaInstance * GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ccaab0: push   rbp
    0x2ccaab1: push   r15
    0x2ccaab3: push   r14
    0x2ccaab5: push   r13
    0x2ccaab7: push   r12
    0x2ccaab9: push   rbx
    0x2ccaaba: push   rax
    0x2ccaabb: mov    r14d,edx
    0x2ccaabe: mov    ebp,esi
    0x2ccaac0: mov    rbx,rdi
    0x2ccaac3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccaac8: mov    r15d,eax
    0x2ccaacb: call   1ec3910 <GameCore::Lua::IMapAreaPortal::GetTypeName()@plt>
    0x2ccaad0: mov    rdi,rbx
    0x2ccaad3: mov    esi,ebp
    0x2ccaad5: mov    rdx,rax
    0x2ccaad8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ccaadd: test   al,al
    0x2ccaadf: je     2ccab2f
    0x2ccaae1: mov    rdi,rbx
    0x2ccaae4: mov    esi,ebp
    0x2ccaae6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ccaaeb: mov    r13b,0x1
    0x2ccaaee: cmp    eax,0x5
    0x2ccaaf1: jne    2ccab6f
    0x2ccaaf3: lea    rdx,[rip+0x23e813]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ccaafa: mov    rdi,rbx
    0x2ccaafd: mov    esi,ebp
    0x2ccaaff: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ccab04: mov    esi,0xffffffff
    0x2ccab09: mov    rdi,rbx
    0x2ccab0c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ccab11: cmp    eax,0x2
    0x2ccab14: jne    2ccab6f
    0x2ccab16: mov    esi,0xffffffff
    0x2ccab1b: mov    rdi,rbx
    0x2ccab1e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ccab23: mov    r12,rax
    0x2ccab26: test   r12,r12
    0x2ccab29: sete   r13b
    0x2ccab2d: jmp    2ccab72
    0x2ccab2f: mov    r13b,0x1
    0x2ccab32: xor    r12d,r12d
    0x2ccab35: test   r13b,r13b
    0x2ccab38: je     2ccab5d
    0x2ccab3a: test   r14b,r14b
    0x2ccab3d: je     2ccab5d
    0x2ccab3f: cmp    ebp,0x1
    0x2ccab42: jne    2ccab55
    0x2ccab44: lea    rsi,[rip+0x23e7cd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ccab4b: xor    eax,eax
    0x2ccab4d: mov    rdi,rbx
    0x2ccab50: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ccab55: mov    rdi,rbx
    0x2ccab58: call   1eff1f0 <GameCore::Lua::IMapAreaPortal::HandleMissingInstance(lua_State*)@plt>
    0x2ccab5d: mov    rax,r12
    0x2ccab60: add    rsp,0x8
    0x2ccab64: pop    rbx
    0x2ccab65: pop    r12
    0x2ccab67: pop    r13
    0x2ccab69: pop    r14
    0x2ccab6b: pop    r15
    0x2ccab6d: pop    rbp
    0x2ccab6e: ret
    0x2ccab6f: xor    r12d,r12d
    0x2ccab72: mov    rdi,rbx
    0x2ccab75: mov    esi,r15d
    0x2ccab78: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ccab7d: test   r13b,r13b
    0x2ccab80: jne    2ccab3a
    0x2ccab82: jmp    2ccab5d
    */
    throw "TODO: reconstruct 0x2ccaab0";
}
// XP2 pending 0x2ccaaa0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ccaaa0: lea    rsi,[rip+0x23e84d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ccaaa7: xor    eax,eax
    0x2ccaaa9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ccaaa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>
// XP2 pending 0x2cc9930
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::Push(lua_State * L, GameCore::Map::Plot::Instance * pkType) {
    /* XP2 assembly
    0x2cc9930: push   rbp
    0x2cc9931: push   r15
    0x2cc9933: push   r14
    0x2cc9935: push   rbx
    0x2cc9936: push   rax
    0x2cc9937: mov    r14,rsi
    0x2cc993a: mov    rbx,rdi
    0x2cc993d: test   r14,r14
    0x2cc9940: je     2cc9b68
    0x2cc9946: call   1e5f2d0 <GameCore::Lua::IMapFeature::GetTypeName()@plt>
    0x2cc994b: mov    rdi,rbx
    0x2cc994e: mov    rsi,rax
    0x2cc9951: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cc9956: mov    esi,0xffffffff
    0x2cc995b: mov    rdi,rbx
    0x2cc995e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cc9963: test   eax,eax
    0x2cc9965: je     2cc9a4b
    0x2cc996b: mov    esi,0x1
    0x2cc9970: mov    rdi,rbx
    0x2cc9973: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc9978: xor    esi,esi
    0x2cc997a: xor    edx,edx
    0x2cc997c: mov    rdi,rbx
    0x2cc997f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc9984: lea    rsi,[rip+0x240108]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cc998b: mov    rdi,rbx
    0x2cc998e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc9993: xor    esi,esi
    0x2cc9995: xor    edx,edx
    0x2cc9997: mov    rdi,rbx
    0x2cc999a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc999f: xor    esi,esi
    0x2cc99a1: xor    edx,edx
    0x2cc99a3: mov    rdi,rbx
    0x2cc99a6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc99ab: lea    rsi,[rip+0x2400ed]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cc99b2: mov    rdi,rbx
    0x2cc99b5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc99ba: lea    rsi,[rip+0x29c48d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cc99c1: mov    rdi,rbx
    0x2cc99c4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc99c9: mov    esi,0xfffffffd
    0x2cc99ce: mov    rdi,rbx
    0x2cc99d1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc99d6: mov    esi,0xfffffffe
    0x2cc99db: mov    rdi,rbx
    0x2cc99de: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cc99e3: mov    esi,0xfffffffd
    0x2cc99e8: mov    rdi,rbx
    0x2cc99eb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc99f0: lea    rsi,[rip+0x2abc2d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cc99f7: mov    rdi,rbx
    0x2cc99fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc99ff: call   1e5f2d0 <GameCore::Lua::IMapFeature::GetTypeName()@plt>
    0x2cc9a04: mov    rdi,rbx
    0x2cc9a07: mov    rsi,rax
    0x2cc9a0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc9a0f: mov    esi,0xfffffffd
    0x2cc9a14: mov    rdi,rbx
    0x2cc9a17: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc9a1c: mov    esi,0xffffffff
    0x2cc9a21: mov    rdi,rbx
    0x2cc9a24: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc9a29: call   1e5f2d0 <GameCore::Lua::IMapFeature::GetTypeName()@plt>
    0x2cc9a2e: mov    rdi,rbx
    0x2cc9a31: mov    rsi,rax
    0x2cc9a34: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cc9a39: mov    rdi,rbx
    0x2cc9a3c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc9a41: mov    rdi,rbx
    0x2cc9a44: mov    esi,eax
    0x2cc9a46: call   1f72060 <GameCore::Lua::IMapFeature::PushMethods(lua_State*, int)@plt>
    0x2cc9a4b: mov    rdi,rbx
    0x2cc9a4e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc9a53: mov    r15d,eax
    0x2cc9a56: lea    rsi,[rip+0x240036]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cc9a5d: mov    rdi,rbx
    0x2cc9a60: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc9a65: mov    esi,0xfffffffe
    0x2cc9a6a: mov    rdi,rbx
    0x2cc9a6d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cc9a72: mov    rdi,rbx
    0x2cc9a75: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc9a7a: mov    ebp,eax
    0x2cc9a7c: mov    rdi,rbx
    0x2cc9a7f: mov    rsi,r14
    0x2cc9a82: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc9a87: mov    esi,0xfffffffe
    0x2cc9a8c: mov    rdi,rbx
    0x2cc9a8f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cc9a94: mov    esi,0xffffffff
    0x2cc9a99: mov    rdi,rbx
    0x2cc9a9c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cc9aa1: test   eax,eax
    0x2cc9aa3: je     2cc9b49
    0x2cc9aa9: mov    esi,0x1
    0x2cc9aae: mov    rdi,rbx
    0x2cc9ab1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc9ab6: xor    esi,esi
    0x2cc9ab8: mov    edx,0x1
    0x2cc9abd: mov    rdi,rbx
    0x2cc9ac0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc9ac5: mov    rdi,rbx
    0x2cc9ac8: mov    rsi,r14
    0x2cc9acb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc9ad0: lea    rdx,[rip+0x23f836]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cc9ad7: mov    esi,0xfffffffe
    0x2cc9adc: mov    rdi,rbx
    0x2cc9adf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc9ae4: xor    esi,esi
    0x2cc9ae6: mov    edx,0x1
    0x2cc9aeb: mov    rdi,rbx
    0x2cc9aee: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc9af3: lea    rsi,[rip+0x23ffac]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cc9afa: mov    rdi,rbx
    0x2cc9afd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc9b02: mov    rdi,rbx
    0x2cc9b05: mov    esi,r15d
    0x2cc9b08: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc9b0d: mov    esi,0xfffffffd
    0x2cc9b12: mov    rdi,rbx
    0x2cc9b15: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc9b1a: mov    esi,0xfffffffe
    0x2cc9b1f: mov    rdi,rbx
    0x2cc9b22: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cc9b27: mov    rdi,rbx
    0x2cc9b2a: mov    rsi,r14
    0x2cc9b2d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc9b32: mov    esi,0xfffffffe
    0x2cc9b37: mov    rdi,rbx
    0x2cc9b3a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc9b3f: mov    rdi,rbx
    0x2cc9b42: mov    esi,ebp
    0x2cc9b44: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc9b49: mov    rdi,rbx
    0x2cc9b4c: mov    esi,ebp
    0x2cc9b4e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cc9b53: mov    rdi,rbx
    0x2cc9b56: mov    esi,r15d
    0x2cc9b59: add    rsp,0x8
    0x2cc9b5d: pop    rbx
    0x2cc9b5e: pop    r14
    0x2cc9b60: pop    r15
    0x2cc9b62: pop    rbp
    0x2cc9b63: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cc9b68: mov    rdi,rbx
    0x2cc9b6b: add    rsp,0x8
    0x2cc9b6f: pop    rbx
    0x2cc9b70: pop    r14
    0x2cc9b72: pop    r15
    0x2cc9b74: pop    rbp
    0x2cc9b75: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cc9930";
}
// XP2 pending 0x2cc5ee0
GameCore::Map::Plot::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cc5ee0: push   rbp
    0x2cc5ee1: push   r15
    0x2cc5ee3: push   r14
    0x2cc5ee5: push   r13
    0x2cc5ee7: push   r12
    0x2cc5ee9: push   rbx
    0x2cc5eea: push   rax
    0x2cc5eeb: mov    r14d,edx
    0x2cc5eee: mov    ebp,esi
    0x2cc5ef0: mov    rbx,rdi
    0x2cc5ef3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc5ef8: mov    r15d,eax
    0x2cc5efb: call   1e5f2d0 <GameCore::Lua::IMapFeature::GetTypeName()@plt>
    0x2cc5f00: mov    rdi,rbx
    0x2cc5f03: mov    esi,ebp
    0x2cc5f05: mov    rdx,rax
    0x2cc5f08: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc5f0d: test   al,al
    0x2cc5f0f: je     2cc5f5f
    0x2cc5f11: mov    rdi,rbx
    0x2cc5f14: mov    esi,ebp
    0x2cc5f16: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc5f1b: mov    r13b,0x1
    0x2cc5f1e: cmp    eax,0x5
    0x2cc5f21: jne    2cc5f9f
    0x2cc5f23: lea    rdx,[rip+0x2433e3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cc5f2a: mov    rdi,rbx
    0x2cc5f2d: mov    esi,ebp
    0x2cc5f2f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc5f34: mov    esi,0xffffffff
    0x2cc5f39: mov    rdi,rbx
    0x2cc5f3c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc5f41: cmp    eax,0x2
    0x2cc5f44: jne    2cc5f9f
    0x2cc5f46: mov    esi,0xffffffff
    0x2cc5f4b: mov    rdi,rbx
    0x2cc5f4e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cc5f53: mov    r12,rax
    0x2cc5f56: test   r12,r12
    0x2cc5f59: sete   r13b
    0x2cc5f5d: jmp    2cc5fa2
    0x2cc5f5f: mov    r13b,0x1
    0x2cc5f62: xor    r12d,r12d
    0x2cc5f65: test   r13b,r13b
    0x2cc5f68: je     2cc5f8d
    0x2cc5f6a: test   r14b,r14b
    0x2cc5f6d: je     2cc5f8d
    0x2cc5f6f: cmp    ebp,0x1
    0x2cc5f72: jne    2cc5f85
    0x2cc5f74: lea    rsi,[rip+0x24339d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cc5f7b: xor    eax,eax
    0x2cc5f7d: mov    rdi,rbx
    0x2cc5f80: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cc5f85: mov    rdi,rbx
    0x2cc5f88: call   1fafab0 <GameCore::Lua::IMapFeature::HandleMissingInstance(lua_State*)@plt>
    0x2cc5f8d: mov    rax,r12
    0x2cc5f90: add    rsp,0x8
    0x2cc5f94: pop    rbx
    0x2cc5f95: pop    r12
    0x2cc5f97: pop    r13
    0x2cc5f99: pop    r14
    0x2cc5f9b: pop    r15
    0x2cc5f9d: pop    rbp
    0x2cc5f9e: ret
    0x2cc5f9f: xor    r12d,r12d
    0x2cc5fa2: mov    rdi,rbx
    0x2cc5fa5: mov    esi,r15d
    0x2cc5fa8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cc5fad: test   r13b,r13b
    0x2cc5fb0: jne    2cc5f6a
    0x2cc5fb2: jmp    2cc5f8d
    */
    throw "TODO: reconstruct 0x2cc5ee0";
}
// XP2 pending 0x2cc5ed0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cc5ed0: lea    rsi,[rip+0x24341d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cc5ed7: xor    eax,eax
    0x2cc5ed9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cc5ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>
// XP2 pending 0x2798dd0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State * L, GameCore::Map::Plot::Instance * pkType) {
    /* XP2 assembly
    0x2798dd0: push   rbp
    0x2798dd1: push   r15
    0x2798dd3: push   r14
    0x2798dd5: push   rbx
    0x2798dd6: push   rax
    0x2798dd7: mov    r14,rsi
    0x2798dda: mov    rbx,rdi
    0x2798ddd: test   r14,r14
    0x2798de0: je     2799008
    0x2798de6: call   1e67760 <GameCore::Lua::IMapPlot::GetTypeName()@plt>
    0x2798deb: mov    rdi,rbx
    0x2798dee: mov    rsi,rax
    0x2798df1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2798df6: mov    esi,0xffffffff
    0x2798dfb: mov    rdi,rbx
    0x2798dfe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2798e03: test   eax,eax
    0x2798e05: je     2798eeb
    0x2798e0b: mov    esi,0x1
    0x2798e10: mov    rdi,rbx
    0x2798e13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2798e18: xor    esi,esi
    0x2798e1a: xor    edx,edx
    0x2798e1c: mov    rdi,rbx
    0x2798e1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798e24: lea    rsi,[rip+0x770c68]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2798e2b: mov    rdi,rbx
    0x2798e2e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798e33: xor    esi,esi
    0x2798e35: xor    edx,edx
    0x2798e37: mov    rdi,rbx
    0x2798e3a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798e3f: xor    esi,esi
    0x2798e41: xor    edx,edx
    0x2798e43: mov    rdi,rbx
    0x2798e46: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798e4b: lea    rsi,[rip+0x770c4d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2798e52: mov    rdi,rbx
    0x2798e55: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798e5a: lea    rsi,[rip+0x7ccfed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2798e61: mov    rdi,rbx
    0x2798e64: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798e69: mov    esi,0xfffffffd
    0x2798e6e: mov    rdi,rbx
    0x2798e71: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2798e76: mov    esi,0xfffffffe
    0x2798e7b: mov    rdi,rbx
    0x2798e7e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2798e83: mov    esi,0xfffffffd
    0x2798e88: mov    rdi,rbx
    0x2798e8b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2798e90: lea    rsi,[rip+0x7dc78d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2798e97: mov    rdi,rbx
    0x2798e9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798e9f: call   1e67760 <GameCore::Lua::IMapPlot::GetTypeName()@plt>
    0x2798ea4: mov    rdi,rbx
    0x2798ea7: mov    rsi,rax
    0x2798eaa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798eaf: mov    esi,0xfffffffd
    0x2798eb4: mov    rdi,rbx
    0x2798eb7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2798ebc: mov    esi,0xffffffff
    0x2798ec1: mov    rdi,rbx
    0x2798ec4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2798ec9: call   1e67760 <GameCore::Lua::IMapPlot::GetTypeName()@plt>
    0x2798ece: mov    rdi,rbx
    0x2798ed1: mov    rsi,rax
    0x2798ed4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2798ed9: mov    rdi,rbx
    0x2798edc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2798ee1: mov    rdi,rbx
    0x2798ee4: mov    esi,eax
    0x2798ee6: call   1e3f360 <GameCore::Lua::IMapPlot::PushMethods(lua_State*, int)@plt>
    0x2798eeb: mov    rdi,rbx
    0x2798eee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2798ef3: mov    r15d,eax
    0x2798ef6: lea    rsi,[rip+0x770b96]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2798efd: mov    rdi,rbx
    0x2798f00: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798f05: mov    esi,0xfffffffe
    0x2798f0a: mov    rdi,rbx
    0x2798f0d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2798f12: mov    rdi,rbx
    0x2798f15: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2798f1a: mov    ebp,eax
    0x2798f1c: mov    rdi,rbx
    0x2798f1f: mov    rsi,r14
    0x2798f22: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2798f27: mov    esi,0xfffffffe
    0x2798f2c: mov    rdi,rbx
    0x2798f2f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2798f34: mov    esi,0xffffffff
    0x2798f39: mov    rdi,rbx
    0x2798f3c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2798f41: test   eax,eax
    0x2798f43: je     2798fe9
    0x2798f49: mov    esi,0x1
    0x2798f4e: mov    rdi,rbx
    0x2798f51: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2798f56: xor    esi,esi
    0x2798f58: mov    edx,0x1
    0x2798f5d: mov    rdi,rbx
    0x2798f60: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798f65: mov    rdi,rbx
    0x2798f68: mov    rsi,r14
    0x2798f6b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2798f70: lea    rdx,[rip+0x770396]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2798f77: mov    esi,0xfffffffe
    0x2798f7c: mov    rdi,rbx
    0x2798f7f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2798f84: xor    esi,esi
    0x2798f86: mov    edx,0x1
    0x2798f8b: mov    rdi,rbx
    0x2798f8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798f93: lea    rsi,[rip+0x770b0c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2798f9a: mov    rdi,rbx
    0x2798f9d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2798fa2: mov    rdi,rbx
    0x2798fa5: mov    esi,r15d
    0x2798fa8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2798fad: mov    esi,0xfffffffd
    0x2798fb2: mov    rdi,rbx
    0x2798fb5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2798fba: mov    esi,0xfffffffe
    0x2798fbf: mov    rdi,rbx
    0x2798fc2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2798fc7: mov    rdi,rbx
    0x2798fca: mov    rsi,r14
    0x2798fcd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2798fd2: mov    esi,0xfffffffe
    0x2798fd7: mov    rdi,rbx
    0x2798fda: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2798fdf: mov    rdi,rbx
    0x2798fe2: mov    esi,ebp
    0x2798fe4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2798fe9: mov    rdi,rbx
    0x2798fec: mov    esi,ebp
    0x2798fee: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2798ff3: mov    rdi,rbx
    0x2798ff6: mov    esi,r15d
    0x2798ff9: add    rsp,0x8
    0x2798ffd: pop    rbx
    0x2798ffe: pop    r14
    0x2799000: pop    r15
    0x2799002: pop    rbp
    0x2799003: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2799008: mov    rdi,rbx
    0x279900b: add    rsp,0x8
    0x279900f: pop    rbx
    0x2799010: pop    r14
    0x2799012: pop    r15
    0x2799014: pop    rbp
    0x2799015: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2798dd0";
}
// XP2 pending 0x27a7820
GameCore::Map::Plot::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x27a7820: push   rbp
    0x27a7821: push   r15
    0x27a7823: push   r14
    0x27a7825: push   r13
    0x27a7827: push   r12
    0x27a7829: push   rbx
    0x27a782a: push   rax
    0x27a782b: mov    r14d,edx
    0x27a782e: mov    ebp,esi
    0x27a7830: mov    rbx,rdi
    0x27a7833: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a7838: mov    r15d,eax
    0x27a783b: call   1e67760 <GameCore::Lua::IMapPlot::GetTypeName()@plt>
    0x27a7840: mov    rdi,rbx
    0x27a7843: mov    esi,ebp
    0x27a7845: mov    rdx,rax
    0x27a7848: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27a784d: test   al,al
    0x27a784f: je     27a789f
    0x27a7851: mov    rdi,rbx
    0x27a7854: mov    esi,ebp
    0x27a7856: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a785b: mov    r13b,0x1
    0x27a785e: cmp    eax,0x5
    0x27a7861: jne    27a78df
    0x27a7863: lea    rdx,[rip+0x761aa3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x27a786a: mov    rdi,rbx
    0x27a786d: mov    esi,ebp
    0x27a786f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27a7874: mov    esi,0xffffffff
    0x27a7879: mov    rdi,rbx
    0x27a787c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a7881: cmp    eax,0x2
    0x27a7884: jne    27a78df
    0x27a7886: mov    esi,0xffffffff
    0x27a788b: mov    rdi,rbx
    0x27a788e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x27a7893: mov    r12,rax
    0x27a7896: test   r12,r12
    0x27a7899: sete   r13b
    0x27a789d: jmp    27a78e2
    0x27a789f: mov    r13b,0x1
    0x27a78a2: xor    r12d,r12d
    0x27a78a5: test   r13b,r13b
    0x27a78a8: je     27a78cd
    0x27a78aa: test   r14b,r14b
    0x27a78ad: je     27a78cd
    0x27a78af: cmp    ebp,0x1
    0x27a78b2: jne    27a78c5
    0x27a78b4: lea    rsi,[rip+0x761a5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x27a78bb: xor    eax,eax
    0x27a78bd: mov    rdi,rbx
    0x27a78c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x27a78c5: mov    rdi,rbx
    0x27a78c8: call   1fade30 <GameCore::Lua::IMapPlot::HandleMissingInstance(lua_State*)@plt>
    0x27a78cd: mov    rax,r12
    0x27a78d0: add    rsp,0x8
    0x27a78d4: pop    rbx
    0x27a78d5: pop    r12
    0x27a78d7: pop    r13
    0x27a78d9: pop    r14
    0x27a78db: pop    r15
    0x27a78dd: pop    rbp
    0x27a78de: ret
    0x27a78df: xor    r12d,r12d
    0x27a78e2: mov    rdi,rbx
    0x27a78e5: mov    esi,r15d
    0x27a78e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x27a78ed: test   r13b,r13b
    0x27a78f0: jne    27a78aa
    0x27a78f2: jmp    27a78cd
    */
    throw "TODO: reconstruct 0x27a7820";
}
// XP2 pending 0x2cc9d50
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cc9d50: mov    eax,0x2
    0x2cc9d55: ret
    */
    throw "TODO: reconstruct 0x2cc9d50";
}
// XP2 pending 0x2cc9880
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cc9880: lea    rsi,[rip+0x23fa6d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cc9887: xor    eax,eax
    0x2cc9889: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cc9880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
// XP2 pending 0x2cc4b00
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::Push(lua_State * L, GameCore::Map::ComponentIDFixedVector * pkType) {
    /* XP2 assembly
    0x2cc4b00: push   rbp
    0x2cc4b01: push   r15
    0x2cc4b03: push   r14
    0x2cc4b05: push   rbx
    0x2cc4b06: push   rax
    0x2cc4b07: mov    r14,rsi
    0x2cc4b0a: mov    rbx,rdi
    0x2cc4b0d: test   r14,r14
    0x2cc4b10: je     2cc4d38
    0x2cc4b16: call   1e409f0 <GameCore::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x2cc4b1b: mov    rdi,rbx
    0x2cc4b1e: mov    rsi,rax
    0x2cc4b21: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cc4b26: mov    esi,0xffffffff
    0x2cc4b2b: mov    rdi,rbx
    0x2cc4b2e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cc4b33: test   eax,eax
    0x2cc4b35: je     2cc4c1b
    0x2cc4b3b: mov    esi,0x1
    0x2cc4b40: mov    rdi,rbx
    0x2cc4b43: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc4b48: xor    esi,esi
    0x2cc4b4a: xor    edx,edx
    0x2cc4b4c: mov    rdi,rbx
    0x2cc4b4f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4b54: lea    rsi,[rip+0x244f38]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cc4b5b: mov    rdi,rbx
    0x2cc4b5e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4b63: xor    esi,esi
    0x2cc4b65: xor    edx,edx
    0x2cc4b67: mov    rdi,rbx
    0x2cc4b6a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4b6f: xor    esi,esi
    0x2cc4b71: xor    edx,edx
    0x2cc4b73: mov    rdi,rbx
    0x2cc4b76: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4b7b: lea    rsi,[rip+0x244f1d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cc4b82: mov    rdi,rbx
    0x2cc4b85: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4b8a: lea    rsi,[rip+0x2a12bd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cc4b91: mov    rdi,rbx
    0x2cc4b94: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4b99: mov    esi,0xfffffffd
    0x2cc4b9e: mov    rdi,rbx
    0x2cc4ba1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc4ba6: mov    esi,0xfffffffe
    0x2cc4bab: mov    rdi,rbx
    0x2cc4bae: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cc4bb3: mov    esi,0xfffffffd
    0x2cc4bb8: mov    rdi,rbx
    0x2cc4bbb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc4bc0: lea    rsi,[rip+0x2b0a5d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cc4bc7: mov    rdi,rbx
    0x2cc4bca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4bcf: call   1e409f0 <GameCore::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x2cc4bd4: mov    rdi,rbx
    0x2cc4bd7: mov    rsi,rax
    0x2cc4bda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4bdf: mov    esi,0xfffffffd
    0x2cc4be4: mov    rdi,rbx
    0x2cc4be7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc4bec: mov    esi,0xffffffff
    0x2cc4bf1: mov    rdi,rbx
    0x2cc4bf4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc4bf9: call   1e409f0 <GameCore::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x2cc4bfe: mov    rdi,rbx
    0x2cc4c01: mov    rsi,rax
    0x2cc4c04: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cc4c09: mov    rdi,rbx
    0x2cc4c0c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc4c11: mov    rdi,rbx
    0x2cc4c14: mov    esi,eax
    0x2cc4c16: call   1e07220 <GameCore::Lua::IMapPlotUnitList::PushMethods(lua_State*, int)@plt>
    0x2cc4c1b: mov    rdi,rbx
    0x2cc4c1e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc4c23: mov    r15d,eax
    0x2cc4c26: lea    rsi,[rip+0x244e66]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cc4c2d: mov    rdi,rbx
    0x2cc4c30: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4c35: mov    esi,0xfffffffe
    0x2cc4c3a: mov    rdi,rbx
    0x2cc4c3d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cc4c42: mov    rdi,rbx
    0x2cc4c45: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc4c4a: mov    ebp,eax
    0x2cc4c4c: mov    rdi,rbx
    0x2cc4c4f: mov    rsi,r14
    0x2cc4c52: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc4c57: mov    esi,0xfffffffe
    0x2cc4c5c: mov    rdi,rbx
    0x2cc4c5f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cc4c64: mov    esi,0xffffffff
    0x2cc4c69: mov    rdi,rbx
    0x2cc4c6c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cc4c71: test   eax,eax
    0x2cc4c73: je     2cc4d19
    0x2cc4c79: mov    esi,0x1
    0x2cc4c7e: mov    rdi,rbx
    0x2cc4c81: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc4c86: xor    esi,esi
    0x2cc4c88: mov    edx,0x1
    0x2cc4c8d: mov    rdi,rbx
    0x2cc4c90: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4c95: mov    rdi,rbx
    0x2cc4c98: mov    rsi,r14
    0x2cc4c9b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc4ca0: lea    rdx,[rip+0x244666]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cc4ca7: mov    esi,0xfffffffe
    0x2cc4cac: mov    rdi,rbx
    0x2cc4caf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4cb4: xor    esi,esi
    0x2cc4cb6: mov    edx,0x1
    0x2cc4cbb: mov    rdi,rbx
    0x2cc4cbe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4cc3: lea    rsi,[rip+0x244ddc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cc4cca: mov    rdi,rbx
    0x2cc4ccd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc4cd2: mov    rdi,rbx
    0x2cc4cd5: mov    esi,r15d
    0x2cc4cd8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc4cdd: mov    esi,0xfffffffd
    0x2cc4ce2: mov    rdi,rbx
    0x2cc4ce5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc4cea: mov    esi,0xfffffffe
    0x2cc4cef: mov    rdi,rbx
    0x2cc4cf2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cc4cf7: mov    rdi,rbx
    0x2cc4cfa: mov    rsi,r14
    0x2cc4cfd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cc4d02: mov    esi,0xfffffffe
    0x2cc4d07: mov    rdi,rbx
    0x2cc4d0a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc4d0f: mov    rdi,rbx
    0x2cc4d12: mov    esi,ebp
    0x2cc4d14: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc4d19: mov    rdi,rbx
    0x2cc4d1c: mov    esi,ebp
    0x2cc4d1e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cc4d23: mov    rdi,rbx
    0x2cc4d26: mov    esi,r15d
    0x2cc4d29: add    rsp,0x8
    0x2cc4d2d: pop    rbx
    0x2cc4d2e: pop    r14
    0x2cc4d30: pop    r15
    0x2cc4d32: pop    rbp
    0x2cc4d33: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cc4d38: mov    rdi,rbx
    0x2cc4d3b: add    rsp,0x8
    0x2cc4d3f: pop    rbx
    0x2cc4d40: pop    r14
    0x2cc4d42: pop    r15
    0x2cc4d44: pop    rbp
    0x2cc4d45: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cc4b00";
}
// XP2 pending 0x2cca4a0
GameCore::Map::ComponentIDFixedVector * GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cca4a0: push   rbp
    0x2cca4a1: push   r15
    0x2cca4a3: push   r14
    0x2cca4a5: push   r13
    0x2cca4a7: push   r12
    0x2cca4a9: push   rbx
    0x2cca4aa: push   rax
    0x2cca4ab: mov    r14d,edx
    0x2cca4ae: mov    ebp,esi
    0x2cca4b0: mov    rbx,rdi
    0x2cca4b3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cca4b8: mov    r15d,eax
    0x2cca4bb: call   1e409f0 <GameCore::Lua::IMapPlotUnitList::GetTypeName()@plt>
    0x2cca4c0: mov    rdi,rbx
    0x2cca4c3: mov    esi,ebp
    0x2cca4c5: mov    rdx,rax
    0x2cca4c8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cca4cd: test   al,al
    0x2cca4cf: je     2cca51f
    0x2cca4d1: mov    rdi,rbx
    0x2cca4d4: mov    esi,ebp
    0x2cca4d6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cca4db: mov    r13b,0x1
    0x2cca4de: cmp    eax,0x5
    0x2cca4e1: jne    2cca55f
    0x2cca4e3: lea    rdx,[rip+0x23ee23]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cca4ea: mov    rdi,rbx
    0x2cca4ed: mov    esi,ebp
    0x2cca4ef: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cca4f4: mov    esi,0xffffffff
    0x2cca4f9: mov    rdi,rbx
    0x2cca4fc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cca501: cmp    eax,0x2
    0x2cca504: jne    2cca55f
    0x2cca506: mov    esi,0xffffffff
    0x2cca50b: mov    rdi,rbx
    0x2cca50e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cca513: mov    r12,rax
    0x2cca516: test   r12,r12
    0x2cca519: sete   r13b
    0x2cca51d: jmp    2cca562
    0x2cca51f: mov    r13b,0x1
    0x2cca522: xor    r12d,r12d
    0x2cca525: test   r13b,r13b
    0x2cca528: je     2cca54d
    0x2cca52a: test   r14b,r14b
    0x2cca52d: je     2cca54d
    0x2cca52f: cmp    ebp,0x1
    0x2cca532: jne    2cca545
    0x2cca534: lea    rsi,[rip+0x23eddd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cca53b: xor    eax,eax
    0x2cca53d: mov    rdi,rbx
    0x2cca540: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cca545: mov    rdi,rbx
    0x2cca548: call   1e64b10 <GameCore::Lua::IMapPlotUnitList::HandleMissingInstance(lua_State*)@plt>
    0x2cca54d: mov    rax,r12
    0x2cca550: add    rsp,0x8
    0x2cca554: pop    rbx
    0x2cca555: pop    r12
    0x2cca557: pop    r13
    0x2cca559: pop    r14
    0x2cca55b: pop    r15
    0x2cca55d: pop    rbp
    0x2cca55e: ret
    0x2cca55f: xor    r12d,r12d
    0x2cca562: mov    rdi,rbx
    0x2cca565: mov    esi,r15d
    0x2cca568: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cca56d: test   r13b,r13b
    0x2cca570: jne    2cca52a
    0x2cca572: jmp    2cca54d
    */
    throw "TODO: reconstruct 0x2cca4a0";
}
// XP2 pending 0x2cca490
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cca490: lea    rsi,[rip+0x23ee5d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cca497: xor    eax,eax
    0x2cca499: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cca490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>
// XP2 pending 0x2cced10
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::Push(lua_State * L, GameCore::Map::Territory::Instance * pkType) {
    /* XP2 assembly
    0x2cced10: push   rbp
    0x2cced11: push   r15
    0x2cced13: push   r14
    0x2cced15: push   rbx
    0x2cced16: push   rax
    0x2cced17: mov    r14,rsi
    0x2cced1a: mov    rbx,rdi
    0x2cced1d: test   r14,r14
    0x2cced20: je     2ccef48
    0x2cced26: call   1e0fb10 <GameCore::Lua::IMapTerritory::GetTypeName()@plt>
    0x2cced2b: mov    rdi,rbx
    0x2cced2e: mov    rsi,rax
    0x2cced31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cced36: mov    esi,0xffffffff
    0x2cced3b: mov    rdi,rbx
    0x2cced3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cced43: test   eax,eax
    0x2cced45: je     2ccee2b
    0x2cced4b: mov    esi,0x1
    0x2cced50: mov    rdi,rbx
    0x2cced53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cced58: xor    esi,esi
    0x2cced5a: xor    edx,edx
    0x2cced5c: mov    rdi,rbx
    0x2cced5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cced64: lea    rsi,[rip+0x23ad28]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cced6b: mov    rdi,rbx
    0x2cced6e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cced73: xor    esi,esi
    0x2cced75: xor    edx,edx
    0x2cced77: mov    rdi,rbx
    0x2cced7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cced7f: xor    esi,esi
    0x2cced81: xor    edx,edx
    0x2cced83: mov    rdi,rbx
    0x2cced86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cced8b: lea    rsi,[rip+0x23ad0d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cced92: mov    rdi,rbx
    0x2cced95: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cced9a: lea    rsi,[rip+0x2970ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cceda1: mov    rdi,rbx
    0x2cceda4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cceda9: mov    esi,0xfffffffd
    0x2ccedae: mov    rdi,rbx
    0x2ccedb1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccedb6: mov    esi,0xfffffffe
    0x2ccedbb: mov    rdi,rbx
    0x2ccedbe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ccedc3: mov    esi,0xfffffffd
    0x2ccedc8: mov    rdi,rbx
    0x2ccedcb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccedd0: lea    rsi,[rip+0x2a684d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ccedd7: mov    rdi,rbx
    0x2ccedda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cceddf: call   1e0fb10 <GameCore::Lua::IMapTerritory::GetTypeName()@plt>
    0x2ccede4: mov    rdi,rbx
    0x2ccede7: mov    rsi,rax
    0x2ccedea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccedef: mov    esi,0xfffffffd
    0x2ccedf4: mov    rdi,rbx
    0x2ccedf7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccedfc: mov    esi,0xffffffff
    0x2ccee01: mov    rdi,rbx
    0x2ccee04: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ccee09: call   1e0fb10 <GameCore::Lua::IMapTerritory::GetTypeName()@plt>
    0x2ccee0e: mov    rdi,rbx
    0x2ccee11: mov    rsi,rax
    0x2ccee14: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ccee19: mov    rdi,rbx
    0x2ccee1c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccee21: mov    rdi,rbx
    0x2ccee24: mov    esi,eax
    0x2ccee26: call   1f27c50 <GameCore::Lua::IMapTerritory::PushMethods(lua_State*, int)@plt>
    0x2ccee2b: mov    rdi,rbx
    0x2ccee2e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccee33: mov    r15d,eax
    0x2ccee36: lea    rsi,[rip+0x23ac56]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ccee3d: mov    rdi,rbx
    0x2ccee40: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccee45: mov    esi,0xfffffffe
    0x2ccee4a: mov    rdi,rbx
    0x2ccee4d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ccee52: mov    rdi,rbx
    0x2ccee55: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccee5a: mov    ebp,eax
    0x2ccee5c: mov    rdi,rbx
    0x2ccee5f: mov    rsi,r14
    0x2ccee62: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ccee67: mov    esi,0xfffffffe
    0x2ccee6c: mov    rdi,rbx
    0x2ccee6f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ccee74: mov    esi,0xffffffff
    0x2ccee79: mov    rdi,rbx
    0x2ccee7c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ccee81: test   eax,eax
    0x2ccee83: je     2ccef29
    0x2ccee89: mov    esi,0x1
    0x2ccee8e: mov    rdi,rbx
    0x2ccee91: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ccee96: xor    esi,esi
    0x2ccee98: mov    edx,0x1
    0x2ccee9d: mov    rdi,rbx
    0x2cceea0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cceea5: mov    rdi,rbx
    0x2cceea8: mov    rsi,r14
    0x2cceeab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cceeb0: lea    rdx,[rip+0x23a456]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cceeb7: mov    esi,0xfffffffe
    0x2cceebc: mov    rdi,rbx
    0x2cceebf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cceec4: xor    esi,esi
    0x2cceec6: mov    edx,0x1
    0x2cceecb: mov    rdi,rbx
    0x2cceece: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cceed3: lea    rsi,[rip+0x23abcc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cceeda: mov    rdi,rbx
    0x2cceedd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cceee2: mov    rdi,rbx
    0x2cceee5: mov    esi,r15d
    0x2cceee8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cceeed: mov    esi,0xfffffffd
    0x2cceef2: mov    rdi,rbx
    0x2cceef5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cceefa: mov    esi,0xfffffffe
    0x2cceeff: mov    rdi,rbx
    0x2ccef02: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ccef07: mov    rdi,rbx
    0x2ccef0a: mov    rsi,r14
    0x2ccef0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ccef12: mov    esi,0xfffffffe
    0x2ccef17: mov    rdi,rbx
    0x2ccef1a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ccef1f: mov    rdi,rbx
    0x2ccef22: mov    esi,ebp
    0x2ccef24: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccef29: mov    rdi,rbx
    0x2ccef2c: mov    esi,ebp
    0x2ccef2e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ccef33: mov    rdi,rbx
    0x2ccef36: mov    esi,r15d
    0x2ccef39: add    rsp,0x8
    0x2ccef3d: pop    rbx
    0x2ccef3e: pop    r14
    0x2ccef40: pop    r15
    0x2ccef42: pop    rbp
    0x2ccef43: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ccef48: mov    rdi,rbx
    0x2ccef4b: add    rsp,0x8
    0x2ccef4f: pop    rbx
    0x2ccef50: pop    r14
    0x2ccef52: pop    r15
    0x2ccef54: pop    rbp
    0x2ccef55: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cced10";
}
// XP2 pending 0x2ccf610
GameCore::Map::Territory::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ccf610: push   rbp
    0x2ccf611: push   r15
    0x2ccf613: push   r14
    0x2ccf615: push   r13
    0x2ccf617: push   r12
    0x2ccf619: push   rbx
    0x2ccf61a: push   rax
    0x2ccf61b: mov    r14d,edx
    0x2ccf61e: mov    ebp,esi
    0x2ccf620: mov    rbx,rdi
    0x2ccf623: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccf628: mov    r15d,eax
    0x2ccf62b: call   1e0fb10 <GameCore::Lua::IMapTerritory::GetTypeName()@plt>
    0x2ccf630: mov    rdi,rbx
    0x2ccf633: mov    esi,ebp
    0x2ccf635: mov    rdx,rax
    0x2ccf638: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ccf63d: test   al,al
    0x2ccf63f: je     2ccf68f
    0x2ccf641: mov    rdi,rbx
    0x2ccf644: mov    esi,ebp
    0x2ccf646: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ccf64b: mov    r13b,0x1
    0x2ccf64e: cmp    eax,0x5
    0x2ccf651: jne    2ccf6cf
    0x2ccf653: lea    rdx,[rip+0x239cb3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ccf65a: mov    rdi,rbx
    0x2ccf65d: mov    esi,ebp
    0x2ccf65f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ccf664: mov    esi,0xffffffff
    0x2ccf669: mov    rdi,rbx
    0x2ccf66c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ccf671: cmp    eax,0x2
    0x2ccf674: jne    2ccf6cf
    0x2ccf676: mov    esi,0xffffffff
    0x2ccf67b: mov    rdi,rbx
    0x2ccf67e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ccf683: mov    r12,rax
    0x2ccf686: test   r12,r12
    0x2ccf689: sete   r13b
    0x2ccf68d: jmp    2ccf6d2
    0x2ccf68f: mov    r13b,0x1
    0x2ccf692: xor    r12d,r12d
    0x2ccf695: test   r13b,r13b
    0x2ccf698: je     2ccf6bd
    0x2ccf69a: test   r14b,r14b
    0x2ccf69d: je     2ccf6bd
    0x2ccf69f: cmp    ebp,0x1
    0x2ccf6a2: jne    2ccf6b5
    0x2ccf6a4: lea    rsi,[rip+0x239c6d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ccf6ab: xor    eax,eax
    0x2ccf6ad: mov    rdi,rbx
    0x2ccf6b0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ccf6b5: mov    rdi,rbx
    0x2ccf6b8: call   1f32850 <GameCore::Lua::IMapTerritory::HandleMissingInstance(lua_State*)@plt>
    0x2ccf6bd: mov    rax,r12
    0x2ccf6c0: add    rsp,0x8
    0x2ccf6c4: pop    rbx
    0x2ccf6c5: pop    r12
    0x2ccf6c7: pop    r13
    0x2ccf6c9: pop    r14
    0x2ccf6cb: pop    r15
    0x2ccf6cd: pop    rbp
    0x2ccf6ce: ret
    0x2ccf6cf: xor    r12d,r12d
    0x2ccf6d2: mov    rdi,rbx
    0x2ccf6d5: mov    esi,r15d
    0x2ccf6d8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ccf6dd: test   r13b,r13b
    0x2ccf6e0: jne    2ccf69a
    0x2ccf6e2: jmp    2ccf6bd
    */
    throw "TODO: reconstruct 0x2ccf610";
}
// XP2 pending 0x2ccf600
void GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ccf600: lea    rsi,[rip+0x239ced]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ccf607: xor    eax,eax
    0x2ccf609: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ccf600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>
// XP2 pending 0x2cd10d0
void GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::Push(lua_State * L, GameCore::Reporting::Notification::Instance * pkType) {
    /* XP2 assembly
    0x2cd10d0: push   rbp
    0x2cd10d1: push   r15
    0x2cd10d3: push   r14
    0x2cd10d5: push   rbx
    0x2cd10d6: push   rax
    0x2cd10d7: mov    r14,rsi
    0x2cd10da: mov    rbx,rdi
    0x2cd10dd: test   r14,r14
    0x2cd10e0: je     2cd1308
    0x2cd10e6: call   1e385c0 <GameCore::Lua::INotificationInstance::GetTypeName()@plt>
    0x2cd10eb: mov    rdi,rbx
    0x2cd10ee: mov    rsi,rax
    0x2cd10f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd10f6: mov    esi,0xffffffff
    0x2cd10fb: mov    rdi,rbx
    0x2cd10fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd1103: test   eax,eax
    0x2cd1105: je     2cd11eb
    0x2cd110b: mov    esi,0x1
    0x2cd1110: mov    rdi,rbx
    0x2cd1113: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd1118: xor    esi,esi
    0x2cd111a: xor    edx,edx
    0x2cd111c: mov    rdi,rbx
    0x2cd111f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd1124: lea    rsi,[rip+0x238968]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd112b: mov    rdi,rbx
    0x2cd112e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd1133: xor    esi,esi
    0x2cd1135: xor    edx,edx
    0x2cd1137: mov    rdi,rbx
    0x2cd113a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd113f: xor    esi,esi
    0x2cd1141: xor    edx,edx
    0x2cd1143: mov    rdi,rbx
    0x2cd1146: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd114b: lea    rsi,[rip+0x23894d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd1152: mov    rdi,rbx
    0x2cd1155: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd115a: lea    rsi,[rip+0x294ced]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd1161: mov    rdi,rbx
    0x2cd1164: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd1169: mov    esi,0xfffffffd
    0x2cd116e: mov    rdi,rbx
    0x2cd1171: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd1176: mov    esi,0xfffffffe
    0x2cd117b: mov    rdi,rbx
    0x2cd117e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd1183: mov    esi,0xfffffffd
    0x2cd1188: mov    rdi,rbx
    0x2cd118b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd1190: lea    rsi,[rip+0x2a448d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd1197: mov    rdi,rbx
    0x2cd119a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd119f: call   1e385c0 <GameCore::Lua::INotificationInstance::GetTypeName()@plt>
    0x2cd11a4: mov    rdi,rbx
    0x2cd11a7: mov    rsi,rax
    0x2cd11aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd11af: mov    esi,0xfffffffd
    0x2cd11b4: mov    rdi,rbx
    0x2cd11b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd11bc: mov    esi,0xffffffff
    0x2cd11c1: mov    rdi,rbx
    0x2cd11c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd11c9: call   1e385c0 <GameCore::Lua::INotificationInstance::GetTypeName()@plt>
    0x2cd11ce: mov    rdi,rbx
    0x2cd11d1: mov    rsi,rax
    0x2cd11d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd11d9: mov    rdi,rbx
    0x2cd11dc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd11e1: mov    rdi,rbx
    0x2cd11e4: mov    esi,eax
    0x2cd11e6: call   1e2fea0 <GameCore::Lua::INotificationInstance::PushMethods(lua_State*, int)@plt>
    0x2cd11eb: mov    rdi,rbx
    0x2cd11ee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd11f3: mov    r15d,eax
    0x2cd11f6: lea    rsi,[rip+0x238896]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd11fd: mov    rdi,rbx
    0x2cd1200: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd1205: mov    esi,0xfffffffe
    0x2cd120a: mov    rdi,rbx
    0x2cd120d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd1212: mov    rdi,rbx
    0x2cd1215: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd121a: mov    ebp,eax
    0x2cd121c: mov    rdi,rbx
    0x2cd121f: mov    rsi,r14
    0x2cd1222: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd1227: mov    esi,0xfffffffe
    0x2cd122c: mov    rdi,rbx
    0x2cd122f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd1234: mov    esi,0xffffffff
    0x2cd1239: mov    rdi,rbx
    0x2cd123c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd1241: test   eax,eax
    0x2cd1243: je     2cd12e9
    0x2cd1249: mov    esi,0x1
    0x2cd124e: mov    rdi,rbx
    0x2cd1251: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd1256: xor    esi,esi
    0x2cd1258: mov    edx,0x1
    0x2cd125d: mov    rdi,rbx
    0x2cd1260: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd1265: mov    rdi,rbx
    0x2cd1268: mov    rsi,r14
    0x2cd126b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd1270: lea    rdx,[rip+0x238096]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd1277: mov    esi,0xfffffffe
    0x2cd127c: mov    rdi,rbx
    0x2cd127f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1284: xor    esi,esi
    0x2cd1286: mov    edx,0x1
    0x2cd128b: mov    rdi,rbx
    0x2cd128e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd1293: lea    rsi,[rip+0x23880c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd129a: mov    rdi,rbx
    0x2cd129d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd12a2: mov    rdi,rbx
    0x2cd12a5: mov    esi,r15d
    0x2cd12a8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd12ad: mov    esi,0xfffffffd
    0x2cd12b2: mov    rdi,rbx
    0x2cd12b5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd12ba: mov    esi,0xfffffffe
    0x2cd12bf: mov    rdi,rbx
    0x2cd12c2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd12c7: mov    rdi,rbx
    0x2cd12ca: mov    rsi,r14
    0x2cd12cd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd12d2: mov    esi,0xfffffffe
    0x2cd12d7: mov    rdi,rbx
    0x2cd12da: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd12df: mov    rdi,rbx
    0x2cd12e2: mov    esi,ebp
    0x2cd12e4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd12e9: mov    rdi,rbx
    0x2cd12ec: mov    esi,ebp
    0x2cd12ee: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd12f3: mov    rdi,rbx
    0x2cd12f6: mov    esi,r15d
    0x2cd12f9: add    rsp,0x8
    0x2cd12fd: pop    rbx
    0x2cd12fe: pop    r14
    0x2cd1300: pop    r15
    0x2cd1302: pop    rbp
    0x2cd1303: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd1308: mov    rdi,rbx
    0x2cd130b: add    rsp,0x8
    0x2cd130f: pop    rbx
    0x2cd1310: pop    r14
    0x2cd1312: pop    r15
    0x2cd1314: pop    rbp
    0x2cd1315: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd10d0";
}
// XP2 pending 0x2cd0210
GameCore::Reporting::Notification::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd0210: push   rbp
    0x2cd0211: push   r15
    0x2cd0213: push   r14
    0x2cd0215: push   r13
    0x2cd0217: push   r12
    0x2cd0219: push   rbx
    0x2cd021a: push   rax
    0x2cd021b: mov    r14d,edx
    0x2cd021e: mov    ebp,esi
    0x2cd0220: mov    rbx,rdi
    0x2cd0223: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd0228: mov    r15d,eax
    0x2cd022b: call   1e385c0 <GameCore::Lua::INotificationInstance::GetTypeName()@plt>
    0x2cd0230: mov    rdi,rbx
    0x2cd0233: mov    esi,ebp
    0x2cd0235: mov    rdx,rax
    0x2cd0238: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd023d: test   al,al
    0x2cd023f: je     2cd028f
    0x2cd0241: mov    rdi,rbx
    0x2cd0244: mov    esi,ebp
    0x2cd0246: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd024b: mov    r13b,0x1
    0x2cd024e: cmp    eax,0x5
    0x2cd0251: jne    2cd02cf
    0x2cd0253: lea    rdx,[rip+0x2390b3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd025a: mov    rdi,rbx
    0x2cd025d: mov    esi,ebp
    0x2cd025f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd0264: mov    esi,0xffffffff
    0x2cd0269: mov    rdi,rbx
    0x2cd026c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd0271: cmp    eax,0x2
    0x2cd0274: jne    2cd02cf
    0x2cd0276: mov    esi,0xffffffff
    0x2cd027b: mov    rdi,rbx
    0x2cd027e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd0283: mov    r12,rax
    0x2cd0286: test   r12,r12
    0x2cd0289: sete   r13b
    0x2cd028d: jmp    2cd02d2
    0x2cd028f: mov    r13b,0x1
    0x2cd0292: xor    r12d,r12d
    0x2cd0295: test   r13b,r13b
    0x2cd0298: je     2cd02bd
    0x2cd029a: test   r14b,r14b
    0x2cd029d: je     2cd02bd
    0x2cd029f: cmp    ebp,0x1
    0x2cd02a2: jne    2cd02b5
    0x2cd02a4: lea    rsi,[rip+0x23906d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd02ab: xor    eax,eax
    0x2cd02ad: mov    rdi,rbx
    0x2cd02b0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd02b5: mov    rdi,rbx
    0x2cd02b8: call   1e6a050 <GameCore::Lua::INotificationInstance::HandleMissingInstance(lua_State*)@plt>
    0x2cd02bd: mov    rax,r12
    0x2cd02c0: add    rsp,0x8
    0x2cd02c4: pop    rbx
    0x2cd02c5: pop    r12
    0x2cd02c7: pop    r13
    0x2cd02c9: pop    r14
    0x2cd02cb: pop    r15
    0x2cd02cd: pop    rbp
    0x2cd02ce: ret
    0x2cd02cf: xor    r12d,r12d
    0x2cd02d2: mov    rdi,rbx
    0x2cd02d5: mov    esi,r15d
    0x2cd02d8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd02dd: test   r13b,r13b
    0x2cd02e0: jne    2cd029a
    0x2cd02e2: jmp    2cd02bd
    */
    throw "TODO: reconstruct 0x2cd0210";
}
// XP2 pending 0x2cd0200
void GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd0200: lea    rsi,[rip+0x2390ed]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd0207: xor    eax,eax
    0x2cd0209: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd0200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>
// XP2 pending 0x2cd3650
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::Push(lua_State * L, GameCore::Player::Cities * pkType) {
    /* XP2 assembly
    0x2cd3650: push   rbp
    0x2cd3651: push   r15
    0x2cd3653: push   r14
    0x2cd3655: push   rbx
    0x2cd3656: push   rax
    0x2cd3657: mov    r14,rsi
    0x2cd365a: mov    rbx,rdi
    0x2cd365d: test   r14,r14
    0x2cd3660: je     2cd3888
    0x2cd3666: call   1e94e90 <GameCore::Lua::IPlayerCities::GetTypeName()@plt>
    0x2cd366b: mov    rdi,rbx
    0x2cd366e: mov    rsi,rax
    0x2cd3671: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd3676: mov    esi,0xffffffff
    0x2cd367b: mov    rdi,rbx
    0x2cd367e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3683: test   eax,eax
    0x2cd3685: je     2cd376b
    0x2cd368b: mov    esi,0x1
    0x2cd3690: mov    rdi,rbx
    0x2cd3693: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3698: xor    esi,esi
    0x2cd369a: xor    edx,edx
    0x2cd369c: mov    rdi,rbx
    0x2cd369f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd36a4: lea    rsi,[rip+0x2363e8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd36ab: mov    rdi,rbx
    0x2cd36ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd36b3: xor    esi,esi
    0x2cd36b5: xor    edx,edx
    0x2cd36b7: mov    rdi,rbx
    0x2cd36ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd36bf: xor    esi,esi
    0x2cd36c1: xor    edx,edx
    0x2cd36c3: mov    rdi,rbx
    0x2cd36c6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd36cb: lea    rsi,[rip+0x2363cd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd36d2: mov    rdi,rbx
    0x2cd36d5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd36da: lea    rsi,[rip+0x29276d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd36e1: mov    rdi,rbx
    0x2cd36e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd36e9: mov    esi,0xfffffffd
    0x2cd36ee: mov    rdi,rbx
    0x2cd36f1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd36f6: mov    esi,0xfffffffe
    0x2cd36fb: mov    rdi,rbx
    0x2cd36fe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3703: mov    esi,0xfffffffd
    0x2cd3708: mov    rdi,rbx
    0x2cd370b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3710: lea    rsi,[rip+0x2a1f0d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd3717: mov    rdi,rbx
    0x2cd371a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd371f: call   1e94e90 <GameCore::Lua::IPlayerCities::GetTypeName()@plt>
    0x2cd3724: mov    rdi,rbx
    0x2cd3727: mov    rsi,rax
    0x2cd372a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd372f: mov    esi,0xfffffffd
    0x2cd3734: mov    rdi,rbx
    0x2cd3737: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd373c: mov    esi,0xffffffff
    0x2cd3741: mov    rdi,rbx
    0x2cd3744: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3749: call   1e94e90 <GameCore::Lua::IPlayerCities::GetTypeName()@plt>
    0x2cd374e: mov    rdi,rbx
    0x2cd3751: mov    rsi,rax
    0x2cd3754: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd3759: mov    rdi,rbx
    0x2cd375c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3761: mov    rdi,rbx
    0x2cd3764: mov    esi,eax
    0x2cd3766: call   1f8a620 <GameCore::Lua::IPlayerCities::PushMethods(lua_State*, int)@plt>
    0x2cd376b: mov    rdi,rbx
    0x2cd376e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3773: mov    r15d,eax
    0x2cd3776: lea    rsi,[rip+0x236316]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd377d: mov    rdi,rbx
    0x2cd3780: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3785: mov    esi,0xfffffffe
    0x2cd378a: mov    rdi,rbx
    0x2cd378d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3792: mov    rdi,rbx
    0x2cd3795: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd379a: mov    ebp,eax
    0x2cd379c: mov    rdi,rbx
    0x2cd379f: mov    rsi,r14
    0x2cd37a2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd37a7: mov    esi,0xfffffffe
    0x2cd37ac: mov    rdi,rbx
    0x2cd37af: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd37b4: mov    esi,0xffffffff
    0x2cd37b9: mov    rdi,rbx
    0x2cd37bc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd37c1: test   eax,eax
    0x2cd37c3: je     2cd3869
    0x2cd37c9: mov    esi,0x1
    0x2cd37ce: mov    rdi,rbx
    0x2cd37d1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd37d6: xor    esi,esi
    0x2cd37d8: mov    edx,0x1
    0x2cd37dd: mov    rdi,rbx
    0x2cd37e0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd37e5: mov    rdi,rbx
    0x2cd37e8: mov    rsi,r14
    0x2cd37eb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd37f0: lea    rdx,[rip+0x235b16]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd37f7: mov    esi,0xfffffffe
    0x2cd37fc: mov    rdi,rbx
    0x2cd37ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd3804: xor    esi,esi
    0x2cd3806: mov    edx,0x1
    0x2cd380b: mov    rdi,rbx
    0x2cd380e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3813: lea    rsi,[rip+0x23628c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd381a: mov    rdi,rbx
    0x2cd381d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3822: mov    rdi,rbx
    0x2cd3825: mov    esi,r15d
    0x2cd3828: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd382d: mov    esi,0xfffffffd
    0x2cd3832: mov    rdi,rbx
    0x2cd3835: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd383a: mov    esi,0xfffffffe
    0x2cd383f: mov    rdi,rbx
    0x2cd3842: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3847: mov    rdi,rbx
    0x2cd384a: mov    rsi,r14
    0x2cd384d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3852: mov    esi,0xfffffffe
    0x2cd3857: mov    rdi,rbx
    0x2cd385a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd385f: mov    rdi,rbx
    0x2cd3862: mov    esi,ebp
    0x2cd3864: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3869: mov    rdi,rbx
    0x2cd386c: mov    esi,ebp
    0x2cd386e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3873: mov    rdi,rbx
    0x2cd3876: mov    esi,r15d
    0x2cd3879: add    rsp,0x8
    0x2cd387d: pop    rbx
    0x2cd387e: pop    r14
    0x2cd3880: pop    r15
    0x2cd3882: pop    rbp
    0x2cd3883: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3888: mov    rdi,rbx
    0x2cd388b: add    rsp,0x8
    0x2cd388f: pop    rbx
    0x2cd3890: pop    r14
    0x2cd3892: pop    r15
    0x2cd3894: pop    rbp
    0x2cd3895: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd3650";
}
// XP2 pending 0x2cd68f0
GameCore::Player::Cities * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd68f0: push   rbp
    0x2cd68f1: push   r15
    0x2cd68f3: push   r14
    0x2cd68f5: push   r13
    0x2cd68f7: push   r12
    0x2cd68f9: push   rbx
    0x2cd68fa: push   rax
    0x2cd68fb: mov    r14d,edx
    0x2cd68fe: mov    ebp,esi
    0x2cd6900: mov    rbx,rdi
    0x2cd6903: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd6908: mov    r15d,eax
    0x2cd690b: call   1e94e90 <GameCore::Lua::IPlayerCities::GetTypeName()@plt>
    0x2cd6910: mov    rdi,rbx
    0x2cd6913: mov    esi,ebp
    0x2cd6915: mov    rdx,rax
    0x2cd6918: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd691d: test   al,al
    0x2cd691f: je     2cd696f
    0x2cd6921: mov    rdi,rbx
    0x2cd6924: mov    esi,ebp
    0x2cd6926: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd692b: mov    r13b,0x1
    0x2cd692e: cmp    eax,0x5
    0x2cd6931: jne    2cd69af
    0x2cd6933: lea    rdx,[rip+0x2329d3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd693a: mov    rdi,rbx
    0x2cd693d: mov    esi,ebp
    0x2cd693f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd6944: mov    esi,0xffffffff
    0x2cd6949: mov    rdi,rbx
    0x2cd694c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd6951: cmp    eax,0x2
    0x2cd6954: jne    2cd69af
    0x2cd6956: mov    esi,0xffffffff
    0x2cd695b: mov    rdi,rbx
    0x2cd695e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd6963: mov    r12,rax
    0x2cd6966: test   r12,r12
    0x2cd6969: sete   r13b
    0x2cd696d: jmp    2cd69b2
    0x2cd696f: mov    r13b,0x1
    0x2cd6972: xor    r12d,r12d
    0x2cd6975: test   r13b,r13b
    0x2cd6978: je     2cd699d
    0x2cd697a: test   r14b,r14b
    0x2cd697d: je     2cd699d
    0x2cd697f: cmp    ebp,0x1
    0x2cd6982: jne    2cd6995
    0x2cd6984: lea    rsi,[rip+0x23298d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd698b: xor    eax,eax
    0x2cd698d: mov    rdi,rbx
    0x2cd6990: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd6995: mov    rdi,rbx
    0x2cd6998: call   1ed1cf0 <GameCore::Lua::IPlayerCities::HandleMissingInstance(lua_State*)@plt>
    0x2cd699d: mov    rax,r12
    0x2cd69a0: add    rsp,0x8
    0x2cd69a4: pop    rbx
    0x2cd69a5: pop    r12
    0x2cd69a7: pop    r13
    0x2cd69a9: pop    r14
    0x2cd69ab: pop    r15
    0x2cd69ad: pop    rbp
    0x2cd69ae: ret
    0x2cd69af: xor    r12d,r12d
    0x2cd69b2: mov    rdi,rbx
    0x2cd69b5: mov    esi,r15d
    0x2cd69b8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd69bd: test   r13b,r13b
    0x2cd69c0: jne    2cd697a
    0x2cd69c2: jmp    2cd699d
    */
    throw "TODO: reconstruct 0x2cd68f0";
}
// XP2 pending 0x2cd68e0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd68e0: lea    rsi,[rip+0x232a0d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd68e7: xor    eax,eax
    0x2cd68e9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd68e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>
// XP2 pending 0x2cd6f80
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::Push(lua_State * L, GameCore::Configuration::Player::Instance * pkType) {
    /* XP2 assembly
    0x2cd6f80: push   rbp
    0x2cd6f81: push   r15
    0x2cd6f83: push   r14
    0x2cd6f85: push   rbx
    0x2cd6f86: push   rax
    0x2cd6f87: mov    r14,rsi
    0x2cd6f8a: mov    rbx,rdi
    0x2cd6f8d: test   r14,r14
    0x2cd6f90: je     2cd71b8
    0x2cd6f96: call   1e80d50 <GameCore::Lua::IPlayerConfiguration::GetTypeName()@plt>
    0x2cd6f9b: mov    rdi,rbx
    0x2cd6f9e: mov    rsi,rax
    0x2cd6fa1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd6fa6: mov    esi,0xffffffff
    0x2cd6fab: mov    rdi,rbx
    0x2cd6fae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd6fb3: test   eax,eax
    0x2cd6fb5: je     2cd709b
    0x2cd6fbb: mov    esi,0x1
    0x2cd6fc0: mov    rdi,rbx
    0x2cd6fc3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd6fc8: xor    esi,esi
    0x2cd6fca: xor    edx,edx
    0x2cd6fcc: mov    rdi,rbx
    0x2cd6fcf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6fd4: lea    rsi,[rip+0x232ab8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd6fdb: mov    rdi,rbx
    0x2cd6fde: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd6fe3: xor    esi,esi
    0x2cd6fe5: xor    edx,edx
    0x2cd6fe7: mov    rdi,rbx
    0x2cd6fea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6fef: xor    esi,esi
    0x2cd6ff1: xor    edx,edx
    0x2cd6ff3: mov    rdi,rbx
    0x2cd6ff6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6ffb: lea    rsi,[rip+0x232a9d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd7002: mov    rdi,rbx
    0x2cd7005: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd700a: lea    rsi,[rip+0x28ee3d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd7011: mov    rdi,rbx
    0x2cd7014: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd7019: mov    esi,0xfffffffd
    0x2cd701e: mov    rdi,rbx
    0x2cd7021: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd7026: mov    esi,0xfffffffe
    0x2cd702b: mov    rdi,rbx
    0x2cd702e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd7033: mov    esi,0xfffffffd
    0x2cd7038: mov    rdi,rbx
    0x2cd703b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd7040: lea    rsi,[rip+0x29e5dd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd7047: mov    rdi,rbx
    0x2cd704a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd704f: call   1e80d50 <GameCore::Lua::IPlayerConfiguration::GetTypeName()@plt>
    0x2cd7054: mov    rdi,rbx
    0x2cd7057: mov    rsi,rax
    0x2cd705a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd705f: mov    esi,0xfffffffd
    0x2cd7064: mov    rdi,rbx
    0x2cd7067: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd706c: mov    esi,0xffffffff
    0x2cd7071: mov    rdi,rbx
    0x2cd7074: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd7079: call   1e80d50 <GameCore::Lua::IPlayerConfiguration::GetTypeName()@plt>
    0x2cd707e: mov    rdi,rbx
    0x2cd7081: mov    rsi,rax
    0x2cd7084: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd7089: mov    rdi,rbx
    0x2cd708c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd7091: mov    rdi,rbx
    0x2cd7094: mov    esi,eax
    0x2cd7096: call   1f5f200 <GameCore::Lua::IPlayerConfiguration::PushMethods(lua_State*, int)@plt>
    0x2cd709b: mov    rdi,rbx
    0x2cd709e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd70a3: mov    r15d,eax
    0x2cd70a6: lea    rsi,[rip+0x2329e6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd70ad: mov    rdi,rbx
    0x2cd70b0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd70b5: mov    esi,0xfffffffe
    0x2cd70ba: mov    rdi,rbx
    0x2cd70bd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd70c2: mov    rdi,rbx
    0x2cd70c5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd70ca: mov    ebp,eax
    0x2cd70cc: mov    rdi,rbx
    0x2cd70cf: mov    rsi,r14
    0x2cd70d2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd70d7: mov    esi,0xfffffffe
    0x2cd70dc: mov    rdi,rbx
    0x2cd70df: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd70e4: mov    esi,0xffffffff
    0x2cd70e9: mov    rdi,rbx
    0x2cd70ec: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd70f1: test   eax,eax
    0x2cd70f3: je     2cd7199
    0x2cd70f9: mov    esi,0x1
    0x2cd70fe: mov    rdi,rbx
    0x2cd7101: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd7106: xor    esi,esi
    0x2cd7108: mov    edx,0x1
    0x2cd710d: mov    rdi,rbx
    0x2cd7110: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd7115: mov    rdi,rbx
    0x2cd7118: mov    rsi,r14
    0x2cd711b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd7120: lea    rdx,[rip+0x2321e6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd7127: mov    esi,0xfffffffe
    0x2cd712c: mov    rdi,rbx
    0x2cd712f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7134: xor    esi,esi
    0x2cd7136: mov    edx,0x1
    0x2cd713b: mov    rdi,rbx
    0x2cd713e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd7143: lea    rsi,[rip+0x23295c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd714a: mov    rdi,rbx
    0x2cd714d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd7152: mov    rdi,rbx
    0x2cd7155: mov    esi,r15d
    0x2cd7158: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd715d: mov    esi,0xfffffffd
    0x2cd7162: mov    rdi,rbx
    0x2cd7165: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd716a: mov    esi,0xfffffffe
    0x2cd716f: mov    rdi,rbx
    0x2cd7172: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd7177: mov    rdi,rbx
    0x2cd717a: mov    rsi,r14
    0x2cd717d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd7182: mov    esi,0xfffffffe
    0x2cd7187: mov    rdi,rbx
    0x2cd718a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd718f: mov    rdi,rbx
    0x2cd7192: mov    esi,ebp
    0x2cd7194: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd7199: mov    rdi,rbx
    0x2cd719c: mov    esi,ebp
    0x2cd719e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd71a3: mov    rdi,rbx
    0x2cd71a6: mov    esi,r15d
    0x2cd71a9: add    rsp,0x8
    0x2cd71ad: pop    rbx
    0x2cd71ae: pop    r14
    0x2cd71b0: pop    r15
    0x2cd71b2: pop    rbp
    0x2cd71b3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd71b8: mov    rdi,rbx
    0x2cd71bb: add    rsp,0x8
    0x2cd71bf: pop    rbx
    0x2cd71c0: pop    r14
    0x2cd71c2: pop    r15
    0x2cd71c4: pop    rbp
    0x2cd71c5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f80";
}
// XP2 pending 0x2cd71d0
GameCore::Configuration::Player::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd71d0: push   rbp
    0x2cd71d1: push   r15
    0x2cd71d3: push   r14
    0x2cd71d5: push   r13
    0x2cd71d7: push   r12
    0x2cd71d9: push   rbx
    0x2cd71da: push   rax
    0x2cd71db: mov    r14d,edx
    0x2cd71de: mov    ebp,esi
    0x2cd71e0: mov    rbx,rdi
    0x2cd71e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd71e8: mov    r15d,eax
    0x2cd71eb: call   1e80d50 <GameCore::Lua::IPlayerConfiguration::GetTypeName()@plt>
    0x2cd71f0: mov    rdi,rbx
    0x2cd71f3: mov    esi,ebp
    0x2cd71f5: mov    rdx,rax
    0x2cd71f8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd71fd: test   al,al
    0x2cd71ff: je     2cd724f
    0x2cd7201: mov    rdi,rbx
    0x2cd7204: mov    esi,ebp
    0x2cd7206: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd720b: mov    r13b,0x1
    0x2cd720e: cmp    eax,0x5
    0x2cd7211: jne    2cd728f
    0x2cd7213: lea    rdx,[rip+0x2320f3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd721a: mov    rdi,rbx
    0x2cd721d: mov    esi,ebp
    0x2cd721f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd7224: mov    esi,0xffffffff
    0x2cd7229: mov    rdi,rbx
    0x2cd722c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd7231: cmp    eax,0x2
    0x2cd7234: jne    2cd728f
    0x2cd7236: mov    esi,0xffffffff
    0x2cd723b: mov    rdi,rbx
    0x2cd723e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd7243: mov    r12,rax
    0x2cd7246: test   r12,r12
    0x2cd7249: sete   r13b
    0x2cd724d: jmp    2cd7292
    0x2cd724f: mov    r13b,0x1
    0x2cd7252: xor    r12d,r12d
    0x2cd7255: test   r13b,r13b
    0x2cd7258: je     2cd727d
    0x2cd725a: test   r14b,r14b
    0x2cd725d: je     2cd727d
    0x2cd725f: cmp    ebp,0x1
    0x2cd7262: jne    2cd7275
    0x2cd7264: lea    rsi,[rip+0x2320ad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd726b: xor    eax,eax
    0x2cd726d: mov    rdi,rbx
    0x2cd7270: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd7275: mov    rdi,rbx
    0x2cd7278: call   1f87e70 <GameCore::Lua::IPlayerConfiguration::HandleMissingInstance(lua_State*)@plt>
    0x2cd727d: mov    rax,r12
    0x2cd7280: add    rsp,0x8
    0x2cd7284: pop    rbx
    0x2cd7285: pop    r12
    0x2cd7287: pop    r13
    0x2cd7289: pop    r14
    0x2cd728b: pop    r15
    0x2cd728d: pop    rbp
    0x2cd728e: ret
    0x2cd728f: xor    r12d,r12d
    0x2cd7292: mov    rdi,rbx
    0x2cd7295: mov    esi,r15d
    0x2cd7298: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd729d: test   r13b,r13b
    0x2cd72a0: jne    2cd725a
    0x2cd72a2: jmp    2cd727d
    */
    throw "TODO: reconstruct 0x2cd71d0";
}
// XP2 pending 0x2cd7380
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cd7380: mov    eax,0x2
    0x2cd7385: ret
    */
    throw "TODO: reconstruct 0x2cd7380";
}
// XP2 pending 0x2cd6f70
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd6f70: lea    rsi,[rip+0x23237d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd6f77: xor    eax,eax
    0x2cd6f79: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>
// XP2 pending 0x2cd5770
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::Push(lua_State * L, GameCore::Player::Eras * pkType) {
    /* XP2 assembly
    0x2cd5770: push   rbp
    0x2cd5771: push   r15
    0x2cd5773: push   r14
    0x2cd5775: push   rbx
    0x2cd5776: push   rax
    0x2cd5777: mov    r14,rsi
    0x2cd577a: mov    rbx,rdi
    0x2cd577d: test   r14,r14
    0x2cd5780: je     2cd59a8
    0x2cd5786: call   1f84d40 <GameCore::Lua::IPlayerEras::GetTypeName()@plt>
    0x2cd578b: mov    rdi,rbx
    0x2cd578e: mov    rsi,rax
    0x2cd5791: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd5796: mov    esi,0xffffffff
    0x2cd579b: mov    rdi,rbx
    0x2cd579e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd57a3: test   eax,eax
    0x2cd57a5: je     2cd588b
    0x2cd57ab: mov    esi,0x1
    0x2cd57b0: mov    rdi,rbx
    0x2cd57b3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd57b8: xor    esi,esi
    0x2cd57ba: xor    edx,edx
    0x2cd57bc: mov    rdi,rbx
    0x2cd57bf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd57c4: lea    rsi,[rip+0x2342c8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd57cb: mov    rdi,rbx
    0x2cd57ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd57d3: xor    esi,esi
    0x2cd57d5: xor    edx,edx
    0x2cd57d7: mov    rdi,rbx
    0x2cd57da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd57df: xor    esi,esi
    0x2cd57e1: xor    edx,edx
    0x2cd57e3: mov    rdi,rbx
    0x2cd57e6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd57eb: lea    rsi,[rip+0x2342ad]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd57f2: mov    rdi,rbx
    0x2cd57f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd57fa: lea    rsi,[rip+0x29064d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd5801: mov    rdi,rbx
    0x2cd5804: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5809: mov    esi,0xfffffffd
    0x2cd580e: mov    rdi,rbx
    0x2cd5811: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5816: mov    esi,0xfffffffe
    0x2cd581b: mov    rdi,rbx
    0x2cd581e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5823: mov    esi,0xfffffffd
    0x2cd5828: mov    rdi,rbx
    0x2cd582b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5830: lea    rsi,[rip+0x29fded]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd5837: mov    rdi,rbx
    0x2cd583a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd583f: call   1f84d40 <GameCore::Lua::IPlayerEras::GetTypeName()@plt>
    0x2cd5844: mov    rdi,rbx
    0x2cd5847: mov    rsi,rax
    0x2cd584a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd584f: mov    esi,0xfffffffd
    0x2cd5854: mov    rdi,rbx
    0x2cd5857: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd585c: mov    esi,0xffffffff
    0x2cd5861: mov    rdi,rbx
    0x2cd5864: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5869: call   1f84d40 <GameCore::Lua::IPlayerEras::GetTypeName()@plt>
    0x2cd586e: mov    rdi,rbx
    0x2cd5871: mov    rsi,rax
    0x2cd5874: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd5879: mov    rdi,rbx
    0x2cd587c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5881: mov    rdi,rbx
    0x2cd5884: mov    esi,eax
    0x2cd5886: call   1e11460 <GameCore::Lua::IPlayerEras::PushMethods(lua_State*, int)@plt>
    0x2cd588b: mov    rdi,rbx
    0x2cd588e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5893: mov    r15d,eax
    0x2cd5896: lea    rsi,[rip+0x2341f6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd589d: mov    rdi,rbx
    0x2cd58a0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd58a5: mov    esi,0xfffffffe
    0x2cd58aa: mov    rdi,rbx
    0x2cd58ad: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd58b2: mov    rdi,rbx
    0x2cd58b5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd58ba: mov    ebp,eax
    0x2cd58bc: mov    rdi,rbx
    0x2cd58bf: mov    rsi,r14
    0x2cd58c2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd58c7: mov    esi,0xfffffffe
    0x2cd58cc: mov    rdi,rbx
    0x2cd58cf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd58d4: mov    esi,0xffffffff
    0x2cd58d9: mov    rdi,rbx
    0x2cd58dc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd58e1: test   eax,eax
    0x2cd58e3: je     2cd5989
    0x2cd58e9: mov    esi,0x1
    0x2cd58ee: mov    rdi,rbx
    0x2cd58f1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd58f6: xor    esi,esi
    0x2cd58f8: mov    edx,0x1
    0x2cd58fd: mov    rdi,rbx
    0x2cd5900: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5905: mov    rdi,rbx
    0x2cd5908: mov    rsi,r14
    0x2cd590b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5910: lea    rdx,[rip+0x2339f6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd5917: mov    esi,0xfffffffe
    0x2cd591c: mov    rdi,rbx
    0x2cd591f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd5924: xor    esi,esi
    0x2cd5926: mov    edx,0x1
    0x2cd592b: mov    rdi,rbx
    0x2cd592e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5933: lea    rsi,[rip+0x23416c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd593a: mov    rdi,rbx
    0x2cd593d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5942: mov    rdi,rbx
    0x2cd5945: mov    esi,r15d
    0x2cd5948: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd594d: mov    esi,0xfffffffd
    0x2cd5952: mov    rdi,rbx
    0x2cd5955: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd595a: mov    esi,0xfffffffe
    0x2cd595f: mov    rdi,rbx
    0x2cd5962: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5967: mov    rdi,rbx
    0x2cd596a: mov    rsi,r14
    0x2cd596d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5972: mov    esi,0xfffffffe
    0x2cd5977: mov    rdi,rbx
    0x2cd597a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd597f: mov    rdi,rbx
    0x2cd5982: mov    esi,ebp
    0x2cd5984: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5989: mov    rdi,rbx
    0x2cd598c: mov    esi,ebp
    0x2cd598e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5993: mov    rdi,rbx
    0x2cd5996: mov    esi,r15d
    0x2cd5999: add    rsp,0x8
    0x2cd599d: pop    rbx
    0x2cd599e: pop    r14
    0x2cd59a0: pop    r15
    0x2cd59a2: pop    rbp
    0x2cd59a3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd59a8: mov    rdi,rbx
    0x2cd59ab: add    rsp,0x8
    0x2cd59af: pop    rbx
    0x2cd59b0: pop    r14
    0x2cd59b2: pop    r15
    0x2cd59b4: pop    rbp
    0x2cd59b5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd5770";
}
// XP2 pending 0x2cd9c60
GameCore::Player::Eras * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cd9c60: push   rbp
    0x2cd9c61: push   r15
    0x2cd9c63: push   r14
    0x2cd9c65: push   r13
    0x2cd9c67: push   r12
    0x2cd9c69: push   rbx
    0x2cd9c6a: push   rax
    0x2cd9c6b: mov    r14d,edx
    0x2cd9c6e: mov    ebp,esi
    0x2cd9c70: mov    rbx,rdi
    0x2cd9c73: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd9c78: mov    r15d,eax
    0x2cd9c7b: call   1f84d40 <GameCore::Lua::IPlayerEras::GetTypeName()@plt>
    0x2cd9c80: mov    rdi,rbx
    0x2cd9c83: mov    esi,ebp
    0x2cd9c85: mov    rdx,rax
    0x2cd9c88: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd9c8d: test   al,al
    0x2cd9c8f: je     2cd9cdf
    0x2cd9c91: mov    rdi,rbx
    0x2cd9c94: mov    esi,ebp
    0x2cd9c96: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9c9b: mov    r13b,0x1
    0x2cd9c9e: cmp    eax,0x5
    0x2cd9ca1: jne    2cd9d1f
    0x2cd9ca3: lea    rdx,[rip+0x22f663]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd9caa: mov    rdi,rbx
    0x2cd9cad: mov    esi,ebp
    0x2cd9caf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cd9cb4: mov    esi,0xffffffff
    0x2cd9cb9: mov    rdi,rbx
    0x2cd9cbc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cd9cc1: cmp    eax,0x2
    0x2cd9cc4: jne    2cd9d1f
    0x2cd9cc6: mov    esi,0xffffffff
    0x2cd9ccb: mov    rdi,rbx
    0x2cd9cce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cd9cd3: mov    r12,rax
    0x2cd9cd6: test   r12,r12
    0x2cd9cd9: sete   r13b
    0x2cd9cdd: jmp    2cd9d22
    0x2cd9cdf: mov    r13b,0x1
    0x2cd9ce2: xor    r12d,r12d
    0x2cd9ce5: test   r13b,r13b
    0x2cd9ce8: je     2cd9d0d
    0x2cd9cea: test   r14b,r14b
    0x2cd9ced: je     2cd9d0d
    0x2cd9cef: cmp    ebp,0x1
    0x2cd9cf2: jne    2cd9d05
    0x2cd9cf4: lea    rsi,[rip+0x22f61d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cd9cfb: xor    eax,eax
    0x2cd9cfd: mov    rdi,rbx
    0x2cd9d00: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cd9d05: mov    rdi,rbx
    0x2cd9d08: call   1eaab70 <GameCore::Lua::IPlayerEras::HandleMissingInstance(lua_State*)@plt>
    0x2cd9d0d: mov    rax,r12
    0x2cd9d10: add    rsp,0x8
    0x2cd9d14: pop    rbx
    0x2cd9d15: pop    r12
    0x2cd9d17: pop    r13
    0x2cd9d19: pop    r14
    0x2cd9d1b: pop    r15
    0x2cd9d1d: pop    rbp
    0x2cd9d1e: ret
    0x2cd9d1f: xor    r12d,r12d
    0x2cd9d22: mov    rdi,rbx
    0x2cd9d25: mov    esi,r15d
    0x2cd9d28: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cd9d2d: test   r13b,r13b
    0x2cd9d30: jne    2cd9cea
    0x2cd9d32: jmp    2cd9d0d
    */
    throw "TODO: reconstruct 0x2cd9c60";
}
// XP2 pending 0x2cd9c50
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd9c50: lea    rsi,[rip+0x22f69d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cd9c57: xor    eax,eax
    0x2cd9c59: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cd9c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>
// XP2 pending 0x2cd52d0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::Push(lua_State * L, GameCore::Player::GreatPeoplePoints * pkType) {
    /* XP2 assembly
    0x2cd52d0: push   rbp
    0x2cd52d1: push   r15
    0x2cd52d3: push   r14
    0x2cd52d5: push   rbx
    0x2cd52d6: push   rax
    0x2cd52d7: mov    r14,rsi
    0x2cd52da: mov    rbx,rdi
    0x2cd52dd: test   r14,r14
    0x2cd52e0: je     2cd5508
    0x2cd52e6: call   1f9af50 <GameCore::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x2cd52eb: mov    rdi,rbx
    0x2cd52ee: mov    rsi,rax
    0x2cd52f1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd52f6: mov    esi,0xffffffff
    0x2cd52fb: mov    rdi,rbx
    0x2cd52fe: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5303: test   eax,eax
    0x2cd5305: je     2cd53eb
    0x2cd530b: mov    esi,0x1
    0x2cd5310: mov    rdi,rbx
    0x2cd5313: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5318: xor    esi,esi
    0x2cd531a: xor    edx,edx
    0x2cd531c: mov    rdi,rbx
    0x2cd531f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5324: lea    rsi,[rip+0x234768]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd532b: mov    rdi,rbx
    0x2cd532e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5333: xor    esi,esi
    0x2cd5335: xor    edx,edx
    0x2cd5337: mov    rdi,rbx
    0x2cd533a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd533f: xor    esi,esi
    0x2cd5341: xor    edx,edx
    0x2cd5343: mov    rdi,rbx
    0x2cd5346: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd534b: lea    rsi,[rip+0x23474d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd5352: mov    rdi,rbx
    0x2cd5355: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd535a: lea    rsi,[rip+0x290aed]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd5361: mov    rdi,rbx
    0x2cd5364: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5369: mov    esi,0xfffffffd
    0x2cd536e: mov    rdi,rbx
    0x2cd5371: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5376: mov    esi,0xfffffffe
    0x2cd537b: mov    rdi,rbx
    0x2cd537e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5383: mov    esi,0xfffffffd
    0x2cd5388: mov    rdi,rbx
    0x2cd538b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5390: lea    rsi,[rip+0x2a028d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd5397: mov    rdi,rbx
    0x2cd539a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd539f: call   1f9af50 <GameCore::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x2cd53a4: mov    rdi,rbx
    0x2cd53a7: mov    rsi,rax
    0x2cd53aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd53af: mov    esi,0xfffffffd
    0x2cd53b4: mov    rdi,rbx
    0x2cd53b7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd53bc: mov    esi,0xffffffff
    0x2cd53c1: mov    rdi,rbx
    0x2cd53c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd53c9: call   1f9af50 <GameCore::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x2cd53ce: mov    rdi,rbx
    0x2cd53d1: mov    rsi,rax
    0x2cd53d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd53d9: mov    rdi,rbx
    0x2cd53dc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd53e1: mov    rdi,rbx
    0x2cd53e4: mov    esi,eax
    0x2cd53e6: call   1efbcb0 <GameCore::Lua::IPlayerGreatPeoplePoints::PushMethods(lua_State*, int)@plt>
    0x2cd53eb: mov    rdi,rbx
    0x2cd53ee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd53f3: mov    r15d,eax
    0x2cd53f6: lea    rsi,[rip+0x234696]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd53fd: mov    rdi,rbx
    0x2cd5400: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5405: mov    esi,0xfffffffe
    0x2cd540a: mov    rdi,rbx
    0x2cd540d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5412: mov    rdi,rbx
    0x2cd5415: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd541a: mov    ebp,eax
    0x2cd541c: mov    rdi,rbx
    0x2cd541f: mov    rsi,r14
    0x2cd5422: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5427: mov    esi,0xfffffffe
    0x2cd542c: mov    rdi,rbx
    0x2cd542f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5434: mov    esi,0xffffffff
    0x2cd5439: mov    rdi,rbx
    0x2cd543c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5441: test   eax,eax
    0x2cd5443: je     2cd54e9
    0x2cd5449: mov    esi,0x1
    0x2cd544e: mov    rdi,rbx
    0x2cd5451: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5456: xor    esi,esi
    0x2cd5458: mov    edx,0x1
    0x2cd545d: mov    rdi,rbx
    0x2cd5460: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5465: mov    rdi,rbx
    0x2cd5468: mov    rsi,r14
    0x2cd546b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5470: lea    rdx,[rip+0x233e96]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd5477: mov    esi,0xfffffffe
    0x2cd547c: mov    rdi,rbx
    0x2cd547f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd5484: xor    esi,esi
    0x2cd5486: mov    edx,0x1
    0x2cd548b: mov    rdi,rbx
    0x2cd548e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5493: lea    rsi,[rip+0x23460c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd549a: mov    rdi,rbx
    0x2cd549d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd54a2: mov    rdi,rbx
    0x2cd54a5: mov    esi,r15d
    0x2cd54a8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd54ad: mov    esi,0xfffffffd
    0x2cd54b2: mov    rdi,rbx
    0x2cd54b5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd54ba: mov    esi,0xfffffffe
    0x2cd54bf: mov    rdi,rbx
    0x2cd54c2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd54c7: mov    rdi,rbx
    0x2cd54ca: mov    rsi,r14
    0x2cd54cd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd54d2: mov    esi,0xfffffffe
    0x2cd54d7: mov    rdi,rbx
    0x2cd54da: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd54df: mov    rdi,rbx
    0x2cd54e2: mov    esi,ebp
    0x2cd54e4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd54e9: mov    rdi,rbx
    0x2cd54ec: mov    esi,ebp
    0x2cd54ee: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd54f3: mov    rdi,rbx
    0x2cd54f6: mov    esi,r15d
    0x2cd54f9: add    rsp,0x8
    0x2cd54fd: pop    rbx
    0x2cd54fe: pop    r14
    0x2cd5500: pop    r15
    0x2cd5502: pop    rbp
    0x2cd5503: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5508: mov    rdi,rbx
    0x2cd550b: add    rsp,0x8
    0x2cd550f: pop    rbx
    0x2cd5510: pop    r14
    0x2cd5512: pop    r15
    0x2cd5514: pop    rbp
    0x2cd5515: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd52d0";
}
// XP2 pending 0x2cda2c0
GameCore::Player::GreatPeoplePoints * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cda2c0: push   rbp
    0x2cda2c1: push   r15
    0x2cda2c3: push   r14
    0x2cda2c5: push   r13
    0x2cda2c7: push   r12
    0x2cda2c9: push   rbx
    0x2cda2ca: push   rax
    0x2cda2cb: mov    r14d,edx
    0x2cda2ce: mov    ebp,esi
    0x2cda2d0: mov    rbx,rdi
    0x2cda2d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cda2d8: mov    r15d,eax
    0x2cda2db: call   1f9af50 <GameCore::Lua::IPlayerGreatPeoplePoints::GetTypeName()@plt>
    0x2cda2e0: mov    rdi,rbx
    0x2cda2e3: mov    esi,ebp
    0x2cda2e5: mov    rdx,rax
    0x2cda2e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cda2ed: test   al,al
    0x2cda2ef: je     2cda33f
    0x2cda2f1: mov    rdi,rbx
    0x2cda2f4: mov    esi,ebp
    0x2cda2f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cda2fb: mov    r13b,0x1
    0x2cda2fe: cmp    eax,0x5
    0x2cda301: jne    2cda37f
    0x2cda303: lea    rdx,[rip+0x22f003]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cda30a: mov    rdi,rbx
    0x2cda30d: mov    esi,ebp
    0x2cda30f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cda314: mov    esi,0xffffffff
    0x2cda319: mov    rdi,rbx
    0x2cda31c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cda321: cmp    eax,0x2
    0x2cda324: jne    2cda37f
    0x2cda326: mov    esi,0xffffffff
    0x2cda32b: mov    rdi,rbx
    0x2cda32e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cda333: mov    r12,rax
    0x2cda336: test   r12,r12
    0x2cda339: sete   r13b
    0x2cda33d: jmp    2cda382
    0x2cda33f: mov    r13b,0x1
    0x2cda342: xor    r12d,r12d
    0x2cda345: test   r13b,r13b
    0x2cda348: je     2cda36d
    0x2cda34a: test   r14b,r14b
    0x2cda34d: je     2cda36d
    0x2cda34f: cmp    ebp,0x1
    0x2cda352: jne    2cda365
    0x2cda354: lea    rsi,[rip+0x22efbd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cda35b: xor    eax,eax
    0x2cda35d: mov    rdi,rbx
    0x2cda360: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cda365: mov    rdi,rbx
    0x2cda368: call   1e29ef0 <GameCore::Lua::IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State*)@plt>
    0x2cda36d: mov    rax,r12
    0x2cda370: add    rsp,0x8
    0x2cda374: pop    rbx
    0x2cda375: pop    r12
    0x2cda377: pop    r13
    0x2cda379: pop    r14
    0x2cda37b: pop    r15
    0x2cda37d: pop    rbp
    0x2cda37e: ret
    0x2cda37f: xor    r12d,r12d
    0x2cda382: mov    rdi,rbx
    0x2cda385: mov    esi,r15d
    0x2cda388: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cda38d: test   r13b,r13b
    0x2cda390: jne    2cda34a
    0x2cda392: jmp    2cda36d
    */
    throw "TODO: reconstruct 0x2cda2c0";
}
// XP2 pending 0x2cda420
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cda420: mov    eax,0x2
    0x2cda425: ret
    */
    throw "TODO: reconstruct 0x2cda420";
}
// XP2 pending 0x2cda2b0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cda2b0: lea    rsi,[rip+0x22f03d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cda2b7: xor    eax,eax
    0x2cda2b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cda2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>
// XP2 pending 0x2cd5520
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::Push(lua_State * L, GameCore::Player::Influence * pkType) {
    /* XP2 assembly
    0x2cd5520: push   rbp
    0x2cd5521: push   r15
    0x2cd5523: push   r14
    0x2cd5525: push   rbx
    0x2cd5526: push   rax
    0x2cd5527: mov    r14,rsi
    0x2cd552a: mov    rbx,rdi
    0x2cd552d: test   r14,r14
    0x2cd5530: je     2cd5758
    0x2cd5536: call   1e971b0 <GameCore::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x2cd553b: mov    rdi,rbx
    0x2cd553e: mov    rsi,rax
    0x2cd5541: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd5546: mov    esi,0xffffffff
    0x2cd554b: mov    rdi,rbx
    0x2cd554e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5553: test   eax,eax
    0x2cd5555: je     2cd563b
    0x2cd555b: mov    esi,0x1
    0x2cd5560: mov    rdi,rbx
    0x2cd5563: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd5568: xor    esi,esi
    0x2cd556a: xor    edx,edx
    0x2cd556c: mov    rdi,rbx
    0x2cd556f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd5574: lea    rsi,[rip+0x234518]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd557b: mov    rdi,rbx
    0x2cd557e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5583: xor    esi,esi
    0x2cd5585: xor    edx,edx
    0x2cd5587: mov    rdi,rbx
    0x2cd558a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd558f: xor    esi,esi
    0x2cd5591: xor    edx,edx
    0x2cd5593: mov    rdi,rbx
    0x2cd5596: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd559b: lea    rsi,[rip+0x2344fd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd55a2: mov    rdi,rbx
    0x2cd55a5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd55aa: lea    rsi,[rip+0x29089d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd55b1: mov    rdi,rbx
    0x2cd55b4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd55b9: mov    esi,0xfffffffd
    0x2cd55be: mov    rdi,rbx
    0x2cd55c1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd55c6: mov    esi,0xfffffffe
    0x2cd55cb: mov    rdi,rbx
    0x2cd55ce: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd55d3: mov    esi,0xfffffffd
    0x2cd55d8: mov    rdi,rbx
    0x2cd55db: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd55e0: lea    rsi,[rip+0x2a003d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd55e7: mov    rdi,rbx
    0x2cd55ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd55ef: call   1e971b0 <GameCore::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x2cd55f4: mov    rdi,rbx
    0x2cd55f7: mov    rsi,rax
    0x2cd55fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd55ff: mov    esi,0xfffffffd
    0x2cd5604: mov    rdi,rbx
    0x2cd5607: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd560c: mov    esi,0xffffffff
    0x2cd5611: mov    rdi,rbx
    0x2cd5614: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd5619: call   1e971b0 <GameCore::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x2cd561e: mov    rdi,rbx
    0x2cd5621: mov    rsi,rax
    0x2cd5624: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd5629: mov    rdi,rbx
    0x2cd562c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5631: mov    rdi,rbx
    0x2cd5634: mov    esi,eax
    0x2cd5636: call   1f08120 <GameCore::Lua::IPlayerInfluence::PushMethods(lua_State*, int)@plt>
    0x2cd563b: mov    rdi,rbx
    0x2cd563e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd5643: mov    r15d,eax
    0x2cd5646: lea    rsi,[rip+0x234446]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd564d: mov    rdi,rbx
    0x2cd5650: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd5655: mov    esi,0xfffffffe
    0x2cd565a: mov    rdi,rbx
    0x2cd565d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5662: mov    rdi,rbx
    0x2cd5665: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd566a: mov    ebp,eax
    0x2cd566c: mov    rdi,rbx
    0x2cd566f: mov    rsi,r14
    0x2cd5672: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5677: mov    esi,0xfffffffe
    0x2cd567c: mov    rdi,rbx
    0x2cd567f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd5684: mov    esi,0xffffffff
    0x2cd5689: mov    rdi,rbx
    0x2cd568c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd5691: test   eax,eax
    0x2cd5693: je     2cd5739
    0x2cd5699: mov    esi,0x1
    0x2cd569e: mov    rdi,rbx
    0x2cd56a1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd56a6: xor    esi,esi
    0x2cd56a8: mov    edx,0x1
    0x2cd56ad: mov    rdi,rbx
    0x2cd56b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd56b5: mov    rdi,rbx
    0x2cd56b8: mov    rsi,r14
    0x2cd56bb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd56c0: lea    rdx,[rip+0x233c46]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd56c7: mov    esi,0xfffffffe
    0x2cd56cc: mov    rdi,rbx
    0x2cd56cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd56d4: xor    esi,esi
    0x2cd56d6: mov    edx,0x1
    0x2cd56db: mov    rdi,rbx
    0x2cd56de: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd56e3: lea    rsi,[rip+0x2343bc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd56ea: mov    rdi,rbx
    0x2cd56ed: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd56f2: mov    rdi,rbx
    0x2cd56f5: mov    esi,r15d
    0x2cd56f8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd56fd: mov    esi,0xfffffffd
    0x2cd5702: mov    rdi,rbx
    0x2cd5705: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd570a: mov    esi,0xfffffffe
    0x2cd570f: mov    rdi,rbx
    0x2cd5712: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5717: mov    rdi,rbx
    0x2cd571a: mov    rsi,r14
    0x2cd571d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5722: mov    esi,0xfffffffe
    0x2cd5727: mov    rdi,rbx
    0x2cd572a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd572f: mov    rdi,rbx
    0x2cd5732: mov    esi,ebp
    0x2cd5734: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5739: mov    rdi,rbx
    0x2cd573c: mov    esi,ebp
    0x2cd573e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5743: mov    rdi,rbx
    0x2cd5746: mov    esi,r15d
    0x2cd5749: add    rsp,0x8
    0x2cd574d: pop    rbx
    0x2cd574e: pop    r14
    0x2cd5750: pop    r15
    0x2cd5752: pop    rbp
    0x2cd5753: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5758: mov    rdi,rbx
    0x2cd575b: add    rsp,0x8
    0x2cd575f: pop    rbx
    0x2cd5760: pop    r14
    0x2cd5762: pop    r15
    0x2cd5764: pop    rbp
    0x2cd5765: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd5520";
}
// XP2 pending 0x2cda7e0
GameCore::Player::Influence * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cda7e0: push   rbp
    0x2cda7e1: push   r15
    0x2cda7e3: push   r14
    0x2cda7e5: push   r13
    0x2cda7e7: push   r12
    0x2cda7e9: push   rbx
    0x2cda7ea: push   rax
    0x2cda7eb: mov    r14d,edx
    0x2cda7ee: mov    ebp,esi
    0x2cda7f0: mov    rbx,rdi
    0x2cda7f3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cda7f8: mov    r15d,eax
    0x2cda7fb: call   1e971b0 <GameCore::Lua::IPlayerInfluence::GetTypeName()@plt>
    0x2cda800: mov    rdi,rbx
    0x2cda803: mov    esi,ebp
    0x2cda805: mov    rdx,rax
    0x2cda808: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cda80d: test   al,al
    0x2cda80f: je     2cda85f
    0x2cda811: mov    rdi,rbx
    0x2cda814: mov    esi,ebp
    0x2cda816: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cda81b: mov    r13b,0x1
    0x2cda81e: cmp    eax,0x5
    0x2cda821: jne    2cda89f
    0x2cda823: lea    rdx,[rip+0x22eae3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cda82a: mov    rdi,rbx
    0x2cda82d: mov    esi,ebp
    0x2cda82f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cda834: mov    esi,0xffffffff
    0x2cda839: mov    rdi,rbx
    0x2cda83c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cda841: cmp    eax,0x2
    0x2cda844: jne    2cda89f
    0x2cda846: mov    esi,0xffffffff
    0x2cda84b: mov    rdi,rbx
    0x2cda84e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cda853: mov    r12,rax
    0x2cda856: test   r12,r12
    0x2cda859: sete   r13b
    0x2cda85d: jmp    2cda8a2
    0x2cda85f: mov    r13b,0x1
    0x2cda862: xor    r12d,r12d
    0x2cda865: test   r13b,r13b
    0x2cda868: je     2cda88d
    0x2cda86a: test   r14b,r14b
    0x2cda86d: je     2cda88d
    0x2cda86f: cmp    ebp,0x1
    0x2cda872: jne    2cda885
    0x2cda874: lea    rsi,[rip+0x22ea9d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cda87b: xor    eax,eax
    0x2cda87d: mov    rdi,rbx
    0x2cda880: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cda885: mov    rdi,rbx
    0x2cda888: call   1e6e400 <GameCore::Lua::IPlayerInfluence::HandleMissingInstance(lua_State*)@plt>
    0x2cda88d: mov    rax,r12
    0x2cda890: add    rsp,0x8
    0x2cda894: pop    rbx
    0x2cda895: pop    r12
    0x2cda897: pop    r13
    0x2cda899: pop    r14
    0x2cda89b: pop    r15
    0x2cda89d: pop    rbp
    0x2cda89e: ret
    0x2cda89f: xor    r12d,r12d
    0x2cda8a2: mov    rdi,rbx
    0x2cda8a5: mov    esi,r15d
    0x2cda8a8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cda8ad: test   r13b,r13b
    0x2cda8b0: jne    2cda86a
    0x2cda8b2: jmp    2cda88d
    */
    throw "TODO: reconstruct 0x2cda7e0";
}
// XP2 pending 0x2cdaa20
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cdaa20: mov    eax,0x2
    0x2cdaa25: ret
    */
    throw "TODO: reconstruct 0x2cdaa20";
}
// XP2 pending 0x2cda7d0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cda7d0: lea    rsi,[rip+0x22eb1d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cda7d7: xor    eax,eax
    0x2cda7d9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cda7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>
// XP2 pending 0x2cd4bc0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::Push(lua_State * L, GameCore::Player::Religion * pkType) {
    /* XP2 assembly
    0x2cd4bc0: push   rbp
    0x2cd4bc1: push   r15
    0x2cd4bc3: push   r14
    0x2cd4bc5: push   rbx
    0x2cd4bc6: push   rax
    0x2cd4bc7: mov    r14,rsi
    0x2cd4bca: mov    rbx,rdi
    0x2cd4bcd: test   r14,r14
    0x2cd4bd0: je     2cd4df8
    0x2cd4bd6: call   1ed4e30 <GameCore::Lua::IPlayerReligion::GetTypeName()@plt>
    0x2cd4bdb: mov    rdi,rbx
    0x2cd4bde: mov    rsi,rax
    0x2cd4be1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd4be6: mov    esi,0xffffffff
    0x2cd4beb: mov    rdi,rbx
    0x2cd4bee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4bf3: test   eax,eax
    0x2cd4bf5: je     2cd4cdb
    0x2cd4bfb: mov    esi,0x1
    0x2cd4c00: mov    rdi,rbx
    0x2cd4c03: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4c08: xor    esi,esi
    0x2cd4c0a: xor    edx,edx
    0x2cd4c0c: mov    rdi,rbx
    0x2cd4c0f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4c14: lea    rsi,[rip+0x234e78]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd4c1b: mov    rdi,rbx
    0x2cd4c1e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4c23: xor    esi,esi
    0x2cd4c25: xor    edx,edx
    0x2cd4c27: mov    rdi,rbx
    0x2cd4c2a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4c2f: xor    esi,esi
    0x2cd4c31: xor    edx,edx
    0x2cd4c33: mov    rdi,rbx
    0x2cd4c36: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4c3b: lea    rsi,[rip+0x234e5d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd4c42: mov    rdi,rbx
    0x2cd4c45: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4c4a: lea    rsi,[rip+0x2911fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd4c51: mov    rdi,rbx
    0x2cd4c54: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4c59: mov    esi,0xfffffffd
    0x2cd4c5e: mov    rdi,rbx
    0x2cd4c61: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4c66: mov    esi,0xfffffffe
    0x2cd4c6b: mov    rdi,rbx
    0x2cd4c6e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4c73: mov    esi,0xfffffffd
    0x2cd4c78: mov    rdi,rbx
    0x2cd4c7b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4c80: lea    rsi,[rip+0x2a099d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd4c87: mov    rdi,rbx
    0x2cd4c8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4c8f: call   1ed4e30 <GameCore::Lua::IPlayerReligion::GetTypeName()@plt>
    0x2cd4c94: mov    rdi,rbx
    0x2cd4c97: mov    rsi,rax
    0x2cd4c9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4c9f: mov    esi,0xfffffffd
    0x2cd4ca4: mov    rdi,rbx
    0x2cd4ca7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4cac: mov    esi,0xffffffff
    0x2cd4cb1: mov    rdi,rbx
    0x2cd4cb4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4cb9: call   1ed4e30 <GameCore::Lua::IPlayerReligion::GetTypeName()@plt>
    0x2cd4cbe: mov    rdi,rbx
    0x2cd4cc1: mov    rsi,rax
    0x2cd4cc4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd4cc9: mov    rdi,rbx
    0x2cd4ccc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4cd1: mov    rdi,rbx
    0x2cd4cd4: mov    esi,eax
    0x2cd4cd6: call   1fad190 <GameCore::Lua::IPlayerReligion::PushMethods(lua_State*, int)@plt>
    0x2cd4cdb: mov    rdi,rbx
    0x2cd4cde: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4ce3: mov    r15d,eax
    0x2cd4ce6: lea    rsi,[rip+0x234da6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd4ced: mov    rdi,rbx
    0x2cd4cf0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4cf5: mov    esi,0xfffffffe
    0x2cd4cfa: mov    rdi,rbx
    0x2cd4cfd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4d02: mov    rdi,rbx
    0x2cd4d05: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4d0a: mov    ebp,eax
    0x2cd4d0c: mov    rdi,rbx
    0x2cd4d0f: mov    rsi,r14
    0x2cd4d12: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4d17: mov    esi,0xfffffffe
    0x2cd4d1c: mov    rdi,rbx
    0x2cd4d1f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4d24: mov    esi,0xffffffff
    0x2cd4d29: mov    rdi,rbx
    0x2cd4d2c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4d31: test   eax,eax
    0x2cd4d33: je     2cd4dd9
    0x2cd4d39: mov    esi,0x1
    0x2cd4d3e: mov    rdi,rbx
    0x2cd4d41: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4d46: xor    esi,esi
    0x2cd4d48: mov    edx,0x1
    0x2cd4d4d: mov    rdi,rbx
    0x2cd4d50: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4d55: mov    rdi,rbx
    0x2cd4d58: mov    rsi,r14
    0x2cd4d5b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4d60: lea    rdx,[rip+0x2345a6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd4d67: mov    esi,0xfffffffe
    0x2cd4d6c: mov    rdi,rbx
    0x2cd4d6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd4d74: xor    esi,esi
    0x2cd4d76: mov    edx,0x1
    0x2cd4d7b: mov    rdi,rbx
    0x2cd4d7e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4d83: lea    rsi,[rip+0x234d1c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd4d8a: mov    rdi,rbx
    0x2cd4d8d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4d92: mov    rdi,rbx
    0x2cd4d95: mov    esi,r15d
    0x2cd4d98: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4d9d: mov    esi,0xfffffffd
    0x2cd4da2: mov    rdi,rbx
    0x2cd4da5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4daa: mov    esi,0xfffffffe
    0x2cd4daf: mov    rdi,rbx
    0x2cd4db2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4db7: mov    rdi,rbx
    0x2cd4dba: mov    rsi,r14
    0x2cd4dbd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4dc2: mov    esi,0xfffffffe
    0x2cd4dc7: mov    rdi,rbx
    0x2cd4dca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4dcf: mov    rdi,rbx
    0x2cd4dd2: mov    esi,ebp
    0x2cd4dd4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4dd9: mov    rdi,rbx
    0x2cd4ddc: mov    esi,ebp
    0x2cd4dde: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd4de3: mov    rdi,rbx
    0x2cd4de6: mov    esi,r15d
    0x2cd4de9: add    rsp,0x8
    0x2cd4ded: pop    rbx
    0x2cd4dee: pop    r14
    0x2cd4df0: pop    r15
    0x2cd4df2: pop    rbp
    0x2cd4df3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd4df8: mov    rdi,rbx
    0x2cd4dfb: add    rsp,0x8
    0x2cd4dff: pop    rbx
    0x2cd4e00: pop    r14
    0x2cd4e02: pop    r15
    0x2cd4e04: pop    rbp
    0x2cd4e05: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd4bc0";
}
// XP2 pending 0x2cdbfc0
GameCore::Player::Religion * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdbfc0: push   rbp
    0x2cdbfc1: push   r15
    0x2cdbfc3: push   r14
    0x2cdbfc5: push   r13
    0x2cdbfc7: push   r12
    0x2cdbfc9: push   rbx
    0x2cdbfca: push   rax
    0x2cdbfcb: mov    r14d,edx
    0x2cdbfce: mov    ebp,esi
    0x2cdbfd0: mov    rbx,rdi
    0x2cdbfd3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdbfd8: mov    r15d,eax
    0x2cdbfdb: call   1ed4e30 <GameCore::Lua::IPlayerReligion::GetTypeName()@plt>
    0x2cdbfe0: mov    rdi,rbx
    0x2cdbfe3: mov    esi,ebp
    0x2cdbfe5: mov    rdx,rax
    0x2cdbfe8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdbfed: test   al,al
    0x2cdbfef: je     2cdc03f
    0x2cdbff1: mov    rdi,rbx
    0x2cdbff4: mov    esi,ebp
    0x2cdbff6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdbffb: mov    r13b,0x1
    0x2cdbffe: cmp    eax,0x5
    0x2cdc001: jne    2cdc07f
    0x2cdc003: lea    rdx,[rip+0x22d303]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdc00a: mov    rdi,rbx
    0x2cdc00d: mov    esi,ebp
    0x2cdc00f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdc014: mov    esi,0xffffffff
    0x2cdc019: mov    rdi,rbx
    0x2cdc01c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdc021: cmp    eax,0x2
    0x2cdc024: jne    2cdc07f
    0x2cdc026: mov    esi,0xffffffff
    0x2cdc02b: mov    rdi,rbx
    0x2cdc02e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdc033: mov    r12,rax
    0x2cdc036: test   r12,r12
    0x2cdc039: sete   r13b
    0x2cdc03d: jmp    2cdc082
    0x2cdc03f: mov    r13b,0x1
    0x2cdc042: xor    r12d,r12d
    0x2cdc045: test   r13b,r13b
    0x2cdc048: je     2cdc06d
    0x2cdc04a: test   r14b,r14b
    0x2cdc04d: je     2cdc06d
    0x2cdc04f: cmp    ebp,0x1
    0x2cdc052: jne    2cdc065
    0x2cdc054: lea    rsi,[rip+0x22d2bd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdc05b: xor    eax,eax
    0x2cdc05d: mov    rdi,rbx
    0x2cdc060: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdc065: mov    rdi,rbx
    0x2cdc068: call   1f06b80 <GameCore::Lua::IPlayerReligion::HandleMissingInstance(lua_State*)@plt>
    0x2cdc06d: mov    rax,r12
    0x2cdc070: add    rsp,0x8
    0x2cdc074: pop    rbx
    0x2cdc075: pop    r12
    0x2cdc077: pop    r13
    0x2cdc079: pop    r14
    0x2cdc07b: pop    r15
    0x2cdc07d: pop    rbp
    0x2cdc07e: ret
    0x2cdc07f: xor    r12d,r12d
    0x2cdc082: mov    rdi,rbx
    0x2cdc085: mov    esi,r15d
    0x2cdc088: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdc08d: test   r13b,r13b
    0x2cdc090: jne    2cdc04a
    0x2cdc092: jmp    2cdc06d
    */
    throw "TODO: reconstruct 0x2cdbfc0";
}
// XP2 pending 0x2cdc170
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cdc170: mov    eax,0x2
    0x2cdc175: ret
    */
    throw "TODO: reconstruct 0x2cdc170";
}
// XP2 pending 0x2cdbfb0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdbfb0: lea    rsi,[rip+0x22d33d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdbfb7: xor    eax,eax
    0x2cdbfb9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdbfb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>
// XP2 pending 0x2cd3d60
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::Push(lua_State * L, GameCore::Player::Techs * pkType) {
    /* XP2 assembly
    0x2cd3d60: push   rbp
    0x2cd3d61: push   r15
    0x2cd3d63: push   r14
    0x2cd3d65: push   rbx
    0x2cd3d66: push   rax
    0x2cd3d67: mov    r14,rsi
    0x2cd3d6a: mov    rbx,rdi
    0x2cd3d6d: test   r14,r14
    0x2cd3d70: je     2cd3f98
    0x2cd3d76: call   1e76540 <GameCore::Lua::IPlayerTechs::GetTypeName()@plt>
    0x2cd3d7b: mov    rdi,rbx
    0x2cd3d7e: mov    rsi,rax
    0x2cd3d81: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd3d86: mov    esi,0xffffffff
    0x2cd3d8b: mov    rdi,rbx
    0x2cd3d8e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3d93: test   eax,eax
    0x2cd3d95: je     2cd3e7b
    0x2cd3d9b: mov    esi,0x1
    0x2cd3da0: mov    rdi,rbx
    0x2cd3da3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3da8: xor    esi,esi
    0x2cd3daa: xor    edx,edx
    0x2cd3dac: mov    rdi,rbx
    0x2cd3daf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3db4: lea    rsi,[rip+0x235cd8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd3dbb: mov    rdi,rbx
    0x2cd3dbe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3dc3: xor    esi,esi
    0x2cd3dc5: xor    edx,edx
    0x2cd3dc7: mov    rdi,rbx
    0x2cd3dca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3dcf: xor    esi,esi
    0x2cd3dd1: xor    edx,edx
    0x2cd3dd3: mov    rdi,rbx
    0x2cd3dd6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3ddb: lea    rsi,[rip+0x235cbd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd3de2: mov    rdi,rbx
    0x2cd3de5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3dea: lea    rsi,[rip+0x29205d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd3df1: mov    rdi,rbx
    0x2cd3df4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3df9: mov    esi,0xfffffffd
    0x2cd3dfe: mov    rdi,rbx
    0x2cd3e01: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3e06: mov    esi,0xfffffffe
    0x2cd3e0b: mov    rdi,rbx
    0x2cd3e0e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3e13: mov    esi,0xfffffffd
    0x2cd3e18: mov    rdi,rbx
    0x2cd3e1b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3e20: lea    rsi,[rip+0x2a17fd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd3e27: mov    rdi,rbx
    0x2cd3e2a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3e2f: call   1e76540 <GameCore::Lua::IPlayerTechs::GetTypeName()@plt>
    0x2cd3e34: mov    rdi,rbx
    0x2cd3e37: mov    rsi,rax
    0x2cd3e3a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3e3f: mov    esi,0xfffffffd
    0x2cd3e44: mov    rdi,rbx
    0x2cd3e47: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3e4c: mov    esi,0xffffffff
    0x2cd3e51: mov    rdi,rbx
    0x2cd3e54: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3e59: call   1e76540 <GameCore::Lua::IPlayerTechs::GetTypeName()@plt>
    0x2cd3e5e: mov    rdi,rbx
    0x2cd3e61: mov    rsi,rax
    0x2cd3e64: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd3e69: mov    rdi,rbx
    0x2cd3e6c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3e71: mov    rdi,rbx
    0x2cd3e74: mov    esi,eax
    0x2cd3e76: call   1f96c80 <GameCore::Lua::IPlayerTechs::PushMethods(lua_State*, int)@plt>
    0x2cd3e7b: mov    rdi,rbx
    0x2cd3e7e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3e83: mov    r15d,eax
    0x2cd3e86: lea    rsi,[rip+0x235c06]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd3e8d: mov    rdi,rbx
    0x2cd3e90: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3e95: mov    esi,0xfffffffe
    0x2cd3e9a: mov    rdi,rbx
    0x2cd3e9d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3ea2: mov    rdi,rbx
    0x2cd3ea5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3eaa: mov    ebp,eax
    0x2cd3eac: mov    rdi,rbx
    0x2cd3eaf: mov    rsi,r14
    0x2cd3eb2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3eb7: mov    esi,0xfffffffe
    0x2cd3ebc: mov    rdi,rbx
    0x2cd3ebf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3ec4: mov    esi,0xffffffff
    0x2cd3ec9: mov    rdi,rbx
    0x2cd3ecc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3ed1: test   eax,eax
    0x2cd3ed3: je     2cd3f79
    0x2cd3ed9: mov    esi,0x1
    0x2cd3ede: mov    rdi,rbx
    0x2cd3ee1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3ee6: xor    esi,esi
    0x2cd3ee8: mov    edx,0x1
    0x2cd3eed: mov    rdi,rbx
    0x2cd3ef0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3ef5: mov    rdi,rbx
    0x2cd3ef8: mov    rsi,r14
    0x2cd3efb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3f00: lea    rdx,[rip+0x235406]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd3f07: mov    esi,0xfffffffe
    0x2cd3f0c: mov    rdi,rbx
    0x2cd3f0f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd3f14: xor    esi,esi
    0x2cd3f16: mov    edx,0x1
    0x2cd3f1b: mov    rdi,rbx
    0x2cd3f1e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3f23: lea    rsi,[rip+0x235b7c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd3f2a: mov    rdi,rbx
    0x2cd3f2d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3f32: mov    rdi,rbx
    0x2cd3f35: mov    esi,r15d
    0x2cd3f38: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3f3d: mov    esi,0xfffffffd
    0x2cd3f42: mov    rdi,rbx
    0x2cd3f45: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3f4a: mov    esi,0xfffffffe
    0x2cd3f4f: mov    rdi,rbx
    0x2cd3f52: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3f57: mov    rdi,rbx
    0x2cd3f5a: mov    rsi,r14
    0x2cd3f5d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3f62: mov    esi,0xfffffffe
    0x2cd3f67: mov    rdi,rbx
    0x2cd3f6a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3f6f: mov    rdi,rbx
    0x2cd3f72: mov    esi,ebp
    0x2cd3f74: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3f79: mov    rdi,rbx
    0x2cd3f7c: mov    esi,ebp
    0x2cd3f7e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3f83: mov    rdi,rbx
    0x2cd3f86: mov    esi,r15d
    0x2cd3f89: add    rsp,0x8
    0x2cd3f8d: pop    rbx
    0x2cd3f8e: pop    r14
    0x2cd3f90: pop    r15
    0x2cd3f92: pop    rbp
    0x2cd3f93: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3f98: mov    rdi,rbx
    0x2cd3f9b: add    rsp,0x8
    0x2cd3f9f: pop    rbx
    0x2cd3fa0: pop    r14
    0x2cd3fa2: pop    r15
    0x2cd3fa4: pop    rbp
    0x2cd3fa5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd3d60";
}
// XP2 pending 0x2cdd330
GameCore::Player::Techs * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdd330: push   rbp
    0x2cdd331: push   r15
    0x2cdd333: push   r14
    0x2cdd335: push   r13
    0x2cdd337: push   r12
    0x2cdd339: push   rbx
    0x2cdd33a: push   rax
    0x2cdd33b: mov    r14d,edx
    0x2cdd33e: mov    ebp,esi
    0x2cdd340: mov    rbx,rdi
    0x2cdd343: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdd348: mov    r15d,eax
    0x2cdd34b: call   1e76540 <GameCore::Lua::IPlayerTechs::GetTypeName()@plt>
    0x2cdd350: mov    rdi,rbx
    0x2cdd353: mov    esi,ebp
    0x2cdd355: mov    rdx,rax
    0x2cdd358: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdd35d: test   al,al
    0x2cdd35f: je     2cdd3af
    0x2cdd361: mov    rdi,rbx
    0x2cdd364: mov    esi,ebp
    0x2cdd366: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdd36b: mov    r13b,0x1
    0x2cdd36e: cmp    eax,0x5
    0x2cdd371: jne    2cdd3ef
    0x2cdd373: lea    rdx,[rip+0x22bf93]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdd37a: mov    rdi,rbx
    0x2cdd37d: mov    esi,ebp
    0x2cdd37f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdd384: mov    esi,0xffffffff
    0x2cdd389: mov    rdi,rbx
    0x2cdd38c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdd391: cmp    eax,0x2
    0x2cdd394: jne    2cdd3ef
    0x2cdd396: mov    esi,0xffffffff
    0x2cdd39b: mov    rdi,rbx
    0x2cdd39e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdd3a3: mov    r12,rax
    0x2cdd3a6: test   r12,r12
    0x2cdd3a9: sete   r13b
    0x2cdd3ad: jmp    2cdd3f2
    0x2cdd3af: mov    r13b,0x1
    0x2cdd3b2: xor    r12d,r12d
    0x2cdd3b5: test   r13b,r13b
    0x2cdd3b8: je     2cdd3dd
    0x2cdd3ba: test   r14b,r14b
    0x2cdd3bd: je     2cdd3dd
    0x2cdd3bf: cmp    ebp,0x1
    0x2cdd3c2: jne    2cdd3d5
    0x2cdd3c4: lea    rsi,[rip+0x22bf4d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdd3cb: xor    eax,eax
    0x2cdd3cd: mov    rdi,rbx
    0x2cdd3d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdd3d5: mov    rdi,rbx
    0x2cdd3d8: call   1f75f60 <GameCore::Lua::IPlayerTechs::HandleMissingInstance(lua_State*)@plt>
    0x2cdd3dd: mov    rax,r12
    0x2cdd3e0: add    rsp,0x8
    0x2cdd3e4: pop    rbx
    0x2cdd3e5: pop    r12
    0x2cdd3e7: pop    r13
    0x2cdd3e9: pop    r14
    0x2cdd3eb: pop    r15
    0x2cdd3ed: pop    rbp
    0x2cdd3ee: ret
    0x2cdd3ef: xor    r12d,r12d
    0x2cdd3f2: mov    rdi,rbx
    0x2cdd3f5: mov    esi,r15d
    0x2cdd3f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdd3fd: test   r13b,r13b
    0x2cdd400: jne    2cdd3ba
    0x2cdd402: jmp    2cdd3dd
    */
    throw "TODO: reconstruct 0x2cdd330";
}
// XP2 pending 0x2cdd4e0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cdd4e0: mov    eax,0x2
    0x2cdd4e5: ret
    */
    throw "TODO: reconstruct 0x2cdd4e0";
}
// XP2 pending 0x2cdd320
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdd320: lea    rsi,[rip+0x22bfcd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdd327: xor    eax,eax
    0x2cdd329: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdd320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>
// XP2 pending 0x2cd4490
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::Push(lua_State * L, GameCore::Player::Treasury * pkType) {
    /* XP2 assembly
    0x2cd4490: push   rbp
    0x2cd4491: push   r15
    0x2cd4493: push   r14
    0x2cd4495: push   rbx
    0x2cd4496: push   rax
    0x2cd4497: mov    r14,rsi
    0x2cd449a: mov    rbx,rdi
    0x2cd449d: test   r14,r14
    0x2cd44a0: je     2cd46c8
    0x2cd44a6: call   1ee6d20 <GameCore::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x2cd44ab: mov    rdi,rbx
    0x2cd44ae: mov    rsi,rax
    0x2cd44b1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd44b6: mov    esi,0xffffffff
    0x2cd44bb: mov    rdi,rbx
    0x2cd44be: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd44c3: test   eax,eax
    0x2cd44c5: je     2cd45ab
    0x2cd44cb: mov    esi,0x1
    0x2cd44d0: mov    rdi,rbx
    0x2cd44d3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd44d8: xor    esi,esi
    0x2cd44da: xor    edx,edx
    0x2cd44dc: mov    rdi,rbx
    0x2cd44df: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd44e4: lea    rsi,[rip+0x2355a8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd44eb: mov    rdi,rbx
    0x2cd44ee: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd44f3: xor    esi,esi
    0x2cd44f5: xor    edx,edx
    0x2cd44f7: mov    rdi,rbx
    0x2cd44fa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd44ff: xor    esi,esi
    0x2cd4501: xor    edx,edx
    0x2cd4503: mov    rdi,rbx
    0x2cd4506: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd450b: lea    rsi,[rip+0x23558d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd4512: mov    rdi,rbx
    0x2cd4515: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd451a: lea    rsi,[rip+0x29192d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd4521: mov    rdi,rbx
    0x2cd4524: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4529: mov    esi,0xfffffffd
    0x2cd452e: mov    rdi,rbx
    0x2cd4531: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4536: mov    esi,0xfffffffe
    0x2cd453b: mov    rdi,rbx
    0x2cd453e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4543: mov    esi,0xfffffffd
    0x2cd4548: mov    rdi,rbx
    0x2cd454b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4550: lea    rsi,[rip+0x2a10cd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd4557: mov    rdi,rbx
    0x2cd455a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd455f: call   1ee6d20 <GameCore::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x2cd4564: mov    rdi,rbx
    0x2cd4567: mov    rsi,rax
    0x2cd456a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd456f: mov    esi,0xfffffffd
    0x2cd4574: mov    rdi,rbx
    0x2cd4577: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd457c: mov    esi,0xffffffff
    0x2cd4581: mov    rdi,rbx
    0x2cd4584: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4589: call   1ee6d20 <GameCore::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x2cd458e: mov    rdi,rbx
    0x2cd4591: mov    rsi,rax
    0x2cd4594: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd4599: mov    rdi,rbx
    0x2cd459c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd45a1: mov    rdi,rbx
    0x2cd45a4: mov    esi,eax
    0x2cd45a6: call   1e261d0 <GameCore::Lua::IPlayerTreasury::PushMethods(lua_State*, int)@plt>
    0x2cd45ab: mov    rdi,rbx
    0x2cd45ae: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd45b3: mov    r15d,eax
    0x2cd45b6: lea    rsi,[rip+0x2354d6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd45bd: mov    rdi,rbx
    0x2cd45c0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd45c5: mov    esi,0xfffffffe
    0x2cd45ca: mov    rdi,rbx
    0x2cd45cd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd45d2: mov    rdi,rbx
    0x2cd45d5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd45da: mov    ebp,eax
    0x2cd45dc: mov    rdi,rbx
    0x2cd45df: mov    rsi,r14
    0x2cd45e2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd45e7: mov    esi,0xfffffffe
    0x2cd45ec: mov    rdi,rbx
    0x2cd45ef: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd45f4: mov    esi,0xffffffff
    0x2cd45f9: mov    rdi,rbx
    0x2cd45fc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4601: test   eax,eax
    0x2cd4603: je     2cd46a9
    0x2cd4609: mov    esi,0x1
    0x2cd460e: mov    rdi,rbx
    0x2cd4611: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4616: xor    esi,esi
    0x2cd4618: mov    edx,0x1
    0x2cd461d: mov    rdi,rbx
    0x2cd4620: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4625: mov    rdi,rbx
    0x2cd4628: mov    rsi,r14
    0x2cd462b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4630: lea    rdx,[rip+0x234cd6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd4637: mov    esi,0xfffffffe
    0x2cd463c: mov    rdi,rbx
    0x2cd463f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd4644: xor    esi,esi
    0x2cd4646: mov    edx,0x1
    0x2cd464b: mov    rdi,rbx
    0x2cd464e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4653: lea    rsi,[rip+0x23544c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd465a: mov    rdi,rbx
    0x2cd465d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4662: mov    rdi,rbx
    0x2cd4665: mov    esi,r15d
    0x2cd4668: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd466d: mov    esi,0xfffffffd
    0x2cd4672: mov    rdi,rbx
    0x2cd4675: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd467a: mov    esi,0xfffffffe
    0x2cd467f: mov    rdi,rbx
    0x2cd4682: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4687: mov    rdi,rbx
    0x2cd468a: mov    rsi,r14
    0x2cd468d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4692: mov    esi,0xfffffffe
    0x2cd4697: mov    rdi,rbx
    0x2cd469a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd469f: mov    rdi,rbx
    0x2cd46a2: mov    esi,ebp
    0x2cd46a4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd46a9: mov    rdi,rbx
    0x2cd46ac: mov    esi,ebp
    0x2cd46ae: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd46b3: mov    rdi,rbx
    0x2cd46b6: mov    esi,r15d
    0x2cd46b9: add    rsp,0x8
    0x2cd46bd: pop    rbx
    0x2cd46be: pop    r14
    0x2cd46c0: pop    r15
    0x2cd46c2: pop    rbp
    0x2cd46c3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd46c8: mov    rdi,rbx
    0x2cd46cb: add    rsp,0x8
    0x2cd46cf: pop    rbx
    0x2cd46d0: pop    r14
    0x2cd46d2: pop    r15
    0x2cd46d4: pop    rbp
    0x2cd46d5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd4490";
}
// XP2 pending 0x2cdde40
GameCore::Player::Treasury * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdde40: push   rbp
    0x2cdde41: push   r15
    0x2cdde43: push   r14
    0x2cdde45: push   r13
    0x2cdde47: push   r12
    0x2cdde49: push   rbx
    0x2cdde4a: push   rax
    0x2cdde4b: mov    r14d,edx
    0x2cdde4e: mov    ebp,esi
    0x2cdde50: mov    rbx,rdi
    0x2cdde53: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdde58: mov    r15d,eax
    0x2cdde5b: call   1ee6d20 <GameCore::Lua::IPlayerTreasury::GetTypeName()@plt>
    0x2cdde60: mov    rdi,rbx
    0x2cdde63: mov    esi,ebp
    0x2cdde65: mov    rdx,rax
    0x2cdde68: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdde6d: test   al,al
    0x2cdde6f: je     2cddebf
    0x2cdde71: mov    rdi,rbx
    0x2cdde74: mov    esi,ebp
    0x2cdde76: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdde7b: mov    r13b,0x1
    0x2cdde7e: cmp    eax,0x5
    0x2cdde81: jne    2cddeff
    0x2cdde83: lea    rdx,[rip+0x22b483]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdde8a: mov    rdi,rbx
    0x2cdde8d: mov    esi,ebp
    0x2cdde8f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdde94: mov    esi,0xffffffff
    0x2cdde99: mov    rdi,rbx
    0x2cdde9c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cddea1: cmp    eax,0x2
    0x2cddea4: jne    2cddeff
    0x2cddea6: mov    esi,0xffffffff
    0x2cddeab: mov    rdi,rbx
    0x2cddeae: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cddeb3: mov    r12,rax
    0x2cddeb6: test   r12,r12
    0x2cddeb9: sete   r13b
    0x2cddebd: jmp    2cddf02
    0x2cddebf: mov    r13b,0x1
    0x2cddec2: xor    r12d,r12d
    0x2cddec5: test   r13b,r13b
    0x2cddec8: je     2cddeed
    0x2cddeca: test   r14b,r14b
    0x2cddecd: je     2cddeed
    0x2cddecf: cmp    ebp,0x1
    0x2cdded2: jne    2cddee5
    0x2cdded4: lea    rsi,[rip+0x22b43d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cddedb: xor    eax,eax
    0x2cddedd: mov    rdi,rbx
    0x2cddee0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cddee5: mov    rdi,rbx
    0x2cddee8: call   1ec41b0 <GameCore::Lua::IPlayerTreasury::HandleMissingInstance(lua_State*)@plt>
    0x2cddeed: mov    rax,r12
    0x2cddef0: add    rsp,0x8
    0x2cddef4: pop    rbx
    0x2cddef5: pop    r12
    0x2cddef7: pop    r13
    0x2cddef9: pop    r14
    0x2cddefb: pop    r15
    0x2cddefd: pop    rbp
    0x2cddefe: ret
    0x2cddeff: xor    r12d,r12d
    0x2cddf02: mov    rdi,rbx
    0x2cddf05: mov    esi,r15d
    0x2cddf08: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cddf0d: test   r13b,r13b
    0x2cddf10: jne    2cddeca
    0x2cddf12: jmp    2cddeed
    */
    throw "TODO: reconstruct 0x2cdde40";
}
// XP2 pending 0x2cddff0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cddff0: mov    eax,0x2
    0x2cddff5: ret
    */
    throw "TODO: reconstruct 0x2cddff0";
}
// XP2 pending 0x2cdde30
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdde30: lea    rsi,[rip+0x22b4bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdde37: xor    eax,eax
    0x2cdde39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdde30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>
// XP2 pending 0x2cd3b10
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::Push(lua_State * L, GameCore::Player::Units * pkType) {
    /* XP2 assembly
    0x2cd3b10: push   rbp
    0x2cd3b11: push   r15
    0x2cd3b13: push   r14
    0x2cd3b15: push   rbx
    0x2cd3b16: push   rax
    0x2cd3b17: mov    r14,rsi
    0x2cd3b1a: mov    rbx,rdi
    0x2cd3b1d: test   r14,r14
    0x2cd3b20: je     2cd3d48
    0x2cd3b26: call   1e6a900 <GameCore::Lua::IPlayerUnits::GetTypeName()@plt>
    0x2cd3b2b: mov    rdi,rbx
    0x2cd3b2e: mov    rsi,rax
    0x2cd3b31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd3b36: mov    esi,0xffffffff
    0x2cd3b3b: mov    rdi,rbx
    0x2cd3b3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3b43: test   eax,eax
    0x2cd3b45: je     2cd3c2b
    0x2cd3b4b: mov    esi,0x1
    0x2cd3b50: mov    rdi,rbx
    0x2cd3b53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3b58: xor    esi,esi
    0x2cd3b5a: xor    edx,edx
    0x2cd3b5c: mov    rdi,rbx
    0x2cd3b5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3b64: lea    rsi,[rip+0x235f28]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd3b6b: mov    rdi,rbx
    0x2cd3b6e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3b73: xor    esi,esi
    0x2cd3b75: xor    edx,edx
    0x2cd3b77: mov    rdi,rbx
    0x2cd3b7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3b7f: xor    esi,esi
    0x2cd3b81: xor    edx,edx
    0x2cd3b83: mov    rdi,rbx
    0x2cd3b86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3b8b: lea    rsi,[rip+0x235f0d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd3b92: mov    rdi,rbx
    0x2cd3b95: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3b9a: lea    rsi,[rip+0x2922ad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd3ba1: mov    rdi,rbx
    0x2cd3ba4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3ba9: mov    esi,0xfffffffd
    0x2cd3bae: mov    rdi,rbx
    0x2cd3bb1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3bb6: mov    esi,0xfffffffe
    0x2cd3bbb: mov    rdi,rbx
    0x2cd3bbe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3bc3: mov    esi,0xfffffffd
    0x2cd3bc8: mov    rdi,rbx
    0x2cd3bcb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3bd0: lea    rsi,[rip+0x2a1a4d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd3bd7: mov    rdi,rbx
    0x2cd3bda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3bdf: call   1e6a900 <GameCore::Lua::IPlayerUnits::GetTypeName()@plt>
    0x2cd3be4: mov    rdi,rbx
    0x2cd3be7: mov    rsi,rax
    0x2cd3bea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3bef: mov    esi,0xfffffffd
    0x2cd3bf4: mov    rdi,rbx
    0x2cd3bf7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3bfc: mov    esi,0xffffffff
    0x2cd3c01: mov    rdi,rbx
    0x2cd3c04: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3c09: call   1e6a900 <GameCore::Lua::IPlayerUnits::GetTypeName()@plt>
    0x2cd3c0e: mov    rdi,rbx
    0x2cd3c11: mov    rsi,rax
    0x2cd3c14: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd3c19: mov    rdi,rbx
    0x2cd3c1c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3c21: mov    rdi,rbx
    0x2cd3c24: mov    esi,eax
    0x2cd3c26: call   1e21570 <GameCore::Lua::IPlayerUnits::PushMethods(lua_State*, int)@plt>
    0x2cd3c2b: mov    rdi,rbx
    0x2cd3c2e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3c33: mov    r15d,eax
    0x2cd3c36: lea    rsi,[rip+0x235e56]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd3c3d: mov    rdi,rbx
    0x2cd3c40: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3c45: mov    esi,0xfffffffe
    0x2cd3c4a: mov    rdi,rbx
    0x2cd3c4d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3c52: mov    rdi,rbx
    0x2cd3c55: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd3c5a: mov    ebp,eax
    0x2cd3c5c: mov    rdi,rbx
    0x2cd3c5f: mov    rsi,r14
    0x2cd3c62: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3c67: mov    esi,0xfffffffe
    0x2cd3c6c: mov    rdi,rbx
    0x2cd3c6f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd3c74: mov    esi,0xffffffff
    0x2cd3c79: mov    rdi,rbx
    0x2cd3c7c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd3c81: test   eax,eax
    0x2cd3c83: je     2cd3d29
    0x2cd3c89: mov    esi,0x1
    0x2cd3c8e: mov    rdi,rbx
    0x2cd3c91: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd3c96: xor    esi,esi
    0x2cd3c98: mov    edx,0x1
    0x2cd3c9d: mov    rdi,rbx
    0x2cd3ca0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3ca5: mov    rdi,rbx
    0x2cd3ca8: mov    rsi,r14
    0x2cd3cab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3cb0: lea    rdx,[rip+0x235656]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd3cb7: mov    esi,0xfffffffe
    0x2cd3cbc: mov    rdi,rbx
    0x2cd3cbf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd3cc4: xor    esi,esi
    0x2cd3cc6: mov    edx,0x1
    0x2cd3ccb: mov    rdi,rbx
    0x2cd3cce: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd3cd3: lea    rsi,[rip+0x235dcc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd3cda: mov    rdi,rbx
    0x2cd3cdd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd3ce2: mov    rdi,rbx
    0x2cd3ce5: mov    esi,r15d
    0x2cd3ce8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3ced: mov    esi,0xfffffffd
    0x2cd3cf2: mov    rdi,rbx
    0x2cd3cf5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3cfa: mov    esi,0xfffffffe
    0x2cd3cff: mov    rdi,rbx
    0x2cd3d02: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd3d07: mov    rdi,rbx
    0x2cd3d0a: mov    rsi,r14
    0x2cd3d0d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd3d12: mov    esi,0xfffffffe
    0x2cd3d17: mov    rdi,rbx
    0x2cd3d1a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd3d1f: mov    rdi,rbx
    0x2cd3d22: mov    esi,ebp
    0x2cd3d24: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd3d29: mov    rdi,rbx
    0x2cd3d2c: mov    esi,ebp
    0x2cd3d2e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3d33: mov    rdi,rbx
    0x2cd3d36: mov    esi,r15d
    0x2cd3d39: add    rsp,0x8
    0x2cd3d3d: pop    rbx
    0x2cd3d3e: pop    r14
    0x2cd3d40: pop    r15
    0x2cd3d42: pop    rbp
    0x2cd3d43: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd3d48: mov    rdi,rbx
    0x2cd3d4b: add    rsp,0x8
    0x2cd3d4f: pop    rbx
    0x2cd3d50: pop    r14
    0x2cd3d52: pop    r15
    0x2cd3d54: pop    rbp
    0x2cd3d55: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd3b10";
}
// XP2 pending 0x2cde4f0
GameCore::Player::Units * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cde4f0: push   rbp
    0x2cde4f1: push   r15
    0x2cde4f3: push   r14
    0x2cde4f5: push   r13
    0x2cde4f7: push   r12
    0x2cde4f9: push   rbx
    0x2cde4fa: push   rax
    0x2cde4fb: mov    r14d,edx
    0x2cde4fe: mov    ebp,esi
    0x2cde500: mov    rbx,rdi
    0x2cde503: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cde508: mov    r15d,eax
    0x2cde50b: call   1e6a900 <GameCore::Lua::IPlayerUnits::GetTypeName()@plt>
    0x2cde510: mov    rdi,rbx
    0x2cde513: mov    esi,ebp
    0x2cde515: mov    rdx,rax
    0x2cde518: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cde51d: test   al,al
    0x2cde51f: je     2cde56f
    0x2cde521: mov    rdi,rbx
    0x2cde524: mov    esi,ebp
    0x2cde526: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cde52b: mov    r13b,0x1
    0x2cde52e: cmp    eax,0x5
    0x2cde531: jne    2cde5af
    0x2cde533: lea    rdx,[rip+0x22add3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cde53a: mov    rdi,rbx
    0x2cde53d: mov    esi,ebp
    0x2cde53f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cde544: mov    esi,0xffffffff
    0x2cde549: mov    rdi,rbx
    0x2cde54c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cde551: cmp    eax,0x2
    0x2cde554: jne    2cde5af
    0x2cde556: mov    esi,0xffffffff
    0x2cde55b: mov    rdi,rbx
    0x2cde55e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cde563: mov    r12,rax
    0x2cde566: test   r12,r12
    0x2cde569: sete   r13b
    0x2cde56d: jmp    2cde5b2
    0x2cde56f: mov    r13b,0x1
    0x2cde572: xor    r12d,r12d
    0x2cde575: test   r13b,r13b
    0x2cde578: je     2cde59d
    0x2cde57a: test   r14b,r14b
    0x2cde57d: je     2cde59d
    0x2cde57f: cmp    ebp,0x1
    0x2cde582: jne    2cde595
    0x2cde584: lea    rsi,[rip+0x22ad8d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cde58b: xor    eax,eax
    0x2cde58d: mov    rdi,rbx
    0x2cde590: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cde595: mov    rdi,rbx
    0x2cde598: call   1e9af10 <GameCore::Lua::IPlayerUnits::HandleMissingInstance(lua_State*)@plt>
    0x2cde59d: mov    rax,r12
    0x2cde5a0: add    rsp,0x8
    0x2cde5a4: pop    rbx
    0x2cde5a5: pop    r12
    0x2cde5a7: pop    r13
    0x2cde5a9: pop    r14
    0x2cde5ab: pop    r15
    0x2cde5ad: pop    rbp
    0x2cde5ae: ret
    0x2cde5af: xor    r12d,r12d
    0x2cde5b2: mov    rdi,rbx
    0x2cde5b5: mov    esi,r15d
    0x2cde5b8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cde5bd: test   r13b,r13b
    0x2cde5c0: jne    2cde57a
    0x2cde5c2: jmp    2cde59d
    */
    throw "TODO: reconstruct 0x2cde4f0";
}
// XP2 pending 0x2cde640
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cde640: mov    eax,0x2
    0x2cde645: ret
    */
    throw "TODO: reconstruct 0x2cde640";
}
// XP2 pending 0x2cde4e0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cde4e0: lea    rsi,[rip+0x22ae0d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cde4e7: xor    eax,eax
    0x2cde4e9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cde4e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
// XP2 pending 0x2cdef30
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State * L, GameCore::Lua::PlayerReference * pkType) {
    /* XP2 assembly
    0x2cdef30: push   rbp
    0x2cdef31: push   r15
    0x2cdef33: push   r14
    0x2cdef35: push   rbx
    0x2cdef36: push   rax
    0x2cdef37: mov    r14,rsi
    0x2cdef3a: mov    rbx,rdi
    0x2cdef3d: test   r14,r14
    0x2cdef40: je     2cdf168
    0x2cdef46: call   1e274f0 <GameCore::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x2cdef4b: mov    rdi,rbx
    0x2cdef4e: mov    rsi,rax
    0x2cdef51: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cdef56: mov    esi,0xffffffff
    0x2cdef5b: mov    rdi,rbx
    0x2cdef5e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cdef63: test   eax,eax
    0x2cdef65: je     2cdf04b
    0x2cdef6b: mov    esi,0x1
    0x2cdef70: mov    rdi,rbx
    0x2cdef73: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cdef78: xor    esi,esi
    0x2cdef7a: xor    edx,edx
    0x2cdef7c: mov    rdi,rbx
    0x2cdef7f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdef84: lea    rsi,[rip+0x22ab08]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cdef8b: mov    rdi,rbx
    0x2cdef8e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdef93: xor    esi,esi
    0x2cdef95: xor    edx,edx
    0x2cdef97: mov    rdi,rbx
    0x2cdef9a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdef9f: xor    esi,esi
    0x2cdefa1: xor    edx,edx
    0x2cdefa3: mov    rdi,rbx
    0x2cdefa6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdefab: lea    rsi,[rip+0x22aaed]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cdefb2: mov    rdi,rbx
    0x2cdefb5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdefba: lea    rsi,[rip+0x286e8d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cdefc1: mov    rdi,rbx
    0x2cdefc4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdefc9: mov    esi,0xfffffffd
    0x2cdefce: mov    rdi,rbx
    0x2cdefd1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cdefd6: mov    esi,0xfffffffe
    0x2cdefdb: mov    rdi,rbx
    0x2cdefde: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cdefe3: mov    esi,0xfffffffd
    0x2cdefe8: mov    rdi,rbx
    0x2cdefeb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cdeff0: lea    rsi,[rip+0x29662d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cdeff7: mov    rdi,rbx
    0x2cdeffa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdefff: call   1e274f0 <GameCore::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x2cdf004: mov    rdi,rbx
    0x2cdf007: mov    rsi,rax
    0x2cdf00a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdf00f: mov    esi,0xfffffffd
    0x2cdf014: mov    rdi,rbx
    0x2cdf017: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cdf01c: mov    esi,0xffffffff
    0x2cdf021: mov    rdi,rbx
    0x2cdf024: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdf029: call   1e274f0 <GameCore::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x2cdf02e: mov    rdi,rbx
    0x2cdf031: mov    rsi,rax
    0x2cdf034: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cdf039: mov    rdi,rbx
    0x2cdf03c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdf041: mov    rdi,rbx
    0x2cdf044: mov    esi,eax
    0x2cdf046: call   1f3abf0 <GameCore::Lua::IPlayerVisibility::PushMethods(lua_State*, int)@plt>
    0x2cdf04b: mov    rdi,rbx
    0x2cdf04e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdf053: mov    r15d,eax
    0x2cdf056: lea    rsi,[rip+0x22aa36]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cdf05d: mov    rdi,rbx
    0x2cdf060: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdf065: mov    esi,0xfffffffe
    0x2cdf06a: mov    rdi,rbx
    0x2cdf06d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cdf072: mov    rdi,rbx
    0x2cdf075: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdf07a: mov    ebp,eax
    0x2cdf07c: mov    rdi,rbx
    0x2cdf07f: mov    rsi,r14
    0x2cdf082: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cdf087: mov    esi,0xfffffffe
    0x2cdf08c: mov    rdi,rbx
    0x2cdf08f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cdf094: mov    esi,0xffffffff
    0x2cdf099: mov    rdi,rbx
    0x2cdf09c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cdf0a1: test   eax,eax
    0x2cdf0a3: je     2cdf149
    0x2cdf0a9: mov    esi,0x1
    0x2cdf0ae: mov    rdi,rbx
    0x2cdf0b1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cdf0b6: xor    esi,esi
    0x2cdf0b8: mov    edx,0x1
    0x2cdf0bd: mov    rdi,rbx
    0x2cdf0c0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdf0c5: mov    rdi,rbx
    0x2cdf0c8: mov    rsi,r14
    0x2cdf0cb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cdf0d0: lea    rdx,[rip+0x22a236]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdf0d7: mov    esi,0xfffffffe
    0x2cdf0dc: mov    rdi,rbx
    0x2cdf0df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf0e4: xor    esi,esi
    0x2cdf0e6: mov    edx,0x1
    0x2cdf0eb: mov    rdi,rbx
    0x2cdf0ee: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdf0f3: lea    rsi,[rip+0x22a9ac]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cdf0fa: mov    rdi,rbx
    0x2cdf0fd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cdf102: mov    rdi,rbx
    0x2cdf105: mov    esi,r15d
    0x2cdf108: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdf10d: mov    esi,0xfffffffd
    0x2cdf112: mov    rdi,rbx
    0x2cdf115: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cdf11a: mov    esi,0xfffffffe
    0x2cdf11f: mov    rdi,rbx
    0x2cdf122: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cdf127: mov    rdi,rbx
    0x2cdf12a: mov    rsi,r14
    0x2cdf12d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cdf132: mov    esi,0xfffffffe
    0x2cdf137: mov    rdi,rbx
    0x2cdf13a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdf13f: mov    rdi,rbx
    0x2cdf142: mov    esi,ebp
    0x2cdf144: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cdf149: mov    rdi,rbx
    0x2cdf14c: mov    esi,ebp
    0x2cdf14e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cdf153: mov    rdi,rbx
    0x2cdf156: mov    esi,r15d
    0x2cdf159: add    rsp,0x8
    0x2cdf15d: pop    rbx
    0x2cdf15e: pop    r14
    0x2cdf160: pop    r15
    0x2cdf162: pop    rbp
    0x2cdf163: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cdf168: mov    rdi,rbx
    0x2cdf16b: add    rsp,0x8
    0x2cdf16f: pop    rbx
    0x2cdf170: pop    r14
    0x2cdf172: pop    r15
    0x2cdf174: pop    rbp
    0x2cdf175: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdef30";
}
// XP2 pending 0x2cdf180
GameCore::Lua::PlayerReference * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdf180: push   rbp
    0x2cdf181: push   r15
    0x2cdf183: push   r14
    0x2cdf185: push   r13
    0x2cdf187: push   r12
    0x2cdf189: push   rbx
    0x2cdf18a: push   rax
    0x2cdf18b: mov    r14d,edx
    0x2cdf18e: mov    ebp,esi
    0x2cdf190: mov    rbx,rdi
    0x2cdf193: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdf198: mov    r15d,eax
    0x2cdf19b: call   1e274f0 <GameCore::Lua::IPlayerVisibility::GetTypeName()@plt>
    0x2cdf1a0: mov    rdi,rbx
    0x2cdf1a3: mov    esi,ebp
    0x2cdf1a5: mov    rdx,rax
    0x2cdf1a8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdf1ad: test   al,al
    0x2cdf1af: je     2cdf1ff
    0x2cdf1b1: mov    rdi,rbx
    0x2cdf1b4: mov    esi,ebp
    0x2cdf1b6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdf1bb: mov    r13b,0x1
    0x2cdf1be: cmp    eax,0x5
    0x2cdf1c1: jne    2cdf23f
    0x2cdf1c3: lea    rdx,[rip+0x22a143]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdf1ca: mov    rdi,rbx
    0x2cdf1cd: mov    esi,ebp
    0x2cdf1cf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdf1d4: mov    esi,0xffffffff
    0x2cdf1d9: mov    rdi,rbx
    0x2cdf1dc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdf1e1: cmp    eax,0x2
    0x2cdf1e4: jne    2cdf23f
    0x2cdf1e6: mov    esi,0xffffffff
    0x2cdf1eb: mov    rdi,rbx
    0x2cdf1ee: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdf1f3: mov    r12,rax
    0x2cdf1f6: test   r12,r12
    0x2cdf1f9: sete   r13b
    0x2cdf1fd: jmp    2cdf242
    0x2cdf1ff: mov    r13b,0x1
    0x2cdf202: xor    r12d,r12d
    0x2cdf205: test   r13b,r13b
    0x2cdf208: je     2cdf22d
    0x2cdf20a: test   r14b,r14b
    0x2cdf20d: je     2cdf22d
    0x2cdf20f: cmp    ebp,0x1
    0x2cdf212: jne    2cdf225
    0x2cdf214: lea    rsi,[rip+0x22a0fd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdf21b: xor    eax,eax
    0x2cdf21d: mov    rdi,rbx
    0x2cdf220: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdf225: mov    rdi,rbx
    0x2cdf228: call   1e94350 <GameCore::Lua::IPlayerVisibility::HandleMissingInstance(lua_State*)@plt>
    0x2cdf22d: mov    rax,r12
    0x2cdf230: add    rsp,0x8
    0x2cdf234: pop    rbx
    0x2cdf235: pop    r12
    0x2cdf237: pop    r13
    0x2cdf239: pop    r14
    0x2cdf23b: pop    r15
    0x2cdf23d: pop    rbp
    0x2cdf23e: ret
    0x2cdf23f: xor    r12d,r12d
    0x2cdf242: mov    rdi,rbx
    0x2cdf245: mov    esi,r15d
    0x2cdf248: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdf24d: test   r13b,r13b
    0x2cdf250: jne    2cdf20a
    0x2cdf252: jmp    2cdf22d
    */
    throw "TODO: reconstruct 0x2cdf180";
}
// XP2 pending 0x2cdef20
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdef20: lea    rsi,[rip+0x22a3cd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdef27: xor    eax,eax
    0x2cdef29: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>
// XP2 pending 0x2cd4e10
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::Push(lua_State * L, GameCore::Player::WMDs * pkType) {
    /* XP2 assembly
    0x2cd4e10: push   rbp
    0x2cd4e11: push   r15
    0x2cd4e13: push   r14
    0x2cd4e15: push   rbx
    0x2cd4e16: push   rax
    0x2cd4e17: mov    r14,rsi
    0x2cd4e1a: mov    rbx,rdi
    0x2cd4e1d: test   r14,r14
    0x2cd4e20: je     2cd5048
    0x2cd4e26: call   1f9e480 <GameCore::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x2cd4e2b: mov    rdi,rbx
    0x2cd4e2e: mov    rsi,rax
    0x2cd4e31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd4e36: mov    esi,0xffffffff
    0x2cd4e3b: mov    rdi,rbx
    0x2cd4e3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4e43: test   eax,eax
    0x2cd4e45: je     2cd4f2b
    0x2cd4e4b: mov    esi,0x1
    0x2cd4e50: mov    rdi,rbx
    0x2cd4e53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4e58: xor    esi,esi
    0x2cd4e5a: xor    edx,edx
    0x2cd4e5c: mov    rdi,rbx
    0x2cd4e5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4e64: lea    rsi,[rip+0x234c28]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd4e6b: mov    rdi,rbx
    0x2cd4e6e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4e73: xor    esi,esi
    0x2cd4e75: xor    edx,edx
    0x2cd4e77: mov    rdi,rbx
    0x2cd4e7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4e7f: xor    esi,esi
    0x2cd4e81: xor    edx,edx
    0x2cd4e83: mov    rdi,rbx
    0x2cd4e86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4e8b: lea    rsi,[rip+0x234c0d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cd4e92: mov    rdi,rbx
    0x2cd4e95: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4e9a: lea    rsi,[rip+0x290fad]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cd4ea1: mov    rdi,rbx
    0x2cd4ea4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4ea9: mov    esi,0xfffffffd
    0x2cd4eae: mov    rdi,rbx
    0x2cd4eb1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4eb6: mov    esi,0xfffffffe
    0x2cd4ebb: mov    rdi,rbx
    0x2cd4ebe: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd4ec3: mov    esi,0xfffffffd
    0x2cd4ec8: mov    rdi,rbx
    0x2cd4ecb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4ed0: lea    rsi,[rip+0x2a074d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cd4ed7: mov    rdi,rbx
    0x2cd4eda: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4edf: call   1f9e480 <GameCore::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x2cd4ee4: mov    rdi,rbx
    0x2cd4ee7: mov    rsi,rax
    0x2cd4eea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4eef: mov    esi,0xfffffffd
    0x2cd4ef4: mov    rdi,rbx
    0x2cd4ef7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4efc: mov    esi,0xffffffff
    0x2cd4f01: mov    rdi,rbx
    0x2cd4f04: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4f09: call   1f9e480 <GameCore::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x2cd4f0e: mov    rdi,rbx
    0x2cd4f11: mov    rsi,rax
    0x2cd4f14: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd4f19: mov    rdi,rbx
    0x2cd4f1c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4f21: mov    rdi,rbx
    0x2cd4f24: mov    esi,eax
    0x2cd4f26: call   1f74490 <GameCore::Lua::IPlayerWMDs::PushMethods(lua_State*, int)@plt>
    0x2cd4f2b: mov    rdi,rbx
    0x2cd4f2e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4f33: mov    r15d,eax
    0x2cd4f36: lea    rsi,[rip+0x234b56]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cd4f3d: mov    rdi,rbx
    0x2cd4f40: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4f45: mov    esi,0xfffffffe
    0x2cd4f4a: mov    rdi,rbx
    0x2cd4f4d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4f52: mov    rdi,rbx
    0x2cd4f55: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd4f5a: mov    ebp,eax
    0x2cd4f5c: mov    rdi,rbx
    0x2cd4f5f: mov    rsi,r14
    0x2cd4f62: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4f67: mov    esi,0xfffffffe
    0x2cd4f6c: mov    rdi,rbx
    0x2cd4f6f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cd4f74: mov    esi,0xffffffff
    0x2cd4f79: mov    rdi,rbx
    0x2cd4f7c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd4f81: test   eax,eax
    0x2cd4f83: je     2cd5029
    0x2cd4f89: mov    esi,0x1
    0x2cd4f8e: mov    rdi,rbx
    0x2cd4f91: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd4f96: xor    esi,esi
    0x2cd4f98: mov    edx,0x1
    0x2cd4f9d: mov    rdi,rbx
    0x2cd4fa0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4fa5: mov    rdi,rbx
    0x2cd4fa8: mov    rsi,r14
    0x2cd4fab: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd4fb0: lea    rdx,[rip+0x234356]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cd4fb7: mov    esi,0xfffffffe
    0x2cd4fbc: mov    rdi,rbx
    0x2cd4fbf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd4fc4: xor    esi,esi
    0x2cd4fc6: mov    edx,0x1
    0x2cd4fcb: mov    rdi,rbx
    0x2cd4fce: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd4fd3: lea    rsi,[rip+0x234acc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cd4fda: mov    rdi,rbx
    0x2cd4fdd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd4fe2: mov    rdi,rbx
    0x2cd4fe5: mov    esi,r15d
    0x2cd4fe8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd4fed: mov    esi,0xfffffffd
    0x2cd4ff2: mov    rdi,rbx
    0x2cd4ff5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd4ffa: mov    esi,0xfffffffe
    0x2cd4fff: mov    rdi,rbx
    0x2cd5002: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cd5007: mov    rdi,rbx
    0x2cd500a: mov    rsi,r14
    0x2cd500d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cd5012: mov    esi,0xfffffffe
    0x2cd5017: mov    rdi,rbx
    0x2cd501a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd501f: mov    rdi,rbx
    0x2cd5022: mov    esi,ebp
    0x2cd5024: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cd5029: mov    rdi,rbx
    0x2cd502c: mov    esi,ebp
    0x2cd502e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5033: mov    rdi,rbx
    0x2cd5036: mov    esi,r15d
    0x2cd5039: add    rsp,0x8
    0x2cd503d: pop    rbx
    0x2cd503e: pop    r14
    0x2cd5040: pop    r15
    0x2cd5042: pop    rbp
    0x2cd5043: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cd5048: mov    rdi,rbx
    0x2cd504b: add    rsp,0x8
    0x2cd504f: pop    rbx
    0x2cd5050: pop    r14
    0x2cd5052: pop    r15
    0x2cd5054: pop    rbp
    0x2cd5055: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd4e10";
}
// XP2 pending 0x2cdf520
GameCore::Player::WMDs * GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdf520: push   rbp
    0x2cdf521: push   r15
    0x2cdf523: push   r14
    0x2cdf525: push   r13
    0x2cdf527: push   r12
    0x2cdf529: push   rbx
    0x2cdf52a: push   rax
    0x2cdf52b: mov    r14d,edx
    0x2cdf52e: mov    ebp,esi
    0x2cdf530: mov    rbx,rdi
    0x2cdf533: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdf538: mov    r15d,eax
    0x2cdf53b: call   1f9e480 <GameCore::Lua::IPlayerWMDs::GetTypeName()@plt>
    0x2cdf540: mov    rdi,rbx
    0x2cdf543: mov    esi,ebp
    0x2cdf545: mov    rdx,rax
    0x2cdf548: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdf54d: test   al,al
    0x2cdf54f: je     2cdf59f
    0x2cdf551: mov    rdi,rbx
    0x2cdf554: mov    esi,ebp
    0x2cdf556: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdf55b: mov    r13b,0x1
    0x2cdf55e: cmp    eax,0x5
    0x2cdf561: jne    2cdf5df
    0x2cdf563: lea    rdx,[rip+0x229da3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdf56a: mov    rdi,rbx
    0x2cdf56d: mov    esi,ebp
    0x2cdf56f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdf574: mov    esi,0xffffffff
    0x2cdf579: mov    rdi,rbx
    0x2cdf57c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdf581: cmp    eax,0x2
    0x2cdf584: jne    2cdf5df
    0x2cdf586: mov    esi,0xffffffff
    0x2cdf58b: mov    rdi,rbx
    0x2cdf58e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdf593: mov    r12,rax
    0x2cdf596: test   r12,r12
    0x2cdf599: sete   r13b
    0x2cdf59d: jmp    2cdf5e2
    0x2cdf59f: mov    r13b,0x1
    0x2cdf5a2: xor    r12d,r12d
    0x2cdf5a5: test   r13b,r13b
    0x2cdf5a8: je     2cdf5cd
    0x2cdf5aa: test   r14b,r14b
    0x2cdf5ad: je     2cdf5cd
    0x2cdf5af: cmp    ebp,0x1
    0x2cdf5b2: jne    2cdf5c5
    0x2cdf5b4: lea    rsi,[rip+0x229d5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdf5bb: xor    eax,eax
    0x2cdf5bd: mov    rdi,rbx
    0x2cdf5c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdf5c5: mov    rdi,rbx
    0x2cdf5c8: call   1fa0d20 <GameCore::Lua::IPlayerWMDs::HandleMissingInstance(lua_State*)@plt>
    0x2cdf5cd: mov    rax,r12
    0x2cdf5d0: add    rsp,0x8
    0x2cdf5d4: pop    rbx
    0x2cdf5d5: pop    r12
    0x2cdf5d7: pop    r13
    0x2cdf5d9: pop    r14
    0x2cdf5db: pop    r15
    0x2cdf5dd: pop    rbp
    0x2cdf5de: ret
    0x2cdf5df: xor    r12d,r12d
    0x2cdf5e2: mov    rdi,rbx
    0x2cdf5e5: mov    esi,r15d
    0x2cdf5e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdf5ed: test   r13b,r13b
    0x2cdf5f0: jne    2cdf5aa
    0x2cdf5f2: jmp    2cdf5cd
    */
    throw "TODO: reconstruct 0x2cdf520";
}
// XP2 pending 0x2cdf510
void GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdf510: lea    rsi,[rip+0x229ddd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdf517: xor    eax,eax
    0x2cdf519: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdf510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>
// XP2 pending 0x2cb44c0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::Push(lua_State * L, GameCore::Quests::Manager * pkType) {
    /* XP2 assembly
    0x2cb44c0: push   rbp
    0x2cb44c1: push   r15
    0x2cb44c3: push   r14
    0x2cb44c5: push   rbx
    0x2cb44c6: push   rax
    0x2cb44c7: mov    r14,rsi
    0x2cb44ca: mov    rbx,rdi
    0x2cb44cd: test   r14,r14
    0x2cb44d0: je     2cb46f8
    0x2cb44d6: call   1e24300 <GameCore::Lua::IQuestsManager::GetTypeName()@plt>
    0x2cb44db: mov    rdi,rbx
    0x2cb44de: mov    rsi,rax
    0x2cb44e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb44e6: mov    esi,0xffffffff
    0x2cb44eb: mov    rdi,rbx
    0x2cb44ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb44f3: test   eax,eax
    0x2cb44f5: je     2cb45db
    0x2cb44fb: mov    esi,0x1
    0x2cb4500: mov    rdi,rbx
    0x2cb4503: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4508: xor    esi,esi
    0x2cb450a: xor    edx,edx
    0x2cb450c: mov    rdi,rbx
    0x2cb450f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4514: lea    rsi,[rip+0x255578]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb451b: mov    rdi,rbx
    0x2cb451e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4523: xor    esi,esi
    0x2cb4525: xor    edx,edx
    0x2cb4527: mov    rdi,rbx
    0x2cb452a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb452f: xor    esi,esi
    0x2cb4531: xor    edx,edx
    0x2cb4533: mov    rdi,rbx
    0x2cb4536: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb453b: lea    rsi,[rip+0x25555d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb4542: mov    rdi,rbx
    0x2cb4545: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb454a: lea    rsi,[rip+0x2b18fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb4551: mov    rdi,rbx
    0x2cb4554: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4559: mov    esi,0xfffffffd
    0x2cb455e: mov    rdi,rbx
    0x2cb4561: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4566: mov    esi,0xfffffffe
    0x2cb456b: mov    rdi,rbx
    0x2cb456e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb4573: mov    esi,0xfffffffd
    0x2cb4578: mov    rdi,rbx
    0x2cb457b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb4580: lea    rsi,[rip+0x2c109d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb4587: mov    rdi,rbx
    0x2cb458a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb458f: call   1e24300 <GameCore::Lua::IQuestsManager::GetTypeName()@plt>
    0x2cb4594: mov    rdi,rbx
    0x2cb4597: mov    rsi,rax
    0x2cb459a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb459f: mov    esi,0xfffffffd
    0x2cb45a4: mov    rdi,rbx
    0x2cb45a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb45ac: mov    esi,0xffffffff
    0x2cb45b1: mov    rdi,rbx
    0x2cb45b4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb45b9: call   1e24300 <GameCore::Lua::IQuestsManager::GetTypeName()@plt>
    0x2cb45be: mov    rdi,rbx
    0x2cb45c1: mov    rsi,rax
    0x2cb45c4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb45c9: mov    rdi,rbx
    0x2cb45cc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb45d1: mov    rdi,rbx
    0x2cb45d4: mov    esi,eax
    0x2cb45d6: call   1f3b740 <GameCore::Lua::IQuestsManager::PushMethods(lua_State*, int)@plt>
    0x2cb45db: mov    rdi,rbx
    0x2cb45de: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb45e3: mov    r15d,eax
    0x2cb45e6: lea    rsi,[rip+0x2554a6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb45ed: mov    rdi,rbx
    0x2cb45f0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb45f5: mov    esi,0xfffffffe
    0x2cb45fa: mov    rdi,rbx
    0x2cb45fd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4602: mov    rdi,rbx
    0x2cb4605: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb460a: mov    ebp,eax
    0x2cb460c: mov    rdi,rbx
    0x2cb460f: mov    rsi,r14
    0x2cb4612: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4617: mov    esi,0xfffffffe
    0x2cb461c: mov    rdi,rbx
    0x2cb461f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb4624: mov    esi,0xffffffff
    0x2cb4629: mov    rdi,rbx
    0x2cb462c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb4631: test   eax,eax
    0x2cb4633: je     2cb46d9
    0x2cb4639: mov    esi,0x1
    0x2cb463e: mov    rdi,rbx
    0x2cb4641: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb4646: xor    esi,esi
    0x2cb4648: mov    edx,0x1
    0x2cb464d: mov    rdi,rbx
    0x2cb4650: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4655: mov    rdi,rbx
    0x2cb4658: mov    rsi,r14
    0x2cb465b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb4660: lea    rdx,[rip+0x254ca6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb4667: mov    esi,0xfffffffe
    0x2cb466c: mov    rdi,rbx
    0x2cb466f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb4674: xor    esi,esi
    0x2cb4676: mov    edx,0x1
    0x2cb467b: mov    rdi,rbx
    0x2cb467e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb4683: lea    rsi,[rip+0x25541c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb468a: mov    rdi,rbx
    0x2cb468d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb4692: mov    rdi,rbx
    0x2cb4695: mov    esi,r15d
    0x2cb4698: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb469d: mov    esi,0xfffffffd
    0x2cb46a2: mov    rdi,rbx
    0x2cb46a5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb46aa: mov    esi,0xfffffffe
    0x2cb46af: mov    rdi,rbx
    0x2cb46b2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb46b7: mov    rdi,rbx
    0x2cb46ba: mov    rsi,r14
    0x2cb46bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb46c2: mov    esi,0xfffffffe
    0x2cb46c7: mov    rdi,rbx
    0x2cb46ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb46cf: mov    rdi,rbx
    0x2cb46d2: mov    esi,ebp
    0x2cb46d4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb46d9: mov    rdi,rbx
    0x2cb46dc: mov    esi,ebp
    0x2cb46de: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb46e3: mov    rdi,rbx
    0x2cb46e6: mov    esi,r15d
    0x2cb46e9: add    rsp,0x8
    0x2cb46ed: pop    rbx
    0x2cb46ee: pop    r14
    0x2cb46f0: pop    r15
    0x2cb46f2: pop    rbp
    0x2cb46f3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb46f8: mov    rdi,rbx
    0x2cb46fb: add    rsp,0x8
    0x2cb46ff: pop    rbx
    0x2cb4700: pop    r14
    0x2cb4702: pop    r15
    0x2cb4704: pop    rbp
    0x2cb4705: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb44c0";
}
// XP2 pending 0x2cdf720
GameCore::Quests::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cdf720: push   rbp
    0x2cdf721: push   r15
    0x2cdf723: push   r14
    0x2cdf725: push   r13
    0x2cdf727: push   r12
    0x2cdf729: push   rbx
    0x2cdf72a: push   rax
    0x2cdf72b: mov    r14d,edx
    0x2cdf72e: mov    ebp,esi
    0x2cdf730: mov    rbx,rdi
    0x2cdf733: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdf738: mov    r15d,eax
    0x2cdf73b: call   1e24300 <GameCore::Lua::IQuestsManager::GetTypeName()@plt>
    0x2cdf740: mov    rdi,rbx
    0x2cdf743: mov    esi,ebp
    0x2cdf745: mov    rdx,rax
    0x2cdf748: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cdf74d: test   al,al
    0x2cdf74f: je     2cdf79f
    0x2cdf751: mov    rdi,rbx
    0x2cdf754: mov    esi,ebp
    0x2cdf756: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdf75b: mov    r13b,0x1
    0x2cdf75e: cmp    eax,0x5
    0x2cdf761: jne    2cdf7df
    0x2cdf763: lea    rdx,[rip+0x229ba3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cdf76a: mov    rdi,rbx
    0x2cdf76d: mov    esi,ebp
    0x2cdf76f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cdf774: mov    esi,0xffffffff
    0x2cdf779: mov    rdi,rbx
    0x2cdf77c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdf781: cmp    eax,0x2
    0x2cdf784: jne    2cdf7df
    0x2cdf786: mov    esi,0xffffffff
    0x2cdf78b: mov    rdi,rbx
    0x2cdf78e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cdf793: mov    r12,rax
    0x2cdf796: test   r12,r12
    0x2cdf799: sete   r13b
    0x2cdf79d: jmp    2cdf7e2
    0x2cdf79f: mov    r13b,0x1
    0x2cdf7a2: xor    r12d,r12d
    0x2cdf7a5: test   r13b,r13b
    0x2cdf7a8: je     2cdf7cd
    0x2cdf7aa: test   r14b,r14b
    0x2cdf7ad: je     2cdf7cd
    0x2cdf7af: cmp    ebp,0x1
    0x2cdf7b2: jne    2cdf7c5
    0x2cdf7b4: lea    rsi,[rip+0x229b5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cdf7bb: xor    eax,eax
    0x2cdf7bd: mov    rdi,rbx
    0x2cdf7c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cdf7c5: mov    rdi,rbx
    0x2cdf7c8: call   1f54ef0 <GameCore::Lua::IQuestsManager::HandleMissingInstance(lua_State*)@plt>
    0x2cdf7cd: mov    rax,r12
    0x2cdf7d0: add    rsp,0x8
    0x2cdf7d4: pop    rbx
    0x2cdf7d5: pop    r12
    0x2cdf7d7: pop    r13
    0x2cdf7d9: pop    r14
    0x2cdf7db: pop    r15
    0x2cdf7dd: pop    rbp
    0x2cdf7de: ret
    0x2cdf7df: xor    r12d,r12d
    0x2cdf7e2: mov    rdi,rbx
    0x2cdf7e5: mov    esi,r15d
    0x2cdf7e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cdf7ed: test   r13b,r13b
    0x2cdf7f0: jne    2cdf7aa
    0x2cdf7f2: jmp    2cdf7cd
    */
    throw "TODO: reconstruct 0x2cdf720";
}
// XP2 pending 0x2cdf710
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cdf710: mov    eax,0x2
    0x2cdf715: ret
    */
    throw "TODO: reconstruct 0x2cdf710";
}
// XP2 pending 0x2cdf660
void GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdf660: lea    rsi,[rip+0x229c8d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2cdf667: xor    eax,eax
    0x2cdf669: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2cdf660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>
// XP2 pending 0x2cb3db0
void GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::Push(lua_State * L, GameCore::Trade::Manager * pkType) {
    /* XP2 assembly
    0x2cb3db0: push   rbp
    0x2cb3db1: push   r15
    0x2cb3db3: push   r14
    0x2cb3db5: push   rbx
    0x2cb3db6: push   rax
    0x2cb3db7: mov    r14,rsi
    0x2cb3dba: mov    rbx,rdi
    0x2cb3dbd: test   r14,r14
    0x2cb3dc0: je     2cb3fe8
    0x2cb3dc6: call   1ec8d60 <GameCore::Lua::ITradeManager::GetTypeName()@plt>
    0x2cb3dcb: mov    rdi,rbx
    0x2cb3dce: mov    rsi,rax
    0x2cb3dd1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb3dd6: mov    esi,0xffffffff
    0x2cb3ddb: mov    rdi,rbx
    0x2cb3dde: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb3de3: test   eax,eax
    0x2cb3de5: je     2cb3ecb
    0x2cb3deb: mov    esi,0x1
    0x2cb3df0: mov    rdi,rbx
    0x2cb3df3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb3df8: xor    esi,esi
    0x2cb3dfa: xor    edx,edx
    0x2cb3dfc: mov    rdi,rbx
    0x2cb3dff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb3e04: lea    rsi,[rip+0x255c88]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb3e0b: mov    rdi,rbx
    0x2cb3e0e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3e13: xor    esi,esi
    0x2cb3e15: xor    edx,edx
    0x2cb3e17: mov    rdi,rbx
    0x2cb3e1a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb3e1f: xor    esi,esi
    0x2cb3e21: xor    edx,edx
    0x2cb3e23: mov    rdi,rbx
    0x2cb3e26: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb3e2b: lea    rsi,[rip+0x255c6d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cb3e32: mov    rdi,rbx
    0x2cb3e35: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3e3a: lea    rsi,[rip+0x2b200d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cb3e41: mov    rdi,rbx
    0x2cb3e44: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3e49: mov    esi,0xfffffffd
    0x2cb3e4e: mov    rdi,rbx
    0x2cb3e51: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb3e56: mov    esi,0xfffffffe
    0x2cb3e5b: mov    rdi,rbx
    0x2cb3e5e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb3e63: mov    esi,0xfffffffd
    0x2cb3e68: mov    rdi,rbx
    0x2cb3e6b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb3e70: lea    rsi,[rip+0x2c17ad]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cb3e77: mov    rdi,rbx
    0x2cb3e7a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3e7f: call   1ec8d60 <GameCore::Lua::ITradeManager::GetTypeName()@plt>
    0x2cb3e84: mov    rdi,rbx
    0x2cb3e87: mov    rsi,rax
    0x2cb3e8a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3e8f: mov    esi,0xfffffffd
    0x2cb3e94: mov    rdi,rbx
    0x2cb3e97: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb3e9c: mov    esi,0xffffffff
    0x2cb3ea1: mov    rdi,rbx
    0x2cb3ea4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb3ea9: call   1ec8d60 <GameCore::Lua::ITradeManager::GetTypeName()@plt>
    0x2cb3eae: mov    rdi,rbx
    0x2cb3eb1: mov    rsi,rax
    0x2cb3eb4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb3eb9: mov    rdi,rbx
    0x2cb3ebc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb3ec1: mov    rdi,rbx
    0x2cb3ec4: mov    esi,eax
    0x2cb3ec6: call   1ecf130 <GameCore::Lua::ITradeManager::PushMethods(lua_State*, int)@plt>
    0x2cb3ecb: mov    rdi,rbx
    0x2cb3ece: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb3ed3: mov    r15d,eax
    0x2cb3ed6: lea    rsi,[rip+0x255bb6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cb3edd: mov    rdi,rbx
    0x2cb3ee0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3ee5: mov    esi,0xfffffffe
    0x2cb3eea: mov    rdi,rbx
    0x2cb3eed: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb3ef2: mov    rdi,rbx
    0x2cb3ef5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb3efa: mov    ebp,eax
    0x2cb3efc: mov    rdi,rbx
    0x2cb3eff: mov    rsi,r14
    0x2cb3f02: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb3f07: mov    esi,0xfffffffe
    0x2cb3f0c: mov    rdi,rbx
    0x2cb3f0f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cb3f14: mov    esi,0xffffffff
    0x2cb3f19: mov    rdi,rbx
    0x2cb3f1c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb3f21: test   eax,eax
    0x2cb3f23: je     2cb3fc9
    0x2cb3f29: mov    esi,0x1
    0x2cb3f2e: mov    rdi,rbx
    0x2cb3f31: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb3f36: xor    esi,esi
    0x2cb3f38: mov    edx,0x1
    0x2cb3f3d: mov    rdi,rbx
    0x2cb3f40: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb3f45: mov    rdi,rbx
    0x2cb3f48: mov    rsi,r14
    0x2cb3f4b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb3f50: lea    rdx,[rip+0x2553b6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb3f57: mov    esi,0xfffffffe
    0x2cb3f5c: mov    rdi,rbx
    0x2cb3f5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb3f64: xor    esi,esi
    0x2cb3f66: mov    edx,0x1
    0x2cb3f6b: mov    rdi,rbx
    0x2cb3f6e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb3f73: lea    rsi,[rip+0x255b2c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb3f7a: mov    rdi,rbx
    0x2cb3f7d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb3f82: mov    rdi,rbx
    0x2cb3f85: mov    esi,r15d
    0x2cb3f88: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb3f8d: mov    esi,0xfffffffd
    0x2cb3f92: mov    rdi,rbx
    0x2cb3f95: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb3f9a: mov    esi,0xfffffffe
    0x2cb3f9f: mov    rdi,rbx
    0x2cb3fa2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb3fa7: mov    rdi,rbx
    0x2cb3faa: mov    rsi,r14
    0x2cb3fad: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cb3fb2: mov    esi,0xfffffffe
    0x2cb3fb7: mov    rdi,rbx
    0x2cb3fba: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb3fbf: mov    rdi,rbx
    0x2cb3fc2: mov    esi,ebp
    0x2cb3fc4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb3fc9: mov    rdi,rbx
    0x2cb3fcc: mov    esi,ebp
    0x2cb3fce: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb3fd3: mov    rdi,rbx
    0x2cb3fd6: mov    esi,r15d
    0x2cb3fd9: add    rsp,0x8
    0x2cb3fdd: pop    rbx
    0x2cb3fde: pop    r14
    0x2cb3fe0: pop    r15
    0x2cb3fe2: pop    rbp
    0x2cb3fe3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cb3fe8: mov    rdi,rbx
    0x2cb3feb: add    rsp,0x8
    0x2cb3fef: pop    rbx
    0x2cb3ff0: pop    r14
    0x2cb3ff2: pop    r15
    0x2cb3ff4: pop    rbp
    0x2cb3ff5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb3db0";
}
// XP2 pending 0x2ce0f70
GameCore::Trade::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ce0f70: push   rbp
    0x2ce0f71: push   r15
    0x2ce0f73: push   r14
    0x2ce0f75: push   r13
    0x2ce0f77: push   r12
    0x2ce0f79: push   rbx
    0x2ce0f7a: push   rax
    0x2ce0f7b: mov    r14d,edx
    0x2ce0f7e: mov    ebp,esi
    0x2ce0f80: mov    rbx,rdi
    0x2ce0f83: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce0f88: mov    r15d,eax
    0x2ce0f8b: call   1ec8d60 <GameCore::Lua::ITradeManager::GetTypeName()@plt>
    0x2ce0f90: mov    rdi,rbx
    0x2ce0f93: mov    esi,ebp
    0x2ce0f95: mov    rdx,rax
    0x2ce0f98: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce0f9d: test   al,al
    0x2ce0f9f: je     2ce0fef
    0x2ce0fa1: mov    rdi,rbx
    0x2ce0fa4: mov    esi,ebp
    0x2ce0fa6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce0fab: mov    r13b,0x1
    0x2ce0fae: cmp    eax,0x5
    0x2ce0fb1: jne    2ce102f
    0x2ce0fb3: lea    rdx,[rip+0x228353]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce0fba: mov    rdi,rbx
    0x2ce0fbd: mov    esi,ebp
    0x2ce0fbf: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce0fc4: mov    esi,0xffffffff
    0x2ce0fc9: mov    rdi,rbx
    0x2ce0fcc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce0fd1: cmp    eax,0x2
    0x2ce0fd4: jne    2ce102f
    0x2ce0fd6: mov    esi,0xffffffff
    0x2ce0fdb: mov    rdi,rbx
    0x2ce0fde: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ce0fe3: mov    r12,rax
    0x2ce0fe6: test   r12,r12
    0x2ce0fe9: sete   r13b
    0x2ce0fed: jmp    2ce1032
    0x2ce0fef: mov    r13b,0x1
    0x2ce0ff2: xor    r12d,r12d
    0x2ce0ff5: test   r13b,r13b
    0x2ce0ff8: je     2ce101d
    0x2ce0ffa: test   r14b,r14b
    0x2ce0ffd: je     2ce101d
    0x2ce0fff: cmp    ebp,0x1
    0x2ce1002: jne    2ce1015
    0x2ce1004: lea    rsi,[rip+0x22830d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ce100b: xor    eax,eax
    0x2ce100d: mov    rdi,rbx
    0x2ce1010: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ce1015: mov    rdi,rbx
    0x2ce1018: call   1e32d90 <GameCore::Lua::ITradeManager::HandleMissingInstance(lua_State*)@plt>
    0x2ce101d: mov    rax,r12
    0x2ce1020: add    rsp,0x8
    0x2ce1024: pop    rbx
    0x2ce1025: pop    r12
    0x2ce1027: pop    r13
    0x2ce1029: pop    r14
    0x2ce102b: pop    r15
    0x2ce102d: pop    rbp
    0x2ce102e: ret
    0x2ce102f: xor    r12d,r12d
    0x2ce1032: mov    rdi,rbx
    0x2ce1035: mov    esi,r15d
    0x2ce1038: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ce103d: test   r13b,r13b
    0x2ce1040: jne    2ce0ffa
    0x2ce1042: jmp    2ce101d
    */
    throw "TODO: reconstruct 0x2ce0f70";
}
// XP2 pending 0x2ce0f60
void GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce0f60: lea    rsi,[rip+0x22838d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce0f67: xor    eax,eax
    0x2ce0f69: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce0f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>
// XP2 pending 0x2cca580
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State * L, GameCore::Unit::Instance * pkType) {
    /* XP2 assembly
    0x2cca580: push   rbp
    0x2cca581: push   r15
    0x2cca583: push   r14
    0x2cca585: push   rbx
    0x2cca586: push   rax
    0x2cca587: mov    r14,rsi
    0x2cca58a: mov    rbx,rdi
    0x2cca58d: test   r14,r14
    0x2cca590: je     2cca7b8
    0x2cca596: call   1ece8e0 <GameCore::Lua::IUnit::GetTypeName()@plt>
    0x2cca59b: mov    rdi,rbx
    0x2cca59e: mov    rsi,rax
    0x2cca5a1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cca5a6: mov    esi,0xffffffff
    0x2cca5ab: mov    rdi,rbx
    0x2cca5ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cca5b3: test   eax,eax
    0x2cca5b5: je     2cca69b
    0x2cca5bb: mov    esi,0x1
    0x2cca5c0: mov    rdi,rbx
    0x2cca5c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cca5c8: xor    esi,esi
    0x2cca5ca: xor    edx,edx
    0x2cca5cc: mov    rdi,rbx
    0x2cca5cf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cca5d4: lea    rsi,[rip+0x23f4b8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cca5db: mov    rdi,rbx
    0x2cca5de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca5e3: xor    esi,esi
    0x2cca5e5: xor    edx,edx
    0x2cca5e7: mov    rdi,rbx
    0x2cca5ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cca5ef: xor    esi,esi
    0x2cca5f1: xor    edx,edx
    0x2cca5f3: mov    rdi,rbx
    0x2cca5f6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cca5fb: lea    rsi,[rip+0x23f49d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2cca602: mov    rdi,rbx
    0x2cca605: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca60a: lea    rsi,[rip+0x29b83d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2cca611: mov    rdi,rbx
    0x2cca614: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca619: mov    esi,0xfffffffd
    0x2cca61e: mov    rdi,rbx
    0x2cca621: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cca626: mov    esi,0xfffffffe
    0x2cca62b: mov    rdi,rbx
    0x2cca62e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cca633: mov    esi,0xfffffffd
    0x2cca638: mov    rdi,rbx
    0x2cca63b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cca640: lea    rsi,[rip+0x2aafdd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2cca647: mov    rdi,rbx
    0x2cca64a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca64f: call   1ece8e0 <GameCore::Lua::IUnit::GetTypeName()@plt>
    0x2cca654: mov    rdi,rbx
    0x2cca657: mov    rsi,rax
    0x2cca65a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca65f: mov    esi,0xfffffffd
    0x2cca664: mov    rdi,rbx
    0x2cca667: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cca66c: mov    esi,0xffffffff
    0x2cca671: mov    rdi,rbx
    0x2cca674: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cca679: call   1ece8e0 <GameCore::Lua::IUnit::GetTypeName()@plt>
    0x2cca67e: mov    rdi,rbx
    0x2cca681: mov    rsi,rax
    0x2cca684: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cca689: mov    rdi,rbx
    0x2cca68c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cca691: mov    rdi,rbx
    0x2cca694: mov    esi,eax
    0x2cca696: call   1ef4540 <GameCore::Lua::IUnit::PushMethods(lua_State*, int)@plt>
    0x2cca69b: mov    rdi,rbx
    0x2cca69e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cca6a3: mov    r15d,eax
    0x2cca6a6: lea    rsi,[rip+0x23f3e6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2cca6ad: mov    rdi,rbx
    0x2cca6b0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca6b5: mov    esi,0xfffffffe
    0x2cca6ba: mov    rdi,rbx
    0x2cca6bd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cca6c2: mov    rdi,rbx
    0x2cca6c5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cca6ca: mov    ebp,eax
    0x2cca6cc: mov    rdi,rbx
    0x2cca6cf: mov    rsi,r14
    0x2cca6d2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cca6d7: mov    esi,0xfffffffe
    0x2cca6dc: mov    rdi,rbx
    0x2cca6df: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2cca6e4: mov    esi,0xffffffff
    0x2cca6e9: mov    rdi,rbx
    0x2cca6ec: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cca6f1: test   eax,eax
    0x2cca6f3: je     2cca799
    0x2cca6f9: mov    esi,0x1
    0x2cca6fe: mov    rdi,rbx
    0x2cca701: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cca706: xor    esi,esi
    0x2cca708: mov    edx,0x1
    0x2cca70d: mov    rdi,rbx
    0x2cca710: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cca715: mov    rdi,rbx
    0x2cca718: mov    rsi,r14
    0x2cca71b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cca720: lea    rdx,[rip+0x23ebe6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cca727: mov    esi,0xfffffffe
    0x2cca72c: mov    rdi,rbx
    0x2cca72f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca734: xor    esi,esi
    0x2cca736: mov    edx,0x1
    0x2cca73b: mov    rdi,rbx
    0x2cca73e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cca743: lea    rsi,[rip+0x23f35c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cca74a: mov    rdi,rbx
    0x2cca74d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cca752: mov    rdi,rbx
    0x2cca755: mov    esi,r15d
    0x2cca758: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cca75d: mov    esi,0xfffffffd
    0x2cca762: mov    rdi,rbx
    0x2cca765: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cca76a: mov    esi,0xfffffffe
    0x2cca76f: mov    rdi,rbx
    0x2cca772: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cca777: mov    rdi,rbx
    0x2cca77a: mov    rsi,r14
    0x2cca77d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2cca782: mov    esi,0xfffffffe
    0x2cca787: mov    rdi,rbx
    0x2cca78a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cca78f: mov    rdi,rbx
    0x2cca792: mov    esi,ebp
    0x2cca794: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cca799: mov    rdi,rbx
    0x2cca79c: mov    esi,ebp
    0x2cca79e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cca7a3: mov    rdi,rbx
    0x2cca7a6: mov    esi,r15d
    0x2cca7a9: add    rsp,0x8
    0x2cca7ad: pop    rbx
    0x2cca7ae: pop    r14
    0x2cca7b0: pop    r15
    0x2cca7b2: pop    rbp
    0x2cca7b3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2cca7b8: mov    rdi,rbx
    0x2cca7bb: add    rsp,0x8
    0x2cca7bf: pop    rbx
    0x2cca7c0: pop    r14
    0x2cca7c2: pop    r15
    0x2cca7c4: pop    rbp
    0x2cca7c5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cca580";
}
// XP2 pending 0x2cb50b0
GameCore::Unit::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2cb50b0: push   rbp
    0x2cb50b1: push   r15
    0x2cb50b3: push   r14
    0x2cb50b5: push   r13
    0x2cb50b7: push   r12
    0x2cb50b9: push   rbx
    0x2cb50ba: push   rax
    0x2cb50bb: mov    r14d,edx
    0x2cb50be: mov    ebp,esi
    0x2cb50c0: mov    rbx,rdi
    0x2cb50c3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb50c8: mov    r15d,eax
    0x2cb50cb: call   1ece8e0 <GameCore::Lua::IUnit::GetTypeName()@plt>
    0x2cb50d0: mov    rdi,rbx
    0x2cb50d3: mov    esi,ebp
    0x2cb50d5: mov    rdx,rax
    0x2cb50d8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cb50dd: test   al,al
    0x2cb50df: je     2cb512f
    0x2cb50e1: mov    rdi,rbx
    0x2cb50e4: mov    esi,ebp
    0x2cb50e6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb50eb: mov    r13b,0x1
    0x2cb50ee: cmp    eax,0x5
    0x2cb50f1: jne    2cb516f
    0x2cb50f3: lea    rdx,[rip+0x254213]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2cb50fa: mov    rdi,rbx
    0x2cb50fd: mov    esi,ebp
    0x2cb50ff: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb5104: mov    esi,0xffffffff
    0x2cb5109: mov    rdi,rbx
    0x2cb510c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb5111: cmp    eax,0x2
    0x2cb5114: jne    2cb516f
    0x2cb5116: mov    esi,0xffffffff
    0x2cb511b: mov    rdi,rbx
    0x2cb511e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb5123: mov    r12,rax
    0x2cb5126: test   r12,r12
    0x2cb5129: sete   r13b
    0x2cb512d: jmp    2cb5172
    0x2cb512f: mov    r13b,0x1
    0x2cb5132: xor    r12d,r12d
    0x2cb5135: test   r13b,r13b
    0x2cb5138: je     2cb515d
    0x2cb513a: test   r14b,r14b
    0x2cb513d: je     2cb515d
    0x2cb513f: cmp    ebp,0x1
    0x2cb5142: jne    2cb5155
    0x2cb5144: lea    rsi,[rip+0x2541cd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2cb514b: xor    eax,eax
    0x2cb514d: mov    rdi,rbx
    0x2cb5150: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb5155: mov    rdi,rbx
    0x2cb5158: call   1f993b0 <GameCore::Lua::IUnit::HandleMissingInstance(lua_State*)@plt>
    0x2cb515d: mov    rax,r12
    0x2cb5160: add    rsp,0x8
    0x2cb5164: pop    rbx
    0x2cb5165: pop    r12
    0x2cb5167: pop    r13
    0x2cb5169: pop    r14
    0x2cb516b: pop    r15
    0x2cb516d: pop    rbp
    0x2cb516e: ret
    0x2cb516f: xor    r12d,r12d
    0x2cb5172: mov    rdi,rbx
    0x2cb5175: mov    esi,r15d
    0x2cb5178: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cb517d: test   r13b,r13b
    0x2cb5180: jne    2cb513a
    0x2cb5182: jmp    2cb515d
    */
    throw "TODO: reconstruct 0x2cb50b0";
}
// XP2 pending 0x2ce3910
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ce3910: mov    eax,0x2
    0x2ce3915: ret
    */
    throw "TODO: reconstruct 0x2ce3910";
}
// XP2 pending 0x2ce2f30
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce2f30: lea    rsi,[rip+0x2263bd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce2f37: xor    eax,eax
    0x2ce2f39: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce2f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>
// XP2 pending 0x2ce3640
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::Push(lua_State * L, GameCore::Unit::Instance * pkType) {
    /* XP2 assembly
    0x2ce3640: push   rbp
    0x2ce3641: push   r15
    0x2ce3643: push   r14
    0x2ce3645: push   rbx
    0x2ce3646: push   rax
    0x2ce3647: mov    r14,rsi
    0x2ce364a: mov    rbx,rdi
    0x2ce364d: test   r14,r14
    0x2ce3650: je     2ce3878
    0x2ce3656: call   1ec74e0 <GameCore::Lua::IUnitAbility::GetTypeName()@plt>
    0x2ce365b: mov    rdi,rbx
    0x2ce365e: mov    rsi,rax
    0x2ce3661: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce3666: mov    esi,0xffffffff
    0x2ce366b: mov    rdi,rbx
    0x2ce366e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce3673: test   eax,eax
    0x2ce3675: je     2ce375b
    0x2ce367b: mov    esi,0x1
    0x2ce3680: mov    rdi,rbx
    0x2ce3683: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce3688: xor    esi,esi
    0x2ce368a: xor    edx,edx
    0x2ce368c: mov    rdi,rbx
    0x2ce368f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3694: lea    rsi,[rip+0x2263f8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce369b: mov    rdi,rbx
    0x2ce369e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce36a3: xor    esi,esi
    0x2ce36a5: xor    edx,edx
    0x2ce36a7: mov    rdi,rbx
    0x2ce36aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce36af: xor    esi,esi
    0x2ce36b1: xor    edx,edx
    0x2ce36b3: mov    rdi,rbx
    0x2ce36b6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce36bb: lea    rsi,[rip+0x2263dd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ce36c2: mov    rdi,rbx
    0x2ce36c5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce36ca: lea    rsi,[rip+0x28277d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ce36d1: mov    rdi,rbx
    0x2ce36d4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce36d9: mov    esi,0xfffffffd
    0x2ce36de: mov    rdi,rbx
    0x2ce36e1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce36e6: mov    esi,0xfffffffe
    0x2ce36eb: mov    rdi,rbx
    0x2ce36ee: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce36f3: mov    esi,0xfffffffd
    0x2ce36f8: mov    rdi,rbx
    0x2ce36fb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3700: lea    rsi,[rip+0x291f1d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ce3707: mov    rdi,rbx
    0x2ce370a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce370f: call   1ec74e0 <GameCore::Lua::IUnitAbility::GetTypeName()@plt>
    0x2ce3714: mov    rdi,rbx
    0x2ce3717: mov    rsi,rax
    0x2ce371a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce371f: mov    esi,0xfffffffd
    0x2ce3724: mov    rdi,rbx
    0x2ce3727: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce372c: mov    esi,0xffffffff
    0x2ce3731: mov    rdi,rbx
    0x2ce3734: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce3739: call   1ec74e0 <GameCore::Lua::IUnitAbility::GetTypeName()@plt>
    0x2ce373e: mov    rdi,rbx
    0x2ce3741: mov    rsi,rax
    0x2ce3744: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce3749: mov    rdi,rbx
    0x2ce374c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3751: mov    rdi,rbx
    0x2ce3754: mov    esi,eax
    0x2ce3756: call   1f074d0 <GameCore::Lua::IUnitAbility::PushMethods(lua_State*, int)@plt>
    0x2ce375b: mov    rdi,rbx
    0x2ce375e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3763: mov    r15d,eax
    0x2ce3766: lea    rsi,[rip+0x226326]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce376d: mov    rdi,rbx
    0x2ce3770: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3775: mov    esi,0xfffffffe
    0x2ce377a: mov    rdi,rbx
    0x2ce377d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce3782: mov    rdi,rbx
    0x2ce3785: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce378a: mov    ebp,eax
    0x2ce378c: mov    rdi,rbx
    0x2ce378f: mov    rsi,r14
    0x2ce3792: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3797: mov    esi,0xfffffffe
    0x2ce379c: mov    rdi,rbx
    0x2ce379f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce37a4: mov    esi,0xffffffff
    0x2ce37a9: mov    rdi,rbx
    0x2ce37ac: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce37b1: test   eax,eax
    0x2ce37b3: je     2ce3859
    0x2ce37b9: mov    esi,0x1
    0x2ce37be: mov    rdi,rbx
    0x2ce37c1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce37c6: xor    esi,esi
    0x2ce37c8: mov    edx,0x1
    0x2ce37cd: mov    rdi,rbx
    0x2ce37d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce37d5: mov    rdi,rbx
    0x2ce37d8: mov    rsi,r14
    0x2ce37db: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce37e0: lea    rdx,[rip+0x225b26]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce37e7: mov    esi,0xfffffffe
    0x2ce37ec: mov    rdi,rbx
    0x2ce37ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce37f4: xor    esi,esi
    0x2ce37f6: mov    edx,0x1
    0x2ce37fb: mov    rdi,rbx
    0x2ce37fe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3803: lea    rsi,[rip+0x22629c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ce380a: mov    rdi,rbx
    0x2ce380d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3812: mov    rdi,rbx
    0x2ce3815: mov    esi,r15d
    0x2ce3818: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce381d: mov    esi,0xfffffffd
    0x2ce3822: mov    rdi,rbx
    0x2ce3825: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce382a: mov    esi,0xfffffffe
    0x2ce382f: mov    rdi,rbx
    0x2ce3832: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce3837: mov    rdi,rbx
    0x2ce383a: mov    rsi,r14
    0x2ce383d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3842: mov    esi,0xfffffffe
    0x2ce3847: mov    rdi,rbx
    0x2ce384a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce384f: mov    rdi,rbx
    0x2ce3852: mov    esi,ebp
    0x2ce3854: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3859: mov    rdi,rbx
    0x2ce385c: mov    esi,ebp
    0x2ce385e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce3863: mov    rdi,rbx
    0x2ce3866: mov    esi,r15d
    0x2ce3869: add    rsp,0x8
    0x2ce386d: pop    rbx
    0x2ce386e: pop    r14
    0x2ce3870: pop    r15
    0x2ce3872: pop    rbp
    0x2ce3873: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce3878: mov    rdi,rbx
    0x2ce387b: add    rsp,0x8
    0x2ce387f: pop    rbx
    0x2ce3880: pop    r14
    0x2ce3882: pop    r15
    0x2ce3884: pop    rbp
    0x2ce3885: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce3640";
}
// XP2 pending 0x2ce3ed0
GameCore::Unit::Instance * GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ce3ed0: push   rbp
    0x2ce3ed1: push   r15
    0x2ce3ed3: push   r14
    0x2ce3ed5: push   r13
    0x2ce3ed7: push   r12
    0x2ce3ed9: push   rbx
    0x2ce3eda: push   rax
    0x2ce3edb: mov    r14d,edx
    0x2ce3ede: mov    ebp,esi
    0x2ce3ee0: mov    rbx,rdi
    0x2ce3ee3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3ee8: mov    r15d,eax
    0x2ce3eeb: call   1ec74e0 <GameCore::Lua::IUnitAbility::GetTypeName()@plt>
    0x2ce3ef0: mov    rdi,rbx
    0x2ce3ef3: mov    esi,ebp
    0x2ce3ef5: mov    rdx,rax
    0x2ce3ef8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce3efd: test   al,al
    0x2ce3eff: je     2ce3f4f
    0x2ce3f01: mov    rdi,rbx
    0x2ce3f04: mov    esi,ebp
    0x2ce3f06: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce3f0b: mov    r13b,0x1
    0x2ce3f0e: cmp    eax,0x5
    0x2ce3f11: jne    2ce3f8f
    0x2ce3f13: lea    rdx,[rip+0x2253f3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce3f1a: mov    rdi,rbx
    0x2ce3f1d: mov    esi,ebp
    0x2ce3f1f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce3f24: mov    esi,0xffffffff
    0x2ce3f29: mov    rdi,rbx
    0x2ce3f2c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce3f31: cmp    eax,0x2
    0x2ce3f34: jne    2ce3f8f
    0x2ce3f36: mov    esi,0xffffffff
    0x2ce3f3b: mov    rdi,rbx
    0x2ce3f3e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ce3f43: mov    r12,rax
    0x2ce3f46: test   r12,r12
    0x2ce3f49: sete   r13b
    0x2ce3f4d: jmp    2ce3f92
    0x2ce3f4f: mov    r13b,0x1
    0x2ce3f52: xor    r12d,r12d
    0x2ce3f55: test   r13b,r13b
    0x2ce3f58: je     2ce3f7d
    0x2ce3f5a: test   r14b,r14b
    0x2ce3f5d: je     2ce3f7d
    0x2ce3f5f: cmp    ebp,0x1
    0x2ce3f62: jne    2ce3f75
    0x2ce3f64: lea    rsi,[rip+0x2253ad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ce3f6b: xor    eax,eax
    0x2ce3f6d: mov    rdi,rbx
    0x2ce3f70: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ce3f75: mov    rdi,rbx
    0x2ce3f78: call   1f00a30 <GameCore::Lua::IUnitAbility::HandleMissingInstance(lua_State*)@plt>
    0x2ce3f7d: mov    rax,r12
    0x2ce3f80: add    rsp,0x8
    0x2ce3f84: pop    rbx
    0x2ce3f85: pop    r12
    0x2ce3f87: pop    r13
    0x2ce3f89: pop    r14
    0x2ce3f8b: pop    r15
    0x2ce3f8d: pop    rbp
    0x2ce3f8e: ret
    0x2ce3f8f: xor    r12d,r12d
    0x2ce3f92: mov    rdi,rbx
    0x2ce3f95: mov    esi,r15d
    0x2ce3f98: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ce3f9d: test   r13b,r13b
    0x2ce3fa0: jne    2ce3f5a
    0x2ce3fa2: jmp    2ce3f7d
    */
    throw "TODO: reconstruct 0x2ce3ed0";
}
// XP2 pending 0x2ce3ec0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce3ec0: lea    rsi,[rip+0x22542d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce3ec7: xor    eax,eax
    0x2ce3ec9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce3ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>
// XP2 pending 0x2ce2f40
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::Push(lua_State * L, GameCore::Unit::Experience * pkType) {
    /* XP2 assembly
    0x2ce2f40: push   rbp
    0x2ce2f41: push   r15
    0x2ce2f43: push   r14
    0x2ce2f45: push   rbx
    0x2ce2f46: push   rax
    0x2ce2f47: mov    r14,rsi
    0x2ce2f4a: mov    rbx,rdi
    0x2ce2f4d: test   r14,r14
    0x2ce2f50: je     2ce3178
    0x2ce2f56: call   1f22240 <GameCore::Lua::IUnitExperience::GetTypeName()@plt>
    0x2ce2f5b: mov    rdi,rbx
    0x2ce2f5e: mov    rsi,rax
    0x2ce2f61: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce2f66: mov    esi,0xffffffff
    0x2ce2f6b: mov    rdi,rbx
    0x2ce2f6e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce2f73: test   eax,eax
    0x2ce2f75: je     2ce305b
    0x2ce2f7b: mov    esi,0x1
    0x2ce2f80: mov    rdi,rbx
    0x2ce2f83: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce2f88: xor    esi,esi
    0x2ce2f8a: xor    edx,edx
    0x2ce2f8c: mov    rdi,rbx
    0x2ce2f8f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2f94: lea    rsi,[rip+0x226af8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce2f9b: mov    rdi,rbx
    0x2ce2f9e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce2fa3: xor    esi,esi
    0x2ce2fa5: xor    edx,edx
    0x2ce2fa7: mov    rdi,rbx
    0x2ce2faa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2faf: xor    esi,esi
    0x2ce2fb1: xor    edx,edx
    0x2ce2fb3: mov    rdi,rbx
    0x2ce2fb6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2fbb: lea    rsi,[rip+0x226add]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ce2fc2: mov    rdi,rbx
    0x2ce2fc5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce2fca: lea    rsi,[rip+0x282e7d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ce2fd1: mov    rdi,rbx
    0x2ce2fd4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce2fd9: mov    esi,0xfffffffd
    0x2ce2fde: mov    rdi,rbx
    0x2ce2fe1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce2fe6: mov    esi,0xfffffffe
    0x2ce2feb: mov    rdi,rbx
    0x2ce2fee: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce2ff3: mov    esi,0xfffffffd
    0x2ce2ff8: mov    rdi,rbx
    0x2ce2ffb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3000: lea    rsi,[rip+0x29261d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ce3007: mov    rdi,rbx
    0x2ce300a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce300f: call   1f22240 <GameCore::Lua::IUnitExperience::GetTypeName()@plt>
    0x2ce3014: mov    rdi,rbx
    0x2ce3017: mov    rsi,rax
    0x2ce301a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce301f: mov    esi,0xfffffffd
    0x2ce3024: mov    rdi,rbx
    0x2ce3027: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce302c: mov    esi,0xffffffff
    0x2ce3031: mov    rdi,rbx
    0x2ce3034: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce3039: call   1f22240 <GameCore::Lua::IUnitExperience::GetTypeName()@plt>
    0x2ce303e: mov    rdi,rbx
    0x2ce3041: mov    rsi,rax
    0x2ce3044: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce3049: mov    rdi,rbx
    0x2ce304c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3051: mov    rdi,rbx
    0x2ce3054: mov    esi,eax
    0x2ce3056: call   1e038d0 <GameCore::Lua::IUnitExperience::PushMethods(lua_State*, int)@plt>
    0x2ce305b: mov    rdi,rbx
    0x2ce305e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3063: mov    r15d,eax
    0x2ce3066: lea    rsi,[rip+0x226a26]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce306d: mov    rdi,rbx
    0x2ce3070: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3075: mov    esi,0xfffffffe
    0x2ce307a: mov    rdi,rbx
    0x2ce307d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce3082: mov    rdi,rbx
    0x2ce3085: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce308a: mov    ebp,eax
    0x2ce308c: mov    rdi,rbx
    0x2ce308f: mov    rsi,r14
    0x2ce3092: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3097: mov    esi,0xfffffffe
    0x2ce309c: mov    rdi,rbx
    0x2ce309f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce30a4: mov    esi,0xffffffff
    0x2ce30a9: mov    rdi,rbx
    0x2ce30ac: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce30b1: test   eax,eax
    0x2ce30b3: je     2ce3159
    0x2ce30b9: mov    esi,0x1
    0x2ce30be: mov    rdi,rbx
    0x2ce30c1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce30c6: xor    esi,esi
    0x2ce30c8: mov    edx,0x1
    0x2ce30cd: mov    rdi,rbx
    0x2ce30d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce30d5: mov    rdi,rbx
    0x2ce30d8: mov    rsi,r14
    0x2ce30db: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce30e0: lea    rdx,[rip+0x226226]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce30e7: mov    esi,0xfffffffe
    0x2ce30ec: mov    rdi,rbx
    0x2ce30ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce30f4: xor    esi,esi
    0x2ce30f6: mov    edx,0x1
    0x2ce30fb: mov    rdi,rbx
    0x2ce30fe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3103: lea    rsi,[rip+0x22699c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ce310a: mov    rdi,rbx
    0x2ce310d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3112: mov    rdi,rbx
    0x2ce3115: mov    esi,r15d
    0x2ce3118: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce311d: mov    esi,0xfffffffd
    0x2ce3122: mov    rdi,rbx
    0x2ce3125: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce312a: mov    esi,0xfffffffe
    0x2ce312f: mov    rdi,rbx
    0x2ce3132: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce3137: mov    rdi,rbx
    0x2ce313a: mov    rsi,r14
    0x2ce313d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3142: mov    esi,0xfffffffe
    0x2ce3147: mov    rdi,rbx
    0x2ce314a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce314f: mov    rdi,rbx
    0x2ce3152: mov    esi,ebp
    0x2ce3154: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3159: mov    rdi,rbx
    0x2ce315c: mov    esi,ebp
    0x2ce315e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce3163: mov    rdi,rbx
    0x2ce3166: mov    esi,r15d
    0x2ce3169: add    rsp,0x8
    0x2ce316d: pop    rbx
    0x2ce316e: pop    r14
    0x2ce3170: pop    r15
    0x2ce3172: pop    rbp
    0x2ce3173: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce3178: mov    rdi,rbx
    0x2ce317b: add    rsp,0x8
    0x2ce317f: pop    rbx
    0x2ce3180: pop    r14
    0x2ce3182: pop    r15
    0x2ce3184: pop    rbp
    0x2ce3185: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce2f40";
}
// XP2 pending 0x2ce4320
GameCore::Unit::Experience * GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ce4320: push   rbp
    0x2ce4321: push   r15
    0x2ce4323: push   r14
    0x2ce4325: push   r13
    0x2ce4327: push   r12
    0x2ce4329: push   rbx
    0x2ce432a: push   rax
    0x2ce432b: mov    r14d,edx
    0x2ce432e: mov    ebp,esi
    0x2ce4330: mov    rbx,rdi
    0x2ce4333: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce4338: mov    r15d,eax
    0x2ce433b: call   1f22240 <GameCore::Lua::IUnitExperience::GetTypeName()@plt>
    0x2ce4340: mov    rdi,rbx
    0x2ce4343: mov    esi,ebp
    0x2ce4345: mov    rdx,rax
    0x2ce4348: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce434d: test   al,al
    0x2ce434f: je     2ce439f
    0x2ce4351: mov    rdi,rbx
    0x2ce4354: mov    esi,ebp
    0x2ce4356: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce435b: mov    r13b,0x1
    0x2ce435e: cmp    eax,0x5
    0x2ce4361: jne    2ce43df
    0x2ce4363: lea    rdx,[rip+0x224fa3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce436a: mov    rdi,rbx
    0x2ce436d: mov    esi,ebp
    0x2ce436f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce4374: mov    esi,0xffffffff
    0x2ce4379: mov    rdi,rbx
    0x2ce437c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce4381: cmp    eax,0x2
    0x2ce4384: jne    2ce43df
    0x2ce4386: mov    esi,0xffffffff
    0x2ce438b: mov    rdi,rbx
    0x2ce438e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ce4393: mov    r12,rax
    0x2ce4396: test   r12,r12
    0x2ce4399: sete   r13b
    0x2ce439d: jmp    2ce43e2
    0x2ce439f: mov    r13b,0x1
    0x2ce43a2: xor    r12d,r12d
    0x2ce43a5: test   r13b,r13b
    0x2ce43a8: je     2ce43cd
    0x2ce43aa: test   r14b,r14b
    0x2ce43ad: je     2ce43cd
    0x2ce43af: cmp    ebp,0x1
    0x2ce43b2: jne    2ce43c5
    0x2ce43b4: lea    rsi,[rip+0x224f5d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ce43bb: xor    eax,eax
    0x2ce43bd: mov    rdi,rbx
    0x2ce43c0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ce43c5: mov    rdi,rbx
    0x2ce43c8: call   1f9d7c0 <GameCore::Lua::IUnitExperience::HandleMissingInstance(lua_State*)@plt>
    0x2ce43cd: mov    rax,r12
    0x2ce43d0: add    rsp,0x8
    0x2ce43d4: pop    rbx
    0x2ce43d5: pop    r12
    0x2ce43d7: pop    r13
    0x2ce43d9: pop    r14
    0x2ce43db: pop    r15
    0x2ce43dd: pop    rbp
    0x2ce43de: ret
    0x2ce43df: xor    r12d,r12d
    0x2ce43e2: mov    rdi,rbx
    0x2ce43e5: mov    esi,r15d
    0x2ce43e8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ce43ed: test   r13b,r13b
    0x2ce43f0: jne    2ce43aa
    0x2ce43f2: jmp    2ce43cd
    */
    throw "TODO: reconstruct 0x2ce4320";
}
// XP2 pending 0x2ce44b0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ce44b0: mov    eax,0x2
    0x2ce44b5: ret
    */
    throw "TODO: reconstruct 0x2ce44b0";
}
// XP2 pending 0x2ce4310
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce4310: lea    rsi,[rip+0x224fdd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce4317: xor    eax,eax
    0x2ce4319: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce4310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>
// XP2 pending 0x2ce3190
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::Push(lua_State * L, GameCore::Unit::GreatPerson * pkType) {
    /* XP2 assembly
    0x2ce3190: push   rbp
    0x2ce3191: push   r15
    0x2ce3193: push   r14
    0x2ce3195: push   rbx
    0x2ce3196: push   rax
    0x2ce3197: mov    r14,rsi
    0x2ce319a: mov    rbx,rdi
    0x2ce319d: test   r14,r14
    0x2ce31a0: je     2ce33c8
    0x2ce31a6: call   1ef8850 <GameCore::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x2ce31ab: mov    rdi,rbx
    0x2ce31ae: mov    rsi,rax
    0x2ce31b1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce31b6: mov    esi,0xffffffff
    0x2ce31bb: mov    rdi,rbx
    0x2ce31be: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce31c3: test   eax,eax
    0x2ce31c5: je     2ce32ab
    0x2ce31cb: mov    esi,0x1
    0x2ce31d0: mov    rdi,rbx
    0x2ce31d3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce31d8: xor    esi,esi
    0x2ce31da: xor    edx,edx
    0x2ce31dc: mov    rdi,rbx
    0x2ce31df: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce31e4: lea    rsi,[rip+0x2268a8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce31eb: mov    rdi,rbx
    0x2ce31ee: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce31f3: xor    esi,esi
    0x2ce31f5: xor    edx,edx
    0x2ce31f7: mov    rdi,rbx
    0x2ce31fa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce31ff: xor    esi,esi
    0x2ce3201: xor    edx,edx
    0x2ce3203: mov    rdi,rbx
    0x2ce3206: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce320b: lea    rsi,[rip+0x22688d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ce3212: mov    rdi,rbx
    0x2ce3215: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce321a: lea    rsi,[rip+0x282c2d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ce3221: mov    rdi,rbx
    0x2ce3224: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3229: mov    esi,0xfffffffd
    0x2ce322e: mov    rdi,rbx
    0x2ce3231: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3236: mov    esi,0xfffffffe
    0x2ce323b: mov    rdi,rbx
    0x2ce323e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce3243: mov    esi,0xfffffffd
    0x2ce3248: mov    rdi,rbx
    0x2ce324b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3250: lea    rsi,[rip+0x2923cd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ce3257: mov    rdi,rbx
    0x2ce325a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce325f: call   1ef8850 <GameCore::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x2ce3264: mov    rdi,rbx
    0x2ce3267: mov    rsi,rax
    0x2ce326a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce326f: mov    esi,0xfffffffd
    0x2ce3274: mov    rdi,rbx
    0x2ce3277: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce327c: mov    esi,0xffffffff
    0x2ce3281: mov    rdi,rbx
    0x2ce3284: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce3289: call   1ef8850 <GameCore::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x2ce328e: mov    rdi,rbx
    0x2ce3291: mov    rsi,rax
    0x2ce3294: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce3299: mov    rdi,rbx
    0x2ce329c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce32a1: mov    rdi,rbx
    0x2ce32a4: mov    esi,eax
    0x2ce32a6: call   1e7c500 <GameCore::Lua::IUnitGreatPerson::PushMethods(lua_State*, int)@plt>
    0x2ce32ab: mov    rdi,rbx
    0x2ce32ae: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce32b3: mov    r15d,eax
    0x2ce32b6: lea    rsi,[rip+0x2267d6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce32bd: mov    rdi,rbx
    0x2ce32c0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce32c5: mov    esi,0xfffffffe
    0x2ce32ca: mov    rdi,rbx
    0x2ce32cd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce32d2: mov    rdi,rbx
    0x2ce32d5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce32da: mov    ebp,eax
    0x2ce32dc: mov    rdi,rbx
    0x2ce32df: mov    rsi,r14
    0x2ce32e2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce32e7: mov    esi,0xfffffffe
    0x2ce32ec: mov    rdi,rbx
    0x2ce32ef: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce32f4: mov    esi,0xffffffff
    0x2ce32f9: mov    rdi,rbx
    0x2ce32fc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce3301: test   eax,eax
    0x2ce3303: je     2ce33a9
    0x2ce3309: mov    esi,0x1
    0x2ce330e: mov    rdi,rbx
    0x2ce3311: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce3316: xor    esi,esi
    0x2ce3318: mov    edx,0x1
    0x2ce331d: mov    rdi,rbx
    0x2ce3320: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3325: mov    rdi,rbx
    0x2ce3328: mov    rsi,r14
    0x2ce332b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3330: lea    rdx,[rip+0x225fd6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce3337: mov    esi,0xfffffffe
    0x2ce333c: mov    rdi,rbx
    0x2ce333f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce3344: xor    esi,esi
    0x2ce3346: mov    edx,0x1
    0x2ce334b: mov    rdi,rbx
    0x2ce334e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3353: lea    rsi,[rip+0x22674c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ce335a: mov    rdi,rbx
    0x2ce335d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3362: mov    rdi,rbx
    0x2ce3365: mov    esi,r15d
    0x2ce3368: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce336d: mov    esi,0xfffffffd
    0x2ce3372: mov    rdi,rbx
    0x2ce3375: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce337a: mov    esi,0xfffffffe
    0x2ce337f: mov    rdi,rbx
    0x2ce3382: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce3387: mov    rdi,rbx
    0x2ce338a: mov    rsi,r14
    0x2ce338d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3392: mov    esi,0xfffffffe
    0x2ce3397: mov    rdi,rbx
    0x2ce339a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce339f: mov    rdi,rbx
    0x2ce33a2: mov    esi,ebp
    0x2ce33a4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce33a9: mov    rdi,rbx
    0x2ce33ac: mov    esi,ebp
    0x2ce33ae: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce33b3: mov    rdi,rbx
    0x2ce33b6: mov    esi,r15d
    0x2ce33b9: add    rsp,0x8
    0x2ce33bd: pop    rbx
    0x2ce33be: pop    r14
    0x2ce33c0: pop    r15
    0x2ce33c2: pop    rbp
    0x2ce33c3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce33c8: mov    rdi,rbx
    0x2ce33cb: add    rsp,0x8
    0x2ce33cf: pop    rbx
    0x2ce33d0: pop    r14
    0x2ce33d2: pop    r15
    0x2ce33d4: pop    rbp
    0x2ce33d5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce3190";
}
// XP2 pending 0x2ce47e0
GameCore::Unit::GreatPerson * GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ce47e0: push   rbp
    0x2ce47e1: push   r15
    0x2ce47e3: push   r14
    0x2ce47e5: push   r13
    0x2ce47e7: push   r12
    0x2ce47e9: push   rbx
    0x2ce47ea: push   rax
    0x2ce47eb: mov    r14d,edx
    0x2ce47ee: mov    ebp,esi
    0x2ce47f0: mov    rbx,rdi
    0x2ce47f3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce47f8: mov    r15d,eax
    0x2ce47fb: call   1ef8850 <GameCore::Lua::IUnitGreatPerson::GetTypeName()@plt>
    0x2ce4800: mov    rdi,rbx
    0x2ce4803: mov    esi,ebp
    0x2ce4805: mov    rdx,rax
    0x2ce4808: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce480d: test   al,al
    0x2ce480f: je     2ce485f
    0x2ce4811: mov    rdi,rbx
    0x2ce4814: mov    esi,ebp
    0x2ce4816: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce481b: mov    r13b,0x1
    0x2ce481e: cmp    eax,0x5
    0x2ce4821: jne    2ce489f
    0x2ce4823: lea    rdx,[rip+0x224ae3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce482a: mov    rdi,rbx
    0x2ce482d: mov    esi,ebp
    0x2ce482f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce4834: mov    esi,0xffffffff
    0x2ce4839: mov    rdi,rbx
    0x2ce483c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce4841: cmp    eax,0x2
    0x2ce4844: jne    2ce489f
    0x2ce4846: mov    esi,0xffffffff
    0x2ce484b: mov    rdi,rbx
    0x2ce484e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ce4853: mov    r12,rax
    0x2ce4856: test   r12,r12
    0x2ce4859: sete   r13b
    0x2ce485d: jmp    2ce48a2
    0x2ce485f: mov    r13b,0x1
    0x2ce4862: xor    r12d,r12d
    0x2ce4865: test   r13b,r13b
    0x2ce4868: je     2ce488d
    0x2ce486a: test   r14b,r14b
    0x2ce486d: je     2ce488d
    0x2ce486f: cmp    ebp,0x1
    0x2ce4872: jne    2ce4885
    0x2ce4874: lea    rsi,[rip+0x224a9d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ce487b: xor    eax,eax
    0x2ce487d: mov    rdi,rbx
    0x2ce4880: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ce4885: mov    rdi,rbx
    0x2ce4888: call   1f6fb30 <GameCore::Lua::IUnitGreatPerson::HandleMissingInstance(lua_State*)@plt>
    0x2ce488d: mov    rax,r12
    0x2ce4890: add    rsp,0x8
    0x2ce4894: pop    rbx
    0x2ce4895: pop    r12
    0x2ce4897: pop    r13
    0x2ce4899: pop    r14
    0x2ce489b: pop    r15
    0x2ce489d: pop    rbp
    0x2ce489e: ret
    0x2ce489f: xor    r12d,r12d
    0x2ce48a2: mov    rdi,rbx
    0x2ce48a5: mov    esi,r15d
    0x2ce48a8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ce48ad: test   r13b,r13b
    0x2ce48b0: jne    2ce486a
    0x2ce48b2: jmp    2ce488d
    */
    throw "TODO: reconstruct 0x2ce47e0";
}
// XP2 pending 0x2ce47d0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce47d0: lea    rsi,[rip+0x224b1d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce47d7: xor    eax,eax
    0x2ce47d9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce47d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>
// XP2 pending 0x2ce33e0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::Push(lua_State * L, GameCore::Unit::Religion * pkType) {
    /* XP2 assembly
    0x2ce33e0: push   rbp
    0x2ce33e1: push   r15
    0x2ce33e3: push   r14
    0x2ce33e5: push   rbx
    0x2ce33e6: push   rax
    0x2ce33e7: mov    r14,rsi
    0x2ce33ea: mov    rbx,rdi
    0x2ce33ed: test   r14,r14
    0x2ce33f0: je     2ce3618
    0x2ce33f6: call   1eb4bb0 <GameCore::Lua::IUnitReligion::GetTypeName()@plt>
    0x2ce33fb: mov    rdi,rbx
    0x2ce33fe: mov    rsi,rax
    0x2ce3401: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce3406: mov    esi,0xffffffff
    0x2ce340b: mov    rdi,rbx
    0x2ce340e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce3413: test   eax,eax
    0x2ce3415: je     2ce34fb
    0x2ce341b: mov    esi,0x1
    0x2ce3420: mov    rdi,rbx
    0x2ce3423: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce3428: xor    esi,esi
    0x2ce342a: xor    edx,edx
    0x2ce342c: mov    rdi,rbx
    0x2ce342f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3434: lea    rsi,[rip+0x226658]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce343b: mov    rdi,rbx
    0x2ce343e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3443: xor    esi,esi
    0x2ce3445: xor    edx,edx
    0x2ce3447: mov    rdi,rbx
    0x2ce344a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce344f: xor    esi,esi
    0x2ce3451: xor    edx,edx
    0x2ce3453: mov    rdi,rbx
    0x2ce3456: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce345b: lea    rsi,[rip+0x22663d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2ce3462: mov    rdi,rbx
    0x2ce3465: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce346a: lea    rsi,[rip+0x2829dd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2ce3471: mov    rdi,rbx
    0x2ce3474: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3479: mov    esi,0xfffffffd
    0x2ce347e: mov    rdi,rbx
    0x2ce3481: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce3486: mov    esi,0xfffffffe
    0x2ce348b: mov    rdi,rbx
    0x2ce348e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce3493: mov    esi,0xfffffffd
    0x2ce3498: mov    rdi,rbx
    0x2ce349b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce34a0: lea    rsi,[rip+0x29217d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2ce34a7: mov    rdi,rbx
    0x2ce34aa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce34af: call   1eb4bb0 <GameCore::Lua::IUnitReligion::GetTypeName()@plt>
    0x2ce34b4: mov    rdi,rbx
    0x2ce34b7: mov    rsi,rax
    0x2ce34ba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce34bf: mov    esi,0xfffffffd
    0x2ce34c4: mov    rdi,rbx
    0x2ce34c7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce34cc: mov    esi,0xffffffff
    0x2ce34d1: mov    rdi,rbx
    0x2ce34d4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce34d9: call   1eb4bb0 <GameCore::Lua::IUnitReligion::GetTypeName()@plt>
    0x2ce34de: mov    rdi,rbx
    0x2ce34e1: mov    rsi,rax
    0x2ce34e4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce34e9: mov    rdi,rbx
    0x2ce34ec: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce34f1: mov    rdi,rbx
    0x2ce34f4: mov    esi,eax
    0x2ce34f6: call   1ecddc0 <GameCore::Lua::IUnitReligion::PushMethods(lua_State*, int)@plt>
    0x2ce34fb: mov    rdi,rbx
    0x2ce34fe: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce3503: mov    r15d,eax
    0x2ce3506: lea    rsi,[rip+0x226586]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2ce350d: mov    rdi,rbx
    0x2ce3510: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce3515: mov    esi,0xfffffffe
    0x2ce351a: mov    rdi,rbx
    0x2ce351d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce3522: mov    rdi,rbx
    0x2ce3525: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce352a: mov    ebp,eax
    0x2ce352c: mov    rdi,rbx
    0x2ce352f: mov    rsi,r14
    0x2ce3532: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3537: mov    esi,0xfffffffe
    0x2ce353c: mov    rdi,rbx
    0x2ce353f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2ce3544: mov    esi,0xffffffff
    0x2ce3549: mov    rdi,rbx
    0x2ce354c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce3551: test   eax,eax
    0x2ce3553: je     2ce35f9
    0x2ce3559: mov    esi,0x1
    0x2ce355e: mov    rdi,rbx
    0x2ce3561: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce3566: xor    esi,esi
    0x2ce3568: mov    edx,0x1
    0x2ce356d: mov    rdi,rbx
    0x2ce3570: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce3575: mov    rdi,rbx
    0x2ce3578: mov    rsi,r14
    0x2ce357b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce3580: lea    rdx,[rip+0x225d86]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce3587: mov    esi,0xfffffffe
    0x2ce358c: mov    rdi,rbx
    0x2ce358f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce3594: xor    esi,esi
    0x2ce3596: mov    edx,0x1
    0x2ce359b: mov    rdi,rbx
    0x2ce359e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce35a3: lea    rsi,[rip+0x2264fc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2ce35aa: mov    rdi,rbx
    0x2ce35ad: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce35b2: mov    rdi,rbx
    0x2ce35b5: mov    esi,r15d
    0x2ce35b8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce35bd: mov    esi,0xfffffffd
    0x2ce35c2: mov    rdi,rbx
    0x2ce35c5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce35ca: mov    esi,0xfffffffe
    0x2ce35cf: mov    rdi,rbx
    0x2ce35d2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2ce35d7: mov    rdi,rbx
    0x2ce35da: mov    rsi,r14
    0x2ce35dd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2ce35e2: mov    esi,0xfffffffe
    0x2ce35e7: mov    rdi,rbx
    0x2ce35ea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce35ef: mov    rdi,rbx
    0x2ce35f2: mov    esi,ebp
    0x2ce35f4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ce35f9: mov    rdi,rbx
    0x2ce35fc: mov    esi,ebp
    0x2ce35fe: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce3603: mov    rdi,rbx
    0x2ce3606: mov    esi,r15d
    0x2ce3609: add    rsp,0x8
    0x2ce360d: pop    rbx
    0x2ce360e: pop    r14
    0x2ce3610: pop    r15
    0x2ce3612: pop    rbp
    0x2ce3613: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2ce3618: mov    rdi,rbx
    0x2ce361b: add    rsp,0x8
    0x2ce361f: pop    rbx
    0x2ce3620: pop    r14
    0x2ce3622: pop    r15
    0x2ce3624: pop    rbp
    0x2ce3625: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce33e0";
}
// XP2 pending 0x2ce6100
GameCore::Unit::Religion * GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ce6100: push   rbp
    0x2ce6101: push   r15
    0x2ce6103: push   r14
    0x2ce6105: push   r13
    0x2ce6107: push   r12
    0x2ce6109: push   rbx
    0x2ce610a: push   rax
    0x2ce610b: mov    r14d,edx
    0x2ce610e: mov    ebp,esi
    0x2ce6110: mov    rbx,rdi
    0x2ce6113: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce6118: mov    r15d,eax
    0x2ce611b: call   1eb4bb0 <GameCore::Lua::IUnitReligion::GetTypeName()@plt>
    0x2ce6120: mov    rdi,rbx
    0x2ce6123: mov    esi,ebp
    0x2ce6125: mov    rdx,rax
    0x2ce6128: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce612d: test   al,al
    0x2ce612f: je     2ce617f
    0x2ce6131: mov    rdi,rbx
    0x2ce6134: mov    esi,ebp
    0x2ce6136: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce613b: mov    r13b,0x1
    0x2ce613e: cmp    eax,0x5
    0x2ce6141: jne    2ce61bf
    0x2ce6143: lea    rdx,[rip+0x2231c3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce614a: mov    rdi,rbx
    0x2ce614d: mov    esi,ebp
    0x2ce614f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce6154: mov    esi,0xffffffff
    0x2ce6159: mov    rdi,rbx
    0x2ce615c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce6161: cmp    eax,0x2
    0x2ce6164: jne    2ce61bf
    0x2ce6166: mov    esi,0xffffffff
    0x2ce616b: mov    rdi,rbx
    0x2ce616e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ce6173: mov    r12,rax
    0x2ce6176: test   r12,r12
    0x2ce6179: sete   r13b
    0x2ce617d: jmp    2ce61c2
    0x2ce617f: mov    r13b,0x1
    0x2ce6182: xor    r12d,r12d
    0x2ce6185: test   r13b,r13b
    0x2ce6188: je     2ce61ad
    0x2ce618a: test   r14b,r14b
    0x2ce618d: je     2ce61ad
    0x2ce618f: cmp    ebp,0x1
    0x2ce6192: jne    2ce61a5
    0x2ce6194: lea    rsi,[rip+0x22317d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ce619b: xor    eax,eax
    0x2ce619d: mov    rdi,rbx
    0x2ce61a0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ce61a5: mov    rdi,rbx
    0x2ce61a8: call   1fb4dd0 <GameCore::Lua::IUnitReligion::HandleMissingInstance(lua_State*)@plt>
    0x2ce61ad: mov    rax,r12
    0x2ce61b0: add    rsp,0x8
    0x2ce61b4: pop    rbx
    0x2ce61b5: pop    r12
    0x2ce61b7: pop    r13
    0x2ce61b9: pop    r14
    0x2ce61bb: pop    r15
    0x2ce61bd: pop    rbp
    0x2ce61be: ret
    0x2ce61bf: xor    r12d,r12d
    0x2ce61c2: mov    rdi,rbx
    0x2ce61c5: mov    esi,r15d
    0x2ce61c8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ce61cd: test   r13b,r13b
    0x2ce61d0: jne    2ce618a
    0x2ce61d2: jmp    2ce61ad
    */
    throw "TODO: reconstruct 0x2ce6100";
}
// XP2 pending 0x2ce62a0
const int GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2ce62a0: mov    eax,0x2
    0x2ce62a5: ret
    */
    throw "TODO: reconstruct 0x2ce62a0";
}
// XP2 pending 0x2ce60f0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce60f0: lea    rsi,[rip+0x2231fd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce60f7: xor    eax,eax
    0x2ce60f9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce60f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>
// XP2 pending 0x2ce6710
GameCore::Unit::RockBand * GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2ce6710: push   rbp
    0x2ce6711: push   r15
    0x2ce6713: push   r14
    0x2ce6715: push   r13
    0x2ce6717: push   r12
    0x2ce6719: push   rbx
    0x2ce671a: push   rax
    0x2ce671b: mov    r14d,edx
    0x2ce671e: mov    ebp,esi
    0x2ce6720: mov    rbx,rdi
    0x2ce6723: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce6728: mov    r15d,eax
    0x2ce672b: call   1e0fc80 <GameCore::Lua::IUnitRockBand::GetTypeName()@plt>
    0x2ce6730: mov    rdi,rbx
    0x2ce6733: mov    esi,ebp
    0x2ce6735: mov    rdx,rax
    0x2ce6738: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce673d: test   al,al
    0x2ce673f: je     2ce678f
    0x2ce6741: mov    rdi,rbx
    0x2ce6744: mov    esi,ebp
    0x2ce6746: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce674b: mov    r13b,0x1
    0x2ce674e: cmp    eax,0x5
    0x2ce6751: jne    2ce67cf
    0x2ce6753: lea    rdx,[rip+0x222bb3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2ce675a: mov    rdi,rbx
    0x2ce675d: mov    esi,ebp
    0x2ce675f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce6764: mov    esi,0xffffffff
    0x2ce6769: mov    rdi,rbx
    0x2ce676c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce6771: cmp    eax,0x2
    0x2ce6774: jne    2ce67cf
    0x2ce6776: mov    esi,0xffffffff
    0x2ce677b: mov    rdi,rbx
    0x2ce677e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2ce6783: mov    r12,rax
    0x2ce6786: test   r12,r12
    0x2ce6789: sete   r13b
    0x2ce678d: jmp    2ce67d2
    0x2ce678f: mov    r13b,0x1
    0x2ce6792: xor    r12d,r12d
    0x2ce6795: test   r13b,r13b
    0x2ce6798: je     2ce67bd
    0x2ce679a: test   r14b,r14b
    0x2ce679d: je     2ce67bd
    0x2ce679f: cmp    ebp,0x1
    0x2ce67a2: jne    2ce67b5
    0x2ce67a4: lea    rsi,[rip+0x222b6d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2ce67ab: xor    eax,eax
    0x2ce67ad: mov    rdi,rbx
    0x2ce67b0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ce67b5: mov    rdi,rbx
    0x2ce67b8: call   1eb8d70 <GameCore::Lua::IUnitRockBand::HandleMissingInstance(lua_State*)@plt>
    0x2ce67bd: mov    rax,r12
    0x2ce67c0: add    rsp,0x8
    0x2ce67c4: pop    rbx
    0x2ce67c5: pop    r12
    0x2ce67c7: pop    r13
    0x2ce67c9: pop    r14
    0x2ce67cb: pop    r15
    0x2ce67cd: pop    rbp
    0x2ce67ce: ret
    0x2ce67cf: xor    r12d,r12d
    0x2ce67d2: mov    rdi,rbx
    0x2ce67d5: mov    esi,r15d
    0x2ce67d8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2ce67dd: test   r13b,r13b
    0x2ce67e0: jne    2ce679a
    0x2ce67e2: jmp    2ce67bd
    */
    throw "TODO: reconstruct 0x2ce6710";
}
// XP2 pending 0x2ce66b0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce66b0: lea    rsi,[rip+0x222c3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2ce66b7: xor    eax,eax
    0x2ce66b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2ce66b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>
// XP2 pending 0x2d41720
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::Push(lua_State * L, GameCore::WorldBuilder::City::Manager * pkType) {
    /* XP2 assembly
    0x2d41720: push   rbp
    0x2d41721: push   r15
    0x2d41723: push   r14
    0x2d41725: push   rbx
    0x2d41726: push   rax
    0x2d41727: mov    r14,rsi
    0x2d4172a: mov    rbx,rdi
    0x2d4172d: test   r14,r14
    0x2d41730: je     2d41958
    0x2d41736: call   1eca660 <GameCore::Lua::IWorldBuilderCityManager::GetTypeName()@plt>
    0x2d4173b: mov    rdi,rbx
    0x2d4173e: mov    rsi,rax
    0x2d41741: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d41746: mov    esi,0xffffffff
    0x2d4174b: mov    rdi,rbx
    0x2d4174e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41753: test   eax,eax
    0x2d41755: je     2d4183b
    0x2d4175b: mov    esi,0x1
    0x2d41760: mov    rdi,rbx
    0x2d41763: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41768: xor    esi,esi
    0x2d4176a: xor    edx,edx
    0x2d4176c: mov    rdi,rbx
    0x2d4176f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41774: lea    rsi,[rip+0x1c8318]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d4177b: mov    rdi,rbx
    0x2d4177e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41783: xor    esi,esi
    0x2d41785: xor    edx,edx
    0x2d41787: mov    rdi,rbx
    0x2d4178a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d4178f: xor    esi,esi
    0x2d41791: xor    edx,edx
    0x2d41793: mov    rdi,rbx
    0x2d41796: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d4179b: lea    rsi,[rip+0x1c82fd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2d417a2: mov    rdi,rbx
    0x2d417a5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d417aa: lea    rsi,[rip+0x22469d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2d417b1: mov    rdi,rbx
    0x2d417b4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d417b9: mov    esi,0xfffffffd
    0x2d417be: mov    rdi,rbx
    0x2d417c1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d417c6: mov    esi,0xfffffffe
    0x2d417cb: mov    rdi,rbx
    0x2d417ce: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d417d3: mov    esi,0xfffffffd
    0x2d417d8: mov    rdi,rbx
    0x2d417db: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d417e0: lea    rsi,[rip+0x233e3d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d417e7: mov    rdi,rbx
    0x2d417ea: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d417ef: call   1eca660 <GameCore::Lua::IWorldBuilderCityManager::GetTypeName()@plt>
    0x2d417f4: mov    rdi,rbx
    0x2d417f7: mov    rsi,rax
    0x2d417fa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d417ff: mov    esi,0xfffffffd
    0x2d41804: mov    rdi,rbx
    0x2d41807: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d4180c: mov    esi,0xffffffff
    0x2d41811: mov    rdi,rbx
    0x2d41814: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41819: call   1eca660 <GameCore::Lua::IWorldBuilderCityManager::GetTypeName()@plt>
    0x2d4181e: mov    rdi,rbx
    0x2d41821: mov    rsi,rax
    0x2d41824: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d41829: mov    rdi,rbx
    0x2d4182c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41831: mov    rdi,rbx
    0x2d41834: mov    esi,eax
    0x2d41836: call   1faaf20 <GameCore::Lua::IWorldBuilderCityManager::PushMethods(lua_State*, int)@plt>
    0x2d4183b: mov    rdi,rbx
    0x2d4183e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41843: mov    r15d,eax
    0x2d41846: lea    rsi,[rip+0x1c8246]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d4184d: mov    rdi,rbx
    0x2d41850: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41855: mov    esi,0xfffffffe
    0x2d4185a: mov    rdi,rbx
    0x2d4185d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41862: mov    rdi,rbx
    0x2d41865: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4186a: mov    ebp,eax
    0x2d4186c: mov    rdi,rbx
    0x2d4186f: mov    rsi,r14
    0x2d41872: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41877: mov    esi,0xfffffffe
    0x2d4187c: mov    rdi,rbx
    0x2d4187f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41884: mov    esi,0xffffffff
    0x2d41889: mov    rdi,rbx
    0x2d4188c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41891: test   eax,eax
    0x2d41893: je     2d41939
    0x2d41899: mov    esi,0x1
    0x2d4189e: mov    rdi,rbx
    0x2d418a1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d418a6: xor    esi,esi
    0x2d418a8: mov    edx,0x1
    0x2d418ad: mov    rdi,rbx
    0x2d418b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d418b5: mov    rdi,rbx
    0x2d418b8: mov    rsi,r14
    0x2d418bb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d418c0: lea    rdx,[rip+0x1c7a46]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d418c7: mov    esi,0xfffffffe
    0x2d418cc: mov    rdi,rbx
    0x2d418cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d418d4: xor    esi,esi
    0x2d418d6: mov    edx,0x1
    0x2d418db: mov    rdi,rbx
    0x2d418de: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d418e3: lea    rsi,[rip+0x1c81bc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2d418ea: mov    rdi,rbx
    0x2d418ed: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d418f2: mov    rdi,rbx
    0x2d418f5: mov    esi,r15d
    0x2d418f8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d418fd: mov    esi,0xfffffffd
    0x2d41902: mov    rdi,rbx
    0x2d41905: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d4190a: mov    esi,0xfffffffe
    0x2d4190f: mov    rdi,rbx
    0x2d41912: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41917: mov    rdi,rbx
    0x2d4191a: mov    rsi,r14
    0x2d4191d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41922: mov    esi,0xfffffffe
    0x2d41927: mov    rdi,rbx
    0x2d4192a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d4192f: mov    rdi,rbx
    0x2d41932: mov    esi,ebp
    0x2d41934: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41939: mov    rdi,rbx
    0x2d4193c: mov    esi,ebp
    0x2d4193e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41943: mov    rdi,rbx
    0x2d41946: mov    esi,r15d
    0x2d41949: add    rsp,0x8
    0x2d4194d: pop    rbx
    0x2d4194e: pop    r14
    0x2d41950: pop    r15
    0x2d41952: pop    rbp
    0x2d41953: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41958: mov    rdi,rbx
    0x2d4195b: add    rsp,0x8
    0x2d4195f: pop    rbx
    0x2d41960: pop    r14
    0x2d41962: pop    r15
    0x2d41964: pop    rbp
    0x2d41965: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d41720";
}
// XP2 pending 0x2d40250
GameCore::WorldBuilder::City::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d40250: push   rbp
    0x2d40251: push   r15
    0x2d40253: push   r14
    0x2d40255: push   r13
    0x2d40257: push   r12
    0x2d40259: push   rbx
    0x2d4025a: push   rax
    0x2d4025b: mov    r14d,edx
    0x2d4025e: mov    ebp,esi
    0x2d40260: mov    rbx,rdi
    0x2d40263: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d40268: mov    r15d,eax
    0x2d4026b: call   1eca660 <GameCore::Lua::IWorldBuilderCityManager::GetTypeName()@plt>
    0x2d40270: mov    rdi,rbx
    0x2d40273: mov    esi,ebp
    0x2d40275: mov    rdx,rax
    0x2d40278: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2d4027d: test   al,al
    0x2d4027f: je     2d402cf
    0x2d40281: mov    rdi,rbx
    0x2d40284: mov    esi,ebp
    0x2d40286: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d4028b: mov    r13b,0x1
    0x2d4028e: cmp    eax,0x5
    0x2d40291: jne    2d4030f
    0x2d40293: lea    rdx,[rip+0x1c9073]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d4029a: mov    rdi,rbx
    0x2d4029d: mov    esi,ebp
    0x2d4029f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d402a4: mov    esi,0xffffffff
    0x2d402a9: mov    rdi,rbx
    0x2d402ac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d402b1: cmp    eax,0x2
    0x2d402b4: jne    2d4030f
    0x2d402b6: mov    esi,0xffffffff
    0x2d402bb: mov    rdi,rbx
    0x2d402be: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2d402c3: mov    r12,rax
    0x2d402c6: test   r12,r12
    0x2d402c9: sete   r13b
    0x2d402cd: jmp    2d40312
    0x2d402cf: mov    r13b,0x1
    0x2d402d2: xor    r12d,r12d
    0x2d402d5: test   r13b,r13b
    0x2d402d8: je     2d402fd
    0x2d402da: test   r14b,r14b
    0x2d402dd: je     2d402fd
    0x2d402df: cmp    ebp,0x1
    0x2d402e2: jne    2d402f5
    0x2d402e4: lea    rsi,[rip+0x1c902d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2d402eb: xor    eax,eax
    0x2d402ed: mov    rdi,rbx
    0x2d402f0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2d402f5: mov    rdi,rbx
    0x2d402f8: call   1f41740 <GameCore::Lua::IWorldBuilderCityManager::HandleMissingInstance(lua_State*)@plt>
    0x2d402fd: mov    rax,r12
    0x2d40300: add    rsp,0x8
    0x2d40304: pop    rbx
    0x2d40305: pop    r12
    0x2d40307: pop    r13
    0x2d40309: pop    r14
    0x2d4030b: pop    r15
    0x2d4030d: pop    rbp
    0x2d4030e: ret
    0x2d4030f: xor    r12d,r12d
    0x2d40312: mov    rdi,rbx
    0x2d40315: mov    esi,r15d
    0x2d40318: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2d4031d: test   r13b,r13b
    0x2d40320: jne    2d402da
    0x2d40322: jmp    2d402fd
    */
    throw "TODO: reconstruct 0x2d40250";
}
// XP2 pending 0x2d40240
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d40240: lea    rsi,[rip+0x1c90ad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2d40247: xor    eax,eax
    0x2d40249: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d40240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>
// XP2 pending 0x2d41e40
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::Push(lua_State * L, GameCore::WorldBuilder::Configuration::Manager * pkType) {
    /* XP2 assembly
    0x2d41e40: push   rbp
    0x2d41e41: push   r15
    0x2d41e43: push   r14
    0x2d41e45: push   rbx
    0x2d41e46: push   rax
    0x2d41e47: mov    r14,rsi
    0x2d41e4a: mov    rbx,rdi
    0x2d41e4d: test   r14,r14
    0x2d41e50: je     2d42078
    0x2d41e56: call   1f62120 <GameCore::Lua::IWorldBuilderConfigurationManager::GetTypeName()@plt>
    0x2d41e5b: mov    rdi,rbx
    0x2d41e5e: mov    rsi,rax
    0x2d41e61: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d41e66: mov    esi,0xffffffff
    0x2d41e6b: mov    rdi,rbx
    0x2d41e6e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41e73: test   eax,eax
    0x2d41e75: je     2d41f5b
    0x2d41e7b: mov    esi,0x1
    0x2d41e80: mov    rdi,rbx
    0x2d41e83: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41e88: xor    esi,esi
    0x2d41e8a: xor    edx,edx
    0x2d41e8c: mov    rdi,rbx
    0x2d41e8f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41e94: lea    rsi,[rip+0x1c7bf8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d41e9b: mov    rdi,rbx
    0x2d41e9e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41ea3: xor    esi,esi
    0x2d41ea5: xor    edx,edx
    0x2d41ea7: mov    rdi,rbx
    0x2d41eaa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41eaf: xor    esi,esi
    0x2d41eb1: xor    edx,edx
    0x2d41eb3: mov    rdi,rbx
    0x2d41eb6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41ebb: lea    rsi,[rip+0x1c7bdd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2d41ec2: mov    rdi,rbx
    0x2d41ec5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41eca: lea    rsi,[rip+0x223f7d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2d41ed1: mov    rdi,rbx
    0x2d41ed4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41ed9: mov    esi,0xfffffffd
    0x2d41ede: mov    rdi,rbx
    0x2d41ee1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41ee6: mov    esi,0xfffffffe
    0x2d41eeb: mov    rdi,rbx
    0x2d41eee: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41ef3: mov    esi,0xfffffffd
    0x2d41ef8: mov    rdi,rbx
    0x2d41efb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41f00: lea    rsi,[rip+0x23371d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d41f07: mov    rdi,rbx
    0x2d41f0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41f0f: call   1f62120 <GameCore::Lua::IWorldBuilderConfigurationManager::GetTypeName()@plt>
    0x2d41f14: mov    rdi,rbx
    0x2d41f17: mov    rsi,rax
    0x2d41f1a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41f1f: mov    esi,0xfffffffd
    0x2d41f24: mov    rdi,rbx
    0x2d41f27: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41f2c: mov    esi,0xffffffff
    0x2d41f31: mov    rdi,rbx
    0x2d41f34: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41f39: call   1f62120 <GameCore::Lua::IWorldBuilderConfigurationManager::GetTypeName()@plt>
    0x2d41f3e: mov    rdi,rbx
    0x2d41f41: mov    rsi,rax
    0x2d41f44: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d41f49: mov    rdi,rbx
    0x2d41f4c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41f51: mov    rdi,rbx
    0x2d41f54: mov    esi,eax
    0x2d41f56: call   1e692c0 <GameCore::Lua::IWorldBuilderConfigurationManager::PushMethods(lua_State*, int)@plt>
    0x2d41f5b: mov    rdi,rbx
    0x2d41f5e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41f63: mov    r15d,eax
    0x2d41f66: lea    rsi,[rip+0x1c7b26]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d41f6d: mov    rdi,rbx
    0x2d41f70: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41f75: mov    esi,0xfffffffe
    0x2d41f7a: mov    rdi,rbx
    0x2d41f7d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41f82: mov    rdi,rbx
    0x2d41f85: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41f8a: mov    ebp,eax
    0x2d41f8c: mov    rdi,rbx
    0x2d41f8f: mov    rsi,r14
    0x2d41f92: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41f97: mov    esi,0xfffffffe
    0x2d41f9c: mov    rdi,rbx
    0x2d41f9f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41fa4: mov    esi,0xffffffff
    0x2d41fa9: mov    rdi,rbx
    0x2d41fac: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41fb1: test   eax,eax
    0x2d41fb3: je     2d42059
    0x2d41fb9: mov    esi,0x1
    0x2d41fbe: mov    rdi,rbx
    0x2d41fc1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41fc6: xor    esi,esi
    0x2d41fc8: mov    edx,0x1
    0x2d41fcd: mov    rdi,rbx
    0x2d41fd0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41fd5: mov    rdi,rbx
    0x2d41fd8: mov    rsi,r14
    0x2d41fdb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41fe0: lea    rdx,[rip+0x1c7326]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d41fe7: mov    esi,0xfffffffe
    0x2d41fec: mov    rdi,rbx
    0x2d41fef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d41ff4: xor    esi,esi
    0x2d41ff6: mov    edx,0x1
    0x2d41ffb: mov    rdi,rbx
    0x2d41ffe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d42003: lea    rsi,[rip+0x1c7a9c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2d4200a: mov    rdi,rbx
    0x2d4200d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d42012: mov    rdi,rbx
    0x2d42015: mov    esi,r15d
    0x2d42018: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d4201d: mov    esi,0xfffffffd
    0x2d42022: mov    rdi,rbx
    0x2d42025: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d4202a: mov    esi,0xfffffffe
    0x2d4202f: mov    rdi,rbx
    0x2d42032: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d42037: mov    rdi,rbx
    0x2d4203a: mov    rsi,r14
    0x2d4203d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d42042: mov    esi,0xfffffffe
    0x2d42047: mov    rdi,rbx
    0x2d4204a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d4204f: mov    rdi,rbx
    0x2d42052: mov    esi,ebp
    0x2d42054: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d42059: mov    rdi,rbx
    0x2d4205c: mov    esi,ebp
    0x2d4205e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d42063: mov    rdi,rbx
    0x2d42066: mov    esi,r15d
    0x2d42069: add    rsp,0x8
    0x2d4206d: pop    rbx
    0x2d4206e: pop    r14
    0x2d42070: pop    r15
    0x2d42072: pop    rbp
    0x2d42073: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d42078: mov    rdi,rbx
    0x2d4207b: add    rsp,0x8
    0x2d4207f: pop    rbx
    0x2d42080: pop    r14
    0x2d42082: pop    r15
    0x2d42084: pop    rbp
    0x2d42085: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d41e40";
}
// XP2 pending 0x2d40930
GameCore::WorldBuilder::Configuration::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d40930: push   rbp
    0x2d40931: push   r15
    0x2d40933: push   r14
    0x2d40935: push   r13
    0x2d40937: push   r12
    0x2d40939: push   rbx
    0x2d4093a: push   rax
    0x2d4093b: mov    r14d,edx
    0x2d4093e: mov    ebp,esi
    0x2d40940: mov    rbx,rdi
    0x2d40943: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d40948: mov    r15d,eax
    0x2d4094b: call   1f62120 <GameCore::Lua::IWorldBuilderConfigurationManager::GetTypeName()@plt>
    0x2d40950: mov    rdi,rbx
    0x2d40953: mov    esi,ebp
    0x2d40955: mov    rdx,rax
    0x2d40958: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2d4095d: test   al,al
    0x2d4095f: je     2d409af
    0x2d40961: mov    rdi,rbx
    0x2d40964: mov    esi,ebp
    0x2d40966: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d4096b: mov    r13b,0x1
    0x2d4096e: cmp    eax,0x5
    0x2d40971: jne    2d409ef
    0x2d40973: lea    rdx,[rip+0x1c8993]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d4097a: mov    rdi,rbx
    0x2d4097d: mov    esi,ebp
    0x2d4097f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d40984: mov    esi,0xffffffff
    0x2d40989: mov    rdi,rbx
    0x2d4098c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d40991: cmp    eax,0x2
    0x2d40994: jne    2d409ef
    0x2d40996: mov    esi,0xffffffff
    0x2d4099b: mov    rdi,rbx
    0x2d4099e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2d409a3: mov    r12,rax
    0x2d409a6: test   r12,r12
    0x2d409a9: sete   r13b
    0x2d409ad: jmp    2d409f2
    0x2d409af: mov    r13b,0x1
    0x2d409b2: xor    r12d,r12d
    0x2d409b5: test   r13b,r13b
    0x2d409b8: je     2d409dd
    0x2d409ba: test   r14b,r14b
    0x2d409bd: je     2d409dd
    0x2d409bf: cmp    ebp,0x1
    0x2d409c2: jne    2d409d5
    0x2d409c4: lea    rsi,[rip+0x1c894d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2d409cb: xor    eax,eax
    0x2d409cd: mov    rdi,rbx
    0x2d409d0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2d409d5: mov    rdi,rbx
    0x2d409d8: call   1ea3600 <GameCore::Lua::IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State*)@plt>
    0x2d409dd: mov    rax,r12
    0x2d409e0: add    rsp,0x8
    0x2d409e4: pop    rbx
    0x2d409e5: pop    r12
    0x2d409e7: pop    r13
    0x2d409e9: pop    r14
    0x2d409eb: pop    r15
    0x2d409ed: pop    rbp
    0x2d409ee: ret
    0x2d409ef: xor    r12d,r12d
    0x2d409f2: mov    rdi,rbx
    0x2d409f5: mov    esi,r15d
    0x2d409f8: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2d409fd: test   r13b,r13b
    0x2d40a00: jne    2d409ba
    0x2d40a02: jmp    2d409dd
    */
    throw "TODO: reconstruct 0x2d40930";
}
// XP2 pending 0x2d40920
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d40920: lea    rsi,[rip+0x1c89cd]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2d40927: xor    eax,eax
    0x2d40929: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d40920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>
// XP2 pending 0x2d41980
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::Push(lua_State * L, GameCore::WorldBuilder::Map::Manager * pkType) {
    /* XP2 assembly
    0x2d41980: push   rbp
    0x2d41981: push   r15
    0x2d41983: push   r14
    0x2d41985: push   rbx
    0x2d41986: push   rax
    0x2d41987: mov    r14,rsi
    0x2d4198a: mov    rbx,rdi
    0x2d4198d: test   r14,r14
    0x2d41990: je     2d41bb8
    0x2d41996: call   1f3bc70 <GameCore::Lua::IWorldBuilderMapManager::GetTypeName()@plt>
    0x2d4199b: mov    rdi,rbx
    0x2d4199e: mov    rsi,rax
    0x2d419a1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d419a6: mov    esi,0xffffffff
    0x2d419ab: mov    rdi,rbx
    0x2d419ae: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d419b3: test   eax,eax
    0x2d419b5: je     2d41a9b
    0x2d419bb: mov    esi,0x1
    0x2d419c0: mov    rdi,rbx
    0x2d419c3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d419c8: xor    esi,esi
    0x2d419ca: xor    edx,edx
    0x2d419cc: mov    rdi,rbx
    0x2d419cf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d419d4: lea    rsi,[rip+0x1c80b8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d419db: mov    rdi,rbx
    0x2d419de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d419e3: xor    esi,esi
    0x2d419e5: xor    edx,edx
    0x2d419e7: mov    rdi,rbx
    0x2d419ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d419ef: xor    esi,esi
    0x2d419f1: xor    edx,edx
    0x2d419f3: mov    rdi,rbx
    0x2d419f6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d419fb: lea    rsi,[rip+0x1c809d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2d41a02: mov    rdi,rbx
    0x2d41a05: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41a0a: lea    rsi,[rip+0x22443d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2d41a11: mov    rdi,rbx
    0x2d41a14: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41a19: mov    esi,0xfffffffd
    0x2d41a1e: mov    rdi,rbx
    0x2d41a21: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41a26: mov    esi,0xfffffffe
    0x2d41a2b: mov    rdi,rbx
    0x2d41a2e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41a33: mov    esi,0xfffffffd
    0x2d41a38: mov    rdi,rbx
    0x2d41a3b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41a40: lea    rsi,[rip+0x233bdd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d41a47: mov    rdi,rbx
    0x2d41a4a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41a4f: call   1f3bc70 <GameCore::Lua::IWorldBuilderMapManager::GetTypeName()@plt>
    0x2d41a54: mov    rdi,rbx
    0x2d41a57: mov    rsi,rax
    0x2d41a5a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41a5f: mov    esi,0xfffffffd
    0x2d41a64: mov    rdi,rbx
    0x2d41a67: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41a6c: mov    esi,0xffffffff
    0x2d41a71: mov    rdi,rbx
    0x2d41a74: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41a79: call   1f3bc70 <GameCore::Lua::IWorldBuilderMapManager::GetTypeName()@plt>
    0x2d41a7e: mov    rdi,rbx
    0x2d41a81: mov    rsi,rax
    0x2d41a84: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d41a89: mov    rdi,rbx
    0x2d41a8c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41a91: mov    rdi,rbx
    0x2d41a94: mov    esi,eax
    0x2d41a96: call   1e8a390 <GameCore::Lua::IWorldBuilderMapManager::PushMethods(lua_State*, int)@plt>
    0x2d41a9b: mov    rdi,rbx
    0x2d41a9e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41aa3: mov    r15d,eax
    0x2d41aa6: lea    rsi,[rip+0x1c7fe6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d41aad: mov    rdi,rbx
    0x2d41ab0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41ab5: mov    esi,0xfffffffe
    0x2d41aba: mov    rdi,rbx
    0x2d41abd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41ac2: mov    rdi,rbx
    0x2d41ac5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41aca: mov    ebp,eax
    0x2d41acc: mov    rdi,rbx
    0x2d41acf: mov    rsi,r14
    0x2d41ad2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41ad7: mov    esi,0xfffffffe
    0x2d41adc: mov    rdi,rbx
    0x2d41adf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41ae4: mov    esi,0xffffffff
    0x2d41ae9: mov    rdi,rbx
    0x2d41aec: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41af1: test   eax,eax
    0x2d41af3: je     2d41b99
    0x2d41af9: mov    esi,0x1
    0x2d41afe: mov    rdi,rbx
    0x2d41b01: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41b06: xor    esi,esi
    0x2d41b08: mov    edx,0x1
    0x2d41b0d: mov    rdi,rbx
    0x2d41b10: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41b15: mov    rdi,rbx
    0x2d41b18: mov    rsi,r14
    0x2d41b1b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41b20: lea    rdx,[rip+0x1c77e6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d41b27: mov    esi,0xfffffffe
    0x2d41b2c: mov    rdi,rbx
    0x2d41b2f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d41b34: xor    esi,esi
    0x2d41b36: mov    edx,0x1
    0x2d41b3b: mov    rdi,rbx
    0x2d41b3e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41b43: lea    rsi,[rip+0x1c7f5c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2d41b4a: mov    rdi,rbx
    0x2d41b4d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41b52: mov    rdi,rbx
    0x2d41b55: mov    esi,r15d
    0x2d41b58: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41b5d: mov    esi,0xfffffffd
    0x2d41b62: mov    rdi,rbx
    0x2d41b65: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41b6a: mov    esi,0xfffffffe
    0x2d41b6f: mov    rdi,rbx
    0x2d41b72: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41b77: mov    rdi,rbx
    0x2d41b7a: mov    rsi,r14
    0x2d41b7d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41b82: mov    esi,0xfffffffe
    0x2d41b87: mov    rdi,rbx
    0x2d41b8a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41b8f: mov    rdi,rbx
    0x2d41b92: mov    esi,ebp
    0x2d41b94: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41b99: mov    rdi,rbx
    0x2d41b9c: mov    esi,ebp
    0x2d41b9e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41ba3: mov    rdi,rbx
    0x2d41ba6: mov    esi,r15d
    0x2d41ba9: add    rsp,0x8
    0x2d41bad: pop    rbx
    0x2d41bae: pop    r14
    0x2d41bb0: pop    r15
    0x2d41bb2: pop    rbp
    0x2d41bb3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41bb8: mov    rdi,rbx
    0x2d41bbb: add    rsp,0x8
    0x2d41bbf: pop    rbx
    0x2d41bc0: pop    r14
    0x2d41bc2: pop    r15
    0x2d41bc4: pop    rbp
    0x2d41bc5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d41980";
}
// XP2 pending 0x2d45550
GameCore::WorldBuilder::Map::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d45550: push   rbp
    0x2d45551: push   r15
    0x2d45553: push   r14
    0x2d45555: push   r13
    0x2d45557: push   r12
    0x2d45559: push   rbx
    0x2d4555a: push   rax
    0x2d4555b: mov    r14d,edx
    0x2d4555e: mov    ebp,esi
    0x2d45560: mov    rbx,rdi
    0x2d45563: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d45568: mov    r15d,eax
    0x2d4556b: call   1f3bc70 <GameCore::Lua::IWorldBuilderMapManager::GetTypeName()@plt>
    0x2d45570: mov    rdi,rbx
    0x2d45573: mov    esi,ebp
    0x2d45575: mov    rdx,rax
    0x2d45578: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2d4557d: test   al,al
    0x2d4557f: je     2d455cf
    0x2d45581: mov    rdi,rbx
    0x2d45584: mov    esi,ebp
    0x2d45586: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d4558b: mov    r13b,0x1
    0x2d4558e: cmp    eax,0x5
    0x2d45591: jne    2d4560f
    0x2d45593: lea    rdx,[rip+0x1c3d73]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d4559a: mov    rdi,rbx
    0x2d4559d: mov    esi,ebp
    0x2d4559f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d455a4: mov    esi,0xffffffff
    0x2d455a9: mov    rdi,rbx
    0x2d455ac: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d455b1: cmp    eax,0x2
    0x2d455b4: jne    2d4560f
    0x2d455b6: mov    esi,0xffffffff
    0x2d455bb: mov    rdi,rbx
    0x2d455be: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2d455c3: mov    r12,rax
    0x2d455c6: test   r12,r12
    0x2d455c9: sete   r13b
    0x2d455cd: jmp    2d45612
    0x2d455cf: mov    r13b,0x1
    0x2d455d2: xor    r12d,r12d
    0x2d455d5: test   r13b,r13b
    0x2d455d8: je     2d455fd
    0x2d455da: test   r14b,r14b
    0x2d455dd: je     2d455fd
    0x2d455df: cmp    ebp,0x1
    0x2d455e2: jne    2d455f5
    0x2d455e4: lea    rsi,[rip+0x1c3d2d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2d455eb: xor    eax,eax
    0x2d455ed: mov    rdi,rbx
    0x2d455f0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2d455f5: mov    rdi,rbx
    0x2d455f8: call   1e190f0 <GameCore::Lua::IWorldBuilderMapManager::HandleMissingInstance(lua_State*)@plt>
    0x2d455fd: mov    rax,r12
    0x2d45600: add    rsp,0x8
    0x2d45604: pop    rbx
    0x2d45605: pop    r12
    0x2d45607: pop    r13
    0x2d45609: pop    r14
    0x2d4560b: pop    r15
    0x2d4560d: pop    rbp
    0x2d4560e: ret
    0x2d4560f: xor    r12d,r12d
    0x2d45612: mov    rdi,rbx
    0x2d45615: mov    esi,r15d
    0x2d45618: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2d4561d: test   r13b,r13b
    0x2d45620: jne    2d455da
    0x2d45622: jmp    2d455fd
    */
    throw "TODO: reconstruct 0x2d45550";
}
// XP2 pending 0x2d45540
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d45540: lea    rsi,[rip+0x1c3dad]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2d45547: xor    eax,eax
    0x2d45549: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d45540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>
// XP2 pending 0x2d41be0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::Push(lua_State * L, GameCore::WorldBuilder::Mod::Manager * pkType) {
    /* XP2 assembly
    0x2d41be0: push   rbp
    0x2d41be1: push   r15
    0x2d41be3: push   r14
    0x2d41be5: push   rbx
    0x2d41be6: push   rax
    0x2d41be7: mov    r14,rsi
    0x2d41bea: mov    rbx,rdi
    0x2d41bed: test   r14,r14
    0x2d41bf0: je     2d41e18
    0x2d41bf6: call   1eae6e0 <GameCore::Lua::IWorldBuilderModManager::GetTypeName()@plt>
    0x2d41bfb: mov    rdi,rbx
    0x2d41bfe: mov    rsi,rax
    0x2d41c01: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d41c06: mov    esi,0xffffffff
    0x2d41c0b: mov    rdi,rbx
    0x2d41c0e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41c13: test   eax,eax
    0x2d41c15: je     2d41cfb
    0x2d41c1b: mov    esi,0x1
    0x2d41c20: mov    rdi,rbx
    0x2d41c23: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41c28: xor    esi,esi
    0x2d41c2a: xor    edx,edx
    0x2d41c2c: mov    rdi,rbx
    0x2d41c2f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41c34: lea    rsi,[rip+0x1c7e58]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d41c3b: mov    rdi,rbx
    0x2d41c3e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41c43: xor    esi,esi
    0x2d41c45: xor    edx,edx
    0x2d41c47: mov    rdi,rbx
    0x2d41c4a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41c4f: xor    esi,esi
    0x2d41c51: xor    edx,edx
    0x2d41c53: mov    rdi,rbx
    0x2d41c56: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41c5b: lea    rsi,[rip+0x1c7e3d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2d41c62: mov    rdi,rbx
    0x2d41c65: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41c6a: lea    rsi,[rip+0x2241dd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2d41c71: mov    rdi,rbx
    0x2d41c74: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41c79: mov    esi,0xfffffffd
    0x2d41c7e: mov    rdi,rbx
    0x2d41c81: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41c86: mov    esi,0xfffffffe
    0x2d41c8b: mov    rdi,rbx
    0x2d41c8e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41c93: mov    esi,0xfffffffd
    0x2d41c98: mov    rdi,rbx
    0x2d41c9b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41ca0: lea    rsi,[rip+0x23397d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d41ca7: mov    rdi,rbx
    0x2d41caa: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41caf: call   1eae6e0 <GameCore::Lua::IWorldBuilderModManager::GetTypeName()@plt>
    0x2d41cb4: mov    rdi,rbx
    0x2d41cb7: mov    rsi,rax
    0x2d41cba: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41cbf: mov    esi,0xfffffffd
    0x2d41cc4: mov    rdi,rbx
    0x2d41cc7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41ccc: mov    esi,0xffffffff
    0x2d41cd1: mov    rdi,rbx
    0x2d41cd4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41cd9: call   1eae6e0 <GameCore::Lua::IWorldBuilderModManager::GetTypeName()@plt>
    0x2d41cde: mov    rdi,rbx
    0x2d41ce1: mov    rsi,rax
    0x2d41ce4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d41ce9: mov    rdi,rbx
    0x2d41cec: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41cf1: mov    rdi,rbx
    0x2d41cf4: mov    esi,eax
    0x2d41cf6: call   1e09f20 <GameCore::Lua::IWorldBuilderModManager::PushMethods(lua_State*, int)@plt>
    0x2d41cfb: mov    rdi,rbx
    0x2d41cfe: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41d03: mov    r15d,eax
    0x2d41d06: lea    rsi,[rip+0x1c7d86]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d41d0d: mov    rdi,rbx
    0x2d41d10: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41d15: mov    esi,0xfffffffe
    0x2d41d1a: mov    rdi,rbx
    0x2d41d1d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41d22: mov    rdi,rbx
    0x2d41d25: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41d2a: mov    ebp,eax
    0x2d41d2c: mov    rdi,rbx
    0x2d41d2f: mov    rsi,r14
    0x2d41d32: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41d37: mov    esi,0xfffffffe
    0x2d41d3c: mov    rdi,rbx
    0x2d41d3f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41d44: mov    esi,0xffffffff
    0x2d41d49: mov    rdi,rbx
    0x2d41d4c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41d51: test   eax,eax
    0x2d41d53: je     2d41df9
    0x2d41d59: mov    esi,0x1
    0x2d41d5e: mov    rdi,rbx
    0x2d41d61: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41d66: xor    esi,esi
    0x2d41d68: mov    edx,0x1
    0x2d41d6d: mov    rdi,rbx
    0x2d41d70: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41d75: mov    rdi,rbx
    0x2d41d78: mov    rsi,r14
    0x2d41d7b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41d80: lea    rdx,[rip+0x1c7586]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d41d87: mov    esi,0xfffffffe
    0x2d41d8c: mov    rdi,rbx
    0x2d41d8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d41d94: xor    esi,esi
    0x2d41d96: mov    edx,0x1
    0x2d41d9b: mov    rdi,rbx
    0x2d41d9e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41da3: lea    rsi,[rip+0x1c7cfc]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2d41daa: mov    rdi,rbx
    0x2d41dad: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41db2: mov    rdi,rbx
    0x2d41db5: mov    esi,r15d
    0x2d41db8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41dbd: mov    esi,0xfffffffd
    0x2d41dc2: mov    rdi,rbx
    0x2d41dc5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41dca: mov    esi,0xfffffffe
    0x2d41dcf: mov    rdi,rbx
    0x2d41dd2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41dd7: mov    rdi,rbx
    0x2d41dda: mov    rsi,r14
    0x2d41ddd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41de2: mov    esi,0xfffffffe
    0x2d41de7: mov    rdi,rbx
    0x2d41dea: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41def: mov    rdi,rbx
    0x2d41df2: mov    esi,ebp
    0x2d41df4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41df9: mov    rdi,rbx
    0x2d41dfc: mov    esi,ebp
    0x2d41dfe: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41e03: mov    rdi,rbx
    0x2d41e06: mov    esi,r15d
    0x2d41e09: add    rsp,0x8
    0x2d41e0d: pop    rbx
    0x2d41e0e: pop    r14
    0x2d41e10: pop    r15
    0x2d41e12: pop    rbp
    0x2d41e13: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41e18: mov    rdi,rbx
    0x2d41e1b: add    rsp,0x8
    0x2d41e1f: pop    rbx
    0x2d41e20: pop    r14
    0x2d41e22: pop    r15
    0x2d41e24: pop    rbp
    0x2d41e25: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d41be0";
}
// XP2 pending 0x2d464c0
GameCore::WorldBuilder::Mod::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d464c0: push   rbp
    0x2d464c1: push   r15
    0x2d464c3: push   r14
    0x2d464c5: push   r13
    0x2d464c7: push   r12
    0x2d464c9: push   rbx
    0x2d464ca: push   rax
    0x2d464cb: mov    r14d,edx
    0x2d464ce: mov    ebp,esi
    0x2d464d0: mov    rbx,rdi
    0x2d464d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d464d8: mov    r15d,eax
    0x2d464db: call   1eae6e0 <GameCore::Lua::IWorldBuilderModManager::GetTypeName()@plt>
    0x2d464e0: mov    rdi,rbx
    0x2d464e3: mov    esi,ebp
    0x2d464e5: mov    rdx,rax
    0x2d464e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2d464ed: test   al,al
    0x2d464ef: je     2d4653f
    0x2d464f1: mov    rdi,rbx
    0x2d464f4: mov    esi,ebp
    0x2d464f6: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d464fb: mov    r13b,0x1
    0x2d464fe: cmp    eax,0x5
    0x2d46501: jne    2d4657f
    0x2d46503: lea    rdx,[rip+0x1c2e03]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d4650a: mov    rdi,rbx
    0x2d4650d: mov    esi,ebp
    0x2d4650f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d46514: mov    esi,0xffffffff
    0x2d46519: mov    rdi,rbx
    0x2d4651c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d46521: cmp    eax,0x2
    0x2d46524: jne    2d4657f
    0x2d46526: mov    esi,0xffffffff
    0x2d4652b: mov    rdi,rbx
    0x2d4652e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2d46533: mov    r12,rax
    0x2d46536: test   r12,r12
    0x2d46539: sete   r13b
    0x2d4653d: jmp    2d46582
    0x2d4653f: mov    r13b,0x1
    0x2d46542: xor    r12d,r12d
    0x2d46545: test   r13b,r13b
    0x2d46548: je     2d4656d
    0x2d4654a: test   r14b,r14b
    0x2d4654d: je     2d4656d
    0x2d4654f: cmp    ebp,0x1
    0x2d46552: jne    2d46565
    0x2d46554: lea    rsi,[rip+0x1c2dbd]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2d4655b: xor    eax,eax
    0x2d4655d: mov    rdi,rbx
    0x2d46560: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2d46565: mov    rdi,rbx
    0x2d46568: call   1e7e200 <GameCore::Lua::IWorldBuilderModManager::HandleMissingInstance(lua_State*)@plt>
    0x2d4656d: mov    rax,r12
    0x2d46570: add    rsp,0x8
    0x2d46574: pop    rbx
    0x2d46575: pop    r12
    0x2d46577: pop    r13
    0x2d46579: pop    r14
    0x2d4657b: pop    r15
    0x2d4657d: pop    rbp
    0x2d4657e: ret
    0x2d4657f: xor    r12d,r12d
    0x2d46582: mov    rdi,rbx
    0x2d46585: mov    esi,r15d
    0x2d46588: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2d4658d: test   r13b,r13b
    0x2d46590: jne    2d4654a
    0x2d46592: jmp    2d4656d
    */
    throw "TODO: reconstruct 0x2d464c0";
}
// XP2 pending 0x2d464b0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d464b0: lea    rsi,[rip+0x1c2e3d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2d464b7: xor    eax,eax
    0x2d464b9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d464b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>
// XP2 pending 0x2d41260
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::Push(lua_State * L, GameCore::WorldBuilder::Player::Manager * pkType) {
    /* XP2 assembly
    0x2d41260: push   rbp
    0x2d41261: push   r15
    0x2d41263: push   r14
    0x2d41265: push   rbx
    0x2d41266: push   rax
    0x2d41267: mov    r14,rsi
    0x2d4126a: mov    rbx,rdi
    0x2d4126d: test   r14,r14
    0x2d41270: je     2d41498
    0x2d41276: call   1f3c4b0 <GameCore::Lua::IWorldBuilderPlayerManager::GetTypeName()@plt>
    0x2d4127b: mov    rdi,rbx
    0x2d4127e: mov    rsi,rax
    0x2d41281: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d41286: mov    esi,0xffffffff
    0x2d4128b: mov    rdi,rbx
    0x2d4128e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41293: test   eax,eax
    0x2d41295: je     2d4137b
    0x2d4129b: mov    esi,0x1
    0x2d412a0: mov    rdi,rbx
    0x2d412a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d412a8: xor    esi,esi
    0x2d412aa: xor    edx,edx
    0x2d412ac: mov    rdi,rbx
    0x2d412af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d412b4: lea    rsi,[rip+0x1c87d8]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d412bb: mov    rdi,rbx
    0x2d412be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d412c3: xor    esi,esi
    0x2d412c5: xor    edx,edx
    0x2d412c7: mov    rdi,rbx
    0x2d412ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d412cf: xor    esi,esi
    0x2d412d1: xor    edx,edx
    0x2d412d3: mov    rdi,rbx
    0x2d412d6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d412db: lea    rsi,[rip+0x1c87bd]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2d412e2: mov    rdi,rbx
    0x2d412e5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d412ea: lea    rsi,[rip+0x224b5d]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2d412f1: mov    rdi,rbx
    0x2d412f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d412f9: mov    esi,0xfffffffd
    0x2d412fe: mov    rdi,rbx
    0x2d41301: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41306: mov    esi,0xfffffffe
    0x2d4130b: mov    rdi,rbx
    0x2d4130e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41313: mov    esi,0xfffffffd
    0x2d41318: mov    rdi,rbx
    0x2d4131b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41320: lea    rsi,[rip+0x2342fd]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d41327: mov    rdi,rbx
    0x2d4132a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4132f: call   1f3c4b0 <GameCore::Lua::IWorldBuilderPlayerManager::GetTypeName()@plt>
    0x2d41334: mov    rdi,rbx
    0x2d41337: mov    rsi,rax
    0x2d4133a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4133f: mov    esi,0xfffffffd
    0x2d41344: mov    rdi,rbx
    0x2d41347: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d4134c: mov    esi,0xffffffff
    0x2d41351: mov    rdi,rbx
    0x2d41354: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d41359: call   1f3c4b0 <GameCore::Lua::IWorldBuilderPlayerManager::GetTypeName()@plt>
    0x2d4135e: mov    rdi,rbx
    0x2d41361: mov    rsi,rax
    0x2d41364: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d41369: mov    rdi,rbx
    0x2d4136c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41371: mov    rdi,rbx
    0x2d41374: mov    esi,eax
    0x2d41376: call   1e41d20 <GameCore::Lua::IWorldBuilderPlayerManager::PushMethods(lua_State*, int)@plt>
    0x2d4137b: mov    rdi,rbx
    0x2d4137e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41383: mov    r15d,eax
    0x2d41386: lea    rsi,[rip+0x1c8706]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d4138d: mov    rdi,rbx
    0x2d41390: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41395: mov    esi,0xfffffffe
    0x2d4139a: mov    rdi,rbx
    0x2d4139d: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d413a2: mov    rdi,rbx
    0x2d413a5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d413aa: mov    ebp,eax
    0x2d413ac: mov    rdi,rbx
    0x2d413af: mov    rsi,r14
    0x2d413b2: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d413b7: mov    esi,0xfffffffe
    0x2d413bc: mov    rdi,rbx
    0x2d413bf: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d413c4: mov    esi,0xffffffff
    0x2d413c9: mov    rdi,rbx
    0x2d413cc: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d413d1: test   eax,eax
    0x2d413d3: je     2d41479
    0x2d413d9: mov    esi,0x1
    0x2d413de: mov    rdi,rbx
    0x2d413e1: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d413e6: xor    esi,esi
    0x2d413e8: mov    edx,0x1
    0x2d413ed: mov    rdi,rbx
    0x2d413f0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d413f5: mov    rdi,rbx
    0x2d413f8: mov    rsi,r14
    0x2d413fb: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41400: lea    rdx,[rip+0x1c7f06]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d41407: mov    esi,0xfffffffe
    0x2d4140c: mov    rdi,rbx
    0x2d4140f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d41414: xor    esi,esi
    0x2d41416: mov    edx,0x1
    0x2d4141b: mov    rdi,rbx
    0x2d4141e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41423: lea    rsi,[rip+0x1c867c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2d4142a: mov    rdi,rbx
    0x2d4142d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41432: mov    rdi,rbx
    0x2d41435: mov    esi,r15d
    0x2d41438: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d4143d: mov    esi,0xfffffffd
    0x2d41442: mov    rdi,rbx
    0x2d41445: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d4144a: mov    esi,0xfffffffe
    0x2d4144f: mov    rdi,rbx
    0x2d41452: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41457: mov    rdi,rbx
    0x2d4145a: mov    rsi,r14
    0x2d4145d: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41462: mov    esi,0xfffffffe
    0x2d41467: mov    rdi,rbx
    0x2d4146a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d4146f: mov    rdi,rbx
    0x2d41472: mov    esi,ebp
    0x2d41474: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41479: mov    rdi,rbx
    0x2d4147c: mov    esi,ebp
    0x2d4147e: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41483: mov    rdi,rbx
    0x2d41486: mov    esi,r15d
    0x2d41489: add    rsp,0x8
    0x2d4148d: pop    rbx
    0x2d4148e: pop    r14
    0x2d41490: pop    r15
    0x2d41492: pop    rbp
    0x2d41493: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d41498: mov    rdi,rbx
    0x2d4149b: add    rsp,0x8
    0x2d4149f: pop    rbx
    0x2d414a0: pop    r14
    0x2d414a2: pop    r15
    0x2d414a4: pop    rbp
    0x2d414a5: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d41260";
}
// XP2 pending 0x2d47ad0
GameCore::WorldBuilder::Player::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d47ad0: push   rbp
    0x2d47ad1: push   r15
    0x2d47ad3: push   r14
    0x2d47ad5: push   r13
    0x2d47ad7: push   r12
    0x2d47ad9: push   rbx
    0x2d47ada: push   rax
    0x2d47adb: mov    r14d,edx
    0x2d47ade: mov    ebp,esi
    0x2d47ae0: mov    rbx,rdi
    0x2d47ae3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47ae8: mov    r15d,eax
    0x2d47aeb: call   1f3c4b0 <GameCore::Lua::IWorldBuilderPlayerManager::GetTypeName()@plt>
    0x2d47af0: mov    rdi,rbx
    0x2d47af3: mov    esi,ebp
    0x2d47af5: mov    rdx,rax
    0x2d47af8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2d47afd: test   al,al
    0x2d47aff: je     2d47b4f
    0x2d47b01: mov    rdi,rbx
    0x2d47b04: mov    esi,ebp
    0x2d47b06: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d47b0b: mov    r13b,0x1
    0x2d47b0e: cmp    eax,0x5
    0x2d47b11: jne    2d47b8f
    0x2d47b13: lea    rdx,[rip+0x1c17f3]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d47b1a: mov    rdi,rbx
    0x2d47b1d: mov    esi,ebp
    0x2d47b1f: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d47b24: mov    esi,0xffffffff
    0x2d47b29: mov    rdi,rbx
    0x2d47b2c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d47b31: cmp    eax,0x2
    0x2d47b34: jne    2d47b8f
    0x2d47b36: mov    esi,0xffffffff
    0x2d47b3b: mov    rdi,rbx
    0x2d47b3e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2d47b43: mov    r12,rax
    0x2d47b46: test   r12,r12
    0x2d47b49: sete   r13b
    0x2d47b4d: jmp    2d47b92
    0x2d47b4f: mov    r13b,0x1
    0x2d47b52: xor    r12d,r12d
    0x2d47b55: test   r13b,r13b
    0x2d47b58: je     2d47b7d
    0x2d47b5a: test   r14b,r14b
    0x2d47b5d: je     2d47b7d
    0x2d47b5f: cmp    ebp,0x1
    0x2d47b62: jne    2d47b75
    0x2d47b64: lea    rsi,[rip+0x1c17ad]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2d47b6b: xor    eax,eax
    0x2d47b6d: mov    rdi,rbx
    0x2d47b70: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2d47b75: mov    rdi,rbx
    0x2d47b78: call   1f98570 <GameCore::Lua::IWorldBuilderPlayerManager::HandleMissingInstance(lua_State*)@plt>
    0x2d47b7d: mov    rax,r12
    0x2d47b80: add    rsp,0x8
    0x2d47b84: pop    rbx
    0x2d47b85: pop    r12
    0x2d47b87: pop    r13
    0x2d47b89: pop    r14
    0x2d47b8b: pop    r15
    0x2d47b8d: pop    rbp
    0x2d47b8e: ret
    0x2d47b8f: xor    r12d,r12d
    0x2d47b92: mov    rdi,rbx
    0x2d47b95: mov    esi,r15d
    0x2d47b98: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2d47b9d: test   r13b,r13b
    0x2d47ba0: jne    2d47b5a
    0x2d47ba2: jmp    2d47b7d
    */
    throw "TODO: reconstruct 0x2d47ad0";
}
// XP2 pending 0x2d47ac0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d47ac0: lea    rsi,[rip+0x1c182d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2d47ac7: xor    eax,eax
    0x2d47ac9: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d47ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>
// XP2 pending 0x2d414c0
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::Push(lua_State * L, GameCore::WorldBuilder::Unit::Manager * pkType) {
    /* XP2 assembly
    0x2d414c0: push   rbp
    0x2d414c1: push   r15
    0x2d414c3: push   r14
    0x2d414c5: push   rbx
    0x2d414c6: push   rax
    0x2d414c7: mov    r14,rsi
    0x2d414ca: mov    rbx,rdi
    0x2d414cd: test   r14,r14
    0x2d414d0: je     2d416f8
    0x2d414d6: call   1ef30a0 <GameCore::Lua::IWorldBuilderUnitManager::GetTypeName()@plt>
    0x2d414db: mov    rdi,rbx
    0x2d414de: mov    rsi,rax
    0x2d414e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d414e6: mov    esi,0xffffffff
    0x2d414eb: mov    rdi,rbx
    0x2d414ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d414f3: test   eax,eax
    0x2d414f5: je     2d415db
    0x2d414fb: mov    esi,0x1
    0x2d41500: mov    rdi,rbx
    0x2d41503: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41508: xor    esi,esi
    0x2d4150a: xor    edx,edx
    0x2d4150c: mov    rdi,rbx
    0x2d4150f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41514: lea    rsi,[rip+0x1c8578]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d4151b: mov    rdi,rbx
    0x2d4151e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41523: xor    esi,esi
    0x2d41525: xor    edx,edx
    0x2d41527: mov    rdi,rbx
    0x2d4152a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d4152f: xor    esi,esi
    0x2d41531: xor    edx,edx
    0x2d41533: mov    rdi,rbx
    0x2d41536: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d4153b: lea    rsi,[rip+0x1c855d]        # 2f09a9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x23f>
    0x2d41542: mov    rdi,rbx
    0x2d41545: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4154a: lea    rsi,[rip+0x2248fd]        # 2f65e4e <Serialization::CurrentVersion+0xe6>
    0x2d41551: mov    rdi,rbx
    0x2d41554: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41559: mov    esi,0xfffffffd
    0x2d4155e: mov    rdi,rbx
    0x2d41561: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41566: mov    esi,0xfffffffe
    0x2d4156b: mov    rdi,rbx
    0x2d4156e: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d41573: mov    esi,0xfffffffd
    0x2d41578: mov    rdi,rbx
    0x2d4157b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d41580: lea    rsi,[rip+0x23409d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d41587: mov    rdi,rbx
    0x2d4158a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4158f: call   1ef30a0 <GameCore::Lua::IWorldBuilderUnitManager::GetTypeName()@plt>
    0x2d41594: mov    rdi,rbx
    0x2d41597: mov    rsi,rax
    0x2d4159a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4159f: mov    esi,0xfffffffd
    0x2d415a4: mov    rdi,rbx
    0x2d415a7: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d415ac: mov    esi,0xffffffff
    0x2d415b1: mov    rdi,rbx
    0x2d415b4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d415b9: call   1ef30a0 <GameCore::Lua::IWorldBuilderUnitManager::GetTypeName()@plt>
    0x2d415be: mov    rdi,rbx
    0x2d415c1: mov    rsi,rax
    0x2d415c4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d415c9: mov    rdi,rbx
    0x2d415cc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d415d1: mov    rdi,rbx
    0x2d415d4: mov    esi,eax
    0x2d415d6: call   1e40b60 <GameCore::Lua::IWorldBuilderUnitManager::PushMethods(lua_State*, int)@plt>
    0x2d415db: mov    rdi,rbx
    0x2d415de: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d415e3: mov    r15d,eax
    0x2d415e6: lea    rsi,[rip+0x1c84a6]        # 2f09a93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x233>
    0x2d415ed: mov    rdi,rbx
    0x2d415f0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d415f5: mov    esi,0xfffffffe
    0x2d415fa: mov    rdi,rbx
    0x2d415fd: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41602: mov    rdi,rbx
    0x2d41605: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4160a: mov    ebp,eax
    0x2d4160c: mov    rdi,rbx
    0x2d4160f: mov    rsi,r14
    0x2d41612: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41617: mov    esi,0xfffffffe
    0x2d4161c: mov    rdi,rbx
    0x2d4161f: call   1e63240 <lua_rawget(lua_State*, int)@plt>
    0x2d41624: mov    esi,0xffffffff
    0x2d41629: mov    rdi,rbx
    0x2d4162c: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d41631: test   eax,eax
    0x2d41633: je     2d416d9
    0x2d41639: mov    esi,0x1
    0x2d4163e: mov    rdi,rbx
    0x2d41641: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d41646: xor    esi,esi
    0x2d41648: mov    edx,0x1
    0x2d4164d: mov    rdi,rbx
    0x2d41650: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41655: mov    rdi,rbx
    0x2d41658: mov    rsi,r14
    0x2d4165b: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d41660: lea    rdx,[rip+0x1c7ca6]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d41667: mov    esi,0xfffffffe
    0x2d4166c: mov    rdi,rbx
    0x2d4166f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d41674: xor    esi,esi
    0x2d41676: mov    edx,0x1
    0x2d4167b: mov    rdi,rbx
    0x2d4167e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d41683: lea    rsi,[rip+0x1c841c]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2d4168a: mov    rdi,rbx
    0x2d4168d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d41692: mov    rdi,rbx
    0x2d41695: mov    esi,r15d
    0x2d41698: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d4169d: mov    esi,0xfffffffd
    0x2d416a2: mov    rdi,rbx
    0x2d416a5: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d416aa: mov    esi,0xfffffffe
    0x2d416af: mov    rdi,rbx
    0x2d416b2: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2d416b7: mov    rdi,rbx
    0x2d416ba: mov    rsi,r14
    0x2d416bd: call   1f3b1d0 <lua_pushlightuserdata(lua_State*, void*)@plt>
    0x2d416c2: mov    esi,0xfffffffe
    0x2d416c7: mov    rdi,rbx
    0x2d416ca: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d416cf: mov    rdi,rbx
    0x2d416d2: mov    esi,ebp
    0x2d416d4: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2d416d9: mov    rdi,rbx
    0x2d416dc: mov    esi,ebp
    0x2d416de: call   1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d416e3: mov    rdi,rbx
    0x2d416e6: mov    esi,r15d
    0x2d416e9: add    rsp,0x8
    0x2d416ed: pop    rbx
    0x2d416ee: pop    r14
    0x2d416f0: pop    r15
    0x2d416f2: pop    rbp
    0x2d416f3: jmp    1e98c10 <lua_remove(lua_State*, int)@plt>
    0x2d416f8: mov    rdi,rbx
    0x2d416fb: add    rsp,0x8
    0x2d416ff: pop    rbx
    0x2d41700: pop    r14
    0x2d41702: pop    r15
    0x2d41704: pop    rbp
    0x2d41705: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d414c0";
}
// XP2 pending 0x2d48160
GameCore::WorldBuilder::Unit::Manager * GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::GetInstance(lua_State * L, int idx, bool bErrorOnFail) {
    /* XP2 assembly
    0x2d48160: push   rbp
    0x2d48161: push   r15
    0x2d48163: push   r14
    0x2d48165: push   r13
    0x2d48167: push   r12
    0x2d48169: push   rbx
    0x2d4816a: push   rax
    0x2d4816b: mov    r14d,edx
    0x2d4816e: mov    ebp,esi
    0x2d48170: mov    rbx,rdi
    0x2d48173: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d48178: mov    r15d,eax
    0x2d4817b: call   1ef30a0 <GameCore::Lua::IWorldBuilderUnitManager::GetTypeName()@plt>
    0x2d48180: mov    rdi,rbx
    0x2d48183: mov    esi,ebp
    0x2d48185: mov    rdx,rax
    0x2d48188: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2d4818d: test   al,al
    0x2d4818f: je     2d481df
    0x2d48191: mov    rdi,rbx
    0x2d48194: mov    esi,ebp
    0x2d48196: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d4819b: mov    r13b,0x1
    0x2d4819e: cmp    eax,0x5
    0x2d481a1: jne    2d4821f
    0x2d481a3: lea    rdx,[rip+0x1c1163]        # 2f0930d <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x18d>
    0x2d481aa: mov    rdi,rbx
    0x2d481ad: mov    esi,ebp
    0x2d481af: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d481b4: mov    esi,0xffffffff
    0x2d481b9: mov    rdi,rbx
    0x2d481bc: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d481c1: cmp    eax,0x2
    0x2d481c4: jne    2d4821f
    0x2d481c6: mov    esi,0xffffffff
    0x2d481cb: mov    rdi,rbx
    0x2d481ce: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2d481d3: mov    r12,rax
    0x2d481d6: test   r12,r12
    0x2d481d9: sete   r13b
    0x2d481dd: jmp    2d48222
    0x2d481df: mov    r13b,0x1
    0x2d481e2: xor    r12d,r12d
    0x2d481e5: test   r13b,r13b
    0x2d481e8: je     2d4820d
    0x2d481ea: test   r14b,r14b
    0x2d481ed: je     2d4820d
    0x2d481ef: cmp    ebp,0x1
    0x2d481f2: jne    2d48205
    0x2d481f4: lea    rsi,[rip+0x1c111d]        # 2f09318 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x198>
    0x2d481fb: xor    eax,eax
    0x2d481fd: mov    rdi,rbx
    0x2d48200: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2d48205: mov    rdi,rbx
    0x2d48208: call   1ec9bb0 <GameCore::Lua::IWorldBuilderUnitManager::HandleMissingInstance(lua_State*)@plt>
    0x2d4820d: mov    rax,r12
    0x2d48210: add    rsp,0x8
    0x2d48214: pop    rbx
    0x2d48215: pop    r12
    0x2d48217: pop    r13
    0x2d48219: pop    r14
    0x2d4821b: pop    r15
    0x2d4821d: pop    rbp
    0x2d4821e: ret
    0x2d4821f: xor    r12d,r12d
    0x2d48222: mov    rdi,rbx
    0x2d48225: mov    esi,r15d
    0x2d48228: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2d4822d: test   r13b,r13b
    0x2d48230: jne    2d481ea
    0x2d48232: jmp    2d4820d
    */
    throw "TODO: reconstruct 0x2d48160";
}
// XP2 pending 0x2d48150
void GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::DefaultHandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d48150: lea    rsi,[rip+0x1c119d]        # 2f092f4 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x174>
    0x2d48157: xor    eax,eax
    0x2d48159: jmp    1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d48150";
}
#endif // XP2 scaffold
