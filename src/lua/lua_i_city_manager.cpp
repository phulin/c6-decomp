
#if 0 // XP2 scaffold
// GameCore::Lua::ICityManager
// XP2 pending 0x2ca5e40
GameCore::Lua::ICityManager::ICityManager() {
    /* XP2 assembly
    0x2ca5e40: mov    rax,QWORD PTR [rip+0xe6a6f1]        # 3b10538 <vtable for GameCore::Lua::ICityManager+0x1d788>
    0x2ca5e47: add    rax,0x10
    0x2ca5e4b: mov    QWORD PTR [rdi],rax
    0x2ca5e4e: ret
    */
    throw "TODO: reconstruct 0x2ca5e40";
}
// XP2 pending 0x2ca57e0
void GameCore::Lua::ICityManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2ca57e0: push   r15
    0x2ca57e2: push   r14
    0x2ca57e4: push   rbx
    0x2ca57e5: mov    r14,rdi
    0x2ca57e8: mov    r15,QWORD PTR [rip+0xe70a51]        # 3b16240 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::ms_pkInitializer-0xf0ea8>
    0x2ca57ef: cmp    QWORD PTR [r15],0x0
    0x2ca57f3: jne    2ca583d
    0x2ca57f5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ca57fa: lea    rdx,[rip+0x2d5d45]        # 2f7b546 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2e6>
    0x2ca5801: mov    edi,0x8
    0x2ca5806: mov    ecx,0x20
    0x2ca580b: mov    r8d,0x33
    0x2ca5811: xor    r9d,r9d
    0x2ca5814: mov    esi,eax
    0x2ca5816: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ca581b: mov    rbx,rax
    0x2ca581e: mov    QWORD PTR [rbx],0x0
    0x2ca5825: mov    rdi,rbx
    0x2ca5828: call   1f36de0 <GameCore::Lua::ICityManager::ICityManager()@plt>
    0x2ca582d: mov    rdi,QWORD PTR [r15]
    0x2ca5830: mov    QWORD PTR [r15],rbx
    0x2ca5833: test   rdi,rdi
    0x2ca5836: je     2ca583d
    0x2ca5838: call   1e79f60 <operator delete(void*)@plt>
    0x2ca583d: mov    rdi,r14
    0x2ca5840: pop    rbx
    0x2ca5841: pop    r14
    0x2ca5843: pop    r15
    0x2ca5845: jmp    1f30550 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca57e0";
}
// XP2 pending 0x2ca5f50
const char * GameCore::Lua::ICityManager::GetInstanceName() {
    /* XP2 assembly
    0x2ca5f50: lea    rax,[rip+0x2e1b5f]        # 2f87ab6 <GameSummaryRepository_CurrentVersion+0x446>
    0x2ca5f57: ret
    */
    throw "TODO: reconstruct 0x2ca5f50";
}
// XP2 pending 0x2ca5850
GameCore::City::Manager * GameCore::Lua::ICityManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ca5850: xor    eax,eax
    0x2ca5852: ret
    */
    throw "TODO: reconstruct 0x2ca5850";
}
// XP2 pending 0x2ca5860
void GameCore::Lua::ICityManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ca5860: push   rbx
    0x2ca5861: mov    rbx,rsi
    0x2ca5864: mov    rsi,QWORD PTR [rip+0xe6e63d]        # 3b13ea8 <GameCore::Lua::ICityManager::lGetCity(lua_State*)+0xe6e558>
    0x2ca586b: lea    rdx,[rip+0x264922]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2ca5872: mov    rdi,rbx
    0x2ca5875: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca587a: mov    rsi,QWORD PTR [rip+0xe77317]        # 3b1cb98 <GameCore::Lua::ICityManager::lGetCityAt(lua_State*)+0xe77198>
    0x2ca5881: lea    rdx,[rip+0x2662a6]        # 2f0bb2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0x10e>
    0x2ca5888: mov    rdi,rbx
    0x2ca588b: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca5890: mov    rsi,QWORD PTR [rip+0xe69519]        # 3b0edb0 <GameCore::Lua::ICityManager::lDestroyCity(lua_State*)+0xe69350>
    0x2ca5897: lea    rdx,[rip+0x2d5823]        # 2f7b0c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2f1>
    0x2ca589e: mov    rdi,rbx
    0x2ca58a1: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca58a6: mov    rsi,QWORD PTR [rip+0xe6b24b]        # 3b10af8 <GameCore::Lua::ICityManager::lTransferCity(lua_State*)+0xe6afc8>
    0x2ca58ad: lea    rdx,[rip+0x2d5ce3]        # 2f7b597 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x337>
    0x2ca58b4: mov    rdi,rbx
    0x2ca58b7: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca58bc: mov    rsi,QWORD PTR [rip+0xe6318d]        # 3b08a50 <GameCore::Lua::ICityManager::lTransferCityToFreeCities(lua_State*)+0xe62eb0>
    0x2ca58c3: lea    rdx,[rip+0x2d5cda]        # 2f7b5a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x344>
    0x2ca58ca: mov    rdi,rbx
    0x2ca58cd: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca58d2: mov    rsi,QWORD PTR [rip+0xe6b07f]        # 3b10958 <GameCore::Lua::ICityManager::lSetAsCapital(lua_State*)+0xe6ad58>
    0x2ca58d9: lea    rdx,[rip+0x2d5cdd]        # 2f7b5bd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x35d>
    0x2ca58e0: mov    rdi,rbx
    0x2ca58e3: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca58e8: mov    rsi,QWORD PTR [rip+0xe79939]        # 3b1f228 <GameCore::Lua::ICityManager::lSetAsOriginalCapital(lua_State*)+0xe795f8>
    0x2ca58ef: lea    rdx,[rip+0x2d5cd4]        # 2f7b5ca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x36a>
    0x2ca58f6: mov    rdi,rbx
    0x2ca58f9: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca58fe: mov    rsi,QWORD PTR [rip+0xe791f3]        # 3b1eaf8 <GameCore::Lua::ICityManager::lGetDistrict(lua_State*)+0xe78e98>
    0x2ca5905: lea    rdx,[rip+0x265987]        # 2f0b293 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xd3>
    0x2ca590c: mov    rdi,rbx
    0x2ca590f: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca5914: mov    rsi,QWORD PTR [rip+0xe7468d]        # 3b19fa8 <GameCore::Lua::ICityManager::lGetDistrictAt(lua_State*)+0xe74298>
    0x2ca591b: lea    rdx,[rip+0x266216]        # 2f0bb38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0x118>
    0x2ca5922: mov    rdi,rbx
    0x2ca5925: call   1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca592a: mov    rsi,QWORD PTR [rip+0xe616a7]        # 3b06fd8 <GameCore::Lua::ICityManager::lDestroyDistrict(lua_State*)+0xe61268>
    0x2ca5931: lea    rdx,[rip+0x2d5ca7]        # 2f7b5df <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x37f>
    0x2ca5938: mov    rdi,rbx
    0x2ca593b: pop    rbx
    0x2ca593c: jmp    1f598c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca5860";
}
// XP2 pending 0x2ca5950
int32 GameCore::Lua::ICityManager::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2ca5950: push   rbp
    0x2ca5951: push   r15
    0x2ca5953: push   r14
    0x2ca5955: push   rbx
    0x2ca5956: push   rax
    0x2ca5957: mov    rbx,rdi
    0x2ca595a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca595f: mov    ebp,eax
    0x2ca5961: xor    r14d,r14d
    0x2ca5964: test   ebp,ebp
    0x2ca5966: jle    2ca59e7
    0x2ca5968: mov    r15,rsp
    0x2ca596b: mov    rdi,r15
    0x2ca596e: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ca5973: mov    edx,0x1
    0x2ca5978: mov    rdi,rbx
    0x2ca597b: mov    rsi,r15
    0x2ca597e: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ca5983: cmp    ebp,0x2
    0x2ca5986: jne    2ca59bd
    0x2ca5988: test   al,al
    0x2ca598a: jne    2ca59bd
    0x2ca598c: mov    esi,0x1
    0x2ca5991: mov    rdi,rbx
    0x2ca5994: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5999: mov    rbp,rsp
    0x2ca599c: mov    rdi,rbp
    0x2ca599f: mov    esi,eax
    0x2ca59a1: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca59a6: mov    esi,0x2
    0x2ca59ab: mov    rdi,rbx
    0x2ca59ae: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca59b3: mov    rdi,rbp
    0x2ca59b6: mov    esi,eax
    0x2ca59b8: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ca59bd: mov    rdi,rsp
    0x2ca59c0: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca59c5: test   al,al
    0x2ca59c7: je     2ca59e7
    0x2ca59c9: mov    rdi,rsp
    0x2ca59cc: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca59d1: test   rax,rax
    0x2ca59d4: je     2ca59e7
    0x2ca59d6: mov    rdi,rbx
    0x2ca59d9: mov    rsi,rax
    0x2ca59dc: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca59e1: mov    r14d,0x1
    0x2ca59e7: mov    eax,r14d
    0x2ca59ea: add    rsp,0x8
    0x2ca59ee: pop    rbx
    0x2ca59ef: pop    r14
    0x2ca59f1: pop    r15
    0x2ca59f3: pop    rbp
    0x2ca59f4: ret
    */
    throw "TODO: reconstruct 0x2ca5950";
}
// XP2 pending 0x2ca5a00
int32 GameCore::Lua::ICityManager::lGetCityAt(lua_State * L) {
    /* XP2 assembly
    0x2ca5a00: push   r15
    0x2ca5a02: push   r14
    0x2ca5a04: push   rbx
    0x2ca5a05: sub    rsp,0x10
    0x2ca5a09: mov    r14,rdi
    0x2ca5a0c: lea    r15,[rsp+0x8]
    0x2ca5a11: mov    rdi,r15
    0x2ca5a14: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca5a19: xor    ebx,ebx
    0x2ca5a1b: mov    edx,0x1
    0x2ca5a20: xor    ecx,ecx
    0x2ca5a22: xor    r8d,r8d
    0x2ca5a25: mov    rdi,r14
    0x2ca5a28: mov    rsi,r15
    0x2ca5a2b: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca5a30: test   al,al
    0x2ca5a32: je     2ca5a53
    0x2ca5a34: lea    rdi,[rsp+0x8]
    0x2ca5a39: call   1e0c590 <GameCore::City::CManager::EditCityAt(GameCore::PlotCoord const&)@plt>
    0x2ca5a3e: test   rax,rax
    0x2ca5a41: je     2ca5a53
    0x2ca5a43: mov    rdi,r14
    0x2ca5a46: mov    rsi,rax
    0x2ca5a49: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca5a4e: mov    ebx,0x1
    0x2ca5a53: mov    eax,ebx
    0x2ca5a55: add    rsp,0x10
    0x2ca5a59: pop    rbx
    0x2ca5a5a: pop    r14
    0x2ca5a5c: pop    r15
    0x2ca5a5e: ret
    */
    throw "TODO: reconstruct 0x2ca5a00";
}
// XP2 pending 0x2ca5a60
int32 GameCore::Lua::ICityManager::lDestroyCity(lua_State * L) {
    /* XP2 assembly
    0x2ca5a60: push   rbp
    0x2ca5a61: push   r14
    0x2ca5a63: push   rbx
    0x2ca5a64: sub    rsp,0x10
    0x2ca5a68: mov    rbx,rdi
    0x2ca5a6b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca5a70: mov    ebp,eax
    0x2ca5a72: test   ebp,ebp
    0x2ca5a74: jle    2ca5b17
    0x2ca5a7a: mov    esi,0x1
    0x2ca5a7f: xor    edx,edx
    0x2ca5a81: mov    rdi,rbx
    0x2ca5a84: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5a89: test   rax,rax
    0x2ca5a8c: je     2ca5a9d
    0x2ca5a8e: mov    esi,0x1
    0x2ca5a93: mov    rdi,rax
    0x2ca5a96: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2ca5a9b: jmp    2ca5b17
    0x2ca5a9d: lea    r14,[rsp+0x8]
    0x2ca5aa2: mov    rdi,r14
    0x2ca5aa5: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ca5aaa: mov    edx,0x1
    0x2ca5aaf: mov    rdi,rbx
    0x2ca5ab2: mov    rsi,r14
    0x2ca5ab5: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ca5aba: cmp    ebp,0x2
    0x2ca5abd: jne    2ca5af6
    0x2ca5abf: test   al,al
    0x2ca5ac1: jne    2ca5af6
    0x2ca5ac3: mov    esi,0x1
    0x2ca5ac8: mov    rdi,rbx
    0x2ca5acb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5ad0: lea    rbp,[rsp+0x8]
    0x2ca5ad5: mov    rdi,rbp
    0x2ca5ad8: mov    esi,eax
    0x2ca5ada: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca5adf: mov    esi,0x2
    0x2ca5ae4: mov    rdi,rbx
    0x2ca5ae7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5aec: mov    rdi,rbp
    0x2ca5aef: mov    esi,eax
    0x2ca5af1: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ca5af6: lea    rdi,[rsp+0x8]
    0x2ca5afb: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca5b00: test   al,al
    0x2ca5b02: je     2ca5b17
    0x2ca5b04: lea    rdi,[rsp+0x8]
    0x2ca5b09: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca5b0e: test   rax,rax
    0x2ca5b11: jne    2ca5a8e
    0x2ca5b17: xor    eax,eax
    0x2ca5b19: add    rsp,0x10
    0x2ca5b1d: pop    rbx
    0x2ca5b1e: pop    r14
    0x2ca5b20: pop    rbp
    0x2ca5b21: ret
    */
    throw "TODO: reconstruct 0x2ca5a60";
}
// XP2 pending 0x2ca5b30
int32 GameCore::Lua::ICityManager::lTransferCity(lua_State * L) {
    /* XP2 assembly
    0x2ca5b30: push   rbp
    0x2ca5b31: push   r14
    0x2ca5b33: push   rbx
    0x2ca5b34: mov    rbx,rdi
    0x2ca5b37: mov    esi,0x1
    0x2ca5b3c: xor    edx,edx
    0x2ca5b3e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5b43: mov    r14,rax
    0x2ca5b46: test   r14,r14
    0x2ca5b49: je     2ca5b8e
    0x2ca5b4b: mov    esi,0x2
    0x2ca5b50: mov    rdi,rbx
    0x2ca5b53: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5b58: mov    ebp,eax
    0x2ca5b5a: cmp    ebp,0xffffffff
    0x2ca5b5d: je     2ca5b8e
    0x2ca5b5f: mov    esi,0x3
    0x2ca5b64: mov    rdi,rbx
    0x2ca5b67: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca5b6c: mov    edx,0x9368ee51
    0x2ca5b71: test   eax,eax
    0x2ca5b73: jne    2ca5b84
    0x2ca5b75: mov    esi,0x3
    0x2ca5b7a: mov    rdi,rbx
    0x2ca5b7d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5b82: mov    edx,eax
    0x2ca5b84: mov    rdi,r14
    0x2ca5b87: mov    esi,ebp
    0x2ca5b89: call   1f34cf0 <GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2ca5b8e: xor    eax,eax
    0x2ca5b90: pop    rbx
    0x2ca5b91: pop    r14
    0x2ca5b93: pop    rbp
    0x2ca5b94: ret
    */
    throw "TODO: reconstruct 0x2ca5b30";
}
// XP2 pending 0x2ca5ba0
int32 GameCore::Lua::ICityManager::lTransferCityToFreeCities(lua_State * L) {
    /* XP2 assembly
    0x2ca5ba0: push   r15
    0x2ca5ba2: push   r14
    0x2ca5ba4: push   rbx
    0x2ca5ba5: mov    esi,0x1
    0x2ca5baa: xor    edx,edx
    0x2ca5bac: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5bb1: mov    r14,rax
    0x2ca5bb4: test   r14,r14
    0x2ca5bb7: je     2ca5bf6
    0x2ca5bb9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2ca5bbe: mov    rdi,rax
    0x2ca5bc1: call   1f32450 <GameCore::Player::Manager::GetAliveFreeCityIDs() const@plt>
    0x2ca5bc6: mov    rbx,rax
    0x2ca5bc9: mov    rdi,rbx
    0x2ca5bcc: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2ca5bd1: mov    r15,rax
    0x2ca5bd4: mov    rdi,rbx
    0x2ca5bd7: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2ca5bdc: cmp    r15,rax
    0x2ca5bdf: je     2ca5bf6
    0x2ca5be1: mov    esi,DWORD PTR [r15]
    0x2ca5be4: cmp    esi,0xffffffff
    0x2ca5be7: je     2ca5bf6
    0x2ca5be9: mov    edx,0xd3fb88ac
    0x2ca5bee: mov    rdi,r14
    0x2ca5bf1: call   1f34cf0 <GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2ca5bf6: xor    eax,eax
    0x2ca5bf8: pop    rbx
    0x2ca5bf9: pop    r14
    0x2ca5bfb: pop    r15
    0x2ca5bfd: ret
    */
    throw "TODO: reconstruct 0x2ca5ba0";
}
// XP2 pending 0x2ca5c00
int32 GameCore::Lua::ICityManager::lSetAsCapital(lua_State * L) {
    /* XP2 assembly
    0x2ca5c00: push   rax
    0x2ca5c01: mov    esi,0x1
    0x2ca5c06: xor    edx,edx
    0x2ca5c08: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5c0d: test   rax,rax
    0x2ca5c10: je     2ca5c1f
    0x2ca5c12: mov    esi,0x1
    0x2ca5c17: mov    rdi,rax
    0x2ca5c1a: call   1e6fdf0 <GameCore::City::Instance::SetAsCapital(bool)@plt>
    0x2ca5c1f: xor    eax,eax
    0x2ca5c21: pop    rcx
    0x2ca5c22: ret
    */
    throw "TODO: reconstruct 0x2ca5c00";
}
// XP2 pending 0x2ca5c30
int32 GameCore::Lua::ICityManager::lSetAsOriginalCapital(lua_State * L) {
    /* XP2 assembly
    0x2ca5c30: push   rax
    0x2ca5c31: mov    esi,0x1
    0x2ca5c36: xor    edx,edx
    0x2ca5c38: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5c3d: test   rax,rax
    0x2ca5c40: je     2ca5c4f
    0x2ca5c42: mov    esi,0x1
    0x2ca5c47: mov    rdi,rax
    0x2ca5c4a: call   1f0d6b0 <GameCore::City::Instance::SetAsOriginalCapital(bool)@plt>
    0x2ca5c4f: xor    eax,eax
    0x2ca5c51: pop    rcx
    0x2ca5c52: ret
    */
    throw "TODO: reconstruct 0x2ca5c30";
}
// XP2 pending 0x2ca5c60
int32 GameCore::Lua::ICityManager::lGetDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca5c60: push   rbp
    0x2ca5c61: push   r15
    0x2ca5c63: push   r14
    0x2ca5c65: push   rbx
    0x2ca5c66: push   rax
    0x2ca5c67: mov    rbx,rdi
    0x2ca5c6a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca5c6f: mov    ebp,eax
    0x2ca5c71: xor    r14d,r14d
    0x2ca5c74: test   ebp,ebp
    0x2ca5c76: jle    2ca5cf7
    0x2ca5c78: mov    r15,rsp
    0x2ca5c7b: mov    rdi,r15
    0x2ca5c7e: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ca5c83: mov    edx,0x1
    0x2ca5c88: mov    rdi,rbx
    0x2ca5c8b: mov    rsi,r15
    0x2ca5c8e: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ca5c93: cmp    ebp,0x2
    0x2ca5c96: jne    2ca5ccd
    0x2ca5c98: test   al,al
    0x2ca5c9a: jne    2ca5ccd
    0x2ca5c9c: mov    esi,0x1
    0x2ca5ca1: mov    rdi,rbx
    0x2ca5ca4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5ca9: mov    rbp,rsp
    0x2ca5cac: mov    rdi,rbp
    0x2ca5caf: mov    esi,eax
    0x2ca5cb1: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca5cb6: mov    esi,0x2
    0x2ca5cbb: mov    rdi,rbx
    0x2ca5cbe: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5cc3: mov    rdi,rbp
    0x2ca5cc6: mov    esi,eax
    0x2ca5cc8: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ca5ccd: mov    rdi,rsp
    0x2ca5cd0: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca5cd5: test   al,al
    0x2ca5cd7: je     2ca5cf7
    0x2ca5cd9: mov    rdi,rsp
    0x2ca5cdc: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2ca5ce1: test   rax,rax
    0x2ca5ce4: je     2ca5cf7
    0x2ca5ce6: mov    rdi,rbx
    0x2ca5ce9: mov    rsi,rax
    0x2ca5cec: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ca5cf1: mov    r14d,0x1
    0x2ca5cf7: mov    eax,r14d
    0x2ca5cfa: add    rsp,0x8
    0x2ca5cfe: pop    rbx
    0x2ca5cff: pop    r14
    0x2ca5d01: pop    r15
    0x2ca5d03: pop    rbp
    0x2ca5d04: ret
    */
    throw "TODO: reconstruct 0x2ca5c60";
}
// XP2 pending 0x2ca5d10
int32 GameCore::Lua::ICityManager::lGetDistrictAt(lua_State * L) {
    /* XP2 assembly
    0x2ca5d10: push   r15
    0x2ca5d12: push   r14
    0x2ca5d14: push   rbx
    0x2ca5d15: sub    rsp,0x10
    0x2ca5d19: mov    r14,rdi
    0x2ca5d1c: lea    r15,[rsp+0x8]
    0x2ca5d21: mov    rdi,r15
    0x2ca5d24: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca5d29: xor    ebx,ebx
    0x2ca5d2b: mov    edx,0x1
    0x2ca5d30: xor    ecx,ecx
    0x2ca5d32: xor    r8d,r8d
    0x2ca5d35: mov    rdi,r14
    0x2ca5d38: mov    rsi,r15
    0x2ca5d3b: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca5d40: test   al,al
    0x2ca5d42: je     2ca5d63
    0x2ca5d44: lea    rdi,[rsp+0x8]
    0x2ca5d49: call   1f68720 <GameCore::City::CManager::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2ca5d4e: test   rax,rax
    0x2ca5d51: je     2ca5d63
    0x2ca5d53: mov    rdi,r14
    0x2ca5d56: mov    rsi,rax
    0x2ca5d59: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ca5d5e: mov    ebx,0x1
    0x2ca5d63: mov    eax,ebx
    0x2ca5d65: add    rsp,0x10
    0x2ca5d69: pop    rbx
    0x2ca5d6a: pop    r14
    0x2ca5d6c: pop    r15
    0x2ca5d6e: ret
    */
    throw "TODO: reconstruct 0x2ca5d10";
}
// XP2 pending 0x2ca5d70
int32 GameCore::Lua::ICityManager::lDestroyDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca5d70: push   rbp
    0x2ca5d71: push   r14
    0x2ca5d73: push   rbx
    0x2ca5d74: sub    rsp,0x10
    0x2ca5d78: mov    rbx,rdi
    0x2ca5d7b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca5d80: mov    ebp,eax
    0x2ca5d82: test   ebp,ebp
    0x2ca5d84: jle    2ca5e27
    0x2ca5d8a: mov    esi,0x1
    0x2ca5d8f: xor    edx,edx
    0x2ca5d91: mov    rdi,rbx
    0x2ca5d94: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5d99: test   rax,rax
    0x2ca5d9c: je     2ca5dad
    0x2ca5d9e: mov    esi,0x1
    0x2ca5da3: mov    rdi,rax
    0x2ca5da6: call   1f92ec0 <GameCore::City::Manager::Destroy(GameCore::District::Instance*, bool)@plt>
    0x2ca5dab: jmp    2ca5e27
    0x2ca5dad: lea    r14,[rsp+0x8]
    0x2ca5db2: mov    rdi,r14
    0x2ca5db5: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ca5dba: mov    edx,0x1
    0x2ca5dbf: mov    rdi,rbx
    0x2ca5dc2: mov    rsi,r14
    0x2ca5dc5: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ca5dca: cmp    ebp,0x2
    0x2ca5dcd: jne    2ca5e06
    0x2ca5dcf: test   al,al
    0x2ca5dd1: jne    2ca5e06
    0x2ca5dd3: mov    esi,0x1
    0x2ca5dd8: mov    rdi,rbx
    0x2ca5ddb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5de0: lea    rbp,[rsp+0x8]
    0x2ca5de5: mov    rdi,rbp
    0x2ca5de8: mov    esi,eax
    0x2ca5dea: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca5def: mov    esi,0x2
    0x2ca5df4: mov    rdi,rbx
    0x2ca5df7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5dfc: mov    rdi,rbp
    0x2ca5dff: mov    esi,eax
    0x2ca5e01: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ca5e06: lea    rdi,[rsp+0x8]
    0x2ca5e0b: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca5e10: test   al,al
    0x2ca5e12: je     2ca5e27
    0x2ca5e14: lea    rdi,[rsp+0x8]
    0x2ca5e19: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2ca5e1e: test   rax,rax
    0x2ca5e21: jne    2ca5d9e
    0x2ca5e27: xor    eax,eax
    0x2ca5e29: add    rsp,0x10
    0x2ca5e2d: pop    rbx
    0x2ca5e2e: pop    r14
    0x2ca5e30: pop    rbp
    0x2ca5e31: ret
    */
    throw "TODO: reconstruct 0x2ca5d70";
}
#endif // XP2 scaffold
