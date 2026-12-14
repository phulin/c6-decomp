
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IDealManager
// XP2 pending 0x2780290
GameCore::Cache::Lua::IDealManager::IDealManager() {
    /* XP2 assembly
    0x2780290: mov    rax,QWORD PTR [rip+0x13944b1]        # 3b14748 <vtable for GameCore::Cache::Lua::IDealManager+0x5e0e8>
    0x2780297: add    rax,0x10
    0x278029b: mov    QWORD PTR [rdi],rax
    0x278029e: ret
    */
    throw "TODO: reconstruct 0x2780290";
}
// XP2 pending 0x2780050
void GameCore::Cache::Lua::IDealManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2780050: push   r15
    0x2780052: push   r14
    0x2780054: push   rbx
    0x2780055: mov    r14,rdi
    0x2780058: mov    r15,QWORD PTR [rip+0x138ad71]        # 3b0add0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::ms_pkInitializer-0xf7c60>
    0x278005f: cmp    QWORD PTR [r15],0x0
    0x2780063: jne    27800ad
    0x2780065: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x278006a: lea    rdx,[rip+0x78c3ba]        # 2f0c42b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x4b>
    0x2780071: mov    edi,0x8
    0x2780076: mov    ecx,0x21
    0x278007b: mov    r8d,0x33
    0x2780081: xor    r9d,r9d
    0x2780084: mov    esi,eax
    0x2780086: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x278008b: mov    rbx,rax
    0x278008e: mov    QWORD PTR [rbx],0x0
    0x2780095: mov    rdi,rbx
    0x2780098: call   1fb6b90 <GameCore::Cache::Lua::IDealManager::IDealManager()@plt>
    0x278009d: mov    rdi,QWORD PTR [r15]
    0x27800a0: mov    QWORD PTR [r15],rbx
    0x27800a3: test   rdi,rdi
    0x27800a6: je     27800ad
    0x27800a8: call   1e79f60 <operator delete(void*)@plt>
    0x27800ad: mov    rdi,r14
    0x27800b0: pop    rbx
    0x27800b1: pop    r14
    0x27800b3: pop    r15
    0x27800b5: jmp    1f589c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780050";
}
// XP2 pending 0x27803a0
const char * GameCore::Cache::Lua::IDealManager::GetInstanceName() {
    /* XP2 assembly
    0x27803a0: lea    rax,[rip+0x78c197]        # 2f0c53e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x15e>
    0x27803a7: ret
    */
    throw "TODO: reconstruct 0x27803a0";
}
// XP2 pending 0x27800c0
GameCore::Cache::Diplomacy::Deal::Manager * GameCore::Cache::Lua::IDealManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27800c0: xor    eax,eax
    0x27800c2: ret
    */
    throw "TODO: reconstruct 0x27800c0";
}
// XP2 pending 0x27800d0
void GameCore::Cache::Lua::IDealManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27800d0: push   rbx
    0x27800d1: mov    rbx,rsi
    0x27800d4: mov    rsi,QWORD PTR [rip+0x139222d]        # 3b12308 <GameCore::Cache::Lua::IDealManager::lGetWorkingDeal(lua_State*)+0x1392148>
    0x27800db: lea    rdx,[rip+0x78c3a2]        # 2f0c484 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xa4>
    0x27800e2: mov    rdi,rbx
    0x27800e5: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27800ea: mov    rsi,QWORD PTR [rip+0x139072f]        # 3b10820 <GameCore::Cache::Lua::IDealManager::lEditWorkingDeal(lua_State*)+0x1390650>
    0x27800f1: lea    rdx,[rip+0x78c39b]        # 2f0c493 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xb3>
    0x27800f8: mov    rdi,rbx
    0x27800fb: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780100: mov    rsi,QWORD PTR [rip+0x138a471]        # 3b0a578 <GameCore::Cache::Lua::IDealManager::lClearWorkingDeal(lua_State*)+0x138a398>
    0x2780107: lea    rdx,[rip+0x78c395]        # 2f0c4a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xc3>
    0x278010e: mov    rdi,rbx
    0x2780111: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780116: mov    rsi,QWORD PTR [rip+0x1399023]        # 3b19140 <GameCore::Cache::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State*)+0x1398f50>
    0x278011d: lea    rdx,[rip+0x78c390]        # 2f0c4b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xd4>
    0x2780124: mov    rdi,rbx
    0x2780127: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x278012c: mov    rsi,QWORD PTR [rip+0x138c52d]        # 3b0c660 <GameCore::Cache::Lua::IDealManager::lSendWorkingDeal(lua_State*)+0x138c460>
    0x2780133: lea    rdx,[rip+0x78c39c]        # 2f0c4d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xf6>
    0x278013a: mov    rdi,rbx
    0x278013d: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780142: mov    rsi,QWORD PTR [rip+0x1396d77]        # 3b16ec0 <GameCore::Cache::Lua::IDealManager::lHasPendingDeal(lua_State*)+0x1396cb0>
    0x2780149: lea    rdx,[rip+0x78c396]        # 2f0c4e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x106>
    0x2780150: mov    rdi,rbx
    0x2780153: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780158: mov    rsi,QWORD PTR [rip+0x138b191]        # 3b0b2f0 <GameCore::Cache::Lua::IDealManager::lAreWorkingDealsEqual(lua_State*)+0x138b0d0>
    0x278015f: lea    rdx,[rip+0x78c38f]        # 2f0c4f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x115>
    0x2780166: mov    rdi,rbx
    0x2780169: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x278016e: mov    rsi,QWORD PTR [rip+0x13876fb]        # 3b07870 <GameCore::Cache::Lua::IDealManager::lGetPossibleDealItems(lua_State*)+0x1387640>
    0x2780175: lea    rdx,[rip+0x78c38e]        # 2f0c50a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x12a>
    0x278017c: mov    rdi,rbx
    0x278017f: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780184: mov    rsi,QWORD PTR [rip+0x138e86d]        # 3b0e9f8 <GameCore::Cache::Lua::IDealManager::lViewPendingDeal(lua_State*)+0x138e7b8>
    0x278018b: lea    rdx,[rip+0x78c38d]        # 2f0c51f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x13f>
    0x2780192: mov    rdi,rbx
    0x2780195: call   1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x278019a: mov    rsi,QWORD PTR [rip+0x138f73f]        # 3b0f8e0 <GameCore::Cache::Lua::IDealManager::lGetPlayerDeals(lua_State*)+0x138f660>
    0x27801a1: lea    rdx,[rip+0x78c387]        # 2f0c52f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x14f>
    0x27801a8: mov    rdi,rbx
    0x27801ab: pop    rbx
    0x27801ac: jmp    1fac1c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27800d0";
}
// XP2 pending 0x27801d0
int32 GameCore::Cache::Lua::IDealManager::lEditWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801d0: jmp    1fb8e18 <GameCore::Lua::IDealManager::lGetWorkingDeal(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27801d0";
}
// XP2 pending 0x27801c0
int32 GameCore::Cache::Lua::IDealManager::lGetWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801c0: jmp    1fb8e18 <GameCore::Lua::IDealManager::lGetWorkingDeal(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27801c0";
}
// XP2 pending 0x2780200
int32 GameCore::Cache::Lua::IDealManager::lSendWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2780200: jmp    1fb8d50 <GameCore::Lua::IDealManager::lSendWorkingDeal(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780200";
}
// XP2 pending 0x27801f0
int32 GameCore::Cache::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801f0: jmp    1fb8938 <GameCore::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27801f0";
}
// XP2 pending 0x27801e0
int32 GameCore::Cache::Lua::IDealManager::lClearWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801e0: jmp    1fb9300 <GameCore::Lua::IDealManager::lClearWorkingDeal(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27801e0";
}
// XP2 pending 0x2780220
int32 GameCore::Cache::Lua::IDealManager::lAreWorkingDealsEqual(lua_State * L) {
    /* XP2 assembly
    0x2780220: jmp    1fb9588 <GameCore::Lua::IDealManager::lAreWorkingDealsEqual(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780220";
}
// XP2 pending 0x2780210
int32 GameCore::Cache::Lua::IDealManager::lHasPendingDeal(lua_State * L) {
    /* XP2 assembly
    0x2780210: jmp    1fb8b68 <GameCore::Lua::IDealManager::lHasPendingDeal(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780210";
}
// XP2 pending 0x2780230
int32 GameCore::Cache::Lua::IDealManager::lGetPossibleDealItems(lua_State * L) {
    /* XP2 assembly
    0x2780230: jmp    1fb8e90 <GameCore::Lua::IDealManager::lGetPossibleDealItems(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780230";
}
// XP2 pending 0x2780240
int32 GameCore::Cache::Lua::IDealManager::lViewPendingDeal(lua_State * L) {
    /* XP2 assembly
    0x2780240: push   rbp
    0x2780241: push   rbx
    0x2780242: push   rax
    0x2780243: mov    rbx,rdi
    0x2780246: mov    esi,0x1
    0x278024b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780250: mov    ebp,eax
    0x2780252: mov    esi,0x2
    0x2780257: mov    rdi,rbx
    0x278025a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278025f: mov    edi,ebp
    0x2780261: mov    esi,eax
    0x2780263: call   1f7e200 <GameCore::Cache::Diplomacy::Deal::Manager::ViewPendingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2780268: movzx  esi,al
    0x278026b: mov    rdi,rbx
    0x278026e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780273: mov    eax,0x1
    0x2780278: add    rsp,0x8
    0x278027c: pop    rbx
    0x278027d: pop    rbp
    0x278027e: ret
    */
    throw "TODO: reconstruct 0x2780240";
}
// XP2 pending 0x2780280
int32 GameCore::Cache::Lua::IDealManager::lGetPlayerDeals(lua_State * L) {
    /* XP2 assembly
    0x2780280: jmp    1fb8f00 <GameCore::Lua::IDealManager::lGetPlayerDeals(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780280";
}
#endif // XP2 scaffold
