
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityTrade
// XP2 pending 0x277fe70
GameCore::Cache::Lua::ICityTrade::ICityTrade() {
    /* XP2 assembly
    0x277fe70: mov    rax,QWORD PTR [rip+0x13972b1]        # 3b17128 <vtable for GameCore::Cache::Lua::ICityTrade+0x60b38>
    0x277fe77: add    rax,0x10
    0x277fe7b: mov    QWORD PTR [rdi],rax
    0x277fe7e: ret
    */
    throw "TODO: reconstruct 0x277fe70";
}
// XP2 pending 0x277f830
void GameCore::Cache::Lua::ICityTrade::Register(lua_State * L) {
    /* XP2 assembly
    0x277f830: push   r14
    0x277f832: push   rbx
    0x277f833: push   rax
    0x277f834: mov    r14,QWORD PTR [rip+0x138acad]        # 3b0a4e8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::ms_pkInitializer-0xf8508>
    0x277f83b: cmp    QWORD PTR [r14],0x0
    0x277f83f: je     277f849
    0x277f841: add    rsp,0x8
    0x277f845: pop    rbx
    0x277f846: pop    r14
    0x277f848: ret
    0x277f849: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277f84e: lea    rdx,[rip+0x78c9bc]        # 2f0c211 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x51>
    0x277f855: mov    edi,0x8
    0x277f85a: mov    ecx,0x1b
    0x277f85f: mov    r8d,0x33
    0x277f865: xor    r9d,r9d
    0x277f868: mov    esi,eax
    0x277f86a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277f86f: mov    rbx,rax
    0x277f872: mov    QWORD PTR [rbx],0x0
    0x277f879: mov    rdi,rbx
    0x277f87c: call   1e55ca0 <GameCore::Cache::Lua::ICityTrade::ICityTrade()@plt>
    0x277f881: mov    rdi,QWORD PTR [r14]
    0x277f884: mov    QWORD PTR [r14],rbx
    0x277f887: test   rdi,rdi
    0x277f88a: je     277f841
    0x277f88c: add    rsp,0x8
    0x277f890: pop    rbx
    0x277f891: pop    r14
    0x277f893: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x277f830";
}
// XP2 pending 0x277f8b0
void GameCore::Cache::Lua::ICityTrade::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x277f8b0: push   rbp
    0x277f8b1: push   rbx
    0x277f8b2: push   rax
    0x277f8b3: mov    ebp,edx
    0x277f8b5: mov    rbx,rsi
    0x277f8b8: mov    rsi,QWORD PTR [rip+0x139d171]        # 3b1ca30 <GameCore::Cache::Lua::ICityTrade::lGetCity(lua_State*)+0x139d060>
    0x277f8bf: lea    rcx,[rip+0x78a8cd]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x277f8c6: xor    edx,edx
    0x277f8c8: xor    r8d,r8d
    0x277f8cb: mov    rdi,rbx
    0x277f8ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f8d3: lea    rdx,[rip+0x78a8ba]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x277f8da: mov    rdi,rbx
    0x277f8dd: mov    esi,ebp
    0x277f8df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f8e4: mov    rsi,QWORD PTR [rip+0x138ca1d]        # 3b0c308 <GameCore::Cache::Lua::ICityTrade::lHasActiveTradingPost(lua_State*)+0x138c478>
    0x277f8eb: lea    rcx,[rip+0x78c976]        # 2f0c268 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xa8>
    0x277f8f2: xor    edx,edx
    0x277f8f4: xor    r8d,r8d
    0x277f8f7: mov    rdi,rbx
    0x277f8fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f8ff: lea    rdx,[rip+0x78c963]        # 2f0c269 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xa9>
    0x277f906: mov    rdi,rbx
    0x277f909: mov    esi,ebp
    0x277f90b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f910: mov    rsi,QWORD PTR [rip+0x1397ca1]        # 3b175b8 <GameCore::Cache::Lua::ICityTrade::lHasInactiveTradingPost(lua_State*)+0x1397718>
    0x277f917: lea    rcx,[rip+0x78c960]        # 2f0c27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xbe>
    0x277f91e: xor    edx,edx
    0x277f920: xor    r8d,r8d
    0x277f923: mov    rdi,rbx
    0x277f926: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f92b: lea    rdx,[rip+0x78c94d]        # 2f0c27f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xbf>
    0x277f932: mov    rdi,rbx
    0x277f935: mov    esi,ebp
    0x277f937: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f93c: mov    rsi,QWORD PTR [rip+0x13a0345]        # 3b1fc88 <GameCore::Cache::Lua::ICityTrade::lGetOutgoingRoutes(lua_State*)+0x13a0288>
    0x277f943: lea    rcx,[rip+0x78c94c]        # 2f0c296 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xd6>
    0x277f94a: xor    edx,edx
    0x277f94c: xor    r8d,r8d
    0x277f94f: mov    rdi,rbx
    0x277f952: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f957: lea    rdx,[rip+0x78c939]        # 2f0c297 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xd7>
    0x277f95e: mov    rdi,rbx
    0x277f961: mov    esi,ebp
    0x277f963: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f968: mov    rsi,QWORD PTR [rip+0x13a24f9]        # 3b21e68 <GameCore::Cache::Lua::ICityTrade::lGetIncomingRoutes(lua_State*)+0x13a23f8>
    0x277f96f: lea    rcx,[rip+0x78c933]        # 2f0c2a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xe9>
    0x277f976: xor    edx,edx
    0x277f978: xor    r8d,r8d
    0x277f97b: mov    rdi,rbx
    0x277f97e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f983: lea    rdx,[rip+0x78c920]        # 2f0c2aa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xea>
    0x277f98a: mov    rdi,rbx
    0x277f98d: mov    esi,ebp
    0x277f98f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f994: mov    rsi,QWORD PTR [rip+0x139c925]        # 3b1c2c0 <GameCore::Cache::Lua::ICityTrade::lHasTradeRouteFrom(lua_State*)+0x139c7e0>
    0x277f99b: lea    rcx,[rip+0x78c91a]        # 2f0c2bc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xfc>
    0x277f9a2: xor    edx,edx
    0x277f9a4: xor    r8d,r8d
    0x277f9a7: mov    rdi,rbx
    0x277f9aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f9af: lea    rdx,[rip+0x78c907]        # 2f0c2bd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0xfd>
    0x277f9b6: mov    rdi,rbx
    0x277f9b9: mov    esi,ebp
    0x277f9bb: add    rsp,0x8
    0x277f9bf: pop    rbx
    0x277f9c0: pop    rbp
    0x277f9c1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x277f8b0";
}
// XP2 pending 0x277f8a0
void GameCore::Cache::Lua::ICityTrade::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277f8a0: jmp    1f35ee0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277f8a0";
}
// XP2 pending 0x2773ea0
const char * GameCore::Cache::Lua::ICityTrade::GetTypeName() {
    /* XP2 assembly
    0x2773ea0: lea    rax,[rip+0x796184]        # 2f0a02b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x31b>
    0x2773ea7: ret
    */
    throw "TODO: reconstruct 0x2773ea0";
}
// XP2 pending 0x277f9d0
int32 GameCore::Cache::Lua::ICityTrade::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x277f9d0: push   rbx
    0x277f9d1: mov    rbx,rdi
    0x277f9d4: mov    esi,0x1
    0x277f9d9: mov    edx,0x1
    0x277f9de: call   1f83390 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x277f9e3: mov    rdi,rax
    0x277f9e6: call   1ee1850 <GameCore::Cache::City::Trade::GetCity() const@plt>
    0x277f9eb: mov    rdi,rbx
    0x277f9ee: mov    rsi,rax
    0x277f9f1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x277f9f6: mov    eax,0x1
    0x277f9fb: pop    rbx
    0x277f9fc: ret
    */
    throw "TODO: reconstruct 0x277f9d0";
}
// XP2 pending 0x277fe90
int32 GameCore::Cache::Lua::ICityTrade::lHasActiveTradingPost(lua_State * L) {
    /* XP2 assembly
    0x277fe90: mov    rsi,QWORD PTR [rip+0x138fe41]        # 3b0fcd8 <GameCore::Cache::City::Trade::HasActiveTradingPost(GameCore::PlayerTypes) const+0x13eed18>
    0x277fe97: xor    edx,edx
    0x277fe99: jmp    1eaa3f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::City::Trade::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x277fe90";
}
// XP2 pending 0x277fea0
int32 GameCore::Cache::Lua::ICityTrade::lHasInactiveTradingPost(lua_State * L) {
    /* XP2 assembly
    0x277fea0: mov    rsi,QWORD PTR [rip+0x1390401]        # 3b102a8 <GameCore::Cache::City::Trade::HasInactiveTradingPost(GameCore::PlayerTypes) const+0x13ef2c8>
    0x277fea7: xor    edx,edx
    0x277fea9: jmp    1eaa3f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::City::Trade::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x277fea0";
}
// XP2 pending 0x277fa00
int32 GameCore::Cache::Lua::ICityTrade::lGetOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x277fa00: push   r15
    0x277fa02: push   r14
    0x277fa04: push   rbx
    0x277fa05: sub    rsp,0x20
    0x277fa09: mov    r14,rdi
    0x277fa0c: mov    esi,0x1
    0x277fa11: mov    edx,0x1
    0x277fa16: call   1f83390 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x277fa1b: mov    rbx,rax
    0x277fa1e: mov    r15,rsp
    0x277fa21: mov    rdi,r15
    0x277fa24: call   1f18be0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::vector()@plt>
    0x277fa29: mov    rdi,rbx
    0x277fa2c: mov    rsi,r15
    0x277fa2f: call   1f1d400 <GameCore::Cache::City::Trade::GetOutgoingRoutes(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>&) const@plt>
    0x277fa34: mov    rsi,rsp
    0x277fa37: mov    rdi,r14
    0x277fa3a: call   1f280a0 <GameCore::Cache::Lua::ICityTrade::lRoutesHelper(lua_State*, eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator> const&)@plt>
    0x277fa3f: mov    rdi,rsp
    0x277fa42: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x277fa47: mov    eax,0x1
    0x277fa4c: add    rsp,0x20
    0x277fa50: pop    rbx
    0x277fa51: pop    r14
    0x277fa53: pop    r15
    0x277fa55: ret
    0x277fa56: mov    rbx,rax
    0x277fa59: mov    rdi,rsp
    0x277fa5c: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x277fa61: mov    rdi,rbx
    0x277fa64: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277fa00";
}
// XP2 pending 0x277fa70
int32 GameCore::Cache::Lua::ICityTrade::lGetIncomingRoutes(lua_State * L) {
    /* XP2 assembly
    0x277fa70: push   r15
    0x277fa72: push   r14
    0x277fa74: push   rbx
    0x277fa75: sub    rsp,0x20
    0x277fa79: mov    r14,rdi
    0x277fa7c: mov    esi,0x1
    0x277fa81: mov    edx,0x1
    0x277fa86: call   1f83390 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x277fa8b: mov    rbx,rax
    0x277fa8e: mov    r15,rsp
    0x277fa91: mov    rdi,r15
    0x277fa94: call   1f18be0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::vector()@plt>
    0x277fa99: mov    rdi,rbx
    0x277fa9c: mov    rsi,r15
    0x277fa9f: call   1f57e80 <GameCore::Cache::City::Trade::GetIncomingRoutes(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>&) const@plt>
    0x277faa4: mov    rsi,rsp
    0x277faa7: mov    rdi,r14
    0x277faaa: call   1f280a0 <GameCore::Cache::Lua::ICityTrade::lRoutesHelper(lua_State*, eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator> const&)@plt>
    0x277faaf: mov    rdi,rsp
    0x277fab2: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x277fab7: mov    eax,0x1
    0x277fabc: add    rsp,0x20
    0x277fac0: pop    rbx
    0x277fac1: pop    r14
    0x277fac3: pop    r15
    0x277fac5: ret
    0x277fac6: mov    rbx,rax
    0x277fac9: mov    rdi,rsp
    0x277facc: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x277fad1: mov    rdi,rbx
    0x277fad4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277fa70";
}
// XP2 pending 0x277fae0
int32 GameCore::Cache::Lua::ICityTrade::lHasTradeRouteFrom(lua_State * L) {
    /* XP2 assembly
    0x277fae0: push   rbp
    0x277fae1: push   r15
    0x277fae3: push   r14
    0x277fae5: push   r12
    0x277fae7: push   rbx
    0x277fae8: sub    rsp,0x20
    0x277faec: mov    r14,rdi
    0x277faef: mov    esi,0x1
    0x277faf4: mov    edx,0x1
    0x277faf9: call   1f83390 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x277fafe: mov    rbx,rax
    0x277fb01: mov    rbp,rsp
    0x277fb04: mov    rdi,rbp
    0x277fb07: call   1f18be0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::vector()@plt>
    0x277fb0c: mov    rdi,rbx
    0x277fb0f: mov    rsi,rbp
    0x277fb12: call   1f57e80 <GameCore::Cache::City::Trade::GetIncomingRoutes(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>&) const@plt>
    0x277fb17: mov    esi,0x2
    0x277fb1c: mov    rdi,r14
    0x277fb1f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277fb24: mov    r15d,eax
    0x277fb27: mov    rbp,rsp
    0x277fb2a: mov    rdi,rbp
    0x277fb2d: call   1f5e6f0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::begin()@plt>
    0x277fb32: mov    rbx,rax
    0x277fb35: mov    rdi,rbp
    0x277fb38: call   1e7f010 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::end()@plt>
    0x277fb3d: mov    r12,rax
    0x277fb40: cmp    rbx,r12
    0x277fb43: je     277fb79
    0x277fb45: add    r12,0xffffffffffffffa8
    0x277fb49: xor    ebp,ebp
    0x277fb4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x277fb50: mov    rdi,rbx
    0x277fb53: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x277fb58: lea    rdx,[rbx+0x58]
    0x277fb5c: mov    cl,0x1
    0x277fb5e: cmp    eax,r15d
    0x277fb61: je     277fb65
    0x277fb63: mov    ecx,ebp
    0x277fb65: je     277fb71
    0x277fb67: cmp    r12,rbx
    0x277fb6a: mov    rbx,rdx
    0x277fb6d: mov    ebp,ecx
    0x277fb6f: jne    277fb50
    0x277fb71: and    cl,0x1
    0x277fb74: movzx  esi,cl
    0x277fb77: jmp    277fb7b
    0x277fb79: xor    esi,esi
    0x277fb7b: mov    rdi,r14
    0x277fb7e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277fb83: mov    rdi,rsp
    0x277fb86: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x277fb8b: mov    eax,0x1
    0x277fb90: add    rsp,0x20
    0x277fb94: pop    rbx
    0x277fb95: pop    r12
    0x277fb97: pop    r14
    0x277fb99: pop    r15
    0x277fb9b: pop    rbp
    0x277fb9c: ret
    0x277fb9d: jmp    277fba1
    0x277fb9f: jmp    277fba1
    0x277fba1: mov    rbx,rax
    0x277fba4: mov    rdi,rsp
    0x277fba7: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x277fbac: mov    rdi,rbx
    0x277fbaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277fae0";
}
// XP2 pending 0x277fbc0
int32 GameCore::Cache::Lua::ICityTrade::lRoutesHelper(lua_State * L, const GameCore::Cache::City::Trade::RoutesVector & routes) {
    /* XP2 assembly
    0x277fbc0: push   rbp
    0x277fbc1: push   r15
    0x277fbc3: push   r14
    0x277fbc5: push   r13
    0x277fbc7: push   r12
    0x277fbc9: push   rbx
    0x277fbca: push   rax
    0x277fbcb: mov    rbp,rsi
    0x277fbce: mov    rbx,rdi
    0x277fbd1: mov    rdi,rbp
    0x277fbd4: call   1f6ab20 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::size() const@plt>
    0x277fbd9: xor    edx,edx
    0x277fbdb: mov    rdi,rbx
    0x277fbde: mov    esi,eax
    0x277fbe0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277fbe5: mov    rdi,rbp
    0x277fbe8: call   1f76980 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::begin() const@plt>
    0x277fbed: mov    r14,rax
    0x277fbf0: mov    rdi,rbp
    0x277fbf3: call   1e37230 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::end() const@plt>
    0x277fbf8: mov    r15,rax
    0x277fbfb: cmp    r14,r15
    0x277fbfe: je     277fd7c
    0x277fc04: mov    r12d,0x1
    0x277fc0a: lea    r13,[rip+0x78c722]        # 2f0c333 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x173>
    0x277fc11: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x277fc20: xor    esi,esi
    0x277fc22: mov    edx,0x8
    0x277fc27: mov    rdi,rbx
    0x277fc2a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277fc2f: mov    rdi,r14
    0x277fc32: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x277fc37: mov    rdi,rbx
    0x277fc3a: mov    esi,eax
    0x277fc3c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fc41: mov    esi,0xfffffffe
    0x277fc46: mov    rdi,rbx
    0x277fc49: lea    rdx,[rip+0x78c67f]        # 2f0c2cf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x10f>
    0x277fc50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fc55: mov    rdi,r14
    0x277fc58: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x277fc5d: mov    rdi,rbx
    0x277fc60: mov    esi,eax
    0x277fc62: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fc67: mov    esi,0xfffffffe
    0x277fc6c: mov    rdi,rbx
    0x277fc6f: lea    rdx,[rip+0x78eb91]        # 2f0e807 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xf7>
    0x277fc76: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fc7b: lea    rbp,[r14+0x8]
    0x277fc7f: mov    rdi,rbp
    0x277fc82: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x277fc87: mov    rdi,rbx
    0x277fc8a: mov    esi,eax
    0x277fc8c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fc91: mov    esi,0xfffffffe
    0x277fc96: mov    rdi,rbx
    0x277fc99: lea    rdx,[rip+0x78c640]        # 2f0c2e0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x120>
    0x277fca0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fca5: mov    rdi,rbp
    0x277fca8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x277fcad: mov    rdi,rbx
    0x277fcb0: mov    esi,eax
    0x277fcb2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fcb7: mov    esi,0xfffffffe
    0x277fcbc: mov    rdi,rbx
    0x277fcbf: lea    rdx,[rip+0x78c630]        # 2f0c2f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x136>
    0x277fcc6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fccb: lea    rbp,[r14+0x10]
    0x277fccf: mov    rdi,rbp
    0x277fcd2: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x277fcd7: mov    rdi,rbx
    0x277fcda: mov    esi,eax
    0x277fcdc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fce1: mov    esi,0xfffffffe
    0x277fce6: mov    rdi,rbx
    0x277fce9: lea    rdx,[rip+0x78c618]        # 2f0c308 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x148>
    0x277fcf0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fcf5: mov    rdi,rbp
    0x277fcf8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x277fcfd: mov    rdi,rbx
    0x277fd00: mov    esi,eax
    0x277fd02: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fd07: mov    esi,0xfffffffe
    0x277fd0c: mov    rdi,rbx
    0x277fd0f: lea    rdx,[rip+0x78c603]        # 2f0c319 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x159>
    0x277fd16: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fd1b: lea    rsi,[r14+0x18]
    0x277fd1f: mov    rdi,rbx
    0x277fd22: call   1ea4640 <GameCore::Cache::Lua::ICityTrade::lRouteYieldsHelper(lua_State*, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x277fd27: mov    esi,0xfffffffe
    0x277fd2c: mov    rdi,rbx
    0x277fd2f: lea    rdx,[rip+0x78c5f0]        # 2f0c326 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x166>
    0x277fd36: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fd3b: lea    rsi,[r14+0x38]
    0x277fd3f: mov    rdi,rbx
    0x277fd42: call   1ea4640 <GameCore::Cache::Lua::ICityTrade::lRouteYieldsHelper(lua_State*, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x277fd47: mov    esi,0xfffffffe
    0x277fd4c: mov    rdi,rbx
    0x277fd4f: mov    rdx,r13
    0x277fd52: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fd57: lea    ebp,[r12+0x1]
    0x277fd5c: mov    esi,0xfffffffe
    0x277fd61: mov    rdi,rbx
    0x277fd64: mov    edx,r12d
    0x277fd67: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x277fd6c: add    r14,0x58
    0x277fd70: mov    r12d,ebp
    0x277fd73: cmp    r14,r15
    0x277fd76: jne    277fc20
    0x277fd7c: mov    eax,0x1
    0x277fd81: add    rsp,0x8
    0x277fd85: pop    rbx
    0x277fd86: pop    r12
    0x277fd88: pop    r13
    0x277fd8a: pop    r14
    0x277fd8c: pop    r15
    0x277fd8e: pop    rbp
    0x277fd8f: ret
    */
    throw "TODO: reconstruct 0x277fbc0";
}
// XP2 pending 0x277fd90
int32 GameCore::Cache::Lua::ICityTrade::lRouteYieldsHelper(lua_State * L, const eastl::vector<FixedPointT<8>, eastl::allocator> & yields) {
    /* XP2 assembly
    0x277fd90: push   rbp
    0x277fd91: push   r15
    0x277fd93: push   r14
    0x277fd95: push   r13
    0x277fd97: push   r12
    0x277fd99: push   rbx
    0x277fd9a: push   rax
    0x277fd9b: mov    r14,rsi
    0x277fd9e: mov    r13,rdi
    0x277fda1: mov    rdi,r14
    0x277fda4: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x277fda9: xor    ebx,ebx
    0x277fdab: xor    edx,edx
    0x277fdad: mov    rdi,r13
    0x277fdb0: mov    esi,eax
    0x277fdb2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277fdb7: mov    rdi,r14
    0x277fdba: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x277fdbf: test   eax,eax
    0x277fdc1: jle    277fe57
    0x277fdc7: lea    r15,[rip+0x718de8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x277fdce: lea    r12,[rip+0x78c570]        # 2f0c345 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>+0x185>
    0x277fdd5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x277fde0: lea    ebp,[rbx+0x1]
    0x277fde3: xor    esi,esi
    0x277fde5: mov    edx,0x2
    0x277fdea: mov    rdi,r13
    0x277fded: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277fdf2: mov    rdi,r14
    0x277fdf5: mov    esi,ebx
    0x277fdf7: call   1f2c560 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x277fdfc: mov    rdi,rax
    0x277fdff: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277fe04: cvtss2sd xmm0,xmm0
    0x277fe08: mov    rdi,r13
    0x277fe0b: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x277fe10: mov    esi,0xfffffffe
    0x277fe15: mov    rdi,r13
    0x277fe18: mov    rdx,r15
    0x277fe1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fe20: mov    rdi,r13
    0x277fe23: mov    esi,ebx
    0x277fe25: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277fe2a: mov    esi,0xfffffffe
    0x277fe2f: mov    rdi,r13
    0x277fe32: mov    rdx,r12
    0x277fe35: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277fe3a: mov    esi,0xfffffffe
    0x277fe3f: mov    rdi,r13
    0x277fe42: mov    edx,ebp
    0x277fe44: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x277fe49: mov    rdi,r14
    0x277fe4c: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x277fe51: mov    ebx,ebp
    0x277fe53: cmp    ebp,eax
    0x277fe55: jl     277fde0
    0x277fe57: mov    eax,0x1
    0x277fe5c: add    rsp,0x8
    0x277fe60: pop    rbx
    0x277fe61: pop    r12
    0x277fe63: pop    r13
    0x277fe65: pop    r14
    0x277fe67: pop    r15
    0x277fe69: pop    rbp
    0x277fe6a: ret
    */
    throw "TODO: reconstruct 0x277fd90";
}
#endif // XP2 scaffold
