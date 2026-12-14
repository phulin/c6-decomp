
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerTreasury
// XP2 pending 0x27a9610
GameCore::Cache::Lua::IPlayerTreasury::IPlayerTreasury() {
    /* XP2 assembly
    0x27a9610: mov    rax,QWORD PTR [rip+0x1375531]        # 3b1eb48 <vtable for GameCore::Cache::Lua::IPlayerTreasury+0x675f8>
    0x27a9617: add    rax,0x10
    0x27a961b: mov    QWORD PTR [rdi],rax
    0x27a961e: ret
    */
    throw "TODO: reconstruct 0x27a9610";
}
// XP2 pending 0x27a9300
void GameCore::Cache::Lua::IPlayerTreasury::Register(lua_State * L) {
    /* XP2 assembly
    0x27a9300: push   r14
    0x27a9302: push   rbx
    0x27a9303: push   rax
    0x27a9304: mov    r14,QWORD PTR [rip+0x136f52d]        # 3b18838 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::ms_pkInitializer-0xea408>
    0x27a930b: cmp    QWORD PTR [r14],0x0
    0x27a930f: je     27a9319
    0x27a9311: add    rsp,0x8
    0x27a9315: pop    rbx
    0x27a9316: pop    r14
    0x27a9318: ret
    0x27a9319: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a931e: lea    rdx,[rip+0x76940a]        # 2f1272f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x4f>
    0x27a9325: mov    edi,0x8
    0x27a932a: mov    ecx,0x1b
    0x27a932f: mov    r8d,0x33
    0x27a9335: xor    r9d,r9d
    0x27a9338: mov    esi,eax
    0x27a933a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a933f: mov    rbx,rax
    0x27a9342: mov    QWORD PTR [rbx],0x0
    0x27a9349: mov    rdi,rbx
    0x27a934c: call   1f1cf80 <GameCore::Cache::Lua::IPlayerTreasury::IPlayerTreasury()@plt>
    0x27a9351: mov    rdi,QWORD PTR [r14]
    0x27a9354: mov    QWORD PTR [r14],rbx
    0x27a9357: test   rdi,rdi
    0x27a935a: je     27a9311
    0x27a935c: add    rsp,0x8
    0x27a9360: pop    rbx
    0x27a9361: pop    r14
    0x27a9363: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a9300";
}
// XP2 pending 0x27a9380
void GameCore::Cache::Lua::IPlayerTreasury::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a9380: push   rbp
    0x27a9381: push   rbx
    0x27a9382: push   rax
    0x27a9383: mov    ebp,edx
    0x27a9385: mov    rbx,rsi
    0x27a9388: mov    rsi,QWORD PTR [rip+0x13713d9]        # 3b1a768 <GameCore::Cache::Lua::IPlayerTreasury::lGetGoldYield(lua_State*)+0x1371138>
    0x27a938f: lea    rcx,[rip+0x7693f5]        # 2f1278b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xab>
    0x27a9396: xor    edx,edx
    0x27a9398: xor    r8d,r8d
    0x27a939b: mov    rdi,rbx
    0x27a939e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a93a3: lea    rdx,[rip+0x7693e2]        # 2f1278c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xac>
    0x27a93aa: mov    rdi,rbx
    0x27a93ad: mov    esi,ebp
    0x27a93af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a93b4: mov    rsi,QWORD PTR [rip+0x136f37d]        # 3b18738 <GameCore::Cache::Lua::IPlayerTreasury::lGetGoldYieldToolTip(lua_State*)+0x136f0f8>
    0x27a93bb: lea    rcx,[rip+0x7693d7]        # 2f12799 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xb9>
    0x27a93c2: xor    edx,edx
    0x27a93c4: xor    r8d,r8d
    0x27a93c7: mov    rdi,rbx
    0x27a93ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a93cf: lea    rdx,[rip+0x7693c4]        # 2f1279a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xba>
    0x27a93d6: mov    rdi,rbx
    0x27a93d9: mov    esi,ebp
    0x27a93db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a93e0: mov    rsi,QWORD PTR [rip+0x13669a9]        # 3b0fd90 <GameCore::Cache::Lua::IPlayerTreasury::lGetGoldBalance(lua_State*)+0x1366740>
    0x27a93e7: lea    rcx,[rip+0x7693c0]        # 2f127ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xce>
    0x27a93ee: xor    edx,edx
    0x27a93f0: xor    r8d,r8d
    0x27a93f3: mov    rdi,rbx
    0x27a93f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a93fb: lea    rdx,[rip+0x7693ad]        # 2f127af <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xcf>
    0x27a9402: mov    rdi,rbx
    0x27a9405: mov    esi,ebp
    0x27a9407: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a940c: mov    rsi,QWORD PTR [rip+0x1361a6d]        # 3b0ae80 <GameCore::Cache::Lua::IPlayerTreasury::lGetTotalMaintenance(lua_State*)+0x1361820>
    0x27a9413: lea    rcx,[rip+0x7693a4]        # 2f127be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xde>
    0x27a941a: xor    edx,edx
    0x27a941c: xor    r8d,r8d
    0x27a941f: mov    rdi,rbx
    0x27a9422: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9427: lea    rdx,[rip+0x769391]        # 2f127bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xdf>
    0x27a942e: mov    rdi,rbx
    0x27a9431: mov    esi,ebp
    0x27a9433: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9438: mov    rsi,QWORD PTR [rip+0x1371c99]        # 3b1b0d8 <GameCore::Cache::Lua::IPlayerTreasury::lGetTotalMaintenanceToolTip(lua_State*)+0x1371a68>
    0x27a943f: lea    rcx,[rip+0x76938d]        # 2f127d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xf3>
    0x27a9446: xor    edx,edx
    0x27a9448: xor    r8d,r8d
    0x27a944b: mov    rdi,rbx
    0x27a944e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9453: lea    rdx,[rip+0x76937a]        # 2f127d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xf4>
    0x27a945a: mov    rdi,rbx
    0x27a945d: mov    esi,ebp
    0x27a945f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9464: mov    rsi,QWORD PTR [rip+0x1376355]        # 3b1f7c0 <GameCore::Cache::Lua::IPlayerTreasury::lGetBuildingMaintenance(lua_State*)+0x1376140>
    0x27a946b: lea    rcx,[rip+0x7611c7]        # 2f0a639 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1d9>
    0x27a9472: xor    edx,edx
    0x27a9474: xor    r8d,r8d
    0x27a9477: mov    rdi,rbx
    0x27a947a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a947f: lea    rdx,[rip+0x7611b4]        # 2f0a63a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1da>
    0x27a9486: mov    rdi,rbx
    0x27a9489: mov    esi,ebp
    0x27a948b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9490: mov    rsi,QWORD PTR [rip+0x1373f31]        # 3b1d3c8 <GameCore::Cache::Lua::IPlayerTreasury::lGetDistrictMaintenance(lua_State*)+0x1373d38>
    0x27a9497: lea    rcx,[rip+0x769351]        # 2f127ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x10f>
    0x27a949e: xor    edx,edx
    0x27a94a0: xor    r8d,r8d
    0x27a94a3: mov    rdi,rbx
    0x27a94a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a94ab: lea    rdx,[rip+0x76933e]        # 2f127f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x110>
    0x27a94b2: mov    rdi,rbx
    0x27a94b5: mov    esi,ebp
    0x27a94b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a94bc: mov    rsi,QWORD PTR [rip+0x136fe05]        # 3b192c8 <GameCore::Cache::Lua::IPlayerTreasury::lGetUnitMaintenance(lua_State*)+0x136fc28>
    0x27a94c3: lea    rcx,[rip+0x76933d]        # 2f12807 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x127>
    0x27a94ca: xor    edx,edx
    0x27a94cc: xor    r8d,r8d
    0x27a94cf: mov    rdi,rbx
    0x27a94d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a94d7: lea    rdx,[rip+0x76932a]        # 2f12808 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x128>
    0x27a94de: mov    rdi,rbx
    0x27a94e1: mov    esi,ebp
    0x27a94e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a94e8: mov    rsi,QWORD PTR [rip+0x1366a19]        # 3b0ff08 <GameCore::Cache::Lua::IPlayerTreasury::lGetMaintDiscountPerUnit(lua_State*)+0x1366858>
    0x27a94ef: lea    rcx,[rip+0x769325]        # 2f1281b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x13b>
    0x27a94f6: xor    edx,edx
    0x27a94f8: xor    r8d,r8d
    0x27a94fb: mov    rdi,rbx
    0x27a94fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9503: lea    rdx,[rip+0x769312]        # 2f1281c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x13c>
    0x27a950a: mov    rdi,rbx
    0x27a950d: mov    esi,ebp
    0x27a950f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9514: mov    rsi,QWORD PTR [rip+0x13617b5]        # 3b0acd0 <GameCore::Cache::Lua::IPlayerTreasury::lGetWMDMaintenance(lua_State*)+0x1361610>
    0x27a951b: lea    rcx,[rip+0x769312]        # 2f12834 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x154>
    0x27a9522: xor    edx,edx
    0x27a9524: xor    r8d,r8d
    0x27a9527: mov    rdi,rbx
    0x27a952a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a952f: lea    rdx,[rip+0x7692ff]        # 2f12835 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x155>
    0x27a9536: mov    rdi,rbx
    0x27a9539: mov    esi,ebp
    0x27a953b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9540: mov    rsi,QWORD PTR [rip+0x1371bf1]        # 3b1b138 <GameCore::Cache::Lua::IPlayerTreasury::lCanAfford(lua_State*)+0x1371bb8>
    0x27a9547: lea    rcx,[rip+0x7688b4]        # 2f11e02 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x192>
    0x27a954e: xor    edx,edx
    0x27a9550: xor    r8d,r8d
    0x27a9553: mov    rdi,rbx
    0x27a9556: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a955b: lea    rdx,[rip+0x7688a1]        # 2f11e03 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x193>
    0x27a9562: mov    rdi,rbx
    0x27a9565: mov    esi,ebp
    0x27a9567: add    rsp,0x8
    0x27a956b: pop    rbx
    0x27a956c: pop    rbp
    0x27a956d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a9380";
}
// XP2 pending 0x27a9370
void GameCore::Cache::Lua::IPlayerTreasury::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a9370: jmp    1f50930 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a9370";
}
// XP2 pending 0x279e970
const char * GameCore::Cache::Lua::IPlayerTreasury::GetTypeName() {
    /* XP2 assembly
    0x279e970: lea    rax,[rip+0x7718fe]        # 2f10275 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2b5>
    0x279e977: ret
    */
    throw "TODO: reconstruct 0x279e970";
}
// XP2 pending 0x27a9630
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetGoldYield(lua_State * L) {
    /* XP2 assembly
    0x27a9630: mov    rsi,QWORD PTR [rip+0x13675d1]        # 3b10c08 <GameCore::Cache::Player::Treasury::GetGoldYield() const+0x131fd38>
    0x27a9637: xor    edx,edx
    0x27a9639: jmp    1f42880 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9630";
}
// XP2 pending 0x27a9640
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetGoldYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a9640: mov    rsi,QWORD PTR [rip+0x13721e9]        # 3b1b830 <GameCore::Cache::Player::Treasury::GetGoldYieldToolTip() const+0x132a940>
    0x27a9647: xor    edx,edx
    0x27a9649: jmp    1e7fbc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9640";
}
// XP2 pending 0x27a9650
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x27a9650: mov    rsi,QWORD PTR [rip+0x1362df1]        # 3b0c448 <GameCore::Cache::Player::Treasury::GetGoldBalance() const+0x131b538>
    0x27a9657: xor    edx,edx
    0x27a9659: jmp    1f42880 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9650";
}
// XP2 pending 0x27a9660
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetTotalMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a9660: mov    rsi,QWORD PTR [rip+0x1371929]        # 3b1af90 <GameCore::Cache::Player::Treasury::GetTotalMaintenance() const+0x132a060>
    0x27a9667: xor    edx,edx
    0x27a9669: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9660";
}
// XP2 pending 0x27a9670
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetTotalMaintenanceToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a9670: mov    rsi,QWORD PTR [rip+0x1363d69]        # 3b0d3e0 <GameCore::Cache::Player::Treasury::GetTotalMaintenanceToolTip() const+0x131c480>
    0x27a9677: xor    edx,edx
    0x27a9679: jmp    1e7fbc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9670";
}
// XP2 pending 0x27a9680
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a9680: mov    rsi,QWORD PTR [rip+0x1368461]        # 3b11ae8 <GameCore::Cache::Player::Treasury::GetBuildingMaintenance() const+0x1320b68>
    0x27a9687: xor    edx,edx
    0x27a9689: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9680";
}
// XP2 pending 0x27a9690
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a9690: mov    rsi,QWORD PTR [rip+0x136c581]        # 3b15c18 <GameCore::Cache::Player::Treasury::GetDistrictMaintenance() const+0x1324c88>
    0x27a9697: xor    edx,edx
    0x27a9699: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9690";
}
// XP2 pending 0x27a96a0
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetUnitMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a96a0: mov    rsi,QWORD PTR [rip+0x13781b1]        # 3b21858 <GameCore::Cache::Player::Treasury::GetUnitMaintenance() const+0x13308b8>
    0x27a96a7: xor    edx,edx
    0x27a96a9: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a96a0";
}
// XP2 pending 0x27a96b0
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetMaintDiscountPerUnit(lua_State * L) {
    /* XP2 assembly
    0x27a96b0: mov    rsi,QWORD PTR [rip+0x1370359]        # 3b19a10 <GameCore::Cache::Player::Treasury::GetMaintDiscountPerUnit() const+0x1328a60>
    0x27a96b7: xor    edx,edx
    0x27a96b9: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a96b0";
}
// XP2 pending 0x27a96c0
int32 GameCore::Cache::Lua::IPlayerTreasury::lGetWMDMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a96c0: mov    rsi,QWORD PTR [rip+0x1376711]        # 3b1fdd8 <GameCore::Cache::Player::Treasury::GetWMDMaintenance() const+0x132ee18>
    0x27a96c7: xor    edx,edx
    0x27a96c9: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a96c0";
}
// XP2 pending 0x27a9580
int32 GameCore::Cache::Lua::IPlayerTreasury::lCanAfford(lua_State * L) {
    /* XP2 assembly
    0x27a9580: push   rbp
    0x27a9581: push   r15
    0x27a9583: push   r14
    0x27a9585: push   rbx
    0x27a9586: push   rax
    0x27a9587: mov    rbx,rdi
    0x27a958a: mov    esi,0x1
    0x27a958f: mov    edx,0x1
    0x27a9594: call   1e7c340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9599: mov    r14,rax
    0x27a959c: mov    esi,0x2
    0x27a95a1: mov    rdi,rbx
    0x27a95a4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a95a9: mov    r15d,eax
    0x27a95ac: mov    esi,0x3
    0x27a95b1: mov    rdi,rbx
    0x27a95b4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a95b9: mov    ebp,eax
    0x27a95bb: mov    esi,0x4
    0x27a95c0: mov    rdi,rbx
    0x27a95c3: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27a95c8: test   eax,eax
    0x27a95ca: je     27a95dd
    0x27a95cc: mov    esi,0x4
    0x27a95d1: mov    rdi,rbx
    0x27a95d4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a95d9: mov    ecx,eax
    0x27a95db: jmp    27a95df
    0x27a95dd: xor    ecx,ecx
    0x27a95df: mov    rdi,r14
    0x27a95e2: mov    esi,r15d
    0x27a95e5: mov    edx,ebp
    0x27a95e7: call   1e94c90 <GameCore::Cache::Player::Treasury::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x27a95ec: movzx  esi,al
    0x27a95ef: mov    rdi,rbx
    0x27a95f2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a95f7: mov    eax,0x1
    0x27a95fc: add    rsp,0x8
    0x27a9600: pop    rbx
    0x27a9601: pop    r14
    0x27a9603: pop    r15
    0x27a9605: pop    rbp
    0x27a9606: ret
    */
    throw "TODO: reconstruct 0x27a9580";
}
#endif // XP2 scaffold
