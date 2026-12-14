
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnit
// XP2 pending 0x27ade20
GameCore::Cache::Lua::IUnit::IUnit() {
    /* XP2 assembly
    0x27ade20: mov    rax,QWORD PTR [rip+0x135c801]        # 3b0a628 <vtable for GameCore::Cache::Lua::IUnit+0x52dc8>
    0x27ade27: add    rax,0x10
    0x27ade2b: mov    QWORD PTR [rdi],rax
    0x27ade2e: ret
    */
    throw "TODO: reconstruct 0x27ade20";
}
// XP2 pending 0x27acd90
void GameCore::Cache::Lua::IUnit::Register(lua_State * L) {
    /* XP2 assembly
    0x27acd90: push   r14
    0x27acd92: push   rbx
    0x27acd93: push   rax
    0x27acd94: mov    r14,QWORD PTR [rip+0x135950d]        # 3b062a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::ms_pkInitializer-0xfc698>
    0x27acd9b: cmp    QWORD PTR [r14],0x0
    0x27acd9f: je     27acda9
    0x27acda1: add    rsp,0x8
    0x27acda5: pop    rbx
    0x27acda6: pop    r14
    0x27acda8: ret
    0x27acda9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27acdae: lea    rdx,[rip+0x76684c]        # 2f13601 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x51>
    0x27acdb5: mov    edi,0x8
    0x27acdba: mov    ecx,0x26
    0x27acdbf: mov    r8d,0x33
    0x27acdc5: xor    r9d,r9d
    0x27acdc8: mov    esi,eax
    0x27acdca: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27acdcf: mov    rbx,rax
    0x27acdd2: mov    QWORD PTR [rbx],0x0
    0x27acdd9: mov    rdi,rbx
    0x27acddc: call   1f08910 <GameCore::Cache::Lua::IUnit::IUnit()@plt>
    0x27acde1: mov    rdi,QWORD PTR [r14]
    0x27acde4: mov    QWORD PTR [r14],rbx
    0x27acde7: test   rdi,rdi
    0x27acdea: je     27acda1
    0x27acdec: add    rsp,0x8
    0x27acdf0: pop    rbx
    0x27acdf1: pop    r14
    0x27acdf3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27acd90";
}
// XP2 pending 0x27ace10
void GameCore::Cache::Lua::IUnit::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27ace10: push   rbp
    0x27ace11: push   rbx
    0x27ace12: push   rax
    0x27ace13: mov    ebp,edx
    0x27ace15: mov    rbx,rsi
    0x27ace18: mov    rsi,QWORD PTR [rip+0x1364261]        # 3b11080 <GameCore::Cache::Lua::IUnit::lGetX(lua_State*)+0x1363240>
    0x27ace1f: lea    rcx,[rip+0x75cf8b]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x27ace26: xor    edx,edx
    0x27ace28: xor    r8d,r8d
    0x27ace2b: mov    rdi,rbx
    0x27ace2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ace33: lea    rdx,[rip+0x75cf78]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x27ace3a: mov    rdi,rbx
    0x27ace3d: mov    esi,ebp
    0x27ace3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ace44: mov    rsi,QWORD PTR [rip+0x1362375]        # 3b0f1c0 <GameCore::Cache::Lua::IUnit::lGetY(lua_State*)+0x1361370>
    0x27ace4b: lea    rcx,[rip+0x75cf65]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x27ace52: xor    edx,edx
    0x27ace54: xor    r8d,r8d
    0x27ace57: mov    rdi,rbx
    0x27ace5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ace5f: lea    rdx,[rip+0x75cf52]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x27ace66: mov    rdi,rbx
    0x27ace69: mov    esi,ebp
    0x27ace6b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ace70: mov    rsi,QWORD PTR [rip+0x1361461]        # 3b0e2d8 <GameCore::Cache::Lua::IUnit::lGetLocation(lua_State*)+0x13608d8>
    0x27ace77: lea    rcx,[rip+0x75cf3f]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x27ace7e: xor    edx,edx
    0x27ace80: xor    r8d,r8d
    0x27ace83: mov    rdi,rbx
    0x27ace86: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ace8b: lea    rdx,[rip+0x75cf2c]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x27ace92: mov    rdi,rbx
    0x27ace95: mov    esi,ebp
    0x27ace97: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ace9c: mov    rsi,QWORD PTR [rip+0x1361ecd]        # 3b0ed70 <GameCore::Cache::Lua::IUnit::lGetPlotId(lua_State*)+0x1361330>
    0x27acea3: lea    rcx,[rip+0x7667a9]        # 2f13653 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xa3>
    0x27aceaa: xor    edx,edx
    0x27aceac: xor    r8d,r8d
    0x27aceaf: mov    rdi,rbx
    0x27aceb2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aceb7: lea    rdx,[rip+0x766796]        # 2f13654 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xa4>
    0x27acebe: mov    rdi,rbx
    0x27acec1: mov    esi,ebp
    0x27acec3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acec8: mov    rsi,QWORD PTR [rip+0x1359f99]        # 3b06e68 <GameCore::Cache::Lua::IUnit::lGetArchaeology(lua_State*)+0x13593c8>
    0x27acecf: lea    rcx,[rip+0x766788]        # 2f1365e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xae>
    0x27aced6: xor    edx,edx
    0x27aced8: xor    r8d,r8d
    0x27acedb: mov    rdi,rbx
    0x27acede: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acee3: lea    rdx,[rip+0x766775]        # 2f1365f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xaf>
    0x27aceea: mov    rdi,rbx
    0x27aceed: mov    esi,ebp
    0x27aceef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acef4: mov    rsi,QWORD PTR [rip+0x13710dd]        # 3b1dfd8 <GameCore::Cache::Lua::IUnit::lGetExperience(lua_State*)+0x1370508>
    0x27acefb: lea    rcx,[rip+0x76676c]        # 2f1366e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xbe>
    0x27acf02: xor    edx,edx
    0x27acf04: xor    r8d,r8d
    0x27acf07: mov    rdi,rbx
    0x27acf0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acf0f: lea    rdx,[rip+0x766759]        # 2f1366f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xbf>
    0x27acf16: mov    rdi,rbx
    0x27acf19: mov    esi,ebp
    0x27acf1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acf20: mov    rsi,QWORD PTR [rip+0x1366bd9]        # 3b13b00 <GameCore::Cache::Lua::IUnit::lGetAbility(lua_State*)+0x1366000>
    0x27acf27: lea    rcx,[rip+0x76674f]        # 2f1367d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xcd>
    0x27acf2e: xor    edx,edx
    0x27acf30: xor    r8d,r8d
    0x27acf33: mov    rdi,rbx
    0x27acf36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acf3b: lea    rdx,[rip+0x76673c]        # 2f1367e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xce>
    0x27acf42: mov    rdi,rbx
    0x27acf45: mov    esi,ebp
    0x27acf47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acf4c: mov    rsi,QWORD PTR [rip+0x136fb15]        # 3b1ca68 <GameCore::Cache::Lua::IUnit::lGetGreatPerson(lua_State*)+0x136ef38>
    0x27acf53: lea    rcx,[rip+0x76672f]        # 2f13689 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xd9>
    0x27acf5a: xor    edx,edx
    0x27acf5c: xor    r8d,r8d
    0x27acf5f: mov    rdi,rbx
    0x27acf62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acf67: lea    rdx,[rip+0x76671c]        # 2f1368a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xda>
    0x27acf6e: mov    rdi,rbx
    0x27acf71: mov    esi,ebp
    0x27acf73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acf78: mov    rsi,QWORD PTR [rip+0x1367729]        # 3b146a8 <GameCore::Cache::Lua::IUnit::lGetTrade(lua_State*)+0x1366b48>
    0x27acf7f: lea    rcx,[rip+0x75cf29]        # 2f09eaf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x19f>
    0x27acf86: xor    edx,edx
    0x27acf88: xor    r8d,r8d
    0x27acf8b: mov    rdi,rbx
    0x27acf8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acf93: lea    rdx,[rip+0x75cf16]        # 2f09eb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1a0>
    0x27acf9a: mov    rdi,rbx
    0x27acf9d: mov    esi,ebp
    0x27acf9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acfa4: mov    rsi,QWORD PTR [rip+0x136471d]        # 3b116c8 <GameCore::Cache::Lua::IUnit::lGetID(lua_State*)+0x1363868>
    0x27acfab: lea    rcx,[rip+0x75ce18]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x27acfb2: xor    edx,edx
    0x27acfb4: xor    r8d,r8d
    0x27acfb7: mov    rdi,rbx
    0x27acfba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acfbf: lea    rdx,[rip+0x75ce05]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x27acfc6: mov    rdi,rbx
    0x27acfc9: mov    esi,ebp
    0x27acfcb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acfd0: mov    rsi,QWORD PTR [rip+0x135dee9]        # 3b0aec0 <GameCore::Cache::Lua::IUnit::lGetOwner(lua_State*)+0x135d050>
    0x27acfd7: lea    rcx,[rip+0x75ce02]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x27acfde: xor    edx,edx
    0x27acfe0: xor    r8d,r8d
    0x27acfe3: mov    rdi,rbx
    0x27acfe6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27acfeb: lea    rdx,[rip+0x75cdef]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x27acff2: mov    rdi,rbx
    0x27acff5: mov    esi,ebp
    0x27acff7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27acffc: mov    rsi,QWORD PTR [rip+0x136a3c5]        # 3b173c8 <GameCore::Cache::Lua::IUnit::lGetComponentID(lua_State*)+0x1369838>
    0x27ad003: lea    rcx,[rip+0x75cf84]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x27ad00a: xor    edx,edx
    0x27ad00c: xor    r8d,r8d
    0x27ad00f: mov    rdi,rbx
    0x27ad012: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad017: lea    rdx,[rip+0x75cf71]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x27ad01e: mov    rdi,rbx
    0x27ad021: mov    esi,ebp
    0x27ad023: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad028: mov    rsi,QWORD PTR [rip+0x13739a1]        # 3b209d0 <GameCore::Cache::Lua::IUnit::lGetUnitType(lua_State*)+0x1372b50>
    0x27ad02f: lea    rcx,[rip+0x766663]        # 2f13699 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xe9>
    0x27ad036: xor    edx,edx
    0x27ad038: xor    r8d,r8d
    0x27ad03b: mov    rdi,rbx
    0x27ad03e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad043: lea    rdx,[rip+0x766650]        # 2f1369a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xea>
    0x27ad04a: mov    rdi,rbx
    0x27ad04d: mov    esi,ebp
    0x27ad04f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad054: mov    rsi,QWORD PTR [rip+0x1370c85]        # 3b1dce0 <GameCore::Cache::Lua::IUnit::lGetType(lua_State*)+0x1370110>
    0x27ad05b: lea    rcx,[rip+0x75f89d]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x27ad062: xor    edx,edx
    0x27ad064: xor    r8d,r8d
    0x27ad067: mov    rdi,rbx
    0x27ad06a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad06f: lea    rdx,[rip+0x75f88a]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x27ad076: mov    rdi,rbx
    0x27ad079: mov    esi,ebp
    0x27ad07b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad080: mov    rsi,QWORD PTR [rip+0x136de61]        # 3b1aee8 <GameCore::Cache::Lua::IUnit::lGetOriginalOwner(lua_State*)+0x136d058>
    0x27ad087: lea    rcx,[rip+0x75cd5c]        # 2f09dea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xda>
    0x27ad08e: xor    edx,edx
    0x27ad090: xor    r8d,r8d
    0x27ad093: mov    rdi,rbx
    0x27ad096: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad09b: lea    rdx,[rip+0x75cd49]        # 2f09deb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xdb>
    0x27ad0a2: mov    rdi,rbx
    0x27ad0a5: mov    esi,ebp
    0x27ad0a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad0ac: mov    rsi,QWORD PTR [rip+0x1363e05]        # 3b10eb8 <GameCore::Cache::Lua::IUnit::lIsAutomated(lua_State*)+0x1363018>
    0x27ad0b3: lea    rcx,[rip+0x7665ec]        # 2f136a6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xf6>
    0x27ad0ba: xor    edx,edx
    0x27ad0bc: xor    r8d,r8d
    0x27ad0bf: mov    rdi,rbx
    0x27ad0c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad0c7: lea    rdx,[rip+0x7665d9]        # 2f136a7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xf7>
    0x27ad0ce: mov    rdi,rbx
    0x27ad0d1: mov    esi,ebp
    0x27ad0d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad0d8: mov    rsi,QWORD PTR [rip+0x1369c61]        # 3b16d40 <GameCore::Cache::Lua::IUnit::lIsDelayedDeath(lua_State*)+0x1368e90>
    0x27ad0df: lea    rcx,[rip+0x7665cd]        # 2f136b3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x103>
    0x27ad0e6: xor    edx,edx
    0x27ad0e8: xor    r8d,r8d
    0x27ad0eb: mov    rdi,rbx
    0x27ad0ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad0f3: lea    rdx,[rip+0x7665ba]        # 2f136b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x104>
    0x27ad0fa: mov    rdi,rbx
    0x27ad0fd: mov    esi,ebp
    0x27ad0ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad104: mov    rsi,QWORD PTR [rip+0x1367c5d]        # 3b14d68 <GameCore::Cache::Lua::IUnit::lIsDead(lua_State*)+0x1366ea8>
    0x27ad10b: lea    rcx,[rip+0x7665b1]        # 2f136c3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x113>
    0x27ad112: xor    edx,edx
    0x27ad114: xor    r8d,r8d
    0x27ad117: mov    rdi,rbx
    0x27ad11a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad11f: lea    rdx,[rip+0x76659e]        # 2f136c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x114>
    0x27ad126: mov    rdi,rbx
    0x27ad129: mov    esi,ebp
    0x27ad12b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad130: mov    rsi,QWORD PTR [rip+0x136c4d1]        # 3b19608 <GameCore::Cache::Lua::IUnit::lIsReadyToAutomate(lua_State*)+0x136b738>
    0x27ad137: lea    rcx,[rip+0x76658d]        # 2f136cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x11b>
    0x27ad13e: xor    edx,edx
    0x27ad140: xor    r8d,r8d
    0x27ad143: mov    rdi,rbx
    0x27ad146: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad14b: lea    rdx,[rip+0x76657a]        # 2f136cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x11c>
    0x27ad152: mov    rdi,rbx
    0x27ad155: mov    esi,ebp
    0x27ad157: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad15c: mov    rsi,QWORD PTR [rip+0x135daf5]        # 3b0ac58 <GameCore::Cache::Lua::IUnit::lIsReadyToSelect(lua_State*)+0x135cd78>
    0x27ad163: lea    rcx,[rip+0x766574]        # 2f136de <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x12e>
    0x27ad16a: xor    edx,edx
    0x27ad16c: xor    r8d,r8d
    0x27ad16f: mov    rdi,rbx
    0x27ad172: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad177: lea    rdx,[rip+0x766561]        # 2f136df <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x12f>
    0x27ad17e: mov    rdi,rbx
    0x27ad181: mov    esi,ebp
    0x27ad183: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad188: mov    rsi,QWORD PTR [rip+0x1359079]        # 3b06208 <GameCore::Cache::Lua::IUnit::lIsReadyToMove(lua_State*)+0x1358318>
    0x27ad18f: lea    rcx,[rip+0x766559]        # 2f136ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x13f>
    0x27ad196: xor    edx,edx
    0x27ad198: xor    r8d,r8d
    0x27ad19b: mov    rdi,rbx
    0x27ad19e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad1a3: lea    rdx,[rip+0x766546]        # 2f136f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x140>
    0x27ad1aa: mov    rdi,rbx
    0x27ad1ad: mov    esi,ebp
    0x27ad1af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad1b4: mov    rsi,QWORD PTR [rip+0x135bc0d]        # 3b08dc8 <GameCore::Cache::Lua::IUnit::lIsCannotAttack(lua_State*)+0x135aec8>
    0x27ad1bb: lea    rcx,[rip+0x76653c]        # 2f136fe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x14e>
    0x27ad1c2: xor    edx,edx
    0x27ad1c4: xor    r8d,r8d
    0x27ad1c7: mov    rdi,rbx
    0x27ad1ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad1cf: lea    rdx,[rip+0x766529]        # 2f136ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x14f>
    0x27ad1d6: mov    rdi,rbx
    0x27ad1d9: mov    esi,ebp
    0x27ad1db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad1e0: mov    rsi,QWORD PTR [rip+0x1374119]        # 3b21300 <GameCore::Cache::Lua::IUnit::lIsEmbarked(lua_State*)+0x13733f0>
    0x27ad1e7: lea    rcx,[rip+0x766520]        # 2f1370e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x15e>
    0x27ad1ee: xor    edx,edx
    0x27ad1f0: xor    r8d,r8d
    0x27ad1f3: mov    rdi,rbx
    0x27ad1f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad1fb: lea    rdx,[rip+0x787939]        # 2f34b3b <GameCore::INVALID_ID+0x23>
    0x27ad202: mov    rdi,rbx
    0x27ad205: mov    esi,ebp
    0x27ad207: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad20c: mov    rsi,QWORD PTR [rip+0x1362445]        # 3b0f658 <GameCore::Cache::Lua::IUnit::lIsHuman(lua_State*)+0x1361738>
    0x27ad213: lea    rcx,[rip+0x762e88]        # 2f100a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe2>
    0x27ad21a: xor    edx,edx
    0x27ad21c: xor    r8d,r8d
    0x27ad21f: mov    rdi,rbx
    0x27ad222: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad227: lea    rdx,[rip+0x762e75]        # 2f100a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe3>
    0x27ad22e: mov    rdi,rbx
    0x27ad231: mov    esi,ebp
    0x27ad233: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad238: mov    rsi,QWORD PTR [rip+0x1373011]        # 3b20250 <GameCore::Cache::Lua::IUnit::lHasPendingOperations(lua_State*)+0x1372320>
    0x27ad23f: lea    rcx,[rip+0x7664d4]        # 2f1371a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x16a>
    0x27ad246: xor    edx,edx
    0x27ad248: xor    r8d,r8d
    0x27ad24b: mov    rdi,rbx
    0x27ad24e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad253: lea    rdx,[rip+0x7664c1]        # 2f1371b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x16b>
    0x27ad25a: mov    rdi,rbx
    0x27ad25d: mov    esi,ebp
    0x27ad25f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad264: mov    rsi,QWORD PTR [rip+0x136fac5]        # 3b1cd30 <GameCore::Cache::Lua::IUnit::lHasMovedIntoZOC(lua_State*)+0x136edf0>
    0x27ad26b: lea    rcx,[rip+0x7664be]        # 2f13730 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x180>
    0x27ad272: xor    edx,edx
    0x27ad274: xor    r8d,r8d
    0x27ad277: mov    rdi,rbx
    0x27ad27a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad27f: lea    rdx,[rip+0x787909]        # 2f34b8f <GameCore::INVALID_ID+0x77>
    0x27ad286: mov    rdi,rbx
    0x27ad289: mov    esi,ebp
    0x27ad28b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad290: mov    rsi,QWORD PTR [rip+0x1374ce9]        # 3b21f80 <GameCore::Cache::Lua::IUnit::lHasHiddenVisibility(lua_State*)+0x1374030>
    0x27ad297: lea    rcx,[rip+0x7664a3]        # 2f13741 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x191>
    0x27ad29e: xor    edx,edx
    0x27ad2a0: xor    r8d,r8d
    0x27ad2a3: mov    rdi,rbx
    0x27ad2a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad2ab: lea    rdx,[rip+0x7c4e13]        # 2f720c5 <typeinfo name for GameCore::Unit::Instance+0x2d5>
    0x27ad2b2: mov    rdi,rbx
    0x27ad2b5: mov    esi,ebp
    0x27ad2b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad2bc: mov    rsi,QWORD PTR [rip+0x1358d4d]        # 3b06010 <GameCore::Cache::Lua::IUnit::lIgnoresZOC(lua_State*)+0x13580b0>
    0x27ad2c3: lea    rcx,[rip+0x76648c]        # 2f13756 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1a6>
    0x27ad2ca: xor    edx,edx
    0x27ad2cc: xor    r8d,r8d
    0x27ad2cf: mov    rdi,rbx
    0x27ad2d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad2d7: lea    rdx,[rip+0x7878c4]        # 2f34ba2 <GameCore::INVALID_ID+0x8a>
    0x27ad2de: mov    rdi,rbx
    0x27ad2e1: mov    esi,ebp
    0x27ad2e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad2e8: mov    rsi,QWORD PTR [rip+0x1364789]        # 3b11a78 <GameCore::Cache::Lua::IUnit::lGetCombat(lua_State*)+0x1363b08>
    0x27ad2ef: lea    rcx,[rip+0x76646c]        # 2f13762 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1b2>
    0x27ad2f6: xor    edx,edx
    0x27ad2f8: xor    r8d,r8d
    0x27ad2fb: mov    rdi,rbx
    0x27ad2fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad303: lea    rdx,[rip+0x766459]        # 2f13763 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1b3>
    0x27ad30a: mov    rdi,rbx
    0x27ad30d: mov    esi,ebp
    0x27ad30f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad314: mov    rsi,QWORD PTR [rip+0x1362b75]        # 3b0fe90 <GameCore::Cache::Lua::IUnit::lGetRangedCombat(lua_State*)+0x1361f10>
    0x27ad31b: lea    rcx,[rip+0x76644b]        # 2f1376d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1bd>
    0x27ad322: xor    edx,edx
    0x27ad324: xor    r8d,r8d
    0x27ad327: mov    rdi,rbx
    0x27ad32a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad32f: lea    rdx,[rip+0x766438]        # 2f1376e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1be>
    0x27ad336: mov    rdi,rbx
    0x27ad339: mov    esi,ebp
    0x27ad33b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad340: mov    rsi,QWORD PTR [rip+0x1367719]        # 3b14a60 <GameCore::Cache::Lua::IUnit::lGetBombardCombat(lua_State*)+0x1366ad0>
    0x27ad347: lea    rcx,[rip+0x766430]        # 2f1377e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1ce>
    0x27ad34e: xor    edx,edx
    0x27ad350: xor    r8d,r8d
    0x27ad353: mov    rdi,rbx
    0x27ad356: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad35b: lea    rdx,[rip+0x76641d]        # 2f1377f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1cf>
    0x27ad362: mov    rdi,rbx
    0x27ad365: mov    esi,ebp
    0x27ad367: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad36c: mov    rsi,QWORD PTR [rip+0x135dde5]        # 3b0b158 <GameCore::Cache::Lua::IUnit::lGetAntiAirCombat(lua_State*)+0x135d1b8>
    0x27ad373: lea    rcx,[rip+0x766416]        # 2f13790 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1e0>
    0x27ad37a: xor    edx,edx
    0x27ad37c: xor    r8d,r8d
    0x27ad37f: mov    rdi,rbx
    0x27ad382: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad387: lea    rdx,[rip+0x766403]        # 2f13791 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1e1>
    0x27ad38e: mov    rdi,rbx
    0x27ad391: mov    esi,ebp
    0x27ad393: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad398: mov    rsi,QWORD PTR [rip+0x13672d9]        # 3b14678 <GameCore::Cache::Lua::IUnit::lGetRange(lua_State*)+0x13666c8>
    0x27ad39f: lea    rcx,[rip+0x7663fc]        # 2f137a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1f2>
    0x27ad3a6: xor    edx,edx
    0x27ad3a8: xor    r8d,r8d
    0x27ad3ab: mov    rdi,rbx
    0x27ad3ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad3b3: lea    rdx,[rip+0x7663e9]        # 2f137a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1f3>
    0x27ad3ba: mov    rdi,rbx
    0x27ad3bd: mov    esi,ebp
    0x27ad3bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad3c4: mov    rsi,QWORD PTR [rip+0x1358c6d]        # 3b06038 <GameCore::Cache::Lua::IUnit::lGetDamage(lua_State*)+0x1358078>
    0x27ad3cb: lea    rcx,[rip+0x75f536]        # 2f0c908 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb8>
    0x27ad3d2: xor    edx,edx
    0x27ad3d4: xor    r8d,r8d
    0x27ad3d7: mov    rdi,rbx
    0x27ad3da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad3df: lea    rdx,[rip+0x75f523]        # 2f0c909 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb9>
    0x27ad3e6: mov    rdi,rbx
    0x27ad3e9: mov    esi,ebp
    0x27ad3eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad3f0: mov    rsi,QWORD PTR [rip+0x1363689]        # 3b10a80 <GameCore::Cache::Lua::IUnit::lGetMaxDamage(lua_State*)+0x1362ab0>
    0x27ad3f7: lea    rcx,[rip+0x75f515]        # 2f0c913 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc3>
    0x27ad3fe: xor    edx,edx
    0x27ad400: xor    r8d,r8d
    0x27ad403: mov    rdi,rbx
    0x27ad406: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad40b: lea    rdx,[rip+0x75f502]        # 2f0c914 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc4>
    0x27ad412: mov    rdi,rbx
    0x27ad415: mov    esi,ebp
    0x27ad417: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad41c: mov    rsi,QWORD PTR [rip+0x1368dfd]        # 3b16220 <GameCore::Cache::Lua::IUnit::lGetMaxMoves(lua_State*)+0x1368240>
    0x27ad423: lea    rcx,[rip+0x766382]        # 2f137ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1fc>
    0x27ad42a: xor    edx,edx
    0x27ad42c: xor    r8d,r8d
    0x27ad42f: mov    rdi,rbx
    0x27ad432: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad437: lea    rdx,[rip+0x76636f]        # 2f137ad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1fd>
    0x27ad43e: mov    rdi,rbx
    0x27ad441: mov    esi,ebp
    0x27ad443: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad448: mov    rsi,QWORD PTR [rip+0x135b411]        # 3b08860 <GameCore::Cache::Lua::IUnit::lGetMovesRemaining(lua_State*)+0x135a870>
    0x27ad44f: lea    rcx,[rip+0x766363]        # 2f137b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x209>
    0x27ad456: xor    edx,edx
    0x27ad458: xor    r8d,r8d
    0x27ad45b: mov    rdi,rbx
    0x27ad45e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad463: lea    rdx,[rip+0x766350]        # 2f137ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x20a>
    0x27ad46a: mov    rdi,rbx
    0x27ad46d: mov    esi,ebp
    0x27ad46f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad474: mov    rsi,QWORD PTR [rip+0x13706dd]        # 3b1db58 <GameCore::Cache::Lua::IUnit::lGetMovementMovesRemaining(lua_State*)+0x136fb58>
    0x27ad47b: lea    rcx,[rip+0x76634a]        # 2f137cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x21c>
    0x27ad482: xor    edx,edx
    0x27ad484: xor    r8d,r8d
    0x27ad487: mov    rdi,rbx
    0x27ad48a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad48f: lea    rdx,[rip+0x766337]        # 2f137cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x21d>
    0x27ad496: mov    rdi,rbx
    0x27ad499: mov    esi,ebp
    0x27ad49b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad4a0: mov    rsi,QWORD PTR [rip+0x1363541]        # 3b109e8 <GameCore::Cache::Lua::IUnit::lGetFormationMovesRemaining(lua_State*)+0x13629d8>
    0x27ad4a7: lea    rcx,[rip+0x766339]        # 2f137e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x237>
    0x27ad4ae: xor    edx,edx
    0x27ad4b0: xor    r8d,r8d
    0x27ad4b3: mov    rdi,rbx
    0x27ad4b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad4bb: lea    rdx,[rip+0x766326]        # 2f137e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x238>
    0x27ad4c2: mov    rdi,rbx
    0x27ad4c5: mov    esi,ebp
    0x27ad4c7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad4cc: mov    rsi,QWORD PTR [rip+0x1359565]        # 3b06a38 <GameCore::Cache::Lua::IUnit::lGetAttacksRemaining(lua_State*)+0x1358a18>
    0x27ad4d3: lea    rcx,[rip+0x766329]        # 2f13803 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x253>
    0x27ad4da: xor    edx,edx
    0x27ad4dc: xor    r8d,r8d
    0x27ad4df: mov    rdi,rbx
    0x27ad4e2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad4e7: lea    rdx,[rip+0x766316]        # 2f13804 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x254>
    0x27ad4ee: mov    rdi,rbx
    0x27ad4f1: mov    esi,ebp
    0x27ad4f3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad4f8: mov    rsi,QWORD PTR [rip+0x135e4c1]        # 3b0b9c0 <GameCore::Cache::Lua::IUnit::lGetFormationMaxMoves(lua_State*)+0x135d990>
    0x27ad4ff: lea    rcx,[rip+0x766312]        # 2f13818 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x268>
    0x27ad506: xor    edx,edx
    0x27ad508: xor    r8d,r8d
    0x27ad50b: mov    rdi,rbx
    0x27ad50e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad513: lea    rdx,[rip+0x7662ff]        # 2f13819 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x269>
    0x27ad51a: mov    rdi,rbx
    0x27ad51d: mov    esi,ebp
    0x27ad51f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad524: mov    rsi,QWORD PTR [rip+0x13655e5]        # 3b12b10 <GameCore::Cache::Lua::IUnit::lGetBuildCharges(lua_State*)+0x1364ad0>
    0x27ad52b: lea    rcx,[rip+0x7662fc]        # 2f1382e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x27e>
    0x27ad532: xor    edx,edx
    0x27ad534: xor    r8d,r8d
    0x27ad537: mov    rdi,rbx
    0x27ad53a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad53f: lea    rdx,[rip+0x7662e9]        # 2f1382f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x27f>
    0x27ad546: mov    rdi,rbx
    0x27ad549: mov    esi,ebp
    0x27ad54b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad550: mov    rsi,QWORD PTR [rip+0x136c5e9]        # 3b19b40 <GameCore::Cache::Lua::IUnit::lGetDisasterCharges(lua_State*)+0x136baf0>
    0x27ad557: lea    rcx,[rip+0x7662e1]        # 2f1383f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x28f>
    0x27ad55e: xor    edx,edx
    0x27ad560: xor    r8d,r8d
    0x27ad563: mov    rdi,rbx
    0x27ad566: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad56b: lea    rdx,[rip+0x7662ce]        # 2f13840 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x290>
    0x27ad572: mov    rdi,rbx
    0x27ad575: mov    esi,ebp
    0x27ad577: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad57c: mov    rsi,QWORD PTR [rip+0x136ffe5]        # 3b1d568 <GameCore::Cache::Lua::IUnit::lGetParkCharges(lua_State*)+0x136f508>
    0x27ad583: lea    rcx,[rip+0x7662c9]        # 2f13853 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2a3>
    0x27ad58a: xor    edx,edx
    0x27ad58c: xor    r8d,r8d
    0x27ad58f: mov    rdi,rbx
    0x27ad592: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad597: lea    rdx,[rip+0x7662b6]        # 2f13854 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2a4>
    0x27ad59e: mov    rdi,rbx
    0x27ad5a1: mov    esi,ebp
    0x27ad5a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad5a8: mov    rsi,QWORD PTR [rip+0x136fab9]        # 3b1d068 <GameCore::Cache::Lua::IUnit::lGetSpreadCharges(lua_State*)+0x136eff8>
    0x27ad5af: lea    rcx,[rip+0x7662ad]        # 2f13863 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2b3>
    0x27ad5b6: xor    edx,edx
    0x27ad5b8: xor    r8d,r8d
    0x27ad5bb: mov    rdi,rbx
    0x27ad5be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad5c3: lea    rdx,[rip+0x76629a]        # 2f13864 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2b4>
    0x27ad5ca: mov    rdi,rbx
    0x27ad5cd: mov    esi,ebp
    0x27ad5cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad5d4: mov    rsi,QWORD PTR [rip+0x1363b7d]        # 3b11158 <GameCore::Cache::Lua::IUnit::lGetReligiousHealCharges(lua_State*)+0x13630d8>
    0x27ad5db: lea    rcx,[rip+0x766293]        # 2f13875 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2c5>
    0x27ad5e2: xor    edx,edx
    0x27ad5e4: xor    r8d,r8d
    0x27ad5e7: mov    rdi,rbx
    0x27ad5ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad5ef: lea    rdx,[rip+0x766280]        # 2f13876 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2c6>
    0x27ad5f6: mov    rdi,rbx
    0x27ad5f9: mov    esi,ebp
    0x27ad5fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad600: mov    rsi,QWORD PTR [rip+0x1372729]        # 3b1fd30 <GameCore::Cache::Lua::IUnit::lGetActionCharges(lua_State*)+0x1371ca0>
    0x27ad607: lea    rcx,[rip+0x766280]        # 2f1388e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2de>
    0x27ad60e: xor    edx,edx
    0x27ad610: xor    r8d,r8d
    0x27ad613: mov    rdi,rbx
    0x27ad616: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad61b: lea    rdx,[rip+0x76626d]        # 2f1388f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2df>
    0x27ad622: mov    rdi,rbx
    0x27ad625: mov    esi,ebp
    0x27ad627: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad62c: mov    rsi,QWORD PTR [rip+0x135ecf5]        # 3b0c328 <GameCore::Cache::Lua::IUnit::lGetReligiousStrength(lua_State*)+0x135e288>
    0x27ad633: lea    rcx,[rip+0x766266]        # 2f138a0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2f0>
    0x27ad63a: xor    edx,edx
    0x27ad63c: xor    r8d,r8d
    0x27ad63f: mov    rdi,rbx
    0x27ad642: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad647: lea    rdx,[rip+0x766253]        # 2f138a1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2f1>
    0x27ad64e: mov    rdi,rbx
    0x27ad651: mov    esi,ebp
    0x27ad653: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad658: mov    rsi,QWORD PTR [rip+0x1359359]        # 3b069b8 <GameCore::Cache::Lua::IUnit::lGetReligionType(lua_State*)+0x1358908>
    0x27ad65f: lea    rcx,[rip+0x766250]        # 2f138b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x306>
    0x27ad666: xor    edx,edx
    0x27ad668: xor    r8d,r8d
    0x27ad66b: mov    rdi,rbx
    0x27ad66e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad673: lea    rdx,[rip+0x76623d]        # 2f138b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x307>
    0x27ad67a: mov    rdi,rbx
    0x27ad67d: mov    esi,ebp
    0x27ad67f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad684: mov    rsi,QWORD PTR [rip+0x136302d]        # 3b106b8 <GameCore::Cache::Lua::IUnit::lGetFortifyTurns(lua_State*)+0x13625f8>
    0x27ad68b: lea    rcx,[rip+0x766235]        # 2f138c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x317>
    0x27ad692: xor    edx,edx
    0x27ad694: xor    r8d,r8d
    0x27ad697: mov    rdi,rbx
    0x27ad69a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad69f: lea    rdx,[rip+0x766222]        # 2f138c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x318>
    0x27ad6a6: mov    rdi,rbx
    0x27ad6a9: mov    esi,ebp
    0x27ad6ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad6b0: mov    rsi,QWORD PTR [rip+0x1371ee1]        # 3b1f598 <GameCore::Cache::Lua::IUnit::lGetFormationUnitCount(lua_State*)+0x13714c8>
    0x27ad6b7: lea    rcx,[rip+0x76621a]        # 2f138d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x328>
    0x27ad6be: xor    edx,edx
    0x27ad6c0: xor    r8d,r8d
    0x27ad6c3: mov    rdi,rbx
    0x27ad6c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad6cb: lea    rdx,[rip+0x766207]        # 2f138d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x329>
    0x27ad6d2: mov    rdi,rbx
    0x27ad6d5: mov    esi,ebp
    0x27ad6d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad6dc: mov    rsi,QWORD PTR [rip+0x1373795]        # 3b20e78 <GameCore::Cache::Lua::IUnit::lGetFormationID(lua_State*)+0x1372d98>
    0x27ad6e3: lea    rcx,[rip+0x766205]        # 2f138ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x33f>
    0x27ad6ea: xor    edx,edx
    0x27ad6ec: xor    r8d,r8d
    0x27ad6ef: mov    rdi,rbx
    0x27ad6f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad6f7: lea    rdx,[rip+0x7661f2]        # 2f138f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x340>
    0x27ad6fe: mov    rdi,rbx
    0x27ad701: mov    esi,ebp
    0x27ad703: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad708: mov    rsi,QWORD PTR [rip+0x1363779]        # 3b10e88 <GameCore::Cache::Lua::IUnit::lGetHeroClassType(lua_State*)+0x1362d98>
    0x27ad70f: lea    rcx,[rip+0x7661e9]        # 2f138ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x34f>
    0x27ad716: xor    edx,edx
    0x27ad718: xor    r8d,r8d
    0x27ad71b: mov    rdi,rbx
    0x27ad71e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad723: lea    rdx,[rip+0x7661d6]        # 2f13900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x350>
    0x27ad72a: mov    rdi,rbx
    0x27ad72d: mov    esi,ebp
    0x27ad72f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad734: mov    rsi,QWORD PTR [rip+0x1359245]        # 3b06980 <GameCore::Cache::Lua::IUnit::lGetName(lua_State*)+0x1358880>
    0x27ad73b: lea    rcx,[rip+0x75c6e3]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x27ad742: xor    edx,edx
    0x27ad744: xor    r8d,r8d
    0x27ad747: mov    rdi,rbx
    0x27ad74a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad74f: lea    rdx,[rip+0x75c6d0]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x27ad756: mov    rdi,rbx
    0x27ad759: mov    esi,ebp
    0x27ad75b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad760: mov    rsi,QWORD PTR [rip+0x135c5c9]        # 3b09d30 <GameCore::Cache::Lua::IUnit::lGetProperty(lua_State*)+0x135c150>
    0x27ad767: lea    rcx,[rip+0x75c6c0]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x27ad76e: xor    edx,edx
    0x27ad770: xor    r8d,r8d
    0x27ad773: mov    rdi,rbx
    0x27ad776: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad77b: lea    rdx,[rip+0x75c6ad]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x27ad782: mov    rdi,rbx
    0x27ad785: mov    esi,ebp
    0x27ad787: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad78c: mov    rsi,QWORD PTR [rip+0x136e875]        # 3b1c008 <GameCore::Cache::Lua::IUnit::lGetProperties(lua_State*)+0x136e3f8>
    0x27ad793: lea    rcx,[rip+0x75c6a1]        # 2f09e3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12b>
    0x27ad79a: xor    edx,edx
    0x27ad79c: xor    r8d,r8d
    0x27ad79f: mov    rdi,rbx
    0x27ad7a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad7a7: lea    rdx,[rip+0x75c68e]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x27ad7ae: mov    rdi,rbx
    0x27ad7b1: mov    esi,ebp
    0x27ad7b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad7b8: mov    rsi,QWORD PTR [rip+0x13686f1]        # 3b15eb0 <GameCore::Cache::Lua::IUnit::lGetMilitaryFormation(lua_State*)+0x1367da0>
    0x27ad7bf: lea    rcx,[rip+0x76614b]        # 2f13911 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x361>
    0x27ad7c6: xor    edx,edx
    0x27ad7c8: xor    r8d,r8d
    0x27ad7cb: mov    rdi,rbx
    0x27ad7ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad7d3: lea    rdx,[rip+0x766138]        # 2f13912 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x362>
    0x27ad7da: mov    rdi,rbx
    0x27ad7dd: mov    esi,ebp
    0x27ad7df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad7e4: mov    rsi,QWORD PTR [rip+0x13599b5]        # 3b071a0 <GameCore::Cache::Lua::IUnit::lGetFormationClass(lua_State*)+0x1359080>
    0x27ad7eb: lea    rcx,[rip+0x766135]        # 2f13927 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x377>
    0x27ad7f2: xor    edx,edx
    0x27ad7f4: xor    r8d,r8d
    0x27ad7f7: mov    rdi,rbx
    0x27ad7fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad7ff: lea    rdx,[rip+0x766122]        # 2f13928 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x378>
    0x27ad806: mov    rdi,rbx
    0x27ad809: mov    esi,ebp
    0x27ad80b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad810: mov    rsi,QWORD PTR [rip+0x136ff59]        # 3b1d770 <GameCore::Cache::Lua::IUnit::lGetUpgradeCost(lua_State*)+0x136f640>
    0x27ad817: lea    rcx,[rip+0x76611c]        # 2f1393a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x38a>
    0x27ad81e: xor    edx,edx
    0x27ad820: xor    r8d,r8d
    0x27ad823: mov    rdi,rbx
    0x27ad826: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad82b: lea    rdx,[rip+0x766109]        # 2f1393b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x38b>
    0x27ad832: mov    rdi,rbx
    0x27ad835: mov    esi,ebp
    0x27ad837: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad83c: mov    rsi,QWORD PTR [rip+0x1371d8d]        # 3b1f5d0 <GameCore::Cache::Lua::IUnit::lGetGreatWorkIndex(lua_State*)+0x1371490>
    0x27ad843: lea    rcx,[rip+0x766100]        # 2f1394a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x39a>
    0x27ad84a: xor    edx,edx
    0x27ad84c: xor    r8d,r8d
    0x27ad84f: mov    rdi,rbx
    0x27ad852: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad857: lea    rdx,[rip+0x7660ed]        # 2f1394b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x39b>
    0x27ad85e: mov    rdi,rbx
    0x27ad861: mov    esi,ebp
    0x27ad863: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad868: mov    rsi,QWORD PTR [rip+0x135e001]        # 3b0b870 <GameCore::Cache::Lua::IUnit::lGetArchaeologyHomeCity(lua_State*)+0x135d720>
    0x27ad86f: lea    rcx,[rip+0x7660e7]        # 2f1395d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3ad>
    0x27ad876: xor    edx,edx
    0x27ad878: xor    r8d,r8d
    0x27ad87b: mov    rdi,rbx
    0x27ad87e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad883: lea    rdx,[rip+0x7660d4]        # 2f1395e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3ae>
    0x27ad88a: mov    rdi,rbx
    0x27ad88d: mov    esi,ebp
    0x27ad88f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad894: mov    rsi,QWORD PTR [rip+0x135ba1d]        # 3b092b8 <GameCore::Cache::Lua::IUnit::lGetSpyOperation(lua_State*)+0x135b158>
    0x27ad89b: lea    rcx,[rip+0x7660d3]        # 2f13975 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3c5>
    0x27ad8a2: xor    edx,edx
    0x27ad8a4: xor    r8d,r8d
    0x27ad8a7: mov    rdi,rbx
    0x27ad8aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad8af: lea    rdx,[rip+0x7660c0]        # 2f13976 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3c6>
    0x27ad8b6: mov    rdi,rbx
    0x27ad8b9: mov    esi,ebp
    0x27ad8bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad8c0: mov    rsi,QWORD PTR [rip+0x13682f9]        # 3b15bc0 <GameCore::Cache::Lua::IUnit::lGetSpyOperationEndTurn(lua_State*)+0x1367a50>
    0x27ad8c7: lea    rcx,[rip+0x7660b8]        # 2f13986 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3d6>
    0x27ad8ce: xor    edx,edx
    0x27ad8d0: xor    r8d,r8d
    0x27ad8d3: mov    rdi,rbx
    0x27ad8d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad8db: lea    rdx,[rip+0x7660a5]        # 2f13987 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3d7>
    0x27ad8e2: mov    rdi,rbx
    0x27ad8e5: mov    esi,ebp
    0x27ad8e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad8ec: mov    rsi,QWORD PTR [rip+0x13601dd]        # 3b0dad0 <GameCore::Cache::Lua::IUnit::lGetLootName(lua_State*)+0x135fe70>
    0x27ad8f3: lea    rcx,[rip+0x7660a4]        # 2f1399e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3ee>
    0x27ad8fa: xor    edx,edx
    0x27ad8fc: xor    r8d,r8d
    0x27ad8ff: mov    rdi,rbx
    0x27ad902: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad907: lea    rdx,[rip+0x766091]        # 2f1399f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3ef>
    0x27ad90e: mov    rdi,rbx
    0x27ad911: mov    esi,ebp
    0x27ad913: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad918: mov    rsi,QWORD PTR [rip+0x1363451]        # 3b10d70 <GameCore::Cache::Lua::IUnit::lGetPursuingSpyName(lua_State*)+0x13630a0>
    0x27ad91f: lea    rcx,[rip+0x766085]        # 2f139ab <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3fb>
    0x27ad926: xor    edx,edx
    0x27ad928: xor    r8d,r8d
    0x27ad92b: mov    rdi,rbx
    0x27ad92e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad933: lea    rdx,[rip+0x766072]        # 2f139ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x3fc>
    0x27ad93a: mov    rdi,rbx
    0x27ad93d: mov    esi,ebp
    0x27ad93f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad944: mov    rsi,QWORD PTR [rip+0x136a8e5]        # 3b18230 <GameCore::Cache::Lua::IUnit::lGetAirUnits(lua_State*)+0x136a4f0>
    0x27ad94b: lea    rcx,[rip+0x75f03d]        # 2f0c98f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x13f>
    0x27ad952: xor    edx,edx
    0x27ad954: xor    r8d,r8d
    0x27ad957: mov    rdi,rbx
    0x27ad95a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad95f: lea    rdx,[rip+0x75f02a]        # 2f0c990 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x140>
    0x27ad966: mov    rdi,rbx
    0x27ad969: mov    esi,ebp
    0x27ad96b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad970: mov    rsi,QWORD PTR [rip+0x1372439]        # 3b1fdb0 <GameCore::Cache::Lua::IUnit::lGetAirSlots(lua_State*)+0x1371c30>
    0x27ad977: lea    rcx,[rip+0x75f01e]        # 2f0c99c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x14c>
    0x27ad97e: xor    edx,edx
    0x27ad980: xor    r8d,r8d
    0x27ad983: mov    rdi,rbx
    0x27ad986: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad98b: lea    rdx,[rip+0x75f00b]        # 2f0c99d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x14d>
    0x27ad992: mov    rdi,rbx
    0x27ad995: mov    esi,ebp
    0x27ad997: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad99c: mov    rsi,QWORD PTR [rip+0x1364f3d]        # 3b128e0 <GameCore::Cache::Lua::IUnit::lGetBarbarianTargetPlayer(lua_State*)+0x1364750>
    0x27ad9a3: lea    rcx,[rip+0x766015]        # 2f139bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x40f>
    0x27ad9aa: xor    edx,edx
    0x27ad9ac: xor    r8d,r8d
    0x27ad9af: mov    rdi,rbx
    0x27ad9b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad9b7: lea    rdx,[rip+0x766002]        # 2f139c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x410>
    0x27ad9be: mov    rdi,rbx
    0x27ad9c1: mov    esi,ebp
    0x27ad9c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ad9c8: mov    rsi,QWORD PTR [rip+0x1372011]        # 3b1f9e0 <GameCore::Cache::Lua::IUnit::lGetBarbarianTribeIndex(lua_State*)+0x1371840>
    0x27ad9cf: lea    rcx,[rip+0x766003]        # 2f139d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x429>
    0x27ad9d6: xor    edx,edx
    0x27ad9d8: xor    r8d,r8d
    0x27ad9db: mov    rdi,rbx
    0x27ad9de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ad9e3: lea    rdx,[rip+0x765ff0]        # 2f139da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x42a>
    0x27ad9ea: mov    rdi,rbx
    0x27ad9ed: mov    esi,ebp
    0x27ad9ef: add    rsp,0x8
    0x27ad9f3: pop    rbx
    0x27ad9f4: pop    rbp
    0x27ad9f5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27ace10";
}
// XP2 pending 0x27ace00
void GameCore::Cache::Lua::IUnit::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ace00: jmp    1f03250 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ace00";
}
// XP2 pending 0x276ff50
const char * GameCore::Cache::Lua::IUnit::GetTypeName() {
    /* XP2 assembly
    0x276ff50: lea    rax,[rip+0x799b57]        # 2f09aae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x24e>
    0x276ff57: ret
    */
    throw "TODO: reconstruct 0x276ff50";
}
// XP2 pending 0x27ade40
int32 GameCore::Cache::Lua::IUnit::lGetX(lua_State * L) {
    /* XP2 assembly
    0x27ade40: mov    rsi,QWORD PTR [rip+0x136e521]        # 3b1c368 <GameCore::Cache::Unit::Instance::GetX() const+0x136d3d8>
    0x27ade47: xor    edx,edx
    0x27ade49: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ade40";
}
// XP2 pending 0x27ade50
int32 GameCore::Cache::Lua::IUnit::lGetY(lua_State * L) {
    /* XP2 assembly
    0x27ade50: mov    rsi,QWORD PTR [rip+0x1365e81]        # 3b13cd8 <GameCore::Cache::Unit::Instance::GetY() const+0x1364d38>
    0x27ade57: xor    edx,edx
    0x27ade59: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ade50";
}
// XP2 pending 0x27ada00
int32 GameCore::Cache::Lua::IUnit::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x27ada00: push   r14
    0x27ada02: push   rbx
    0x27ada03: push   rax
    0x27ada04: mov    rbx,rdi
    0x27ada07: mov    esi,0x1
    0x27ada0c: mov    edx,0x1
    0x27ada11: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27ada16: mov    r14,rsp
    0x27ada19: mov    rdi,r14
    0x27ada1c: mov    rsi,rax
    0x27ada1f: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27ada24: mov    rdi,rbx
    0x27ada27: mov    rsi,r14
    0x27ada2a: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x27ada2f: mov    eax,0x1
    0x27ada34: add    rsp,0x8
    0x27ada38: pop    rbx
    0x27ada39: pop    r14
    0x27ada3b: ret
    */
    throw "TODO: reconstruct 0x27ada00";
}
// XP2 pending 0x27ada40
int32 GameCore::Cache::Lua::IUnit::lGetPlotId(lua_State * L) {
    /* XP2 assembly
    0x27ada40: push   r15
    0x27ada42: push   r14
    0x27ada44: push   r12
    0x27ada46: push   rbx
    0x27ada47: push   rax
    0x27ada48: mov    r14,rdi
    0x27ada4b: mov    esi,0x1
    0x27ada50: mov    edx,0x1
    0x27ada55: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27ada5a: mov    rbx,rax
    0x27ada5d: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27ada62: mov    r15,rax
    0x27ada65: mov    r12,rsp
    0x27ada68: mov    rdi,r12
    0x27ada6b: mov    rsi,rbx
    0x27ada6e: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27ada73: mov    rdi,r15
    0x27ada76: mov    rsi,r12
    0x27ada79: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x27ada7e: mov    rdi,r14
    0x27ada81: mov    esi,eax
    0x27ada83: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27ada88: mov    eax,0x1
    0x27ada8d: add    rsp,0x8
    0x27ada91: pop    rbx
    0x27ada92: pop    r12
    0x27ada94: pop    r14
    0x27ada96: pop    r15
    0x27ada98: ret
    */
    throw "TODO: reconstruct 0x27ada40";
}
// XP2 pending 0x27adaa0
int32 GameCore::Cache::Lua::IUnit::lGetArchaeology(lua_State * L) {
    /* XP2 assembly
    0x27adaa0: push   rbx
    0x27adaa1: mov    rbx,rdi
    0x27adaa4: mov    esi,0x1
    0x27adaa9: mov    edx,0x1
    0x27adaae: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adab3: mov    rdi,rax
    0x27adab6: call   1e82f60 <GameCore::Cache::Unit::Instance::GetArchaeology() const@plt>
    0x27adabb: mov    rdi,rbx
    0x27adabe: mov    rsi,rax
    0x27adac1: call   1e89c40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::Push(lua_State*, GameCore::Cache::Unit::Archaeology*)@plt>
    0x27adac6: mov    eax,0x1
    0x27adacb: pop    rbx
    0x27adacc: ret
    */
    throw "TODO: reconstruct 0x27adaa0";
}
// XP2 pending 0x27adad0
int32 GameCore::Cache::Lua::IUnit::lGetExperience(lua_State * L) {
    /* XP2 assembly
    0x27adad0: push   rbx
    0x27adad1: mov    rbx,rdi
    0x27adad4: mov    esi,0x1
    0x27adad9: mov    edx,0x1
    0x27adade: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adae3: mov    rdi,rax
    0x27adae6: call   1e8baa0 <GameCore::Cache::Unit::Instance::GetExperience() const@plt>
    0x27adaeb: mov    rdi,rbx
    0x27adaee: mov    rsi,rax
    0x27adaf1: call   1e03310 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::Push(lua_State*, GameCore::Cache::Unit::Experience*)@plt>
    0x27adaf6: mov    eax,0x1
    0x27adafb: pop    rbx
    0x27adafc: ret
    */
    throw "TODO: reconstruct 0x27adad0";
}
// XP2 pending 0x27adb00
int32 GameCore::Cache::Lua::IUnit::lGetAbility(lua_State * L) {
    /* XP2 assembly
    0x27adb00: push   rbx
    0x27adb01: mov    rbx,rdi
    0x27adb04: mov    esi,0x1
    0x27adb09: mov    edx,0x1
    0x27adb0e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adb13: mov    rdi,rax
    0x27adb16: call   1e4a580 <GameCore::Cache::Unit::Instance::GetAbility() const@plt>
    0x27adb1b: mov    rdi,rbx
    0x27adb1e: mov    rsi,rax
    0x27adb21: call   1f61dd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::Push(lua_State*, GameCore::Cache::Unit::Ability*)@plt>
    0x27adb26: mov    eax,0x1
    0x27adb2b: pop    rbx
    0x27adb2c: ret
    */
    throw "TODO: reconstruct 0x27adb00";
}
// XP2 pending 0x27adb30
int32 GameCore::Cache::Lua::IUnit::lGetGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x27adb30: push   rbx
    0x27adb31: mov    rbx,rdi
    0x27adb34: mov    esi,0x1
    0x27adb39: mov    edx,0x1
    0x27adb3e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adb43: mov    rdi,rax
    0x27adb46: call   1ed4330 <GameCore::Cache::Unit::Instance::GetGreatPerson() const@plt>
    0x27adb4b: mov    rdi,rbx
    0x27adb4e: mov    rsi,rax
    0x27adb51: call   1fa40f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::Push(lua_State*, GameCore::Cache::Unit::GreatPerson*)@plt>
    0x27adb56: mov    eax,0x1
    0x27adb5b: pop    rbx
    0x27adb5c: ret
    */
    throw "TODO: reconstruct 0x27adb30";
}
// XP2 pending 0x27adb60
int32 GameCore::Cache::Lua::IUnit::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x27adb60: push   rbx
    0x27adb61: mov    rbx,rdi
    0x27adb64: mov    esi,0x1
    0x27adb69: mov    edx,0x1
    0x27adb6e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adb73: mov    rdi,rax
    0x27adb76: call   1f77c70 <GameCore::Cache::Unit::Instance::GetTrade() const@plt>
    0x27adb7b: mov    rdi,rbx
    0x27adb7e: mov    rsi,rax
    0x27adb81: call   1e68d20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::Push(lua_State*, GameCore::Cache::Unit::Trade*)@plt>
    0x27adb86: mov    eax,0x1
    0x27adb8b: pop    rbx
    0x27adb8c: ret
    */
    throw "TODO: reconstruct 0x27adb60";
}
// XP2 pending 0x27ade60
int32 GameCore::Cache::Lua::IUnit::lGetID(lua_State * L) {
    /* XP2 assembly
    0x27ade60: mov    rsi,QWORD PTR [rip+0x1363bb1]        # 3b11a18 <GameCore::Cache::Unit::Instance::GetID() const+0x1387498>
    0x27ade67: xor    edx,edx
    0x27ade69: jmp    1e9d9b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ade60";
}
// XP2 pending 0x27ade70
int32 GameCore::Cache::Lua::IUnit::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x27ade70: mov    rsi,QWORD PTR [rip+0x136a989]        # 3b18800 <GameCore::Cache::Unit::Instance::GetOwner() const+0x138e160>
    0x27ade77: xor    edx,edx
    0x27ade79: jmp    1ec8f70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ade70";
}
// XP2 pending 0x27adb90
int32 GameCore::Cache::Lua::IUnit::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x27adb90: push   r14
    0x27adb92: push   rbx
    0x27adb93: push   rax
    0x27adb94: mov    rbx,rdi
    0x27adb97: mov    esi,0x1
    0x27adb9c: mov    edx,0x1
    0x27adba1: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adba6: mov    r14,rsp
    0x27adba9: mov    rdi,r14
    0x27adbac: mov    rsi,rax
    0x27adbaf: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27adbb4: mov    rdi,rbx
    0x27adbb7: mov    rsi,r14
    0x27adbba: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27adbbf: mov    eax,0x1
    0x27adbc4: add    rsp,0x8
    0x27adbc8: pop    rbx
    0x27adbc9: pop    r14
    0x27adbcb: ret
    */
    throw "TODO: reconstruct 0x27adb90";
}
// XP2 pending 0x27ade80
int32 GameCore::Cache::Lua::IUnit::lGetUnitType(lua_State * L) {
    /* XP2 assembly
    0x27ade80: mov    rsi,QWORD PTR [rip+0x13600f1]        # 3b0df78 <GameCore::Cache::Unit::Instance::GetUnitType() const+0x135eed8>
    0x27ade87: xor    edx,edx
    0x27ade89: jmp    1f1e2d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::UnitTypes>(lua_State*, GameCore::UnitTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ade80";
}
// XP2 pending 0x27adbd0
int32 GameCore::Cache::Lua::IUnit::lGetType(lua_State * L) {
    /* XP2 assembly
    0x27adbd0: jmp    1fb9708 <GameCore::Cache::Lua::IUnit::lGetUnitType(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27adbd0";
}
// XP2 pending 0x27ade90
int32 GameCore::Cache::Lua::IUnit::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x27ade90: mov    rsi,QWORD PTR [rip+0x136ca29]        # 3b1a8c0 <GameCore::Cache::Unit::Instance::GetOriginalOwner() const+0x136b800>
    0x27ade97: xor    edx,edx
    0x27ade99: jmp    1ec8f70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ade90";
}
// XP2 pending 0x27adea0
int32 GameCore::Cache::Lua::IUnit::lIsAutomated(lua_State * L) {
    /* XP2 assembly
    0x27adea0: mov    rsi,QWORD PTR [rip+0x1361ef1]        # 3b0fd98 <GameCore::Cache::Unit::Instance::IsAutomated() const+0x1360c78>
    0x27adea7: xor    edx,edx
    0x27adea9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adea0";
}
// XP2 pending 0x27adeb0
int32 GameCore::Cache::Lua::IUnit::lIsDelayedDeath(lua_State * L) {
    /* XP2 assembly
    0x27adeb0: mov    rsi,QWORD PTR [rip+0x1368801]        # 3b166b8 <GameCore::Cache::Unit::Instance::IsDelayedDeath() const+0x13edf28>
    0x27adeb7: xor    edx,edx
    0x27adeb9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adeb0";
}
// XP2 pending 0x27adec0
int32 GameCore::Cache::Lua::IUnit::lIsDead(lua_State * L) {
    /* XP2 assembly
    0x27adec0: mov    rsi,QWORD PTR [rip+0x1366651]        # 3b14518 <GameCore::Cache::Unit::Instance::IsDead() const+0x13653e8>
    0x27adec7: xor    edx,edx
    0x27adec9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adec0";
}
// XP2 pending 0x27aded0
int32 GameCore::Cache::Lua::IUnit::lIsReadyToAutomate(lua_State * L) {
    /* XP2 assembly
    0x27aded0: mov    rsi,QWORD PTR [rip+0x1366b61]        # 3b14a38 <GameCore::Cache::Unit::Instance::IsReadyToAutomate() const+0x13658b8>
    0x27aded7: xor    edx,edx
    0x27aded9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27aded0";
}
// XP2 pending 0x27adee0
int32 GameCore::Cache::Lua::IUnit::lIsReadyToSelect(lua_State * L) {
    /* XP2 assembly
    0x27adee0: mov    rsi,QWORD PTR [rip+0x136b579]        # 3b19460 <GameCore::Cache::Unit::Instance::IsReadyToSelect() const+0x136a2d0>
    0x27adee7: xor    edx,edx
    0x27adee9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adee0";
}
// XP2 pending 0x27adef0
int32 GameCore::Cache::Lua::IUnit::lIsReadyToMove(lua_State * L) {
    /* XP2 assembly
    0x27adef0: mov    rsi,QWORD PTR [rip+0x13610d1]        # 3b0efc8 <GameCore::Cache::Unit::Instance::IsReadyToMove() const+0x135fe28>
    0x27adef7: xor    edx,edx
    0x27adef9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adef0";
}
// XP2 pending 0x27adf00
int32 GameCore::Cache::Lua::IUnit::lIsCannotAttack(lua_State * L) {
    /* XP2 assembly
    0x27adf00: mov    rsi,QWORD PTR [rip+0x135eb59]        # 3b0ca60 <GameCore::Cache::Unit::Instance::IsCannotAttack() const+0x135d8b0>
    0x27adf07: xor    edx,edx
    0x27adf09: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf00";
}
// XP2 pending 0x27adf10
int32 GameCore::Cache::Lua::IUnit::lIsEmbarked(lua_State * L) {
    /* XP2 assembly
    0x27adf10: mov    rsi,QWORD PTR [rip+0x1369801]        # 3b17718 <GameCore::Cache::Unit::Instance::IsEmbarked() const+0x1368558>
    0x27adf17: xor    edx,edx
    0x27adf19: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf10";
}
// XP2 pending 0x27adf20
int32 GameCore::Cache::Lua::IUnit::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x27adf20: mov    rsi,QWORD PTR [rip+0x135a351]        # 3b08278 <GameCore::Cache::Unit::Instance::IsHuman() const+0x1302a58>
    0x27adf27: xor    edx,edx
    0x27adf29: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf20";
}
// XP2 pending 0x27adf30
int32 GameCore::Cache::Lua::IUnit::lHasPendingOperations(lua_State * L) {
    /* XP2 assembly
    0x27adf30: mov    rsi,QWORD PTR [rip+0x135d369]        # 3b0b2a0 <GameCore::Cache::Unit::Instance::HasPendingOperations() const+0x135c0d0>
    0x27adf37: xor    edx,edx
    0x27adf39: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf30";
}
// XP2 pending 0x27adf40
int32 GameCore::Cache::Lua::IUnit::lHasMovedIntoZOC(lua_State * L) {
    /* XP2 assembly
    0x27adf40: mov    rsi,QWORD PTR [rip+0x13589e9]        # 3b06930 <GameCore::Cache::Unit::Instance::HasMovedIntoZOC() const+0x1357750>
    0x27adf47: xor    edx,edx
    0x27adf49: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf40";
}
// XP2 pending 0x27adf50
int32 GameCore::Cache::Lua::IUnit::lHasHiddenVisibility(lua_State * L) {
    /* XP2 assembly
    0x27adf50: mov    rsi,QWORD PTR [rip+0x136c0c9]        # 3b1a020 <GameCore::Cache::Unit::Instance::HasHiddenVisibility() const+0x136ae30>
    0x27adf57: xor    edx,edx
    0x27adf59: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf50";
}
// XP2 pending 0x27adf60
int32 GameCore::Cache::Lua::IUnit::lIgnoresZOC(lua_State * L) {
    /* XP2 assembly
    0x27adf60: mov    rsi,QWORD PTR [rip+0x1367dc1]        # 3b15d28 <GameCore::Cache::Unit::Instance::IgnoresZOC() const+0x1366b28>
    0x27adf67: xor    edx,edx
    0x27adf69: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf60";
}
// XP2 pending 0x27adf70
int32 GameCore::Cache::Lua::IUnit::lGetCombat(lua_State * L) {
    /* XP2 assembly
    0x27adf70: mov    rsi,QWORD PTR [rip+0x136fd81]        # 3b1dcf8 <GameCore::Cache::Unit::Instance::GetCombat() const+0x136eae8>
    0x27adf77: xor    edx,edx
    0x27adf79: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf70";
}
// XP2 pending 0x27adf80
int32 GameCore::Cache::Lua::IUnit::lGetRangedCombat(lua_State * L) {
    /* XP2 assembly
    0x27adf80: mov    rsi,QWORD PTR [rip+0x136b0b1]        # 3b19038 <GameCore::Cache::Unit::Instance::GetRangedCombat() const+0x1369e18>
    0x27adf87: xor    edx,edx
    0x27adf89: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf80";
}
// XP2 pending 0x27adf90
int32 GameCore::Cache::Lua::IUnit::lGetBombardCombat(lua_State * L) {
    /* XP2 assembly
    0x27adf90: mov    rsi,QWORD PTR [rip+0x1358139]        # 3b060d0 <GameCore::Cache::Unit::Instance::GetBombardCombat() const+0x1356ea0>
    0x27adf97: xor    edx,edx
    0x27adf99: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adf90";
}
// XP2 pending 0x27adfa0
int32 GameCore::Cache::Lua::IUnit::lGetAntiAirCombat(lua_State * L) {
    /* XP2 assembly
    0x27adfa0: mov    rsi,QWORD PTR [rip+0x1365811]        # 3b137b8 <GameCore::Cache::Unit::Instance::GetAntiAirCombat() const+0x1364578>
    0x27adfa7: xor    edx,edx
    0x27adfa9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adfa0";
}
// XP2 pending 0x27adfb0
int32 GameCore::Cache::Lua::IUnit::lGetRange(lua_State * L) {
    /* XP2 assembly
    0x27adfb0: mov    rsi,QWORD PTR [rip+0x135ff31]        # 3b0dee8 <GameCore::Cache::Unit::Instance::GetRange() const+0x135ec98>
    0x27adfb7: xor    edx,edx
    0x27adfb9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adfb0";
}
// XP2 pending 0x27adfc0
int32 GameCore::Cache::Lua::IUnit::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x27adfc0: mov    rsi,QWORD PTR [rip+0x13616f9]        # 3b0f6c0 <GameCore::Cache::Unit::Instance::GetDamage() const+0x1360560>
    0x27adfc7: xor    edx,edx
    0x27adfc9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adfc0";
}
// XP2 pending 0x27adfd0
int32 GameCore::Cache::Lua::IUnit::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x27adfd0: mov    rsi,QWORD PTR [rip+0x1363859]        # 3b11830 <GameCore::Cache::Unit::Instance::GetMaxDamage() const+0x13626c0>
    0x27adfd7: xor    edx,edx
    0x27adfd9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adfd0";
}
// XP2 pending 0x27adfe0
int32 GameCore::Cache::Lua::IUnit::lGetMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x27adfe0: mov    rsi,QWORD PTR [rip+0x135a5d9]        # 3b085c0 <GameCore::Cache::Unit::Instance::GetMaxMoves() const+0x1359360>
    0x27adfe7: xor    edx,edx
    0x27adfe9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adfe0";
}
// XP2 pending 0x27adff0
int32 GameCore::Cache::Lua::IUnit::lGetMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x27adff0: mov    rsi,QWORD PTR [rip+0x1358fa1]        # 3b06f98 <GameCore::Cache::Unit::Instance::GetMovesRemaining() const+0x1357cc8>
    0x27adff7: xor    edx,edx
    0x27adff9: jmp    1f10640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27adff0";
}
// XP2 pending 0x27ae000
int32 GameCore::Cache::Lua::IUnit::lGetMovementMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x27ae000: mov    rsi,QWORD PTR [rip+0x1362db9]        # 3b10dc0 <GameCore::Cache::Unit::Instance::GetMovementMovesRemaining() const+0x1361ad0>
    0x27ae007: xor    edx,edx
    0x27ae009: jmp    1f10640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae000";
}
// XP2 pending 0x27ae010
int32 GameCore::Cache::Lua::IUnit::lGetFormationMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x27ae010: mov    rsi,QWORD PTR [rip+0x136ba89]        # 3b19aa0 <GameCore::Cache::Unit::Instance::GetFormationMovesRemaining() const+0x136a790>
    0x27ae017: xor    edx,edx
    0x27ae019: jmp    1f10640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae010";
}
// XP2 pending 0x27ae020
int32 GameCore::Cache::Lua::IUnit::lGetAttacksRemaining(lua_State * L) {
    /* XP2 assembly
    0x27ae020: mov    rsi,QWORD PTR [rip+0x136be61]        # 3b19e88 <GameCore::Cache::Unit::Instance::GetAttacksRemaining() const+0x136ab58>
    0x27ae027: xor    edx,edx
    0x27ae029: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae020";
}
// XP2 pending 0x27ae030
int32 GameCore::Cache::Lua::IUnit::lGetFormationMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x27ae030: mov    rsi,QWORD PTR [rip+0x135c5e1]        # 3b0a618 <GameCore::Cache::Unit::Instance::GetFormationMaxMoves() const+0x135b2d8>
    0x27ae037: xor    edx,edx
    0x27ae039: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae030";
}
// XP2 pending 0x27ae040
int32 GameCore::Cache::Lua::IUnit::lGetBuildCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae040: mov    rsi,QWORD PTR [rip+0x135a259]        # 3b082a0 <GameCore::Cache::Unit::Instance::GetBuildCharges() const+0x1358f50>
    0x27ae047: xor    edx,edx
    0x27ae049: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae040";
}
// XP2 pending 0x27ae050
int32 GameCore::Cache::Lua::IUnit::lGetDisasterCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae050: mov    rsi,QWORD PTR [rip+0x1371811]        # 3b1f868 <GameCore::Cache::Unit::Instance::GetDisasterCharges() const+0x1370508>
    0x27ae057: xor    edx,edx
    0x27ae059: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae050";
}
// XP2 pending 0x27ae060
int32 GameCore::Cache::Lua::IUnit::lGetParkCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae060: mov    rsi,QWORD PTR [rip+0x13597c1]        # 3b07828 <GameCore::Cache::Unit::Instance::GetParkCharges() const+0x13584b8>
    0x27ae067: xor    edx,edx
    0x27ae069: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae060";
}
// XP2 pending 0x27ae070
int32 GameCore::Cache::Lua::IUnit::lGetSpreadCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae070: mov    rsi,QWORD PTR [rip+0x136a4f1]        # 3b18568 <GameCore::Cache::Unit::Instance::GetSpreadCharges() const+0x13691e8>
    0x27ae077: xor    edx,edx
    0x27ae079: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae070";
}
// XP2 pending 0x27ae080
int32 GameCore::Cache::Lua::IUnit::lGetReligiousHealCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae080: mov    rsi,QWORD PTR [rip+0x13731d1]        # 3b21258 <GameCore::Cache::Unit::Instance::GetReligiousHealCharges() const+0x1371ec8>
    0x27ae087: xor    edx,edx
    0x27ae089: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae080";
}
// XP2 pending 0x27ae090
int32 GameCore::Cache::Lua::IUnit::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae090: mov    rsi,QWORD PTR [rip+0x13609a1]        # 3b0ea38 <GameCore::Cache::Unit::Instance::GetActionCharges() const+0x135f698>
    0x27ae097: xor    edx,edx
    0x27ae099: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae090";
}
// XP2 pending 0x27ae0a0
int32 GameCore::Cache::Lua::IUnit::lGetReligiousStrength(lua_State * L) {
    /* XP2 assembly
    0x27ae0a0: mov    rsi,QWORD PTR [rip+0x1362149]        # 3b101f0 <GameCore::Cache::Unit::Instance::GetReligiousStrength() const+0x1360e40>
    0x27ae0a7: xor    edx,edx
    0x27ae0a9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae0a0";
}
// XP2 pending 0x27ae0b0
int32 GameCore::Cache::Lua::IUnit::lGetReligionType(lua_State * L) {
    /* XP2 assembly
    0x27ae0b0: mov    rsi,QWORD PTR [rip+0x13732c9]        # 3b21380 <GameCore::Cache::Unit::Instance::GetReligionType() const+0x1371f70>
    0x27ae0b7: xor    edx,edx
    0x27ae0b9: jmp    1e89a40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae0b0";
}
// XP2 pending 0x27ae0c0
int32 GameCore::Cache::Lua::IUnit::lGetFortifyTurns(lua_State * L) {
    /* XP2 assembly
    0x27ae0c0: mov    rsi,QWORD PTR [rip+0x1367d99]        # 3b15e60 <GameCore::Cache::Unit::Instance::GetFortifyTurns() const+0x1366a40>
    0x27ae0c7: xor    edx,edx
    0x27ae0c9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae0c0";
}
// XP2 pending 0x27ae110
int32 GameCore::Cache::Lua::IUnit::lGetMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x27ae110: mov    rsi,QWORD PTR [rip+0x1367dc9]        # 3b15ee0 <GameCore::Cache::Unit::Instance::GetMilitaryFormation() const+0x13669b0>
    0x27ae117: xor    edx,edx
    0x27ae119: jmp    1e86c30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::MilitaryFormationTypes>(lua_State*, GameCore::MilitaryFormationTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae110";
}
// XP2 pending 0x27ae120
int32 GameCore::Cache::Lua::IUnit::lGetFormationClass(lua_State * L) {
    /* XP2 assembly
    0x27ae120: mov    rsi,QWORD PTR [rip+0x135daa9]        # 3b0bbd0 <GameCore::Cache::Unit::Instance::GetFormationClass() const+0x135c630>
    0x27ae127: xor    edx,edx
    0x27ae129: jmp    1ea9810 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::FormationClassTypes>(lua_State*, GameCore::FormationClassTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae120";
}
// XP2 pending 0x27ae130
int32 GameCore::Cache::Lua::IUnit::lGetUpgradeCost(lua_State * L) {
    /* XP2 assembly
    0x27ae130: mov    rsi,QWORD PTR [rip+0x1360509]        # 3b0e640 <GameCore::Cache::Unit::Instance::GetUpgradeCost() const+0x135f080>
    0x27ae137: xor    edx,edx
    0x27ae139: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae130";
}
// XP2 pending 0x27ae140
int32 GameCore::Cache::Lua::IUnit::lGetGreatWorkIndex(lua_State * L) {
    /* XP2 assembly
    0x27ae140: mov    rsi,QWORD PTR [rip+0x1366b49]        # 3b14c90 <GameCore::Cache::Unit::Instance::GetGreatWorkIndex() const+0x13656c0>
    0x27ae147: xor    edx,edx
    0x27ae149: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae140";
}
// XP2 pending 0x27ae150
int32 GameCore::Cache::Lua::IUnit::lGetArchaeologyHomeCity(lua_State * L) {
    /* XP2 assembly
    0x27ae150: mov    rsi,QWORD PTR [rip+0x135d0a1]        # 3b0b1f8 <GameCore::Cache::Unit::Instance::GetArchaeologyHomeCity() const+0x135bc18>
    0x27ae157: xor    edx,edx
    0x27ae159: jmp    1e9d9b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae150";
}
// XP2 pending 0x27ae160
int32 GameCore::Cache::Lua::IUnit::lGetSpyOperation(lua_State * L) {
    /* XP2 assembly
    0x27ae160: mov    rsi,QWORD PTR [rip+0x1369529]        # 3b17690 <GameCore::Cache::Unit::Instance::GetSpyOperation() const+0x1368050>
    0x27ae167: xor    edx,edx
    0x27ae169: jmp    1ec03f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::UnitOperationTypes>(lua_State*, GameCore::UnitOperationTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae160";
}
// XP2 pending 0x27ae170
int32 GameCore::Cache::Lua::IUnit::lGetSpyOperationEndTurn(lua_State * L) {
    /* XP2 assembly
    0x27ae170: mov    rsi,QWORD PTR [rip+0x13671f1]        # 3b15368 <GameCore::Cache::Unit::Instance::GetSpyOperationEndTurn() const+0x1365d08>
    0x27ae177: xor    edx,edx
    0x27ae179: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae170";
}
// XP2 pending 0x27ae190
int32 GameCore::Cache::Lua::IUnit::lGetBarbarianTargetPlayer(lua_State * L) {
    /* XP2 assembly
    0x27ae190: mov    rsi,QWORD PTR [rip+0x1372b51]        # 3b20ce8 <GameCore::Cache::Unit::Instance::GetBarbarianTargetPlayer() const+0x1371668>
    0x27ae197: xor    edx,edx
    0x27ae199: jmp    1ec8f70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae190";
}
// XP2 pending 0x27ae1a0
int32 GameCore::Cache::Lua::IUnit::lGetBarbarianTribeIndex(lua_State * L) {
    /* XP2 assembly
    0x27ae1a0: mov    rsi,QWORD PTR [rip+0x1361d49]        # 3b0fef0 <GameCore::Cache::Unit::Instance::GetBarbarianTribeIndex() const+0x130a570>
    0x27ae1a7: xor    edx,edx
    0x27ae1a9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae1a0";
}
// XP2 pending 0x27ae0d0
int32 GameCore::Cache::Lua::IUnit::lGetFormationUnitCount(lua_State * L) {
    /* XP2 assembly
    0x27ae0d0: mov    rsi,QWORD PTR [rip+0x13669f1]        # 3b14ac8 <GameCore::Cache::Unit::Instance::GetFormationUnitCount() const+0x130f278>
    0x27ae0d7: xor    edx,edx
    0x27ae0d9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae0d0";
}
// XP2 pending 0x27ae0e0
int32 GameCore::Cache::Lua::IUnit::lGetFormationID(lua_State * L) {
    /* XP2 assembly
    0x27ae0e0: mov    rsi,QWORD PTR [rip+0x136ae39]        # 3b18f20 <GameCore::Cache::Unit::Instance::GetFormationID() const+0x1313690>
    0x27ae0e7: xor    edx,edx
    0x27ae0e9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae0e0";
}
// XP2 pending 0x27ae0f0
int32 GameCore::Cache::Lua::IUnit::lGetHeroClassType(lua_State * L) {
    /* XP2 assembly
    0x27ae0f0: mov    rsi,QWORD PTR [rip+0x1359e39]        # 3b07f30 <GameCore::Cache::Unit::Instance::GetHeroClassType() const+0x1302660>
    0x27ae0f7: xor    edx,edx
    0x27ae0f9: jmp    1e96aa0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::HeroClassTypes>(lua_State*, GameCore::HeroClassTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae0f0";
}
// XP2 pending 0x27ae100
int32 GameCore::Cache::Lua::IUnit::lGetName(lua_State * L) {
    /* XP2 assembly
    0x27ae100: mov    rsi,QWORD PTR [rip+0x13668f1]        # 3b149f8 <GameCore::Cache::Unit::Instance::GetName() const+0x1365528>
    0x27ae107: xor    edx,edx
    0x27ae109: jmp    1f586f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae100";
}
// XP2 pending 0x27adbe0
int32 GameCore::Cache::Lua::IUnit::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x27adbe0: push   rbx
    0x27adbe1: mov    rbx,rdi
    0x27adbe4: mov    esi,0x1
    0x27adbe9: mov    edx,0x1
    0x27adbee: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adbf3: mov    rdi,rax
    0x27adbf6: call   1f0b3e0 <GameCore::Cache::Unit::Instance::GetProperties() const@plt>
    0x27adbfb: mov    esi,0x2
    0x27adc00: mov    rdi,rbx
    0x27adc03: mov    rdx,rax
    0x27adc06: pop    rbx
    0x27adc07: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x27adbe0";
}
// XP2 pending 0x27adc10
int32 GameCore::Cache::Lua::IUnit::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x27adc10: push   r15
    0x27adc12: push   r14
    0x27adc14: push   rbx
    0x27adc15: mov    r15,rdi
    0x27adc18: mov    esi,0x1
    0x27adc1d: mov    edx,0x1
    0x27adc22: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adc27: mov    rdi,rax
    0x27adc2a: call   1f0b3e0 <GameCore::Cache::Unit::Instance::GetProperties() const@plt>
    0x27adc2f: mov    r14,rax
    0x27adc32: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27adc37: mov    rbx,QWORD PTR [rax]
    0x27adc3a: mov    ecx,0x1
    0x27adc3f: mov    rdi,rax
    0x27adc42: mov    rsi,r15
    0x27adc45: mov    rdx,r14
    0x27adc48: call   QWORD PTR [rbx+0xa8]
    0x27adc4e: mov    eax,0x1
    0x27adc53: pop    rbx
    0x27adc54: pop    r14
    0x27adc56: pop    r15
    0x27adc58: ret
    */
    throw "TODO: reconstruct 0x27adc10";
}
// XP2 pending 0x27adc60
int32 GameCore::Cache::Lua::IUnit::lGetLootName(lua_State * L) {
    /* XP2 assembly
    0x27adc60: push   r14
    0x27adc62: push   rbx
    0x27adc63: sub    rsp,0x88
    0x27adc6a: mov    rbx,rdi
    0x27adc6d: mov    esi,0x1
    0x27adc72: mov    edx,0x1
    0x27adc77: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adc7c: lea    r14,[rsp+0x8]
    0x27adc81: mov    rdi,r14
    0x27adc84: mov    rsi,rax
    0x27adc87: call   1f49890 <GameCore::Cache::Unit::Instance::GetLootName() const@plt>
    0x27adc8c: mov    rdi,r14
    0x27adc8f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27adc94: mov    rdi,rbx
    0x27adc97: mov    rsi,rax
    0x27adc9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27adc9f: lea    rdi,[rsp+0x8]
    0x27adca4: call   1e2f960 <Localization::String::~String()@plt>
    0x27adca9: mov    eax,0x1
    0x27adcae: add    rsp,0x88
    0x27adcb5: pop    rbx
    0x27adcb6: pop    r14
    0x27adcb8: ret
    0x27adcb9: mov    rbx,rax
    0x27adcbc: lea    rdi,[rsp+0x8]
    0x27adcc1: call   1e2f960 <Localization::String::~String()@plt>
    0x27adcc6: mov    rdi,rbx
    0x27adcc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27adc60";
}
// XP2 pending 0x27adcd0
int32 GameCore::Cache::Lua::IUnit::lGetPursuingSpyName(lua_State * L) {
    /* XP2 assembly
    0x27adcd0: push   r14
    0x27adcd2: push   rbx
    0x27adcd3: sub    rsp,0x88
    0x27adcda: mov    rbx,rdi
    0x27adcdd: mov    esi,0x1
    0x27adce2: mov    edx,0x1
    0x27adce7: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adcec: lea    r14,[rsp+0x8]
    0x27adcf1: mov    rdi,r14
    0x27adcf4: mov    rsi,rax
    0x27adcf7: call   1ef65d0 <GameCore::Cache::Unit::Instance::GetPursuingSpyName() const@plt>
    0x27adcfc: mov    rdi,r14
    0x27adcff: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27add04: mov    rdi,rbx
    0x27add07: mov    rsi,rax
    0x27add0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27add0f: lea    rdi,[rsp+0x8]
    0x27add14: call   1e2f960 <Localization::String::~String()@plt>
    0x27add19: mov    eax,0x1
    0x27add1e: add    rsp,0x88
    0x27add25: pop    rbx
    0x27add26: pop    r14
    0x27add28: ret
    0x27add29: mov    rbx,rax
    0x27add2c: lea    rdi,[rsp+0x8]
    0x27add31: call   1e2f960 <Localization::String::~String()@plt>
    0x27add36: mov    rdi,rbx
    0x27add39: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27adcd0";
}
// XP2 pending 0x27ae180
int32 GameCore::Cache::Lua::IUnit::lGetAirSlots(lua_State * L) {
    /* XP2 assembly
    0x27ae180: mov    rsi,QWORD PTR [rip+0x135ba51]        # 3b09bd8 <GameCore::Cache::Unit::Instance::GetAirSlots() const+0x135a568>
    0x27ae187: xor    edx,edx
    0x27ae189: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27ae180";
}
// XP2 pending 0x27add40
int32 GameCore::Cache::Lua::IUnit::lGetAirUnits(lua_State * L) {
    /* XP2 assembly
    0x27add40: push   rbp
    0x27add41: push   r15
    0x27add43: push   r14
    0x27add45: push   rbx
    0x27add46: sub    rsp,0x28
    0x27add4a: mov    r14,rdi
    0x27add4d: mov    esi,0x1
    0x27add52: mov    edx,0x1
    0x27add57: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27add5c: mov    rbx,rax
    0x27add5f: lea    rbp,[rsp+0x8]
    0x27add64: mov    rdi,rbp
    0x27add67: call   1e722b0 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::vector()@plt>
    0x27add6c: mov    rdi,rbx
    0x27add6f: mov    rsi,rbp
    0x27add72: call   1f6ad80 <GameCore::Cache::Unit::Instance::GetAirUnits(eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>*) const@plt>
    0x27add77: movzx  esi,al
    0x27add7a: mov    rdi,r14
    0x27add7d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27add82: lea    rdi,[rsp+0x8]
    0x27add87: call   1e69200 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::size() const@plt>
    0x27add8c: xor    edx,edx
    0x27add8e: mov    rdi,r14
    0x27add91: mov    esi,eax
    0x27add93: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27add98: lea    rbp,[rsp+0x8]
    0x27add9d: mov    rdi,rbp
    0x27adda0: call   1e69a00 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::begin()@plt>
    0x27adda5: mov    rbx,rax
    0x27adda8: mov    rdi,rbp
    0x27addab: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x27addb0: cmp    rbx,rax
    0x27addb3: je     27addee
    0x27addb5: mov    ebp,0x1
    0x27addba: lea    r15,[rsp+0x8]
    0x27addbf: nop
    0x27addc0: mov    rsi,QWORD PTR [rbx]
    0x27addc3: mov    rdi,r14
    0x27addc6: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27addcb: mov    esi,0xfffffffe
    0x27addd0: mov    rdi,r14
    0x27addd3: mov    edx,ebp
    0x27addd5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27addda: add    ebp,0x1
    0x27adddd: add    rbx,0x8
    0x27adde1: mov    rdi,r15
    0x27adde4: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x27adde9: cmp    rbx,rax
    0x27addec: jne    27addc0
    0x27addee: lea    rdi,[rsp+0x8]
    0x27addf3: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x27addf8: mov    eax,0x2
    0x27addfd: add    rsp,0x28
    0x27ade01: pop    rbx
    0x27ade02: pop    r14
    0x27ade04: pop    r15
    0x27ade06: pop    rbp
    0x27ade07: ret
    0x27ade08: jmp    27ade0a
    0x27ade0a: mov    rbx,rax
    0x27ade0d: lea    rdi,[rsp+0x8]
    0x27ade12: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x27ade17: mov    rdi,rbx
    0x27ade1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27add40";
}
#endif // XP2 scaffold
