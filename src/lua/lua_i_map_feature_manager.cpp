
#if 0 // XP2 scaffold
// GameCore::Lua::IMapFeatureManager
// XP2 pending 0x2ce9cd0
const char * GameCore::Lua::IMapFeatureManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce9cd0: lea    rax,[rip+0x299358]        # 2f8302f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x72f>
    0x2ce9cd7: ret
    */
    throw "TODO: reconstruct 0x2ce9cd0";
}
// XP2 pending 0x2cc5fd0
GameCore::Map::Feature::Manager * GameCore::Lua::IMapFeatureManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc5fd0: push   rax
    0x2cc5fd1: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2cc5fd6: pop    rcx
    0x2cc5fd7: ret
    */
    throw "TODO: reconstruct 0x2cc5fd0";
}
// XP2 pending 0x2cc5fe0
void GameCore::Lua::IMapFeatureManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cc5fe0: push   rbx
    0x2cc5fe1: mov    rbx,rdi
    0x2cc5fe4: mov    rsi,QWORD PTR [rip+0xe5416d]        # 3b1a158 <GameCore::Lua::IMapFeatureManager::lIsVolcano(lua_State*)+0xe53fe8>
    0x2cc5feb: lea    rdx,[rip+0x2ba97c]        # 2f8096e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1ae>
    0x2cc5ff2: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc5ff7: mov    rsi,QWORD PTR [rip+0xe49d52]        # 3b0fd50 <GameCore::Lua::IMapFeatureManager::lGetNumVolcanoes(lua_State*)+0xe49b80>
    0x2cc5ffe: lea    rdx,[rip+0x2ba973]        # 2f80978 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1b8>
    0x2cc6005: mov    rdi,rbx
    0x2cc6008: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc600d: mov    rsi,QWORD PTR [rip+0xe5b94c]        # 3b21960 <GameCore::Lua::IMapFeatureManager::lGetNumNaturalWonderVolcanoes(lua_State*)+0xe5b760>
    0x2cc6014: lea    rdx,[rip+0x2ba96d]        # 2f80988 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1c8>
    0x2cc601b: mov    rdi,rbx
    0x2cc601e: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6023: mov    rsi,QWORD PTR [rip+0xe4f7a6]        # 3b157d0 <GameCore::Lua::IMapFeatureManager::lGetNumActiveVolcanoes(lua_State*)+0xe4f5a0>
    0x2cc602a: lea    rdx,[rip+0x2ba974]        # 2f809a5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1e5>
    0x2cc6031: mov    rdi,rbx
    0x2cc6034: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6039: mov    rsi,QWORD PTR [rip+0xe41880]        # 3b078c0 <GameCore::Lua::IMapFeatureManager::lGetVolcanoTypeAtIndex(lua_State*)+0xe41660>
    0x2cc6040: lea    rdx,[rip+0x2ba974]        # 2f809bb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1fb>
    0x2cc6047: mov    rdi,rbx
    0x2cc604a: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc604f: mov    rsi,QWORD PTR [rip+0xe455d2]        # 3b0b628 <GameCore::Lua::IMapFeatureManager::lGetVolcanoType(lua_State*)+0xe45388>
    0x2cc6056: lea    rdx,[rip+0x2ba974]        # 2f809d1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x211>
    0x2cc605d: mov    rdi,rbx
    0x2cc6060: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6065: mov    rsi,QWORD PTR [rip+0xe42fac]        # 3b09018 <GameCore::Lua::IMapFeatureManager::lGetVolcanoName(lua_State*)+0xe42d28>
    0x2cc606c: lea    rdx,[rip+0x2ba96d]        # 2f809e0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x220>
    0x2cc6073: mov    rdi,rbx
    0x2cc6076: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc607b: mov    rsi,QWORD PTR [rip+0xe4a206]        # 3b10288 <GameCore::Lua::IMapFeatureManager::lGetVolcanoNameByType(lua_State*)+0xe49f08>
    0x2cc6082: lea    rdx,[rip+0x2ba966]        # 2f809ef <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x22f>
    0x2cc6089: mov    rdi,rbx
    0x2cc608c: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6091: mov    rsi,QWORD PTR [rip+0xe46050]        # 3b0c0e8 <GameCore::Lua::IMapFeatureManager::lGetPercentVolcanoesActive(lua_State*)+0xe45cd8>
    0x2cc6098: lea    rdx,[rip+0x2ba965]        # 2f80a04 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x244>
    0x2cc609f: mov    rdi,rbx
    0x2cc60a2: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc60a7: mov    rsi,QWORD PTR [rip+0xe575e2]        # 3b1d690 <GameCore::Lua::IMapFeatureManager::lGetNumEruptions(lua_State*)+0xe57250>
    0x2cc60ae: lea    rdx,[rip+0x2ba969]        # 2f80a1e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x25e>
    0x2cc60b5: mov    rdi,rbx
    0x2cc60b8: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc60bd: mov    rsi,QWORD PTR [rip+0xe4151c]        # 3b075e0 <GameCore::Lua::IMapFeatureManager::lGetTotalVolcanoes(lua_State*)+0xe41170>
    0x2cc60c4: lea    rdx,[rip+0x2ba963]        # 2f80a2e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x26e>
    0x2cc60cb: mov    rdi,rbx
    0x2cc60ce: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc60d3: mov    rsi,QWORD PTR [rip+0xe432fe]        # 3b093d8 <GameCore::Lua::IMapFeatureManager::lGetNumNormalVolcanoes(lua_State*)+0xe42f38>
    0x2cc60da: lea    rdx,[rip+0x2ba95f]        # 2f80a40 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x280>
    0x2cc60e1: mov    rdi,rbx
    0x2cc60e4: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc60e9: mov    rsi,QWORD PTR [rip+0xe56f08]        # 3b1cff8 <GameCore::Lua::IMapFeatureManager::lGetNamedVolcanoes(lua_State*)+0xe56b18>
    0x2cc60f0: lea    rdx,[rip+0x2ba95f]        # 2f80a56 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x296>
    0x2cc60f7: mov    rdi,rbx
    0x2cc60fa: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc60ff: mov    rsi,QWORD PTR [rip+0xe42eea]        # 3b08ff0 <GameCore::Lua::IMapFeatureManager::lCanSufferEruption(lua_State*)+0xe42860>
    0x2cc6106: lea    rdx,[rip+0x2ba95b]        # 2f80a68 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x2a8>
    0x2cc610d: mov    rdi,rbx
    0x2cc6110: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6115: mov    rsi,QWORD PTR [rip+0xe4b844]        # 3b11960 <GameCore::Lua::IMapFeatureManager::lIsActiveVolcano(lua_State*)+0xe4b170>
    0x2cc611c: lea    rdx,[rip+0x2ba957]        # 2f80a7a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x2ba>
    0x2cc6123: mov    rdi,rbx
    0x2cc6126: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc612b: mov    rsi,QWORD PTR [rip+0xe4f5d6]        # 3b15708 <GameCore::Lua::IMapFeatureManager::lIsVolcanoErupting(lua_State*)+0xe4eeb8>
    0x2cc6132: lea    rdx,[rip+0x2ba951]        # 2f80a8a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x2ca>
    0x2cc6139: mov    rdi,rbx
    0x2cc613c: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6141: mov    rsi,QWORD PTR [rip+0xe58398]        # 3b1e4e0 <GameCore::Lua::IMapFeatureManager::lIsAffectedByEruption(lua_State*)+0xe57c00>
    0x2cc6148: lea    rdx,[rip+0x2ba94d]        # 2f80a9c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x2dc>
    0x2cc614f: mov    rdi,rbx
    0x2cc6152: call   1ea8f20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6157: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cc615c: mov    rdi,rax
    0x2cc615f: mov    rsi,rbx
    0x2cc6162: pop    rbx
    0x2cc6163: jmp    1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    */
    throw "TODO: reconstruct 0x2cc5fe0";
}
// XP2 pending 0x2cc6170
int32 GameCore::Lua::IMapFeatureManager::lIsVolcano(lua_State * L) {
    /* XP2 assembly
    0x2cc6170: push   r14
    0x2cc6172: push   rbx
    0x2cc6173: push   rax
    0x2cc6174: mov    rbx,rdi
    0x2cc6177: xor    r14d,r14d
    0x2cc617a: lea    rsi,[rsp+0x4]
    0x2cc617f: mov    edx,0x1
    0x2cc6184: xor    ecx,ecx
    0x2cc6186: xor    r8d,r8d
    0x2cc6189: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc618e: test   al,al
    0x2cc6190: je     2cc61aa
    0x2cc6192: mov    rdi,rbx
    0x2cc6195: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc619a: mov    rcx,QWORD PTR [rax]
    0x2cc619d: mov    esi,DWORD PTR [rsp+0x4]
    0x2cc61a1: mov    rdi,rax
    0x2cc61a4: call   QWORD PTR [rcx]
    0x2cc61a6: movzx  r14d,al
    0x2cc61aa: mov    rdi,rbx
    0x2cc61ad: mov    esi,r14d
    0x2cc61b0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc61b5: mov    eax,0x1
    0x2cc61ba: add    rsp,0x8
    0x2cc61be: pop    rbx
    0x2cc61bf: pop    r14
    0x2cc61c1: ret
    */
    throw "TODO: reconstruct 0x2cc6170";
}
// XP2 pending 0x2cc61d0
int32 GameCore::Lua::IMapFeatureManager::lGetNumVolcanoes(lua_State * L) {
    /* XP2 assembly
    0x2cc61d0: push   rbx
    0x2cc61d1: mov    rbx,rdi
    0x2cc61d4: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc61d9: mov    rcx,QWORD PTR [rax]
    0x2cc61dc: mov    rdi,rax
    0x2cc61df: call   QWORD PTR [rcx+0x8]
    0x2cc61e2: mov    rdi,rbx
    0x2cc61e5: mov    esi,eax
    0x2cc61e7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc61ec: mov    eax,0x1
    0x2cc61f1: pop    rbx
    0x2cc61f2: ret
    */
    throw "TODO: reconstruct 0x2cc61d0";
}
// XP2 pending 0x2cc6200
int32 GameCore::Lua::IMapFeatureManager::lGetNumNaturalWonderVolcanoes(lua_State * L) {
    /* XP2 assembly
    0x2cc6200: push   rbx
    0x2cc6201: mov    rbx,rdi
    0x2cc6204: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc6209: mov    rcx,QWORD PTR [rax]
    0x2cc620c: mov    rdi,rax
    0x2cc620f: call   QWORD PTR [rcx+0x10]
    0x2cc6212: mov    rdi,rbx
    0x2cc6215: mov    esi,eax
    0x2cc6217: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc621c: mov    eax,0x1
    0x2cc6221: pop    rbx
    0x2cc6222: ret
    */
    throw "TODO: reconstruct 0x2cc6200";
}
// XP2 pending 0x2cc6230
int32 GameCore::Lua::IMapFeatureManager::lGetNumActiveVolcanoes(lua_State * L) {
    /* XP2 assembly
    0x2cc6230: push   rbx
    0x2cc6231: mov    rbx,rdi
    0x2cc6234: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc6239: mov    rcx,QWORD PTR [rax]
    0x2cc623c: mov    rdi,rax
    0x2cc623f: call   QWORD PTR [rcx+0x58]
    0x2cc6242: mov    rdi,rbx
    0x2cc6245: mov    esi,eax
    0x2cc6247: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc624c: mov    eax,0x1
    0x2cc6251: pop    rbx
    0x2cc6252: ret
    */
    throw "TODO: reconstruct 0x2cc6230";
}
// XP2 pending 0x2cc6260
int32 GameCore::Lua::IMapFeatureManager::lGetVolcanoTypeAtIndex(lua_State * L) {
    /* XP2 assembly
    0x2cc6260: push   rbp
    0x2cc6261: push   rbx
    0x2cc6262: push   rax
    0x2cc6263: mov    rbx,rdi
    0x2cc6266: mov    esi,0x1
    0x2cc626b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc6270: mov    ebp,eax
    0x2cc6272: mov    rdi,rbx
    0x2cc6275: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc627a: mov    rcx,QWORD PTR [rax]
    0x2cc627d: mov    rdi,rax
    0x2cc6280: mov    esi,ebp
    0x2cc6282: call   QWORD PTR [rcx+0x18]
    0x2cc6285: mov    rdi,rbx
    0x2cc6288: mov    esi,eax
    0x2cc628a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc628f: mov    eax,0x1
    0x2cc6294: add    rsp,0x8
    0x2cc6298: pop    rbx
    0x2cc6299: pop    rbp
    0x2cc629a: ret
    */
    throw "TODO: reconstruct 0x2cc6260";
}
// XP2 pending 0x2cc62a0
int32 GameCore::Lua::IMapFeatureManager::lGetVolcanoType(lua_State * L) {
    /* XP2 assembly
    0x2cc62a0: push   rbx
    0x2cc62a1: sub    rsp,0x10
    0x2cc62a5: mov    rbx,rdi
    0x2cc62a8: lea    rsi,[rsp+0xc]
    0x2cc62ad: mov    edx,0x1
    0x2cc62b2: xor    ecx,ecx
    0x2cc62b4: xor    r8d,r8d
    0x2cc62b7: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc62bc: mov    esi,0xffffffff
    0x2cc62c1: test   al,al
    0x2cc62c3: je     2cc62dc
    0x2cc62c5: mov    rdi,rbx
    0x2cc62c8: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc62cd: mov    rcx,QWORD PTR [rax]
    0x2cc62d0: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc62d4: mov    rdi,rax
    0x2cc62d7: call   QWORD PTR [rcx+0x20]
    0x2cc62da: mov    esi,eax
    0x2cc62dc: mov    rdi,rbx
    0x2cc62df: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc62e4: mov    eax,0x1
    0x2cc62e9: add    rsp,0x10
    0x2cc62ed: pop    rbx
    0x2cc62ee: ret
    */
    throw "TODO: reconstruct 0x2cc62a0";
}
// XP2 pending 0x2cc62f0
int32 GameCore::Lua::IMapFeatureManager::lGetVolcanoName(lua_State * L) {
    /* XP2 assembly
    0x2cc62f0: push   r14
    0x2cc62f2: push   rbx
    0x2cc62f3: sub    rsp,0x88
    0x2cc62fa: mov    r14,rdi
    0x2cc62fd: xor    ebx,ebx
    0x2cc62ff: lea    rsi,[rsp+0x4]
    0x2cc6304: mov    edx,0x1
    0x2cc6309: xor    ecx,ecx
    0x2cc630b: xor    r8d,r8d
    0x2cc630e: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc6313: test   al,al
    0x2cc6315: je     2cc6356
    0x2cc6317: mov    rdi,r14
    0x2cc631a: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc631f: mov    rcx,QWORD PTR [rax]
    0x2cc6322: mov    edx,DWORD PTR [rsp+0x4]
    0x2cc6326: lea    rbx,[rsp+0x8]
    0x2cc632b: mov    rdi,rbx
    0x2cc632e: mov    rsi,rax
    0x2cc6331: call   QWORD PTR [rcx+0x30]
    0x2cc6334: mov    rdi,rbx
    0x2cc6337: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc633c: mov    rdi,r14
    0x2cc633f: mov    rsi,rax
    0x2cc6342: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc6347: lea    rdi,[rsp+0x8]
    0x2cc634c: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc6351: mov    ebx,0x1
    0x2cc6356: mov    eax,ebx
    0x2cc6358: add    rsp,0x88
    0x2cc635f: pop    rbx
    0x2cc6360: pop    r14
    0x2cc6362: ret
    0x2cc6363: mov    rbx,rax
    0x2cc6366: lea    rdi,[rsp+0x8]
    0x2cc636b: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc6370: mov    rdi,rbx
    0x2cc6373: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cc62f0";
}
// XP2 pending 0x2cc6380
int32 GameCore::Lua::IMapFeatureManager::lGetVolcanoNameByType(lua_State * L) {
    /* XP2 assembly
    0x2cc6380: push   rbp
    0x2cc6381: push   r14
    0x2cc6383: push   rbx
    0x2cc6384: sub    rsp,0x80
    0x2cc638b: mov    rbx,rdi
    0x2cc638e: mov    esi,0x1
    0x2cc6393: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc6398: mov    ebp,eax
    0x2cc639a: mov    rdi,rbx
    0x2cc639d: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc63a2: mov    rcx,QWORD PTR [rax]
    0x2cc63a5: mov    r14,rsp
    0x2cc63a8: mov    rdi,r14
    0x2cc63ab: mov    rsi,rax
    0x2cc63ae: mov    edx,ebp
    0x2cc63b0: call   QWORD PTR [rcx+0x38]
    0x2cc63b3: mov    rdi,r14
    0x2cc63b6: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2cc63bb: xor    ebp,ebp
    0x2cc63bd: test   al,al
    0x2cc63bf: jne    2cc63d9
    0x2cc63c1: mov    rdi,rsp
    0x2cc63c4: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc63c9: mov    ebp,0x1
    0x2cc63ce: mov    rdi,rbx
    0x2cc63d1: mov    rsi,rax
    0x2cc63d4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc63d9: mov    rdi,rsp
    0x2cc63dc: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc63e1: mov    eax,ebp
    0x2cc63e3: add    rsp,0x80
    0x2cc63ea: pop    rbx
    0x2cc63eb: pop    r14
    0x2cc63ed: pop    rbp
    0x2cc63ee: ret
    0x2cc63ef: mov    rbx,rax
    0x2cc63f2: mov    rdi,rsp
    0x2cc63f5: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc63fa: mov    rdi,rbx
    0x2cc63fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cc6380";
}
// XP2 pending 0x2cc6410
int32 GameCore::Lua::IMapFeatureManager::lGetPercentVolcanoesActive(lua_State * L) {
    /* XP2 assembly
    0x2cc6410: push   rbx
    0x2cc6411: mov    rbx,rdi
    0x2cc6414: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc6419: mov    rcx,QWORD PTR [rax]
    0x2cc641c: mov    rdi,rax
    0x2cc641f: call   QWORD PTR [rcx+0x50]
    0x2cc6422: mov    rdi,rbx
    0x2cc6425: mov    esi,eax
    0x2cc6427: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc642c: mov    eax,0x1
    0x2cc6431: pop    rbx
    0x2cc6432: ret
    */
    throw "TODO: reconstruct 0x2cc6410";
}
// XP2 pending 0x2cc6440
int32 GameCore::Lua::IMapFeatureManager::lGetNumEruptions(lua_State * L) {
    /* XP2 assembly
    0x2cc6440: push   rbx
    0x2cc6441: mov    rbx,rdi
    0x2cc6444: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc6449: mov    rcx,QWORD PTR [rax]
    0x2cc644c: mov    rdi,rax
    0x2cc644f: call   QWORD PTR [rcx+0x70]
    0x2cc6452: mov    rdi,rbx
    0x2cc6455: mov    esi,eax
    0x2cc6457: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc645c: mov    eax,0x1
    0x2cc6461: pop    rbx
    0x2cc6462: ret
    */
    throw "TODO: reconstruct 0x2cc6440";
}
// XP2 pending 0x2cc6470
int32 GameCore::Lua::IMapFeatureManager::lGetTotalVolcanoes(lua_State * L) {
    /* XP2 assembly
    0x2cc6470: push   rbx
    0x2cc6471: mov    rbx,rdi
    0x2cc6474: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc6479: mov    rcx,QWORD PTR [rax]
    0x2cc647c: mov    rdi,rax
    0x2cc647f: call   QWORD PTR [rcx+0x60]
    0x2cc6482: mov    rdi,rbx
    0x2cc6485: mov    esi,eax
    0x2cc6487: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc648c: mov    eax,0x1
    0x2cc6491: pop    rbx
    0x2cc6492: ret
    */
    throw "TODO: reconstruct 0x2cc6470";
}
// XP2 pending 0x2cc64a0
int32 GameCore::Lua::IMapFeatureManager::lGetNumNormalVolcanoes(lua_State * L) {
    /* XP2 assembly
    0x2cc64a0: push   rbp
    0x2cc64a1: push   rbx
    0x2cc64a2: push   rax
    0x2cc64a3: mov    rbx,rdi
    0x2cc64a6: mov    esi,0x1
    0x2cc64ab: xor    edx,edx
    0x2cc64ad: call   1eed3b0 <GameCore::luaL_optbool(lua_State*, int, bool)@plt>
    0x2cc64b2: mov    ebp,eax
    0x2cc64b4: mov    rdi,rbx
    0x2cc64b7: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc64bc: mov    rcx,QWORD PTR [rax]
    0x2cc64bf: movzx  esi,bpl
    0x2cc64c3: mov    rdi,rax
    0x2cc64c6: call   QWORD PTR [rcx+0x68]
    0x2cc64c9: mov    rdi,rbx
    0x2cc64cc: mov    esi,eax
    0x2cc64ce: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc64d3: mov    eax,0x1
    0x2cc64d8: add    rsp,0x8
    0x2cc64dc: pop    rbx
    0x2cc64dd: pop    rbp
    0x2cc64de: ret
    */
    throw "TODO: reconstruct 0x2cc64a0";
}
// XP2 pending 0x2cc64e0
int32 GameCore::Lua::IMapFeatureManager::lGetNamedVolcanoes(lua_State * L) {
    /* XP2 assembly
    0x2cc64e0: push   rbp
    0x2cc64e1: push   r15
    0x2cc64e3: push   r14
    0x2cc64e5: push   r13
    0x2cc64e7: push   r12
    0x2cc64e9: push   rbx
    0x2cc64ea: sub    rsp,0x138
    0x2cc64f1: mov    r14,rdi
    0x2cc64f4: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc64f9: mov    r13,rax
    0x2cc64fc: mov    rax,QWORD PTR [r13+0x0]
    0x2cc6500: mov    rdi,r13
    0x2cc6503: call   QWORD PTR [rax+0x8]
    0x2cc6506: mov    ebx,eax
    0x2cc6508: lea    rdi,[rsp+0x30]
    0x2cc650d: xor    r15d,r15d
    0x2cc6510: xor    ecx,ecx
    0x2cc6512: mov    rsi,r14
    0x2cc6515: mov    edx,ebx
    0x2cc6517: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2cc651c: test   ebx,ebx
    0x2cc651e: je     2cc66c9
    0x2cc6524: mov    DWORD PTR [rsp+0xc],0x1
    0x2cc652c: mov    DWORD PTR [rsp+0x24],ebx
    0x2cc6530: mov    QWORD PTR [rsp+0x40],r14
    0x2cc6535: mov    rax,QWORD PTR [r13+0x0]
    0x2cc6539: mov    rdi,r13
    0x2cc653c: mov    esi,r15d
    0x2cc653f: call   QWORD PTR [rax+0x18]
    0x2cc6542: mov    r12d,eax
    0x2cc6545: cmp    r12d,0xffffffff
    0x2cc6549: je     2cc66bc
    0x2cc654f: mov    rax,QWORD PTR [r13+0x0]
    0x2cc6553: lea    rdi,[rsp+0x28]
    0x2cc6558: mov    rsi,r13
    0x2cc655b: mov    edx,r12d
    0x2cc655e: call   QWORD PTR [rax+0x40]
    0x2cc6561: mov    rax,QWORD PTR [r13+0x0]
    0x2cc6565: lea    rdi,[rsp+0xb8]
    0x2cc656d: mov    rsi,r13
    0x2cc6570: mov    edx,r12d
    0x2cc6573: call   QWORD PTR [rax+0x38]
    0x2cc6576: xor    edx,edx
    0x2cc6578: mov    ecx,0x4
    0x2cc657d: lea    rdi,[rsp+0x10]
    0x2cc6582: mov    rsi,r14
    0x2cc6585: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2cc658a: lea    rdi,[rsp+0xb8]
    0x2cc6592: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc6597: mov    r14,rax
    0x2cc659a: lea    rdi,[rsp+0xa0]
    0x2cc65a2: lea    rsi,[rsp+0x10]
    0x2cc65a7: lea    rdx,[rip+0x29f901]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2cc65ae: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cc65b3: lea    rbx,[rsp+0xa0]
    0x2cc65bb: mov    rdi,rbx
    0x2cc65be: mov    rsi,r14
    0x2cc65c1: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2cc65c6: mov    rdi,rbx
    0x2cc65c9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc65ce: lea    rdi,[rsp+0x88]
    0x2cc65d6: lea    rsi,[rsp+0x10]
    0x2cc65db: lea    rdx,[rip+0x2b54c6]        # 2f7baa8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x238>
    0x2cc65e2: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cc65e7: lea    rbx,[rsp+0x88]
    0x2cc65ef: mov    rdi,rbx
    0x2cc65f2: mov    esi,r12d
    0x2cc65f5: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cc65fa: mov    rdi,rbx
    0x2cc65fd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6602: mov    ebx,DWORD PTR [rsp+0x28]
    0x2cc6606: lea    rdi,[rsp+0x70]
    0x2cc660b: lea    rsi,[rsp+0x10]
    0x2cc6610: lea    rdx,[rip+0x24847b]        # 2f0ea92 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1a2>
    0x2cc6617: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cc661c: lea    r14,[rsp+0x58]
    0x2cc6621: lea    rbp,[rsp+0x70]
    0x2cc6626: mov    rdi,rbp
    0x2cc6629: mov    esi,ebx
    0x2cc662b: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cc6630: mov    rdi,rbp
    0x2cc6633: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6638: mov    ebx,DWORD PTR [rsp+0x2c]
    0x2cc663c: mov    rdi,r14
    0x2cc663f: lea    rsi,[rsp+0x10]
    0x2cc6644: lea    rdx,[rip+0x248453]        # 2f0ea9e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1ae>
    0x2cc664b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cc6650: lea    rdi,[rsp+0x58]
    0x2cc6655: mov    esi,ebx
    0x2cc6657: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cc665c: lea    rdi,[rsp+0x58]
    0x2cc6661: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6666: lea    rdi,[rsp+0x48]
    0x2cc666b: lea    rsi,[rsp+0x10]
    0x2cc6670: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2cc6675: lea    rdi,[rsp+0x30]
    0x2cc667a: mov    ebx,DWORD PTR [rsp+0xc]
    0x2cc667e: mov    esi,ebx
    0x2cc6680: lea    rbp,[rsp+0x48]
    0x2cc6685: mov    rdx,rbp
    0x2cc6688: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2cc668d: add    ebx,0x1
    0x2cc6690: mov    DWORD PTR [rsp+0xc],ebx
    0x2cc6694: mov    rdi,rbp
    0x2cc6697: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cc669c: lea    rdi,[rsp+0x10]
    0x2cc66a1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cc66a6: lea    rdi,[rsp+0xb8]
    0x2cc66ae: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc66b3: mov    r14,QWORD PTR [rsp+0x40]
    0x2cc66b8: mov    ebx,DWORD PTR [rsp+0x24]
    0x2cc66bc: add    r15d,0x1
    0x2cc66c0: cmp    r15d,ebx
    0x2cc66c3: jb     2cc6535
    0x2cc66c9: lea    rdi,[rsp+0x30]
    0x2cc66ce: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2cc66d3: lea    rdi,[rsp+0x30]
    0x2cc66d8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cc66dd: mov    eax,0x1
    0x2cc66e2: add    rsp,0x138
    0x2cc66e9: pop    rbx
    0x2cc66ea: pop    r12
    0x2cc66ec: pop    r13
    0x2cc66ee: pop    r14
    0x2cc66f0: pop    r15
    0x2cc66f2: pop    rbp
    0x2cc66f3: ret
    0x2cc66f4: jmp    2cc6750
    0x2cc66f6: mov    rbx,rax
    0x2cc66f9: lea    rdi,[rsp+0x48]
    0x2cc66fe: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cc6703: jmp    2cc6758
    0x2cc6705: mov    rbx,rax
    0x2cc6708: lea    rdi,[rsp+0x58]
    0x2cc670d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6712: jmp    2cc6758
    0x2cc6714: mov    rbx,rax
    0x2cc6717: lea    rdi,[rsp+0x70]
    0x2cc671c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6721: jmp    2cc6758
    0x2cc6723: mov    rbx,rax
    0x2cc6726: lea    rdi,[rsp+0x88]
    0x2cc672e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6733: jmp    2cc6758
    0x2cc6735: mov    rbx,rax
    0x2cc6738: lea    rdi,[rsp+0xa0]
    0x2cc6740: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cc6745: jmp    2cc6758
    0x2cc6747: mov    rbx,rax
    0x2cc674a: jmp    2cc6762
    0x2cc674c: jmp    2cc6750
    0x2cc674e: jmp    2cc6750
    0x2cc6750: mov    rbx,rax
    0x2cc6753: jmp    2cc676f
    0x2cc6755: mov    rbx,rax
    0x2cc6758: lea    rdi,[rsp+0x10]
    0x2cc675d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cc6762: lea    rdi,[rsp+0xb8]
    0x2cc676a: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc676f: lea    rdi,[rsp+0x30]
    0x2cc6774: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cc6779: mov    rdi,rbx
    0x2cc677c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cc64e0";
}
// XP2 pending 0x2cc6790
int32 GameCore::Lua::IMapFeatureManager::lCanSufferEruption(lua_State * L) {
    /* XP2 assembly
    0x2cc6790: push   r14
    0x2cc6792: push   rbx
    0x2cc6793: push   rax
    0x2cc6794: mov    rbx,rdi
    0x2cc6797: xor    r14d,r14d
    0x2cc679a: lea    rsi,[rsp+0x4]
    0x2cc679f: mov    edx,0x1
    0x2cc67a4: xor    ecx,ecx
    0x2cc67a6: xor    r8d,r8d
    0x2cc67a9: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc67ae: test   al,al
    0x2cc67b0: je     2cc67cb
    0x2cc67b2: mov    rdi,rbx
    0x2cc67b5: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc67ba: mov    rcx,QWORD PTR [rax]
    0x2cc67bd: mov    esi,DWORD PTR [rsp+0x4]
    0x2cc67c1: mov    rdi,rax
    0x2cc67c4: call   QWORD PTR [rcx+0x78]
    0x2cc67c7: movzx  r14d,al
    0x2cc67cb: mov    rdi,rbx
    0x2cc67ce: mov    esi,r14d
    0x2cc67d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc67d6: mov    eax,0x1
    0x2cc67db: add    rsp,0x8
    0x2cc67df: pop    rbx
    0x2cc67e0: pop    r14
    0x2cc67e2: ret
    */
    throw "TODO: reconstruct 0x2cc6790";
}
// XP2 pending 0x2cc67f0
int32 GameCore::Lua::IMapFeatureManager::lIsActiveVolcano(lua_State * L) {
    /* XP2 assembly
    0x2cc67f0: push   r14
    0x2cc67f2: push   rbx
    0x2cc67f3: push   rax
    0x2cc67f4: mov    rbx,rdi
    0x2cc67f7: xor    r14d,r14d
    0x2cc67fa: lea    rsi,[rsp+0x4]
    0x2cc67ff: mov    edx,0x1
    0x2cc6804: xor    ecx,ecx
    0x2cc6806: xor    r8d,r8d
    0x2cc6809: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc680e: test   al,al
    0x2cc6810: je     2cc682e
    0x2cc6812: mov    rdi,rbx
    0x2cc6815: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc681a: mov    rcx,QWORD PTR [rax]
    0x2cc681d: mov    esi,DWORD PTR [rsp+0x4]
    0x2cc6821: mov    rdi,rax
    0x2cc6824: call   QWORD PTR [rcx+0x80]
    0x2cc682a: movzx  r14d,al
    0x2cc682e: mov    rdi,rbx
    0x2cc6831: mov    esi,r14d
    0x2cc6834: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc6839: mov    eax,0x1
    0x2cc683e: add    rsp,0x8
    0x2cc6842: pop    rbx
    0x2cc6843: pop    r14
    0x2cc6845: ret
    */
    throw "TODO: reconstruct 0x2cc67f0";
}
// XP2 pending 0x2cc6850
int32 GameCore::Lua::IMapFeatureManager::lIsVolcanoErupting(lua_State * L) {
    /* XP2 assembly
    0x2cc6850: push   rbp
    0x2cc6851: push   rbx
    0x2cc6852: sub    rsp,0x18
    0x2cc6856: mov    rbx,rdi
    0x2cc6859: lea    rsi,[rsp+0x14]
    0x2cc685e: mov    ebp,0x1
    0x2cc6863: mov    edx,0x1
    0x2cc6868: xor    ecx,ecx
    0x2cc686a: xor    r8d,r8d
    0x2cc686d: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc6872: test   al,al
    0x2cc6874: je     2cc68c7
    0x2cc6876: mov    rdi,rbx
    0x2cc6879: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc687e: mov    r8,QWORD PTR [rax]
    0x2cc6881: mov    esi,DWORD PTR [rsp+0x14]
    0x2cc6885: lea    rdx,[rsp+0x10]
    0x2cc688a: lea    rcx,[rsp+0xc]
    0x2cc688f: mov    rdi,rax
    0x2cc6892: call   QWORD PTR [r8+0x88]
    0x2cc6899: test   al,al
    0x2cc689b: je     2cc68c7
    0x2cc689d: movzx  esi,al
    0x2cc68a0: mov    rdi,rbx
    0x2cc68a3: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc68a8: mov    esi,DWORD PTR [rsp+0x10]
    0x2cc68ac: mov    rdi,rbx
    0x2cc68af: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc68b4: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc68b8: mov    rdi,rbx
    0x2cc68bb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc68c0: mov    ebp,0x3
    0x2cc68c5: jmp    2cc68d1
    0x2cc68c7: xor    esi,esi
    0x2cc68c9: mov    rdi,rbx
    0x2cc68cc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc68d1: mov    eax,ebp
    0x2cc68d3: add    rsp,0x18
    0x2cc68d7: pop    rbx
    0x2cc68d8: pop    rbp
    0x2cc68d9: ret
    */
    throw "TODO: reconstruct 0x2cc6850";
}
// XP2 pending 0x2cc68e0
int32 GameCore::Lua::IMapFeatureManager::lIsAffectedByEruption(lua_State * L) {
    /* XP2 assembly
    0x2cc68e0: push   rbp
    0x2cc68e1: push   rbx
    0x2cc68e2: sub    rsp,0x18
    0x2cc68e6: mov    rbx,rdi
    0x2cc68e9: lea    rsi,[rsp+0x14]
    0x2cc68ee: mov    ebp,0x1
    0x2cc68f3: mov    edx,0x1
    0x2cc68f8: xor    ecx,ecx
    0x2cc68fa: xor    r8d,r8d
    0x2cc68fd: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc6902: test   al,al
    0x2cc6904: je     2cc6957
    0x2cc6906: mov    rdi,rbx
    0x2cc6909: call   2cc6970 <GameCore::Lua::GetSharedInterface(lua_State*)>
    0x2cc690e: mov    r8,QWORD PTR [rax]
    0x2cc6911: mov    esi,DWORD PTR [rsp+0x14]
    0x2cc6915: lea    rdx,[rsp+0x10]
    0x2cc691a: lea    rcx,[rsp+0xc]
    0x2cc691f: mov    rdi,rax
    0x2cc6922: call   QWORD PTR [r8+0x90]
    0x2cc6929: test   al,al
    0x2cc692b: je     2cc6957
    0x2cc692d: movzx  esi,al
    0x2cc6930: mov    rdi,rbx
    0x2cc6933: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc6938: mov    esi,DWORD PTR [rsp+0x10]
    0x2cc693c: mov    rdi,rbx
    0x2cc693f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc6944: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc6948: mov    rdi,rbx
    0x2cc694b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc6950: mov    ebp,0x3
    0x2cc6955: jmp    2cc6961
    0x2cc6957: xor    esi,esi
    0x2cc6959: mov    rdi,rbx
    0x2cc695c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc6961: mov    eax,ebp
    0x2cc6963: add    rsp,0x18
    0x2cc6967: pop    rbx
    0x2cc6968: pop    rbp
    0x2cc6969: ret
    */
    throw "TODO: reconstruct 0x2cc68e0";
}
#endif // XP2 scaffold
