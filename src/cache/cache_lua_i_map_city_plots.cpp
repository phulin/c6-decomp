
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IMapCityPlots
// XP2 pending 0x2799e20
GameCore::Cache::Lua::IMapCityPlots::IMapCityPlots() {
    /* XP2 assembly
    0x2799e20: mov    rax,QWORD PTR [rip+0x13725d9]        # 3b0c400 <vtable for GameCore::Cache::Lua::IMapCityPlots+0x55620>
    0x2799e27: add    rax,0x10
    0x2799e2b: mov    QWORD PTR [rdi],rax
    0x2799e2e: ret
    */
    throw "TODO: reconstruct 0x2799e20";
}
// XP2 pending 0x27997d0
void GameCore::Cache::Lua::IMapCityPlots::Register(lua_State * L) {
    /* XP2 assembly
    0x27997d0: push   r14
    0x27997d2: push   rbx
    0x27997d3: push   rax
    0x27997d4: mov    r14,QWORD PTR [rip+0x136daad]        # 3b07288 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::ms_pkInitializer-0xfb928>
    0x27997db: cmp    QWORD PTR [r14],0x0
    0x27997df: je     27997e9
    0x27997e1: add    rsp,0x8
    0x27997e5: pop    rbx
    0x27997e6: pop    r14
    0x27997e8: ret
    0x27997e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27997ee: lea    rdx,[rip+0x776501]        # 2f0fcf6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0x46>
    0x27997f5: mov    edi,0x8
    0x27997fa: mov    ecx,0x1c
    0x27997ff: mov    r8d,0x33
    0x2799805: xor    r9d,r9d
    0x2799808: mov    esi,eax
    0x279980a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279980f: mov    rbx,rax
    0x2799812: mov    QWORD PTR [rbx],0x0
    0x2799819: mov    rdi,rbx
    0x279981c: call   1fa1690 <GameCore::Cache::Lua::IMapCityPlots::IMapCityPlots()@plt>
    0x2799821: mov    rdi,QWORD PTR [r14]
    0x2799824: mov    QWORD PTR [r14],rbx
    0x2799827: test   rdi,rdi
    0x279982a: je     27997e1
    0x279982c: add    rsp,0x8
    0x2799830: pop    rbx
    0x2799831: pop    r14
    0x2799833: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27997d0";
}
// XP2 pending 0x2799850
void GameCore::Cache::Lua::IMapCityPlots::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2799850: push   rbp
    0x2799851: push   rbx
    0x2799852: push   rax
    0x2799853: mov    ebp,edx
    0x2799855: mov    rbx,rsi
    0x2799858: mov    rsi,QWORD PTR [rip+0x13837b1]        # 3b1d010 <GameCore::Cache::Lua::IMapCityPlots::lGetWorkingCity(lua_State*)+0x13836a0>
    0x279985f: lea    rcx,[rip+0x7764ea]        # 2f0fd50 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xa0>
    0x2799866: xor    edx,edx
    0x2799868: xor    r8d,r8d
    0x279986b: mov    rdi,rbx
    0x279986e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2799873: lea    rdx,[rip+0x7764d7]        # 2f0fd51 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xa1>
    0x279987a: mov    rdi,rbx
    0x279987d: mov    esi,ebp
    0x279987f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2799884: mov    rsi,QWORD PTR [rip+0x137683d]        # 3b100c8 <GameCore::Cache::Lua::IMapCityPlots::lGetWorkingCityID(lua_State*)+0x13766d8>
    0x279988b: lea    rcx,[rip+0x7764ce]        # 2f0fd60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xb0>
    0x2799892: xor    edx,edx
    0x2799894: xor    r8d,r8d
    0x2799897: mov    rdi,rbx
    0x279989a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279989f: lea    rdx,[rip+0x7764bb]        # 2f0fd61 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xb1>
    0x27998a6: mov    rdi,rbx
    0x27998a9: mov    esi,ebp
    0x27998ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27998b0: mov    rsi,QWORD PTR [rip+0x13882d9]        # 3b21b90 <GameCore::Cache::Lua::IMapCityPlots::lGetPurchasedByCity(lua_State*)+0x1388110>
    0x27998b7: lea    rcx,[rip+0x7764b4]        # 2f0fd72 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xc2>
    0x27998be: xor    edx,edx
    0x27998c0: xor    r8d,r8d
    0x27998c3: mov    rdi,rbx
    0x27998c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27998cb: lea    rdx,[rip+0x7764a1]        # 2f0fd73 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xc3>
    0x27998d2: mov    rdi,rbx
    0x27998d5: mov    esi,ebp
    0x27998d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27998dc: mov    rsi,QWORD PTR [rip+0x13801a5]        # 3b19a88 <GameCore::Cache::Lua::IMapCityPlots::lGetPurchasedByCityID(lua_State*)+0x137ff88>
    0x27998e3: lea    rcx,[rip+0x77649c]        # 2f0fd86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xd6>
    0x27998ea: xor    edx,edx
    0x27998ec: xor    r8d,r8d
    0x27998ef: mov    rdi,rbx
    0x27998f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27998f7: lea    rdx,[rip+0x776489]        # 2f0fd87 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xd7>
    0x27998fe: mov    rdi,rbx
    0x2799901: mov    esi,ebp
    0x2799903: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2799908: mov    rsi,QWORD PTR [rip+0x1376219]        # 3b0fb28 <GameCore::Cache::Lua::IMapCityPlots::lGetPurchasedPlots(lua_State*)+0x1375f98>
    0x279990f: lea    rcx,[rip+0x776486]        # 2f0fd9c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xec>
    0x2799916: xor    edx,edx
    0x2799918: xor    r8d,r8d
    0x279991b: mov    rdi,rbx
    0x279991e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2799923: lea    rdx,[rip+0x776473]        # 2f0fd9d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xed>
    0x279992a: mov    rdi,rbx
    0x279992d: mov    esi,ebp
    0x279992f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2799934: mov    rsi,QWORD PTR [rip+0x1378535]        # 3b11e70 <GameCore::Cache::Lua::IMapCityPlots::lGetVisiblePurchasedPlots(lua_State*)+0x13781d0>
    0x279993b: lea    rcx,[rip+0x77646d]        # 2f0fdaf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0xff>
    0x2799942: xor    edx,edx
    0x2799944: xor    r8d,r8d
    0x2799947: mov    rdi,rbx
    0x279994a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279994f: lea    rdx,[rip+0x77645a]        # 2f0fdb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>+0x100>
    0x2799956: mov    rdi,rbx
    0x2799959: mov    esi,ebp
    0x279995b: add    rsp,0x8
    0x279995f: pop    rbx
    0x2799960: pop    rbp
    0x2799961: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2799850";
}
// XP2 pending 0x2799840
void GameCore::Cache::Lua::IMapCityPlots::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2799840: jmp    1fb1b00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2799840";
}
// XP2 pending 0x27997b0
const char * GameCore::Cache::Lua::IMapCityPlots::GetTypeName() {
    /* XP2 assembly
    0x27997b0: lea    rax,[rip+0x776328]        # 2f0fadf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x19f>
    0x27997b7: ret
    */
    throw "TODO: reconstruct 0x27997b0";
}
// XP2 pending 0x2799970
int32 GameCore::Cache::Lua::IMapCityPlots::lGetWorkingCity(lua_State * L) {
    /* XP2 assembly
    0x2799970: push   r15
    0x2799972: push   r14
    0x2799974: push   r12
    0x2799976: push   rbx
    0x2799977: push   rax
    0x2799978: mov    rbx,rdi
    0x279997b: mov    esi,0x1
    0x2799980: mov    edx,0x1
    0x2799985: call   1e833f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State*, int, bool)@plt>
    0x279998a: mov    r15,rax
    0x279998d: mov    r12,rsp
    0x2799990: mov    rdi,r12
    0x2799993: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2799998: xor    r14d,r14d
    0x279999b: mov    edx,0x2
    0x27999a0: xor    ecx,ecx
    0x27999a2: xor    r8d,r8d
    0x27999a5: mov    rdi,rbx
    0x27999a8: mov    rsi,r12
    0x27999ab: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27999b0: test   al,al
    0x27999b2: je     27999d5
    0x27999b4: mov    rsi,rsp
    0x27999b7: mov    rdi,r15
    0x27999ba: call   1e32870 <GameCore::Cache::Map::CityPlots::GetWorkingCity(GameCore::PlotCoord const&) const@plt>
    0x27999bf: test   rax,rax
    0x27999c2: je     27999d5
    0x27999c4: mov    rdi,rbx
    0x27999c7: mov    rsi,rax
    0x27999ca: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x27999cf: mov    r14d,0x1
    0x27999d5: mov    eax,r14d
    0x27999d8: add    rsp,0x8
    0x27999dc: pop    rbx
    0x27999dd: pop    r12
    0x27999df: pop    r14
    0x27999e1: pop    r15
    0x27999e3: ret
    */
    throw "TODO: reconstruct 0x2799970";
}
// XP2 pending 0x27999f0
int32 GameCore::Cache::Lua::IMapCityPlots::lGetWorkingCityID(lua_State * L) {
    /* XP2 assembly
    0x27999f0: push   r15
    0x27999f2: push   r14
    0x27999f4: push   r12
    0x27999f6: push   rbx
    0x27999f7: push   rax
    0x27999f8: mov    rbx,rdi
    0x27999fb: mov    esi,0x1
    0x2799a00: mov    edx,0x1
    0x2799a05: call   1e833f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State*, int, bool)@plt>
    0x2799a0a: mov    r15,rax
    0x2799a0d: mov    r12,rsp
    0x2799a10: mov    rdi,r12
    0x2799a13: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2799a18: xor    r14d,r14d
    0x2799a1b: mov    edx,0x2
    0x2799a20: xor    ecx,ecx
    0x2799a22: xor    r8d,r8d
    0x2799a25: mov    rdi,rbx
    0x2799a28: mov    rsi,r12
    0x2799a2b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2799a30: test   al,al
    0x2799a32: je     2799a71
    0x2799a34: mov    rsi,rsp
    0x2799a37: mov    rdi,r15
    0x2799a3a: call   1e32870 <GameCore::Cache::Map::CityPlots::GetWorkingCity(GameCore::PlotCoord const&) const@plt>
    0x2799a3f: mov    r15,rax
    0x2799a42: test   r15,r15
    0x2799a45: je     2799a71
    0x2799a47: mov    rdi,r15
    0x2799a4a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2799a4f: mov    rdi,rbx
    0x2799a52: mov    esi,eax
    0x2799a54: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2799a59: mov    rdi,r15
    0x2799a5c: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x2799a61: mov    rdi,rbx
    0x2799a64: mov    esi,eax
    0x2799a66: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2799a6b: mov    r14d,0x2
    0x2799a71: mov    eax,r14d
    0x2799a74: add    rsp,0x8
    0x2799a78: pop    rbx
    0x2799a79: pop    r12
    0x2799a7b: pop    r14
    0x2799a7d: pop    r15
    0x2799a7f: ret
    */
    throw "TODO: reconstruct 0x27999f0";
}
// XP2 pending 0x2799a80
int32 GameCore::Cache::Lua::IMapCityPlots::lGetPurchasedByCity(lua_State * L) {
    /* XP2 assembly
    0x2799a80: push   r15
    0x2799a82: push   r14
    0x2799a84: push   r12
    0x2799a86: push   rbx
    0x2799a87: push   rax
    0x2799a88: mov    rbx,rdi
    0x2799a8b: mov    esi,0x1
    0x2799a90: mov    edx,0x1
    0x2799a95: call   1e833f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State*, int, bool)@plt>
    0x2799a9a: mov    r15,rax
    0x2799a9d: mov    r12,rsp
    0x2799aa0: mov    rdi,r12
    0x2799aa3: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2799aa8: xor    r14d,r14d
    0x2799aab: mov    edx,0x2
    0x2799ab0: xor    ecx,ecx
    0x2799ab2: xor    r8d,r8d
    0x2799ab5: mov    rdi,rbx
    0x2799ab8: mov    rsi,r12
    0x2799abb: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2799ac0: test   al,al
    0x2799ac2: je     2799ae5
    0x2799ac4: mov    rsi,rsp
    0x2799ac7: mov    rdi,r15
    0x2799aca: call   1e08e70 <GameCore::Cache::Map::CityPlots::GetPurchasedByCity(GameCore::PlotCoord const&) const@plt>
    0x2799acf: test   rax,rax
    0x2799ad2: je     2799ae5
    0x2799ad4: mov    rdi,rbx
    0x2799ad7: mov    rsi,rax
    0x2799ada: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2799adf: mov    r14d,0x1
    0x2799ae5: mov    eax,r14d
    0x2799ae8: add    rsp,0x8
    0x2799aec: pop    rbx
    0x2799aed: pop    r12
    0x2799aef: pop    r14
    0x2799af1: pop    r15
    0x2799af3: ret
    */
    throw "TODO: reconstruct 0x2799a80";
}
// XP2 pending 0x2799b00
int32 GameCore::Cache::Lua::IMapCityPlots::lGetPurchasedByCityID(lua_State * L) {
    /* XP2 assembly
    0x2799b00: push   r15
    0x2799b02: push   r14
    0x2799b04: push   r12
    0x2799b06: push   rbx
    0x2799b07: push   rax
    0x2799b08: mov    rbx,rdi
    0x2799b0b: mov    esi,0x1
    0x2799b10: mov    edx,0x1
    0x2799b15: call   1e833f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State*, int, bool)@plt>
    0x2799b1a: mov    r15,rax
    0x2799b1d: mov    r12,rsp
    0x2799b20: mov    rdi,r12
    0x2799b23: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2799b28: xor    r14d,r14d
    0x2799b2b: mov    edx,0x2
    0x2799b30: xor    ecx,ecx
    0x2799b32: xor    r8d,r8d
    0x2799b35: mov    rdi,rbx
    0x2799b38: mov    rsi,r12
    0x2799b3b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2799b40: test   al,al
    0x2799b42: je     2799b81
    0x2799b44: mov    rsi,rsp
    0x2799b47: mov    rdi,r15
    0x2799b4a: call   1e08e70 <GameCore::Cache::Map::CityPlots::GetPurchasedByCity(GameCore::PlotCoord const&) const@plt>
    0x2799b4f: mov    r15,rax
    0x2799b52: test   r15,r15
    0x2799b55: je     2799b81
    0x2799b57: mov    rdi,r15
    0x2799b5a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2799b5f: mov    rdi,rbx
    0x2799b62: mov    esi,eax
    0x2799b64: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2799b69: mov    rdi,r15
    0x2799b6c: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x2799b71: mov    rdi,rbx
    0x2799b74: mov    esi,eax
    0x2799b76: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2799b7b: mov    r14d,0x2
    0x2799b81: mov    eax,r14d
    0x2799b84: add    rsp,0x8
    0x2799b88: pop    rbx
    0x2799b89: pop    r12
    0x2799b8b: pop    r14
    0x2799b8d: pop    r15
    0x2799b8f: ret
    */
    throw "TODO: reconstruct 0x2799b00";
}
// XP2 pending 0x2799b90
int32 GameCore::Cache::Lua::IMapCityPlots::lGetPurchasedPlots(lua_State * L) {
    /* XP2 assembly
    0x2799b90: push   rbp
    0x2799b91: push   r15
    0x2799b93: push   r14
    0x2799b95: push   rbx
    0x2799b96: sub    rsp,0x28
    0x2799b9a: mov    rbx,rdi
    0x2799b9d: mov    esi,0x1
    0x2799ba2: mov    edx,0x1
    0x2799ba7: call   1e833f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State*, int, bool)@plt>
    0x2799bac: mov    r15,rax
    0x2799baf: xor    r14d,r14d
    0x2799bb2: mov    esi,0x2
    0x2799bb7: xor    edx,edx
    0x2799bb9: mov    rdi,rbx
    0x2799bbc: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2799bc1: mov    rbp,rax
    0x2799bc4: test   rbp,rbp
    0x2799bc7: je     2799c77
    0x2799bcd: mov    rdi,rsp
    0x2799bd0: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2799bd5: lea    rdi,[rsp+0x20]
    0x2799bda: mov    rsi,rbp
    0x2799bdd: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2799be2: lea    rsi,[rsp+0x20]
    0x2799be7: mov    rdx,rsp
    0x2799bea: mov    rdi,r15
    0x2799bed: call   1f5da10 <GameCore::Cache::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2799bf2: mov    rdi,rsp
    0x2799bf5: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799bfa: mov    rdi,rsp
    0x2799bfd: test   eax,eax
    0x2799bff: je     2799c72
    0x2799c01: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799c06: xor    edx,edx
    0x2799c08: mov    rdi,rbx
    0x2799c0b: mov    esi,eax
    0x2799c0d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2799c12: mov    rdi,rsp
    0x2799c15: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799c1a: test   eax,eax
    0x2799c1c: je     2799c62
    0x2799c1e: xor    ebp,ebp
    0x2799c20: mov    r14,rsp
    0x2799c23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2799c30: mov    rdi,r14
    0x2799c33: mov    esi,ebp
    0x2799c35: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2799c3a: mov    esi,DWORD PTR [rax]
    0x2799c3c: mov    rdi,rbx
    0x2799c3f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2799c44: add    ebp,0x1
    0x2799c47: mov    esi,0xfffffffe
    0x2799c4c: mov    rdi,rbx
    0x2799c4f: mov    edx,ebp
    0x2799c51: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2799c56: mov    rdi,r14
    0x2799c59: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799c5e: cmp    ebp,eax
    0x2799c60: jb     2799c30
    0x2799c62: mov    rdi,rsp
    0x2799c65: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2799c6a: mov    r14d,0x1
    0x2799c70: jmp    2799c77
    0x2799c72: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2799c77: mov    eax,r14d
    0x2799c7a: add    rsp,0x28
    0x2799c7e: pop    rbx
    0x2799c7f: pop    r14
    0x2799c81: pop    r15
    0x2799c83: pop    rbp
    0x2799c84: ret
    0x2799c85: jmp    2799c89
    0x2799c87: jmp    2799c89
    0x2799c89: mov    rbx,rax
    0x2799c8c: mov    rdi,rsp
    0x2799c8f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2799c94: mov    rdi,rbx
    0x2799c97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2799b90";
}
// XP2 pending 0x2799ca0
int32 GameCore::Cache::Lua::IMapCityPlots::lGetVisiblePurchasedPlots(lua_State * L) {
    /* XP2 assembly
    0x2799ca0: push   rbp
    0x2799ca1: push   r15
    0x2799ca3: push   r14
    0x2799ca5: push   r12
    0x2799ca7: push   rbx
    0x2799ca8: sub    rsp,0x30
    0x2799cac: mov    r15,rdi
    0x2799caf: mov    esi,0x1
    0x2799cb4: mov    edx,0x1
    0x2799cb9: call   1e833f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::GetInstance(lua_State*, int, bool)@plt>
    0x2799cbe: mov    r12,rax
    0x2799cc1: call   1f4e460 <GameCore::Cache::Context::GetLocalPlayer()@plt>
    0x2799cc6: mov    ebx,eax
    0x2799cc8: test   ebx,ebx
    0x2799cca: js     2799de4
    0x2799cd0: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2799cd5: mov    rdi,rax
    0x2799cd8: mov    esi,ebx
    0x2799cda: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2799cdf: mov    r14,rax
    0x2799ce2: xor    ebp,ebp
    0x2799ce4: mov    esi,0x2
    0x2799ce9: xor    edx,edx
    0x2799ceb: mov    rdi,r15
    0x2799cee: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2799cf3: mov    rbx,rax
    0x2799cf6: test   rbx,rbx
    0x2799cf9: je     2799ded
    0x2799cff: lea    rdi,[rsp+0x8]
    0x2799d04: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2799d09: lea    rdi,[rsp+0x28]
    0x2799d0e: mov    rsi,rbx
    0x2799d11: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2799d16: lea    rsi,[rsp+0x28]
    0x2799d1b: lea    rdx,[rsp+0x8]
    0x2799d20: mov    rdi,r12
    0x2799d23: call   1f5da10 <GameCore::Cache::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2799d28: lea    rdi,[rsp+0x8]
    0x2799d2d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799d32: lea    rdi,[rsp+0x8]
    0x2799d37: test   eax,eax
    0x2799d39: je     2799de8
    0x2799d3f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799d44: xor    edx,edx
    0x2799d46: mov    rdi,r15
    0x2799d49: mov    esi,eax
    0x2799d4b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2799d50: lea    rdi,[rsp+0x8]
    0x2799d55: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799d5a: test   eax,eax
    0x2799d5c: je     2799dd3
    0x2799d5e: xor    ebx,ebx
    0x2799d60: lea    r12,[rsp+0x8]
    0x2799d65: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2799d70: mov    rdi,r12
    0x2799d73: mov    esi,ebx
    0x2799d75: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2799d7a: mov    esi,DWORD PTR [rax]
    0x2799d7c: mov    rdi,r14
    0x2799d7f: call   1e7c3d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x2799d84: test   al,al
    0x2799d86: jne    2799da0
    0x2799d88: mov    rdi,r12
    0x2799d8b: mov    esi,ebx
    0x2799d8d: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2799d92: mov    esi,DWORD PTR [rax]
    0x2799d94: mov    rdi,r14
    0x2799d97: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2799d9c: test   al,al
    0x2799d9e: je     2799dc4
    0x2799da0: mov    rdi,r12
    0x2799da3: mov    esi,ebx
    0x2799da5: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2799daa: mov    esi,DWORD PTR [rax]
    0x2799dac: mov    rdi,r15
    0x2799daf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2799db4: lea    edx,[rbx+0x1]
    0x2799db7: mov    esi,0xfffffffe
    0x2799dbc: mov    rdi,r15
    0x2799dbf: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2799dc4: add    ebx,0x1
    0x2799dc7: mov    rdi,r12
    0x2799dca: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2799dcf: cmp    ebx,eax
    0x2799dd1: jb     2799d70
    0x2799dd3: lea    rdi,[rsp+0x8]
    0x2799dd8: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2799ddd: mov    ebp,0x1
    0x2799de2: jmp    2799ded
    0x2799de4: xor    ebp,ebp
    0x2799de6: jmp    2799ded
    0x2799de8: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2799ded: mov    eax,ebp
    0x2799def: add    rsp,0x30
    0x2799df3: pop    rbx
    0x2799df4: pop    r12
    0x2799df6: pop    r14
    0x2799df8: pop    r15
    0x2799dfa: pop    rbp
    0x2799dfb: ret
    0x2799dfc: jmp    2799e00
    0x2799dfe: jmp    2799e00
    0x2799e00: mov    rbx,rax
    0x2799e03: lea    rdi,[rsp+0x8]
    0x2799e08: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2799e0d: mov    rdi,rbx
    0x2799e10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2799ca0";
}
#endif // XP2 scaffold
