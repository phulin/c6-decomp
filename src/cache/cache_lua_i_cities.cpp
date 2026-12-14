
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICities
// XP2 pending 0x2770be0
GameCore::Cache::Lua::ICities::ICities() {
    /* XP2 assembly
    0x2770be0: mov    rax,QWORD PTR [rip+0x13aefd9]        # 3b1fbc0 <vtable for GameCore::Cache::Lua::ICities+0x69ba0>
    0x2770be7: add    rax,0x10
    0x2770beb: mov    QWORD PTR [rdi],rax
    0x2770bee: ret
    */
    throw "TODO: reconstruct 0x2770be0";
}
// XP2 pending 0x2770920
void GameCore::Cache::Lua::ICities::Register(lua_State * L) {
    /* XP2 assembly
    0x2770920: push   r15
    0x2770922: push   r14
    0x2770924: push   rbx
    0x2770925: mov    r14,rdi
    0x2770928: mov    r15,QWORD PTR [rip+0x13990b1]        # 3b099e0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::ms_pkInitializer-0xf8f70>
    0x277092f: cmp    QWORD PTR [r15],0x0
    0x2770933: jne    277097d
    0x2770935: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277093a: lea    rdx,[rip+0x7992ae]        # 2f09bef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x9f>
    0x2770941: mov    edi,0x8
    0x2770946: mov    ecx,0x25
    0x277094b: mov    r8d,0x33
    0x2770951: xor    r9d,r9d
    0x2770954: mov    esi,eax
    0x2770956: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277095b: mov    rbx,rax
    0x277095e: mov    QWORD PTR [rbx],0x0
    0x2770965: mov    rdi,rbx
    0x2770968: call   1e7c6a0 <GameCore::Cache::Lua::ICities::ICities()@plt>
    0x277096d: mov    rdi,QWORD PTR [r15]
    0x2770970: mov    QWORD PTR [r15],rbx
    0x2770973: test   rdi,rdi
    0x2770976: je     277097d
    0x2770978: call   1e79f60 <operator delete(void*)@plt>
    0x277097d: mov    rdi,r14
    0x2770980: pop    rbx
    0x2770981: pop    r14
    0x2770983: pop    r15
    0x2770985: jmp    1f618f0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2770920";
}
// XP2 pending 0x2770fb0
const char * GameCore::Cache::Lua::ICities::GetInstanceName() {
    /* XP2 assembly
    0x2770fb0: lea    rax,[rip+0x6c2f89]        # 2e33f40 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x160>
    0x2770fb7: ret
    */
    throw "TODO: reconstruct 0x2770fb0";
}
// XP2 pending 0x2770990
GameCore::Cache::Map::CityContainer * GameCore::Cache::Lua::ICities::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2770990: push   rax
    0x2770991: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2770996: mov    rcx,QWORD PTR [rax]
    0x2770999: mov    rdi,rax
    0x277099c: call   QWORD PTR [rcx+0xd0]
    0x27709a2: pop    rcx
    0x27709a3: ret
    */
    throw "TODO: reconstruct 0x2770990";
}
// XP2 pending 0x27709b0
void GameCore::Cache::Lua::ICities::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27709b0: push   rbx
    0x27709b1: mov    rbx,rsi
    0x27709b4: mov    rsi,QWORD PTR [rip+0x13a02f5]        # 3b10cb0 <GameCore::Cache::Lua::ICities::lGetCityInPlot(lua_State*)+0x13a02b0>
    0x27709bb: lea    rdx,[rip+0x799281]        # 2f09c43 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0xf3>
    0x27709c2: mov    rdi,rbx
    0x27709c5: call   1f29db0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27709ca: mov    rsi,QWORD PTR [rip+0x139cb47]        # 3b0d518 <GameCore::Cache::Lua::ICities::lGetPlotPurchaseCity(lua_State*)+0x139ca58>
    0x27709d1: lea    rdx,[rip+0x799279]        # 2f09c51 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x101>
    0x27709d8: mov    rdi,rbx
    0x27709db: call   1f29db0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27709e0: mov    rsi,QWORD PTR [rip+0x139a1c1]        # 3b0aba8 <GameCore::Cache::Lua::ICities::lGetPlotWorkingCity(lua_State*)+0x139a058>
    0x27709e7: lea    rdx,[rip+0x799277]        # 2f09c65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x115>
    0x27709ee: mov    rdi,rbx
    0x27709f1: pop    rbx
    0x27709f2: jmp    1f29db0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27709b0";
}
// XP2 pending 0x2770a00
int32 GameCore::Cache::Lua::ICities::lGetCityInPlot(lua_State * L) {
    /* XP2 assembly
    0x2770a00: push   r15
    0x2770a02: push   r14
    0x2770a04: push   rbx
    0x2770a05: sub    rsp,0x20
    0x2770a09: mov    r14,rdi
    0x2770a0c: lea    r15,[rsp+0x10]
    0x2770a11: mov    rdi,r15
    0x2770a14: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2770a19: xor    ebx,ebx
    0x2770a1b: mov    edx,0x1
    0x2770a20: xor    ecx,ecx
    0x2770a22: xor    r8d,r8d
    0x2770a25: mov    rdi,r14
    0x2770a28: mov    rsi,r15
    0x2770a2b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2770a30: test   al,al
    0x2770a32: je     2770aa3
    0x2770a34: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2770a39: mov    rcx,QWORD PTR [rax]
    0x2770a3c: mov    rdi,rax
    0x2770a3f: call   QWORD PTR [rcx+0xd0]
    0x2770a45: lea    rbx,[rsp+0x8]
    0x2770a4a: lea    rdx,[rsp+0x10]
    0x2770a4f: mov    rdi,rbx
    0x2770a52: mov    rsi,rax
    0x2770a55: call   1e53cf0 <GameCore::Map::CityContainer::GetDistrict(GameCore::PlotCoord const&) const@plt>
    0x2770a5a: mov    rdi,rbx
    0x2770a5d: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2770a62: test   al,al
    0x2770a64: je     2770aa1
    0x2770a66: lea    rdi,[rsp+0x8]
    0x2770a6b: call   1f3d960 <GameCore::Cache::City::Manager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2770a70: mov    rbx,rax
    0x2770a73: test   rbx,rbx
    0x2770a76: je     2770aa1
    0x2770a78: mov    rdi,rbx
    0x2770a7b: call   1f411a0 <GameCore::Cache::District::Instance::IsCityCenter() const@plt>
    0x2770a80: test   al,al
    0x2770a82: je     2770aa1
    0x2770a84: lea    r15,[rsp+0x18]
    0x2770a89: mov    rdi,r15
    0x2770a8c: mov    rsi,rbx
    0x2770a8f: call   1e789a0 <GameCore::Cache::District::Instance::GetCityID() const@plt>
    0x2770a94: mov    rdi,r15
    0x2770a97: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2770a9c: mov    rbx,rax
    0x2770a9f: jmp    2770aa3
    0x2770aa1: xor    ebx,ebx
    0x2770aa3: mov    rdi,r14
    0x2770aa6: mov    rsi,rbx
    0x2770aa9: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2770aae: mov    eax,0x1
    0x2770ab3: add    rsp,0x20
    0x2770ab7: pop    rbx
    0x2770ab8: pop    r14
    0x2770aba: pop    r15
    0x2770abc: ret
    */
    throw "TODO: reconstruct 0x2770a00";
}
// XP2 pending 0x2770ac0
int32 GameCore::Cache::Lua::ICities::lGetPlotPurchaseCity(lua_State * L) {
    /* XP2 assembly
    0x2770ac0: push   r14
    0x2770ac2: push   rbx
    0x2770ac3: sub    rsp,0x18
    0x2770ac7: mov    r14,rdi
    0x2770aca: xor    ebx,ebx
    0x2770acc: lea    rsi,[rsp+0x8]
    0x2770ad1: mov    edx,0x1
    0x2770ad6: xor    ecx,ecx
    0x2770ad8: xor    r8d,r8d
    0x2770adb: call   1e91540 <GameCore::Cache::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Cache::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2770ae0: test   al,al
    0x2770ae2: je     2770b33
    0x2770ae4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2770ae9: call   1e6ead0 <GameCore::Cache::City::Manager::GetAttributes(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2770aee: lea    rbx,[rsp+0x10]
    0x2770af3: mov    rdi,rbx
    0x2770af6: mov    rsi,rax
    0x2770af9: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2770afe: mov    rdi,rbx
    0x2770b01: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2770b06: test   al,al
    0x2770b08: je     2770b31
    0x2770b0a: mov    rdi,QWORD PTR [rsp+0x8]
    0x2770b0f: call   1e6ead0 <GameCore::Cache::City::Manager::GetAttributes(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2770b14: lea    rbx,[rsp+0x10]
    0x2770b19: mov    rdi,rbx
    0x2770b1c: mov    rsi,rax
    0x2770b1f: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2770b24: mov    rdi,rbx
    0x2770b27: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2770b2c: mov    rbx,rax
    0x2770b2f: jmp    2770b33
    0x2770b31: xor    ebx,ebx
    0x2770b33: mov    rdi,r14
    0x2770b36: mov    rsi,rbx
    0x2770b39: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2770b3e: mov    eax,0x1
    0x2770b43: add    rsp,0x18
    0x2770b47: pop    rbx
    0x2770b48: pop    r14
    0x2770b4a: ret
    */
    throw "TODO: reconstruct 0x2770ac0";
}
// XP2 pending 0x2770b50
int32 GameCore::Cache::Lua::ICities::lGetPlotWorkingCity(lua_State * L) {
    /* XP2 assembly
    0x2770b50: push   r14
    0x2770b52: push   rbx
    0x2770b53: sub    rsp,0x18
    0x2770b57: mov    r14,rdi
    0x2770b5a: xor    ebx,ebx
    0x2770b5c: lea    rsi,[rsp+0x8]
    0x2770b61: mov    edx,0x1
    0x2770b66: xor    ecx,ecx
    0x2770b68: xor    r8d,r8d
    0x2770b6b: call   1e91540 <GameCore::Cache::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Cache::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2770b70: test   al,al
    0x2770b72: je     2770bc3
    0x2770b74: mov    rdi,QWORD PTR [rsp+0x8]
    0x2770b79: call   1e6ead0 <GameCore::Cache::City::Manager::GetAttributes(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2770b7e: lea    rbx,[rsp+0x10]
    0x2770b83: mov    rdi,rbx
    0x2770b86: mov    rsi,rax
    0x2770b89: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2770b8e: mov    rdi,rbx
    0x2770b91: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2770b96: test   al,al
    0x2770b98: je     2770bc1
    0x2770b9a: mov    rdi,QWORD PTR [rsp+0x8]
    0x2770b9f: call   1e6ead0 <GameCore::Cache::City::Manager::GetAttributes(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2770ba4: lea    rbx,[rsp+0x10]
    0x2770ba9: mov    rdi,rbx
    0x2770bac: mov    rsi,rax
    0x2770baf: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2770bb4: mov    rdi,rbx
    0x2770bb7: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2770bbc: mov    rbx,rax
    0x2770bbf: jmp    2770bc3
    0x2770bc1: xor    ebx,ebx
    0x2770bc3: mov    rdi,r14
    0x2770bc6: mov    rsi,rbx
    0x2770bc9: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2770bce: mov    eax,0x1
    0x2770bd3: add    rsp,0x18
    0x2770bd7: pop    rbx
    0x2770bd8: pop    r14
    0x2770bda: ret
    */
    throw "TODO: reconstruct 0x2770b50";
}
#endif // XP2 scaffold
