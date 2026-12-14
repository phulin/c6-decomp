
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityPower
// XP2 pending 0x277c9a0
void GameCore::Cache::Lua::ICityPower::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x277c9a0: push   rbp
    0x277c9a1: push   rbx
    0x277c9a2: push   rax
    0x277c9a3: mov    ebp,esi
    0x277c9a5: mov    rbx,rdi
    0x277c9a8: mov    rsi,QWORD PTR [rip+0x1390259]        # 3b0cc08 <GameCore::Cache::Lua::ICityPower::lGetFreePower(lua_State*)+0x138e3e8>
    0x277c9af: lea    rcx,[rip+0x78f289]        # 2f0bc3f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x4f>
    0x277c9b6: xor    edx,edx
    0x277c9b8: xor    r8d,r8d
    0x277c9bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277c9c0: lea    rdx,[rip+0x78f279]        # 2f0bc40 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x50>
    0x277c9c7: mov    rdi,rbx
    0x277c9ca: mov    esi,ebp
    0x277c9cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277c9d1: mov    rsi,QWORD PTR [rip+0x139fb30]        # 3b1c508 <GameCore::Cache::Lua::ICityPower::lGetFreePowerSources(lua_State*)+0x139f948>
    0x277c9d8: lea    rcx,[rip+0x78f26e]        # 2f0bc4d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x5d>
    0x277c9df: xor    edx,edx
    0x277c9e1: xor    r8d,r8d
    0x277c9e4: mov    rdi,rbx
    0x277c9e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277c9ec: lea    rdx,[rip+0x78f25b]        # 2f0bc4e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x5e>
    0x277c9f3: mov    rdi,rbx
    0x277c9f6: mov    esi,ebp
    0x277c9f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277c9fd: mov    rsi,QWORD PTR [rip+0x13986f4]        # 3b150f8 <GameCore::Cache::Lua::ICityPower::lGetTemporaryPower(lua_State*)+0x13968c8>
    0x277ca04: lea    rcx,[rip+0x78f257]        # 2f0bc62 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x72>
    0x277ca0b: xor    edx,edx
    0x277ca0d: xor    r8d,r8d
    0x277ca10: mov    rdi,rbx
    0x277ca13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ca18: lea    rdx,[rip+0x78f244]        # 2f0bc63 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x73>
    0x277ca1f: mov    rdi,rbx
    0x277ca22: mov    esi,ebp
    0x277ca24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277ca29: mov    rsi,QWORD PTR [rip+0x13a22f0]        # 3b1ed20 <GameCore::Cache::Lua::ICityPower::lGetTemporaryPowerSources(lua_State*)+0x13a16d0>
    0x277ca30: lea    rcx,[rip+0x78f23e]        # 2f0bc75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x85>
    0x277ca37: xor    edx,edx
    0x277ca39: xor    r8d,r8d
    0x277ca3c: mov    rdi,rbx
    0x277ca3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ca44: lea    rdx,[rip+0x78f22b]        # 2f0bc76 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x86>
    0x277ca4b: mov    rdi,rbx
    0x277ca4e: mov    esi,ebp
    0x277ca50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277ca55: mov    rsi,QWORD PTR [rip+0x1395c14]        # 3b12670 <GameCore::Cache::Lua::ICityPower::lGetRequiredPower(lua_State*)+0x1393e30>
    0x277ca5c: lea    rcx,[rip+0x78f22c]        # 2f0bc8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x9f>
    0x277ca63: xor    edx,edx
    0x277ca65: xor    r8d,r8d
    0x277ca68: mov    rdi,rbx
    0x277ca6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ca70: lea    rdx,[rip+0x78f219]        # 2f0bc90 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xa0>
    0x277ca77: mov    rdi,rbx
    0x277ca7a: mov    esi,ebp
    0x277ca7c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277ca81: mov    rsi,QWORD PTR [rip+0x1389cb0]        # 3b06738 <GameCore::Cache::Lua::ICityPower::lGetRequiredPowerSources(lua_State*)+0x1388e08>
    0x277ca88: lea    rcx,[rip+0x78f212]        # 2f0bca1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xb1>
    0x277ca8f: xor    edx,edx
    0x277ca91: xor    r8d,r8d
    0x277ca94: mov    rdi,rbx
    0x277ca97: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ca9c: lea    rdx,[rip+0x78f1ff]        # 2f0bca2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xb2>
    0x277caa3: mov    rdi,rbx
    0x277caa6: mov    esi,ebp
    0x277caa8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277caad: mov    rsi,QWORD PTR [rip+0x1398d3c]        # 3b157f0 <GameCore::Cache::Lua::ICityPower::lGetMissingPower(lua_State*)+0x1396fa0>
    0x277cab4: lea    rcx,[rip+0x78f1ff]        # 2f0bcba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xca>
    0x277cabb: xor    edx,edx
    0x277cabd: xor    r8d,r8d
    0x277cac0: mov    rdi,rbx
    0x277cac3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277cac8: lea    rdx,[rip+0x78f1ec]        # 2f0bcbb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xcb>
    0x277cacf: mov    rdi,rbx
    0x277cad2: mov    esi,ebp
    0x277cad4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277cad9: mov    rsi,QWORD PTR [rip+0x139ba90]        # 3b18570 <GameCore::Cache::Lua::ICityPower::lGetGeneratedPowerSources(lua_State*)+0x139a910>
    0x277cae0: lea    rcx,[rip+0x78f1e4]        # 2f0bccb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xdb>
    0x277cae7: xor    edx,edx
    0x277cae9: xor    r8d,r8d
    0x277caec: mov    rdi,rbx
    0x277caef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277caf4: lea    rdx,[rip+0x78f1d1]        # 2f0bccc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xdc>
    0x277cafb: mov    rdi,rbx
    0x277cafe: mov    esi,ebp
    0x277cb00: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277cb05: mov    rsi,QWORD PTR [rip+0x13a2d7c]        # 3b1f888 <GameCore::Cache::Lua::ICityPower::lIsFullyPowered(lua_State*)+0x13a1028>
    0x277cb0c: lea    rcx,[rip+0x78f1d2]        # 2f0bce5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xf5>
    0x277cb13: xor    edx,edx
    0x277cb15: xor    r8d,r8d
    0x277cb18: mov    rdi,rbx
    0x277cb1b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277cb20: lea    rdx,[rip+0x78f1bf]        # 2f0bce6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0xf6>
    0x277cb27: mov    rdi,rbx
    0x277cb2a: mov    esi,ebp
    0x277cb2c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277cb31: mov    rsi,QWORD PTR [rip+0x13934b0]        # 3b0ffe8 <GameCore::Cache::Lua::ICityPower::lIsFullyPoweredByActiveProject(lua_State*)+0x1391778>
    0x277cb38: lea    rcx,[rip+0x78f1b6]        # 2f0bcf5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x105>
    0x277cb3f: xor    edx,edx
    0x277cb41: xor    r8d,r8d
    0x277cb44: mov    rdi,rbx
    0x277cb47: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277cb4c: lea    rdx,[rip+0x78f1a3]        # 2f0bcf6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x106>
    0x277cb53: mov    rdi,rbx
    0x277cb56: mov    esi,ebp
    0x277cb58: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277cb5d: mov    rsi,QWORD PTR [rip+0x1395fe4]        # 3b12b48 <GameCore::Cache::Lua::ICityPower::lGetPlotsProvidingPower(lua_State*)+0x1394c08>
    0x277cb64: lea    rcx,[rip+0x78f1a9]        # 2f0bd14 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x124>
    0x277cb6b: xor    edx,edx
    0x277cb6d: xor    r8d,r8d
    0x277cb70: mov    rdi,rbx
    0x277cb73: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277cb78: lea    rdx,[rip+0x78f196]        # 2f0bd15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x125>
    0x277cb7f: mov    rdi,rbx
    0x277cb82: mov    esi,ebp
    0x277cb84: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277cb89: mov    rsi,QWORD PTR [rip+0x139e508]        # 3b1b098 <GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)+0x139cc18>
    0x277cb90: lea    rcx,[rip+0x78f195]        # 2f0bd2c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x13c>
    0x277cb97: xor    edx,edx
    0x277cb99: xor    r8d,r8d
    0x277cb9c: mov    rdi,rbx
    0x277cb9f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277cba4: lea    rdx,[rip+0x78f182]        # 2f0bd2d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x13d>
    0x277cbab: mov    rdi,rbx
    0x277cbae: mov    esi,ebp
    0x277cbb0: add    rsp,0x8
    0x277cbb4: pop    rbx
    0x277cbb5: pop    rbp
    0x277cbb6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x277c9a0";
}
// XP2 pending 0x277e6b0
void GameCore::Cache::Lua::ICityPower::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277e6b0: jmp    1eeee30 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277e6b0";
}
// XP2 pending 0x277edc0
const char * GameCore::Cache::Lua::ICityPower::GetTypeName() {
    /* XP2 assembly
    0x277edc0: lea    rax,[rip+0x78d0fe]        # 2f0bec5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x2d5>
    0x277edc7: ret
    */
    throw "TODO: reconstruct 0x277edc0";
}
// XP2 pending 0x277e820
int32 GameCore::Cache::Lua::ICityPower::lGetFreePower(lua_State * L) {
    /* XP2 assembly
    0x277e820: mov    rsi,QWORD PTR [rip+0x1393d59]        # 3b12580 <GameCore::Cache::City::Power::GetFreePower() const+0x1393930>
    0x277e827: xor    edx,edx
    0x277e829: jmp    1f69500 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Power::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277e820";
}
// XP2 pending 0x277cbc0
int32 GameCore::Cache::Lua::ICityPower::lGetFreePowerSources(lua_State * L) {
    /* XP2 assembly
    0x277cbc0: push   rbp
    0x277cbc1: push   r14
    0x277cbc3: push   rbx
    0x277cbc4: sub    rsp,0x3b0
    0x277cbcb: mov    rbx,rdi
    0x277cbce: mov    ebp,0x1
    0x277cbd3: mov    esi,0x1
    0x277cbd8: mov    edx,0x1
    0x277cbdd: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277cbe2: mov    r14,rax
    0x277cbe5: mov    esi,0x6
    0x277cbea: xor    edx,edx
    0x277cbec: mov    rdi,rbx
    0x277cbef: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277cbf4: lea    rdi,[rsp+0x28]
    0x277cbf9: mov    edx,0xffffffff
    0x277cbfe: mov    rsi,rbx
    0x277cc01: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277cc06: mov    rdi,r14
    0x277cc09: call   1fb9388 <GameCore::Cache::City::Power::IsFullyPoweredByActiveProject() const@plt>
    0x277cc0e: test   al,al
    0x277cc10: je     277cd55
    0x277cc16: lea    rdi,[rsp+0x38]
    0x277cc1b: mov    rsi,r14
    0x277cc1e: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277cc23: lea    rdi,[rsp+0x40]
    0x277cc28: xor    esi,esi
    0x277cc2a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277cc2f: lea    rdi,[rsp+0x38]
    0x277cc34: lea    rsi,[rsp+0x40]
    0x277cc39: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277cc3e: test   al,al
    0x277cc40: je     277cc4f
    0x277cc42: mov    rdi,rsp
    0x277cc45: mov    rsi,r14
    0x277cc48: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277cc4d: jmp    277cc59
    0x277cc4f: mov    rdi,rsp
    0x277cc52: xor    esi,esi
    0x277cc54: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277cc59: xor    esi,esi
    0x277cc5b: mov    edx,0x1
    0x277cc60: mov    rdi,rbx
    0x277cc63: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277cc68: lea    rdi,[rsp+0x18]
    0x277cc6d: mov    edx,0xffffffff
    0x277cc72: mov    rsi,rbx
    0x277cc75: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277cc7a: lea    rsi,[rip+0x78f0cb]        # 2f0bd4c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x15c>
    0x277cc81: lea    rdi,[rsp+0x40]
    0x277cc86: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277cc8b: lea    rdi,[rsp+0x40]
    0x277cc90: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277cc95: lea    rdi,[rsp+0x8]
    0x277cc9a: mov    rsi,rax
    0x277cc9d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277cca2: mov    rdi,rsp
    0x277cca5: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277ccaa: movss  DWORD PTR [rsp+0x14],xmm0
    0x277ccb0: lea    rdi,[rsp+0x8]
    0x277ccb5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277ccba: lea    rdi,[rsp+0x198]
    0x277ccc2: lea    rsi,[rsp+0x18]
    0x277ccc7: mov    rdx,rax
    0x277ccca: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277cccf: lea    rdi,[rsp+0x198]
    0x277ccd7: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277ccdd: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277cce2: lea    rdi,[rsp+0x198]
    0x277ccea: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277ccef: lea    rdi,[rsp+0x110]
    0x277ccf7: lea    rsi,[rsp+0x18]
    0x277ccfc: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277cd01: lea    rdi,[rsp+0x28]
    0x277cd06: lea    rdx,[rsp+0x110]
    0x277cd0e: mov    esi,0x1
    0x277cd13: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277cd18: lea    rdi,[rsp+0x110]
    0x277cd20: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277cd25: mov    esi,0x1
    0x277cd2a: mov    rdi,rbx
    0x277cd2d: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277cd32: lea    rdi,[rsp+0x8]
    0x277cd37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277cd3c: lea    rdi,[rsp+0x40]
    0x277cd41: call   1e2f960 <Localization::String::~String()@plt>
    0x277cd46: lea    rdi,[rsp+0x18]
    0x277cd4b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277cd50: mov    ebp,0x2
    0x277cd55: mov    rdi,rsp
    0x277cd58: xor    edx,edx
    0x277cd5a: mov    rsi,r14
    0x277cd5d: call   1e16640 <GameCore::Cache::City::Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes) const@plt>
    0x277cd62: lea    rdi,[rsp+0x40]
    0x277cd67: xor    esi,esi
    0x277cd69: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277cd6e: mov    rdi,rsp
    0x277cd71: lea    rsi,[rsp+0x40]
    0x277cd76: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277cd7b: test   al,al
    0x277cd7d: je     277cead
    0x277cd83: xor    esi,esi
    0x277cd85: mov    edx,0x1
    0x277cd8a: mov    rdi,rbx
    0x277cd8d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277cd92: lea    rdi,[rsp+0x18]
    0x277cd97: mov    edx,0xffffffff
    0x277cd9c: mov    rsi,rbx
    0x277cd9f: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277cda4: lea    rsi,[rip+0x78efd1]        # 2f0bd7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x18c>
    0x277cdab: lea    rdi,[rsp+0x40]
    0x277cdb0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277cdb5: lea    rsi,[rip+0x78efdc]        # 2f0bd98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x1a8>
    0x277cdbc: lea    rdi,[rsp+0x330]
    0x277cdc4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277cdc9: lea    rdi,[rsp+0x40]
    0x277cdce: lea    rsi,[rsp+0x330]
    0x277cdd6: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x277cddb: lea    rdi,[rsp+0x330]
    0x277cde3: call   1e2f960 <Localization::String::~String()@plt>
    0x277cde8: lea    rdi,[rsp+0x40]
    0x277cded: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277cdf2: lea    rdi,[rsp+0x8]
    0x277cdf7: mov    rsi,rax
    0x277cdfa: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277cdff: mov    rdi,rsp
    0x277ce02: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277ce07: movss  DWORD PTR [rsp+0x14],xmm0
    0x277ce0d: lea    rdi,[rsp+0x8]
    0x277ce12: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277ce17: lea    rdi,[rsp+0x180]
    0x277ce1f: lea    rsi,[rsp+0x18]
    0x277ce24: mov    rdx,rax
    0x277ce27: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277ce2c: lea    rdi,[rsp+0x180]
    0x277ce34: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277ce3a: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277ce3f: lea    rdi,[rsp+0x180]
    0x277ce47: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277ce4c: lea    rdi,[rsp+0x100]
    0x277ce54: lea    rsi,[rsp+0x18]
    0x277ce59: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277ce5e: lea    rdi,[rsp+0x28]
    0x277ce63: lea    rdx,[rsp+0x100]
    0x277ce6b: mov    esi,ebp
    0x277ce6d: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277ce72: add    ebp,0x1
    0x277ce75: lea    rdi,[rsp+0x100]
    0x277ce7d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277ce82: mov    esi,0x1
    0x277ce87: mov    rdi,rbx
    0x277ce8a: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277ce8f: lea    rdi,[rsp+0x8]
    0x277ce94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277ce99: lea    rdi,[rsp+0x40]
    0x277ce9e: call   1e2f960 <Localization::String::~String()@plt>
    0x277cea3: lea    rdi,[rsp+0x18]
    0x277cea8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277cead: lea    rdi,[rsp+0x40]
    0x277ceb2: mov    edx,0x1
    0x277ceb7: mov    rsi,r14
    0x277ceba: call   1e16640 <GameCore::Cache::City::Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes) const@plt>
    0x277cebf: mov    rdi,rsp
    0x277cec2: lea    rsi,[rsp+0x40]
    0x277cec7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x277cecc: lea    rdi,[rsp+0x40]
    0x277ced1: xor    esi,esi
    0x277ced3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277ced8: mov    rdi,rsp
    0x277cedb: lea    rsi,[rsp+0x40]
    0x277cee0: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277cee5: test   al,al
    0x277cee7: je     277d017
    0x277ceed: xor    esi,esi
    0x277ceef: mov    edx,0x1
    0x277cef4: mov    rdi,rbx
    0x277cef7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277cefc: lea    rdi,[rsp+0x18]
    0x277cf01: mov    edx,0xffffffff
    0x277cf06: mov    rsi,rbx
    0x277cf09: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277cf0e: lea    rsi,[rip+0x78ee67]        # 2f0bd7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x18c>
    0x277cf15: lea    rdi,[rsp+0x40]
    0x277cf1a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277cf1f: lea    rsi,[rip+0x78ee93]        # 2f0bdb9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x1c9>
    0x277cf26: lea    rdi,[rsp+0x2b0]
    0x277cf2e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277cf33: lea    rdi,[rsp+0x40]
    0x277cf38: lea    rsi,[rsp+0x2b0]
    0x277cf40: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x277cf45: lea    rdi,[rsp+0x2b0]
    0x277cf4d: call   1e2f960 <Localization::String::~String()@plt>
    0x277cf52: lea    rdi,[rsp+0x40]
    0x277cf57: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277cf5c: lea    rdi,[rsp+0x8]
    0x277cf61: mov    rsi,rax
    0x277cf64: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277cf69: mov    rdi,rsp
    0x277cf6c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277cf71: movss  DWORD PTR [rsp+0x14],xmm0
    0x277cf77: lea    rdi,[rsp+0x8]
    0x277cf7c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277cf81: lea    rdi,[rsp+0x168]
    0x277cf89: lea    rsi,[rsp+0x18]
    0x277cf8e: mov    rdx,rax
    0x277cf91: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277cf96: lea    rdi,[rsp+0x168]
    0x277cf9e: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277cfa4: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277cfa9: lea    rdi,[rsp+0x168]
    0x277cfb1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277cfb6: lea    rdi,[rsp+0xf0]
    0x277cfbe: lea    rsi,[rsp+0x18]
    0x277cfc3: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277cfc8: lea    rdi,[rsp+0x28]
    0x277cfcd: lea    rdx,[rsp+0xf0]
    0x277cfd5: mov    esi,ebp
    0x277cfd7: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277cfdc: add    ebp,0x1
    0x277cfdf: lea    rdi,[rsp+0xf0]
    0x277cfe7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277cfec: mov    esi,0x1
    0x277cff1: mov    rdi,rbx
    0x277cff4: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277cff9: lea    rdi,[rsp+0x8]
    0x277cffe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d003: lea    rdi,[rsp+0x40]
    0x277d008: call   1e2f960 <Localization::String::~String()@plt>
    0x277d00d: lea    rdi,[rsp+0x18]
    0x277d012: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d017: lea    rdi,[rsp+0x40]
    0x277d01c: mov    edx,0x2
    0x277d021: mov    rsi,r14
    0x277d024: call   1e16640 <GameCore::Cache::City::Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes) const@plt>
    0x277d029: mov    rdi,rsp
    0x277d02c: lea    rsi,[rsp+0x40]
    0x277d031: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x277d036: lea    rdi,[rsp+0x40]
    0x277d03b: xor    esi,esi
    0x277d03d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277d042: mov    rdi,rsp
    0x277d045: lea    rsi,[rsp+0x40]
    0x277d04a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277d04f: test   al,al
    0x277d051: je     277d181
    0x277d057: xor    esi,esi
    0x277d059: mov    edx,0x1
    0x277d05e: mov    rdi,rbx
    0x277d061: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d066: lea    rdi,[rsp+0x18]
    0x277d06b: mov    edx,0xffffffff
    0x277d070: mov    rsi,rbx
    0x277d073: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d078: lea    rsi,[rip+0x78ecfd]        # 2f0bd7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x18c>
    0x277d07f: lea    rdi,[rsp+0x40]
    0x277d084: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d089: lea    rsi,[rip+0x78ed45]        # 2f0bdd5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x1e5>
    0x277d090: lea    rdi,[rsp+0x230]
    0x277d098: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d09d: lea    rdi,[rsp+0x40]
    0x277d0a2: lea    rsi,[rsp+0x230]
    0x277d0aa: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x277d0af: lea    rdi,[rsp+0x230]
    0x277d0b7: call   1e2f960 <Localization::String::~String()@plt>
    0x277d0bc: lea    rdi,[rsp+0x40]
    0x277d0c1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277d0c6: lea    rdi,[rsp+0x8]
    0x277d0cb: mov    rsi,rax
    0x277d0ce: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277d0d3: mov    rdi,rsp
    0x277d0d6: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277d0db: movss  DWORD PTR [rsp+0x14],xmm0
    0x277d0e1: lea    rdi,[rsp+0x8]
    0x277d0e6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277d0eb: lea    rdi,[rsp+0x150]
    0x277d0f3: lea    rsi,[rsp+0x18]
    0x277d0f8: mov    rdx,rax
    0x277d0fb: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277d100: lea    rdi,[rsp+0x150]
    0x277d108: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277d10e: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277d113: lea    rdi,[rsp+0x150]
    0x277d11b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d120: lea    rdi,[rsp+0xe0]
    0x277d128: lea    rsi,[rsp+0x18]
    0x277d12d: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277d132: lea    rdi,[rsp+0x28]
    0x277d137: lea    rdx,[rsp+0xe0]
    0x277d13f: mov    esi,ebp
    0x277d141: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277d146: add    ebp,0x1
    0x277d149: lea    rdi,[rsp+0xe0]
    0x277d151: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d156: mov    esi,0x1
    0x277d15b: mov    rdi,rbx
    0x277d15e: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277d163: lea    rdi,[rsp+0x8]
    0x277d168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d16d: lea    rdi,[rsp+0x40]
    0x277d172: call   1e2f960 <Localization::String::~String()@plt>
    0x277d177: lea    rdi,[rsp+0x18]
    0x277d17c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d181: lea    rdi,[rsp+0x40]
    0x277d186: mov    edx,0x3
    0x277d18b: mov    rsi,r14
    0x277d18e: call   1e16640 <GameCore::Cache::City::Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes) const@plt>
    0x277d193: mov    rdi,rsp
    0x277d196: lea    rsi,[rsp+0x40]
    0x277d19b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x277d1a0: lea    rdi,[rsp+0x40]
    0x277d1a5: xor    esi,esi
    0x277d1a7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277d1ac: mov    rdi,rsp
    0x277d1af: lea    rsi,[rsp+0x40]
    0x277d1b4: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277d1b9: test   al,al
    0x277d1bb: je     277d2eb
    0x277d1c1: xor    esi,esi
    0x277d1c3: mov    edx,0x1
    0x277d1c8: mov    rdi,rbx
    0x277d1cb: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d1d0: lea    rdi,[rsp+0x18]
    0x277d1d5: mov    edx,0xffffffff
    0x277d1da: mov    rsi,rbx
    0x277d1dd: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d1e2: lea    rsi,[rip+0x78eb93]        # 2f0bd7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x18c>
    0x277d1e9: lea    rdi,[rsp+0x40]
    0x277d1ee: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d1f3: lea    rsi,[rip+0x78ebf7]        # 2f0bdf1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x201>
    0x277d1fa: lea    rdi,[rsp+0x1b0]
    0x277d202: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d207: lea    rdi,[rsp+0x40]
    0x277d20c: lea    rsi,[rsp+0x1b0]
    0x277d214: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x277d219: lea    rdi,[rsp+0x1b0]
    0x277d221: call   1e2f960 <Localization::String::~String()@plt>
    0x277d226: lea    rdi,[rsp+0x40]
    0x277d22b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277d230: lea    rdi,[rsp+0x8]
    0x277d235: mov    rsi,rax
    0x277d238: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277d23d: mov    rdi,rsp
    0x277d240: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277d245: movss  DWORD PTR [rsp+0x14],xmm0
    0x277d24b: lea    rdi,[rsp+0x8]
    0x277d250: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277d255: lea    rdi,[rsp+0x138]
    0x277d25d: lea    rsi,[rsp+0x18]
    0x277d262: mov    rdx,rax
    0x277d265: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277d26a: lea    rdi,[rsp+0x138]
    0x277d272: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277d278: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277d27d: lea    rdi,[rsp+0x138]
    0x277d285: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d28a: lea    rdi,[rsp+0xd0]
    0x277d292: lea    rsi,[rsp+0x18]
    0x277d297: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277d29c: lea    rdi,[rsp+0x28]
    0x277d2a1: lea    rdx,[rsp+0xd0]
    0x277d2a9: mov    esi,ebp
    0x277d2ab: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277d2b0: add    ebp,0x1
    0x277d2b3: lea    rdi,[rsp+0xd0]
    0x277d2bb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d2c0: mov    esi,0x1
    0x277d2c5: mov    rdi,rbx
    0x277d2c8: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277d2cd: lea    rdi,[rsp+0x8]
    0x277d2d2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d2d7: lea    rdi,[rsp+0x40]
    0x277d2dc: call   1e2f960 <Localization::String::~String()@plt>
    0x277d2e1: lea    rdi,[rsp+0x18]
    0x277d2e6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d2eb: lea    rdi,[rsp+0x40]
    0x277d2f0: mov    edx,0x4
    0x277d2f5: mov    rsi,r14
    0x277d2f8: call   1e16640 <GameCore::Cache::City::Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes) const@plt>
    0x277d2fd: mov    rdi,rsp
    0x277d300: lea    rsi,[rsp+0x40]
    0x277d305: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x277d30a: lea    rdi,[rsp+0x40]
    0x277d30f: xor    esi,esi
    0x277d311: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277d316: mov    rdi,rsp
    0x277d319: lea    rsi,[rsp+0x40]
    0x277d31e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277d323: test   al,al
    0x277d325: je     277d41f
    0x277d32b: xor    esi,esi
    0x277d32d: mov    edx,0x1
    0x277d332: mov    rdi,rbx
    0x277d335: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d33a: lea    rdi,[rsp+0x18]
    0x277d33f: mov    edx,0xffffffff
    0x277d344: mov    rsi,rbx
    0x277d347: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d34c: lea    rsi,[rip+0x78eab9]        # 2f0be0c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x21c>
    0x277d353: lea    rdi,[rsp+0x40]
    0x277d358: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d35d: lea    rdi,[rsp+0x40]
    0x277d362: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277d367: lea    rdi,[rsp+0x8]
    0x277d36c: mov    rsi,rax
    0x277d36f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277d374: mov    rdi,rsp
    0x277d377: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277d37c: movss  DWORD PTR [rsp+0x14],xmm0
    0x277d382: lea    rdi,[rsp+0x8]
    0x277d387: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277d38c: lea    rdi,[rsp+0x120]
    0x277d394: lea    rsi,[rsp+0x18]
    0x277d399: mov    rdx,rax
    0x277d39c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277d3a1: lea    rdi,[rsp+0x120]
    0x277d3a9: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277d3af: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277d3b4: lea    rdi,[rsp+0x120]
    0x277d3bc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d3c1: lea    rdi,[rsp+0xc0]
    0x277d3c9: lea    rsi,[rsp+0x18]
    0x277d3ce: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277d3d3: lea    rdi,[rsp+0x28]
    0x277d3d8: lea    rdx,[rsp+0xc0]
    0x277d3e0: mov    esi,ebp
    0x277d3e2: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277d3e7: lea    rdi,[rsp+0xc0]
    0x277d3ef: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d3f4: mov    esi,0x1
    0x277d3f9: mov    rdi,rbx
    0x277d3fc: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277d401: lea    rdi,[rsp+0x8]
    0x277d406: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d40b: lea    rdi,[rsp+0x40]
    0x277d410: call   1e2f960 <Localization::String::~String()@plt>
    0x277d415: lea    rdi,[rsp+0x18]
    0x277d41a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d41f: lea    rdi,[rsp+0x28]
    0x277d424: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d429: mov    eax,0x1
    0x277d42e: add    rsp,0x3b0
    0x277d435: pop    rbx
    0x277d436: pop    r14
    0x277d438: pop    rbp
    0x277d439: ret
    0x277d43a: mov    rbx,rax
    0x277d43d: lea    rdi,[rsp+0xc0]
    0x277d445: jmp    277d5b0
    0x277d44a: mov    rbx,rax
    0x277d44d: lea    rdi,[rsp+0x120]
    0x277d455: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d45a: jmp    277d611
    0x277d45f: mov    rbx,rax
    0x277d462: jmp    277d625
    0x277d467: jmp    277d631
    0x277d46c: mov    rbx,rax
    0x277d46f: lea    rdi,[rsp+0xd0]
    0x277d477: jmp    277d5b0
    0x277d47c: mov    rbx,rax
    0x277d47f: lea    rdi,[rsp+0x138]
    0x277d487: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d48c: jmp    277d611
    0x277d491: mov    rbx,rax
    0x277d494: lea    rdi,[rsp+0x1b0]
    0x277d49c: call   1e2f960 <Localization::String::~String()@plt>
    0x277d4a1: jmp    277d61b
    0x277d4a6: mov    rbx,rax
    0x277d4a9: jmp    277d61b
    0x277d4ae: mov    rbx,rax
    0x277d4b1: jmp    277d625
    0x277d4b6: jmp    277d631
    0x277d4bb: mov    rbx,rax
    0x277d4be: lea    rdi,[rsp+0xe0]
    0x277d4c6: jmp    277d5b0
    0x277d4cb: mov    rbx,rax
    0x277d4ce: lea    rdi,[rsp+0x150]
    0x277d4d6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d4db: jmp    277d611
    0x277d4e0: mov    rbx,rax
    0x277d4e3: lea    rdi,[rsp+0x230]
    0x277d4eb: call   1e2f960 <Localization::String::~String()@plt>
    0x277d4f0: jmp    277d61b
    0x277d4f5: mov    rbx,rax
    0x277d4f8: jmp    277d61b
    0x277d4fd: mov    rbx,rax
    0x277d500: jmp    277d625
    0x277d505: jmp    277d631
    0x277d50a: mov    rbx,rax
    0x277d50d: lea    rdi,[rsp+0xf0]
    0x277d515: jmp    277d5b0
    0x277d51a: mov    rbx,rax
    0x277d51d: lea    rdi,[rsp+0x168]
    0x277d525: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d52a: jmp    277d611
    0x277d52f: mov    rbx,rax
    0x277d532: lea    rdi,[rsp+0x2b0]
    0x277d53a: call   1e2f960 <Localization::String::~String()@plt>
    0x277d53f: jmp    277d61b
    0x277d544: mov    rbx,rax
    0x277d547: jmp    277d61b
    0x277d54c: mov    rbx,rax
    0x277d54f: jmp    277d625
    0x277d554: jmp    277d631
    0x277d559: mov    rbx,rax
    0x277d55c: lea    rdi,[rsp+0x100]
    0x277d564: jmp    277d5b0
    0x277d566: mov    rbx,rax
    0x277d569: lea    rdi,[rsp+0x180]
    0x277d571: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d576: jmp    277d611
    0x277d57b: mov    rbx,rax
    0x277d57e: lea    rdi,[rsp+0x330]
    0x277d586: call   1e2f960 <Localization::String::~String()@plt>
    0x277d58b: jmp    277d61b
    0x277d590: mov    rbx,rax
    0x277d593: jmp    277d61b
    0x277d598: mov    rbx,rax
    0x277d59b: jmp    277d625
    0x277d5a0: jmp    277d631
    0x277d5a5: mov    rbx,rax
    0x277d5a8: lea    rdi,[rsp+0x110]
    0x277d5b0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d5b5: jmp    277d611
    0x277d5b7: mov    rbx,rax
    0x277d5ba: lea    rdi,[rsp+0x198]
    0x277d5c2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d5c7: jmp    277d611
    0x277d5c9: mov    rbx,rax
    0x277d5cc: jmp    277d625
    0x277d5ce: jmp    277d631
    0x277d5d0: mov    rbx,rax
    0x277d5d3: jmp    277d61b
    0x277d5d5: jmp    277d631
    0x277d5d7: jmp    277d631
    0x277d5d9: mov    rbx,rax
    0x277d5dc: jmp    277d61b
    0x277d5de: jmp    277d631
    0x277d5e0: jmp    277d631
    0x277d5e2: mov    rbx,rax
    0x277d5e5: jmp    277d61b
    0x277d5e7: jmp    277d631
    0x277d5e9: jmp    277d631
    0x277d5eb: mov    rbx,rax
    0x277d5ee: jmp    277d61b
    0x277d5f0: jmp    277d631
    0x277d5f2: jmp    277d631
    0x277d5f4: mov    rbx,rax
    0x277d5f7: jmp    277d61b
    0x277d5f9: jmp    277d631
    0x277d5fb: mov    rbx,rax
    0x277d5fe: jmp    277d61b
    0x277d600: jmp    277d631
    0x277d602: jmp    277d631
    0x277d604: jmp    277d60e
    0x277d606: jmp    277d60e
    0x277d608: jmp    277d60e
    0x277d60a: jmp    277d60e
    0x277d60c: jmp    277d60e
    0x277d60e: mov    rbx,rax
    0x277d611: lea    rdi,[rsp+0x8]
    0x277d616: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d61b: lea    rdi,[rsp+0x40]
    0x277d620: call   1e2f960 <Localization::String::~String()@plt>
    0x277d625: lea    rdi,[rsp+0x18]
    0x277d62a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d62f: jmp    277d634
    0x277d631: mov    rbx,rax
    0x277d634: lea    rdi,[rsp+0x28]
    0x277d639: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d63e: mov    rdi,rbx
    0x277d641: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277cbc0";
}
// XP2 pending 0x277e830
int32 GameCore::Cache::Lua::ICityPower::lGetTemporaryPower(lua_State * L) {
    /* XP2 assembly
    0x277e830: mov    rsi,QWORD PTR [rip+0x1395299]        # 3b13ad0 <GameCore::Cache::City::Power::GetTemporaryPower() const+0x1394e60>
    0x277e837: xor    edx,edx
    0x277e839: jmp    1f69500 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Power::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277e830";
}
// XP2 pending 0x277d650
int32 GameCore::Cache::Lua::ICityPower::lGetTemporaryPowerSources(lua_State * L) {
    /* XP2 assembly
    0x277d650: push   rbp
    0x277d651: push   r15
    0x277d653: push   r14
    0x277d655: push   r13
    0x277d657: push   r12
    0x277d659: push   rbx
    0x277d65a: sub    rsp,0xf8
    0x277d661: mov    r13,rdi
    0x277d664: mov    r15d,0x1
    0x277d66a: mov    esi,0x1
    0x277d66f: mov    edx,0x1
    0x277d674: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277d679: mov    rbx,rax
    0x277d67c: mov    rdi,rbx
    0x277d67f: call   1f76290 <GameCore::Cache::City::Power::GetTemporaryPowerSources() const@plt>
    0x277d684: mov    rdi,rax
    0x277d687: call   1e01e40 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::size() const@plt>
    0x277d68c: xor    edx,edx
    0x277d68e: mov    rdi,r13
    0x277d691: mov    esi,eax
    0x277d693: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d698: lea    rdi,[rsp+0x30]
    0x277d69d: mov    edx,0xffffffff
    0x277d6a2: mov    rsi,r13
    0x277d6a5: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d6aa: mov    QWORD PTR [rsp+0x20],rbx
    0x277d6af: mov    rdi,rbx
    0x277d6b2: call   1f76290 <GameCore::Cache::City::Power::GetTemporaryPowerSources() const@plt>
    0x277d6b7: mov    rbx,rax
    0x277d6ba: mov    rdi,rbx
    0x277d6bd: call   1f16820 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::begin() const@plt>
    0x277d6c2: mov    r12,rax
    0x277d6c5: mov    rdi,rbx
    0x277d6c8: call   1e2bf50 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::end() const@plt>
    0x277d6cd: mov    r14,rax
    0x277d6d0: cmp    r12,r14
    0x277d6d3: je     277d8a4
    0x277d6d9: mov    rbx,rsp
    0x277d6dc: lea    rbp,[rsp+0x50]
    0x277d6e1: mov    QWORD PTR [rsp+0x18],r14
    0x277d6e6: mov    QWORD PTR [rsp+0x8],r13
    0x277d6eb: mov    rdi,rbx
    0x277d6ee: mov    rsi,r12
    0x277d6f1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277d6f6: xor    esi,esi
    0x277d6f8: mov    edx,0x1
    0x277d6fd: mov    rdi,r13
    0x277d700: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d705: mov    edx,0xffffffff
    0x277d70a: mov    rdi,rbp
    0x277d70d: mov    rsi,r13
    0x277d710: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d715: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x277d71a: mov    esi,DWORD PTR [r12+0x4]
    0x277d71f: mov    rdi,rax
    0x277d722: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x277d727: mov    r13,rax
    0x277d72a: test   r13,r13
    0x277d72d: je     277d88a
    0x277d733: mov    DWORD PTR [rsp+0x4],r15d
    0x277d738: lea    rdi,[r12+0x8]
    0x277d73d: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x277d742: mov    r14,rax
    0x277d745: test   r14,r14
    0x277d748: je     277d87d
    0x277d74e: lea    rdi,[rsp+0x78]
    0x277d753: lea    rsi,[rip+0x78e6cd]        # 2f0be27 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x237>
    0x277d75a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d75f: mov    rdi,QWORD PTR [rsp+0x20]
    0x277d764: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277d769: mov    rcx,rax
    0x277d76c: lea    rax,[rip+0x67f5df]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x277d773: test   rcx,rcx
    0x277d776: je     277d78a
    0x277d778: mov    rdi,QWORD PTR [rsp+0x20]
    0x277d77d: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277d782: mov    rdi,rax
    0x277d785: call   1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    0x277d78a: lea    rdi,[rsp+0x78]
    0x277d78f: mov    rsi,rax
    0x277d792: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x277d797: mov    rdi,r13
    0x277d79a: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x277d79f: lea    rdi,[rsp+0x78]
    0x277d7a4: mov    rsi,rax
    0x277d7a7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x277d7ac: mov    rdi,r14
    0x277d7af: call   1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    0x277d7b4: lea    rdi,[rsp+0x78]
    0x277d7b9: mov    rsi,rax
    0x277d7bc: call   1e37630 <Localization::String& operator<< <char*>(Localization::String&, char*)@plt>
    0x277d7c1: lea    rdi,[rsp+0x78]
    0x277d7c6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277d7cb: lea    rbx,[rsp+0x28]
    0x277d7d0: mov    rdi,rbx
    0x277d7d3: mov    rsi,rax
    0x277d7d6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277d7db: mov    rdi,rsp
    0x277d7de: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277d7e3: movss  DWORD PTR [rsp+0x14],xmm0
    0x277d7e9: mov    rdi,rbx
    0x277d7ec: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277d7f1: mov    r14,QWORD PTR [rsp+0x18]
    0x277d7f6: mov    r13,QWORD PTR [rsp+0x8]
    0x277d7fb: lea    rbx,[rsp+0x60]
    0x277d800: mov    rdi,rbx
    0x277d803: mov    rsi,rbp
    0x277d806: mov    rdx,rax
    0x277d809: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277d80e: mov    rdi,rbx
    0x277d811: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277d817: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277d81c: mov    rdi,rbx
    0x277d81f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d824: lea    rdi,[rsp+0x40]
    0x277d829: mov    rsi,rbp
    0x277d82c: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277d831: lea    rdi,[rsp+0x30]
    0x277d836: mov    r15d,DWORD PTR [rsp+0x4]
    0x277d83b: mov    esi,r15d
    0x277d83e: lea    rbx,[rsp+0x40]
    0x277d843: mov    rdx,rbx
    0x277d846: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277d84b: add    r15d,0x1
    0x277d84f: mov    rdi,rbx
    0x277d852: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d857: mov    esi,0x1
    0x277d85c: mov    rdi,r13
    0x277d85f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277d864: lea    rdi,[rsp+0x28]
    0x277d869: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d86e: lea    rdi,[rsp+0x78]
    0x277d873: call   1e2f960 <Localization::String::~String()@plt>
    0x277d878: mov    rbx,rsp
    0x277d87b: jmp    277d88f
    0x277d87d: mov    r15d,DWORD PTR [rsp+0x4]
    0x277d882: mov    r14,QWORD PTR [rsp+0x18]
    0x277d887: mov    rbx,rsp
    0x277d88a: mov    r13,QWORD PTR [rsp+0x8]
    0x277d88f: mov    rdi,rbp
    0x277d892: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d897: add    r12,0x10
    0x277d89b: cmp    r12,r14
    0x277d89e: jne    277d6eb
    0x277d8a4: lea    rdi,[rsp+0x30]
    0x277d8a9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d8ae: mov    eax,0x1
    0x277d8b3: add    rsp,0xf8
    0x277d8ba: pop    rbx
    0x277d8bb: pop    r12
    0x277d8bd: pop    r13
    0x277d8bf: pop    r14
    0x277d8c1: pop    r15
    0x277d8c3: pop    rbp
    0x277d8c4: ret
    0x277d8c5: mov    rbx,rax
    0x277d8c8: lea    rdi,[rsp+0x40]
    0x277d8cd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d8d2: jmp    277d8ec
    0x277d8d4: mov    rbx,rax
    0x277d8d7: lea    rdi,[rsp+0x60]
    0x277d8dc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277d8e1: jmp    277d8ec
    0x277d8e3: jmp    277d909
    0x277d8e5: jmp    277d8fa
    0x277d8e7: jmp    277d909
    0x277d8e9: mov    rbx,rax
    0x277d8ec: lea    rdi,[rsp+0x28]
    0x277d8f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277d8f6: jmp    277d8fd
    0x277d8f8: jmp    277d918
    0x277d8fa: mov    rbx,rax
    0x277d8fd: lea    rdi,[rsp+0x78]
    0x277d902: call   1e2f960 <Localization::String::~String()@plt>
    0x277d907: jmp    277d90c
    0x277d909: mov    rbx,rax
    0x277d90c: lea    rdi,[rsp+0x50]
    0x277d911: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d916: jmp    277d91b
    0x277d918: mov    rbx,rax
    0x277d91b: lea    rdi,[rsp+0x30]
    0x277d920: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277d925: mov    rdi,rbx
    0x277d928: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277d650";
}
// XP2 pending 0x277e840
int32 GameCore::Cache::Lua::ICityPower::lGetRequiredPower(lua_State * L) {
    /* XP2 assembly
    0x277e840: mov    rsi,QWORD PTR [rip+0x139e3c1]        # 3b1cc08 <GameCore::Cache::City::Power::GetRequiredPower() const+0x139e288>
    0x277e847: xor    edx,edx
    0x277e849: jmp    1f69500 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Power::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277e840";
}
// XP2 pending 0x277d930
int32 GameCore::Cache::Lua::ICityPower::lGetRequiredPowerSources(lua_State * L) {
    /* XP2 assembly
    0x277d930: push   rbp
    0x277d931: push   r15
    0x277d933: push   r14
    0x277d935: push   r13
    0x277d937: push   r12
    0x277d939: push   rbx
    0x277d93a: sub    rsp,0x168
    0x277d941: mov    r14,rdi
    0x277d944: mov    DWORD PTR [rsp+0x8],0x1
    0x277d94c: mov    esi,0x1
    0x277d951: mov    edx,0x1
    0x277d956: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277d95b: mov    rbx,rax
    0x277d95e: mov    rdi,rbx
    0x277d961: call   1edfee0 <GameCore::Cache::City::Power::GetRequiredPowerSources() const@plt>
    0x277d966: mov    rdi,rax
    0x277d969: call   1e701e0 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::size() const@plt>
    0x277d96e: xor    edx,edx
    0x277d970: mov    rdi,r14
    0x277d973: mov    esi,eax
    0x277d975: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d97a: lea    rdi,[rsp+0x20]
    0x277d97f: mov    edx,0xffffffff
    0x277d984: mov    rsi,r14
    0x277d987: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d98c: mov    rdi,rbx
    0x277d98f: call   1edfee0 <GameCore::Cache::City::Power::GetRequiredPowerSources() const@plt>
    0x277d994: mov    rbp,rax
    0x277d997: mov    rdi,rbp
    0x277d99a: call   1e23a10 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::begin() const@plt>
    0x277d99f: mov    r13,rax
    0x277d9a2: mov    rdi,rbp
    0x277d9a5: call   1f700c0 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::end() const@plt>
    0x277d9aa: mov    QWORD PTR [rsp+0x10],rax
    0x277d9af: cmp    r13,rax
    0x277d9b2: je     277dbb1
    0x277d9b8: mov    rdi,rsp
    0x277d9bb: lea    r12,[rsp+0x40]
    0x277d9c0: lea    r15,[rsp+0xe8]
    0x277d9c8: mov    rsi,r13
    0x277d9cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277d9d0: xor    esi,esi
    0x277d9d2: mov    edx,0x1
    0x277d9d7: mov    rdi,r14
    0x277d9da: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277d9df: mov    edx,0xffffffff
    0x277d9e4: mov    rdi,r12
    0x277d9e7: mov    rsi,r14
    0x277d9ea: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277d9ef: mov    rdi,r15
    0x277d9f2: lea    rsi,[rip+0x78e44f]        # 2f0be48 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x258>
    0x277d9f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277d9fe: mov    eax,DWORD PTR [r13+0x8]
    0x277da02: cmp    DWORD PTR [r13+0x4],0xffffffff
    0x277da07: je     277da70
    0x277da09: cmp    eax,0xffffffff
    0x277da0c: jne    277dad0
    0x277da12: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x277da17: mov    esi,DWORD PTR [r13+0x4]
    0x277da1b: mov    rdi,rax
    0x277da1e: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x277da23: mov    r12,rax
    0x277da26: test   r12,r12
    0x277da29: je     277dad0
    0x277da2f: mov    rdi,r12
    0x277da32: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x277da37: test   rax,rax
    0x277da3a: je     277dad0
    0x277da40: mov    rdi,r12
    0x277da43: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x277da48: lea    rbp,[rsp+0x68]
    0x277da4d: mov    rdi,rbp
    0x277da50: mov    rsi,rax
    0x277da53: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277da58: lea    rdi,[rsp+0xe8]
    0x277da60: mov    rsi,rbp
    0x277da63: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x277da68: jmp    277dac3
    0x277da6a: nop    WORD PTR [rax+rax*1+0x0]
    0x277da70: cmp    eax,0xffffffff
    0x277da73: je     277dad0
    0x277da75: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x277da7a: mov    esi,DWORD PTR [r13+0x8]
    0x277da7e: mov    rdi,rax
    0x277da81: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x277da86: mov    rbp,rax
    0x277da89: test   rbp,rbp
    0x277da8c: je     277dad0
    0x277da8e: mov    rdi,rbp
    0x277da91: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x277da96: test   rax,rax
    0x277da99: je     277dad0
    0x277da9b: mov    rdi,rbp
    0x277da9e: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x277daa3: lea    rbp,[rsp+0x68]
    0x277daa8: mov    rdi,rbp
    0x277daab: mov    rsi,rax
    0x277daae: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277dab3: lea    rdi,[rsp+0xe8]
    0x277dabb: mov    rsi,rbp
    0x277dabe: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x277dac3: mov    rdi,rbp
    0x277dac6: call   1e2f960 <Localization::String::~String()@plt>
    0x277dacb: nop    DWORD PTR [rax+rax*1+0x0]
    0x277dad0: lea    r15,[rsp+0xe8]
    0x277dad8: mov    rdi,r15
    0x277dadb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277dae0: lea    rbx,[rsp+0x68]
    0x277dae5: mov    rdi,rbx
    0x277dae8: mov    rsi,rax
    0x277daeb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277daf0: mov    QWORD PTR [rsp+0x18],r13
    0x277daf5: mov    r13,r14
    0x277daf8: mov    rdi,rsp
    0x277dafb: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277db00: movss  DWORD PTR [rsp+0xc],xmm0
    0x277db06: mov    rdi,rbx
    0x277db09: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277db0e: lea    r12,[rsp+0x40]
    0x277db13: lea    r14,[rsp+0x50]
    0x277db18: mov    rdi,r14
    0x277db1b: mov    rsi,r12
    0x277db1e: mov    rdx,rax
    0x277db21: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277db26: mov    rdi,r14
    0x277db29: movss  xmm0,DWORD PTR [rsp+0xc]
    0x277db2f: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277db34: mov    rdi,r14
    0x277db37: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277db3c: lea    rdi,[rsp+0x30]
    0x277db41: mov    rsi,r12
    0x277db44: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277db49: lea    rdi,[rsp+0x20]
    0x277db4e: mov    ebp,DWORD PTR [rsp+0x8]
    0x277db52: mov    esi,ebp
    0x277db54: lea    rbx,[rsp+0x30]
    0x277db59: mov    rdx,rbx
    0x277db5c: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277db61: add    ebp,0x1
    0x277db64: mov    DWORD PTR [rsp+0x8],ebp
    0x277db68: mov    rdi,rbx
    0x277db6b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277db70: mov    esi,0x1
    0x277db75: mov    r14,r13
    0x277db78: mov    rdi,r14
    0x277db7b: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277db80: lea    rdi,[rsp+0x68]
    0x277db85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277db8a: mov    rdi,r15
    0x277db8d: call   1e2f960 <Localization::String::~String()@plt>
    0x277db92: mov    rdi,r12
    0x277db95: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277db9a: mov    r13,QWORD PTR [rsp+0x18]
    0x277db9f: add    r13,0xc
    0x277dba3: cmp    QWORD PTR [rsp+0x10],r13
    0x277dba8: mov    rdi,rsp
    0x277dbab: jne    277d9c8
    0x277dbb1: lea    rdi,[rsp+0x20]
    0x277dbb6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277dbbb: mov    eax,0x1
    0x277dbc0: add    rsp,0x168
    0x277dbc7: pop    rbx
    0x277dbc8: pop    r12
    0x277dbca: pop    r13
    0x277dbcc: pop    r14
    0x277dbce: pop    r15
    0x277dbd0: pop    rbp
    0x277dbd1: ret
    0x277dbd2: jmp    277dbd4
    0x277dbd4: mov    rbx,rax
    0x277dbd7: lea    rdi,[rsp+0x68]
    0x277dbdc: call   1e2f960 <Localization::String::~String()@plt>
    0x277dbe1: jmp    277dc36
    0x277dbe3: mov    rbx,rax
    0x277dbe6: jmp    277dc36
    0x277dbe8: mov    rbx,rax
    0x277dbeb: jmp    277dc36
    0x277dbed: mov    rbx,rax
    0x277dbf0: jmp    277dc36
    0x277dbf2: mov    rbx,rax
    0x277dbf5: jmp    277dc36
    0x277dbf7: mov    rbx,rax
    0x277dbfa: lea    rdi,[rsp+0x30]
    0x277dbff: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277dc04: jmp    277dc2c
    0x277dc06: mov    rbx,rax
    0x277dc09: lea    rdi,[rsp+0x50]
    0x277dc0e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277dc13: jmp    277dc2c
    0x277dc15: mov    rbx,rax
    0x277dc18: jmp    277dc43
    0x277dc1a: mov    rbx,rax
    0x277dc1d: jmp    277dc4d
    0x277dc1f: mov    rbx,rax
    0x277dc22: jmp    277dc36
    0x277dc24: mov    rbx,rax
    0x277dc27: jmp    277dc4d
    0x277dc29: mov    rbx,rax
    0x277dc2c: lea    rdi,[rsp+0x68]
    0x277dc31: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277dc36: lea    rdi,[rsp+0xe8]
    0x277dc3e: call   1e2f960 <Localization::String::~String()@plt>
    0x277dc43: lea    rdi,[rsp+0x40]
    0x277dc48: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277dc4d: lea    rdi,[rsp+0x20]
    0x277dc52: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277dc57: mov    rdi,rbx
    0x277dc5a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277d930";
}
// XP2 pending 0x277e850
int32 GameCore::Cache::Lua::ICityPower::lGetMissingPower(lua_State * L) {
    /* XP2 assembly
    0x277e850: mov    rsi,QWORD PTR [rip+0x1387dc1]        # 3b06618 <GameCore::Cache::City::Power::GetMissingPower() const+0x1387988>
    0x277e857: xor    edx,edx
    0x277e859: jmp    1f69500 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Power::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277e850";
}
// XP2 pending 0x277dc60
int32 GameCore::Cache::Lua::ICityPower::lGetGeneratedPowerSources(lua_State * L) {
    /* XP2 assembly
    0x277dc60: push   rbp
    0x277dc61: push   r15
    0x277dc63: push   r14
    0x277dc65: push   r13
    0x277dc67: push   r12
    0x277dc69: push   rbx
    0x277dc6a: sub    rsp,0xf8
    0x277dc71: mov    r13,rdi
    0x277dc74: mov    r15d,0x1
    0x277dc7a: mov    esi,0x1
    0x277dc7f: mov    edx,0x1
    0x277dc84: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277dc89: mov    rbx,rax
    0x277dc8c: mov    rdi,rbx
    0x277dc8f: call   1e3aee0 <GameCore::Cache::City::Power::GetGeneratedPowerSources() const@plt>
    0x277dc94: mov    rdi,rax
    0x277dc97: call   1f4ccd0 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::size() const@plt>
    0x277dc9c: xor    edx,edx
    0x277dc9e: mov    rdi,r13
    0x277dca1: mov    esi,eax
    0x277dca3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277dca8: lea    rdi,[rsp+0x30]
    0x277dcad: mov    edx,0xffffffff
    0x277dcb2: mov    rsi,r13
    0x277dcb5: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277dcba: mov    QWORD PTR [rsp+0x20],rbx
    0x277dcbf: mov    rdi,rbx
    0x277dcc2: call   1e3aee0 <GameCore::Cache::City::Power::GetGeneratedPowerSources() const@plt>
    0x277dcc7: mov    rbx,rax
    0x277dcca: mov    rdi,rbx
    0x277dccd: call   1f93f40 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::begin() const@plt>
    0x277dcd2: mov    r12,rax
    0x277dcd5: mov    rdi,rbx
    0x277dcd8: call   1e52100 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::end() const@plt>
    0x277dcdd: mov    r14,rax
    0x277dce0: cmp    r12,r14
    0x277dce3: je     277deb4
    0x277dce9: mov    rbx,rsp
    0x277dcec: lea    rbp,[rsp+0x50]
    0x277dcf1: mov    QWORD PTR [rsp+0x18],r14
    0x277dcf6: mov    QWORD PTR [rsp+0x8],r13
    0x277dcfb: mov    rdi,rbx
    0x277dcfe: mov    rsi,r12
    0x277dd01: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277dd06: xor    esi,esi
    0x277dd08: mov    edx,0x1
    0x277dd0d: mov    rdi,r13
    0x277dd10: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277dd15: mov    edx,0xffffffff
    0x277dd1a: mov    rdi,rbp
    0x277dd1d: mov    rsi,r13
    0x277dd20: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277dd25: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x277dd2a: mov    esi,DWORD PTR [r12+0x4]
    0x277dd2f: mov    rdi,rax
    0x277dd32: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x277dd37: mov    r13,rax
    0x277dd3a: test   r13,r13
    0x277dd3d: je     277de9a
    0x277dd43: mov    DWORD PTR [rsp+0x4],r15d
    0x277dd48: lea    rdi,[r12+0x10]
    0x277dd4d: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x277dd52: mov    r14,rax
    0x277dd55: test   r14,r14
    0x277dd58: je     277de8d
    0x277dd5e: lea    rdi,[rsp+0x78]
    0x277dd63: lea    rsi,[rip+0x78e0f9]        # 2f0be63 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x273>
    0x277dd6a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277dd6f: mov    rdi,QWORD PTR [rsp+0x20]
    0x277dd74: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277dd79: mov    rcx,rax
    0x277dd7c: lea    rax,[rip+0x67efcf]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x277dd83: test   rcx,rcx
    0x277dd86: je     277dd9a
    0x277dd88: mov    rdi,QWORD PTR [rsp+0x20]
    0x277dd8d: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277dd92: mov    rdi,rax
    0x277dd95: call   1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    0x277dd9a: lea    rdi,[rsp+0x78]
    0x277dd9f: mov    rsi,rax
    0x277dda2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x277dda7: mov    rdi,r13
    0x277ddaa: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x277ddaf: lea    rdi,[rsp+0x78]
    0x277ddb4: mov    rsi,rax
    0x277ddb7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x277ddbc: mov    rdi,r14
    0x277ddbf: call   1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    0x277ddc4: lea    rdi,[rsp+0x78]
    0x277ddc9: mov    rsi,rax
    0x277ddcc: call   1e37630 <Localization::String& operator<< <char*>(Localization::String&, char*)@plt>
    0x277ddd1: lea    rdi,[rsp+0x78]
    0x277ddd6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277dddb: lea    rbx,[rsp+0x28]
    0x277dde0: mov    rdi,rbx
    0x277dde3: mov    rsi,rax
    0x277dde6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277ddeb: mov    rdi,rsp
    0x277ddee: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277ddf3: movss  DWORD PTR [rsp+0x14],xmm0
    0x277ddf9: mov    rdi,rbx
    0x277ddfc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277de01: mov    r14,QWORD PTR [rsp+0x18]
    0x277de06: mov    r13,QWORD PTR [rsp+0x8]
    0x277de0b: lea    rbx,[rsp+0x60]
    0x277de10: mov    rdi,rbx
    0x277de13: mov    rsi,rbp
    0x277de16: mov    rdx,rax
    0x277de19: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277de1e: mov    rdi,rbx
    0x277de21: movss  xmm0,DWORD PTR [rsp+0x14]
    0x277de27: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277de2c: mov    rdi,rbx
    0x277de2f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277de34: lea    rdi,[rsp+0x40]
    0x277de39: mov    rsi,rbp
    0x277de3c: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277de41: lea    rdi,[rsp+0x30]
    0x277de46: mov    r15d,DWORD PTR [rsp+0x4]
    0x277de4b: mov    esi,r15d
    0x277de4e: lea    rbx,[rsp+0x40]
    0x277de53: mov    rdx,rbx
    0x277de56: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277de5b: add    r15d,0x1
    0x277de5f: mov    rdi,rbx
    0x277de62: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277de67: mov    esi,0x1
    0x277de6c: mov    rdi,r13
    0x277de6f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277de74: lea    rdi,[rsp+0x28]
    0x277de79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277de7e: lea    rdi,[rsp+0x78]
    0x277de83: call   1e2f960 <Localization::String::~String()@plt>
    0x277de88: mov    rbx,rsp
    0x277de8b: jmp    277de9f
    0x277de8d: mov    r15d,DWORD PTR [rsp+0x4]
    0x277de92: mov    r14,QWORD PTR [rsp+0x18]
    0x277de97: mov    rbx,rsp
    0x277de9a: mov    r13,QWORD PTR [rsp+0x8]
    0x277de9f: mov    rdi,rbp
    0x277dea2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277dea7: add    r12,0x20
    0x277deab: cmp    r12,r14
    0x277deae: jne    277dcfb
    0x277deb4: lea    rdi,[rsp+0x30]
    0x277deb9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277debe: mov    eax,0x1
    0x277dec3: add    rsp,0xf8
    0x277deca: pop    rbx
    0x277decb: pop    r12
    0x277decd: pop    r13
    0x277decf: pop    r14
    0x277ded1: pop    r15
    0x277ded3: pop    rbp
    0x277ded4: ret
    0x277ded5: mov    rbx,rax
    0x277ded8: lea    rdi,[rsp+0x40]
    0x277dedd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277dee2: jmp    277defc
    0x277dee4: mov    rbx,rax
    0x277dee7: lea    rdi,[rsp+0x60]
    0x277deec: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277def1: jmp    277defc
    0x277def3: jmp    277df19
    0x277def5: jmp    277df0a
    0x277def7: jmp    277df19
    0x277def9: mov    rbx,rax
    0x277defc: lea    rdi,[rsp+0x28]
    0x277df01: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277df06: jmp    277df0d
    0x277df08: jmp    277df28
    0x277df0a: mov    rbx,rax
    0x277df0d: lea    rdi,[rsp+0x78]
    0x277df12: call   1e2f960 <Localization::String::~String()@plt>
    0x277df17: jmp    277df1c
    0x277df19: mov    rbx,rax
    0x277df1c: lea    rdi,[rsp+0x50]
    0x277df21: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277df26: jmp    277df2b
    0x277df28: mov    rbx,rax
    0x277df2b: lea    rdi,[rsp+0x30]
    0x277df30: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277df35: mov    rdi,rbx
    0x277df38: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277dc60";
}
// XP2 pending 0x277e860
int32 GameCore::Cache::Lua::ICityPower::lIsFullyPowered(lua_State * L) {
    /* XP2 assembly
    0x277e860: mov    rsi,QWORD PTR [rip+0x1399999]        # 3b18200 <GameCore::Cache::City::Power::IsFullyPowered() const+0x13994b0>
    0x277e867: xor    edx,edx
    0x277e869: jmp    1fb3fe0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Power::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277e860";
}
// XP2 pending 0x277e870
int32 GameCore::Cache::Lua::ICityPower::lIsFullyPoweredByActiveProject(lua_State * L) {
    /* XP2 assembly
    0x277e870: mov    rsi,QWORD PTR [rip+0x139ba31]        # 3b1a2a8 <GameCore::Cache::City::Power::IsFullyPoweredByActiveProject() const+0x139b938>
    0x277e877: xor    edx,edx
    0x277e879: jmp    1fb3fe0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Power::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277e870";
}
// XP2 pending 0x277df40
int32 GameCore::Cache::Lua::ICityPower::lGetPlotsProvidingPower(lua_State * L) {
    /* XP2 assembly
    0x277df40: push   rbp
    0x277df41: push   r15
    0x277df43: push   r14
    0x277df45: push   r13
    0x277df47: push   r12
    0x277df49: push   rbx
    0x277df4a: sub    rsp,0x1a8
    0x277df51: mov    rbx,rdi
    0x277df54: mov    esi,0x1
    0x277df59: mov    edx,0x1
    0x277df5e: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277df63: mov    r15,rax
    0x277df66: lea    rdi,[rsp+0x118]
    0x277df6e: call   1ea65b0 <eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5ul, true, eastl::allocator>::fixed_vector()@plt>
    0x277df73: lea    rdi,[rsp+0xd0]
    0x277df7b: call   1e168f0 <eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1ul, true, eastl::allocator>::fixed_vector()@plt>
    0x277df80: lea    rsi,[rsp+0x118]
    0x277df88: mov    rdi,r15
    0x277df8b: call   1e53640 <GameCore::Cache::City::Power::CountFreePowerByPlots(eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5ul, true, eastl::allocator>&) const@plt>
    0x277df90: mov    ebp,eax
    0x277df92: lea    rsi,[rsp+0xd0]
    0x277df9a: mov    rdi,r15
    0x277df9d: call   1f93440 <GameCore::Cache::City::Power::CountGeneratedPowerByPlots(eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1ul, true, eastl::allocator>&) const@plt>
    0x277dfa2: add    eax,ebp
    0x277dfa4: xor    esi,esi
    0x277dfa6: mov    rdi,rbx
    0x277dfa9: mov    edx,eax
    0x277dfab: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277dfb0: lea    rdi,[rsp+0x38]
    0x277dfb5: mov    edx,0xffffffff
    0x277dfba: mov    rsi,rbx
    0x277dfbd: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277dfc2: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x277dfc7: mov    QWORD PTR [rsp+0x18],rax
    0x277dfcc: lea    rbp,[rsp+0x118]
    0x277dfd4: mov    rdi,rbp
    0x277dfd7: call   1ef54b0 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x277dfdc: mov    rbx,rax
    0x277dfdf: mov    rdi,rbp
    0x277dfe2: call   1e2d510 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x277dfe7: mov    r12,rax
    0x277dfea: cmp    rbx,r12
    0x277dfed: je     277e15b
    0x277dff3: mov    DWORD PTR [rsp+0x14],0x0
    0x277dffb: lea    r13,[rsp+0x50]
    0x277e000: lea    rbp,[rbx+0xc]
    0x277e004: mov    rdi,rbp
    0x277e007: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x277e00c: test   al,al
    0x277e00e: je     277e143
    0x277e014: xor    esi,esi
    0x277e016: mov    rdi,r13
    0x277e019: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277e01e: mov    rdi,rbx
    0x277e021: mov    rsi,r13
    0x277e024: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277e029: test   al,al
    0x277e02b: je     277e143
    0x277e031: mov    rdi,QWORD PTR [rsp+0x18]
    0x277e036: mov    rsi,rbp
    0x277e039: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x277e03e: mov    r14d,eax
    0x277e041: lea    rdi,[rsp+0x8]
    0x277e046: mov    rsi,rbx
    0x277e049: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277e04e: test   BYTE PTR [rsp+0x14],0x1
    0x277e053: jne    277e100
    0x277e059: mov    rdi,r15
    0x277e05c: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e061: test   rax,rax
    0x277e064: je     277e100
    0x277e06a: mov    rdi,r15
    0x277e06d: call   1fb9388 <GameCore::Cache::City::Power::IsFullyPoweredByActiveProject() const@plt>
    0x277e072: test   al,al
    0x277e074: je     277e100
    0x277e07a: mov    rdi,r15
    0x277e07d: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e082: lea    rdi,[rsp+0x48]
    0x277e087: mov    rsi,rax
    0x277e08a: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x277e08f: lea    rdi,[rsp+0x48]
    0x277e094: mov    rsi,rbp
    0x277e097: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x277e09c: test   al,al
    0x277e09e: je     277e100
    0x277e0a0: lea    rdi,[rsp+0x30]
    0x277e0a5: mov    rsi,r15
    0x277e0a8: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277e0ad: xor    esi,esi
    0x277e0af: lea    rdi,[rsp+0x28]
    0x277e0b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277e0b9: lea    rdi,[rsp+0x30]
    0x277e0be: lea    rsi,[rsp+0x28]
    0x277e0c3: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277e0c8: test   al,al
    0x277e0ca: je     277e0d9
    0x277e0cc: mov    rdi,r13
    0x277e0cf: mov    rsi,r15
    0x277e0d2: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277e0d7: jmp    277e0e3
    0x277e0d9: xor    esi,esi
    0x277e0db: mov    rdi,r13
    0x277e0de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277e0e3: lea    rdi,[rsp+0x8]
    0x277e0e8: mov    rsi,r13
    0x277e0eb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x277e0f0: mov    al,0x1
    0x277e0f2: mov    DWORD PTR [rsp+0x14],eax
    0x277e0f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x277e100: mov    rdi,r13
    0x277e103: lea    rsi,[rip+0x78dd7a]        # 2f0be84 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x294>
    0x277e10a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277e10f: lea    rdi,[rsp+0x8]
    0x277e114: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x277e119: mov    rdi,r13
    0x277e11c: mov    esi,eax
    0x277e11e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x277e123: mov    rdi,r13
    0x277e126: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277e12b: lea    rdi,[rsp+0x38]
    0x277e130: mov    esi,r14d
    0x277e133: mov    rdx,rax
    0x277e136: call   1e75040 <void Lua::Table::SetField<char const*>(int, char const*)@plt>
    0x277e13b: mov    rdi,r13
    0x277e13e: call   1e2f960 <Localization::String::~String()@plt>
    0x277e143: add    rbx,0x14
    0x277e147: cmp    r12,rbx
    0x277e14a: jne    277e000
    0x277e150: test   BYTE PTR [rsp+0x14],0x1
    0x277e155: jne    277e233
    0x277e15b: mov    rdi,r15
    0x277e15e: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e163: test   rax,rax
    0x277e166: je     277e233
    0x277e16c: mov    rdi,r15
    0x277e16f: call   1fb9388 <GameCore::Cache::City::Power::IsFullyPoweredByActiveProject() const@plt>
    0x277e174: test   al,al
    0x277e176: je     277e233
    0x277e17c: mov    rdi,r15
    0x277e17f: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e184: lea    rdi,[rsp+0x50]
    0x277e189: mov    rsi,rax
    0x277e18c: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x277e191: lea    rsi,[rsp+0x50]
    0x277e196: mov    rdi,QWORD PTR [rsp+0x18]
    0x277e19b: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x277e1a0: mov    ebx,eax
    0x277e1a2: lea    rdi,[rsp+0x20]
    0x277e1a7: mov    rsi,r15
    0x277e1aa: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277e1af: lea    rdi,[rsp+0x50]
    0x277e1b4: xor    esi,esi
    0x277e1b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277e1bb: lea    rdi,[rsp+0x20]
    0x277e1c0: lea    rsi,[rsp+0x50]
    0x277e1c5: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277e1ca: test   al,al
    0x277e1cc: je     277e1dd
    0x277e1ce: lea    rdi,[rsp+0x8]
    0x277e1d3: mov    rsi,r15
    0x277e1d6: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277e1db: jmp    277e1e9
    0x277e1dd: lea    rdi,[rsp+0x8]
    0x277e1e2: xor    esi,esi
    0x277e1e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277e1e9: lea    rsi,[rip+0x78dc94]        # 2f0be84 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x294>
    0x277e1f0: lea    rdi,[rsp+0x50]
    0x277e1f5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277e1fa: lea    rdi,[rsp+0x8]
    0x277e1ff: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x277e204: lea    rdi,[rsp+0x50]
    0x277e209: mov    esi,eax
    0x277e20b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x277e210: lea    rdi,[rsp+0x50]
    0x277e215: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277e21a: lea    rdi,[rsp+0x38]
    0x277e21f: mov    esi,ebx
    0x277e221: mov    rdx,rax
    0x277e224: call   1e75040 <void Lua::Table::SetField<char const*>(int, char const*)@plt>
    0x277e229: lea    rdi,[rsp+0x50]
    0x277e22e: call   1e2f960 <Localization::String::~String()@plt>
    0x277e233: lea    rbp,[rsp+0xd0]
    0x277e23b: mov    rdi,rbp
    0x277e23e: call   1f748a0 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x277e243: mov    rbx,rax
    0x277e246: mov    rdi,rbp
    0x277e249: call   1e6b810 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x277e24e: mov    r12,rax
    0x277e251: cmp    rbx,r12
    0x277e254: je     277e37d
    0x277e25a: lea    r15,[rsp+0x50]
    0x277e25f: lea    r13,[rsp+0x8]
    0x277e264: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x277e270: lea    rbp,[rbx+0x18]
    0x277e274: mov    rdi,rbp
    0x277e277: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x277e27c: test   al,al
    0x277e27e: je     277e370
    0x277e284: xor    esi,esi
    0x277e286: mov    rdi,r15
    0x277e289: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277e28e: mov    rdi,rbx
    0x277e291: mov    rsi,r15
    0x277e294: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x277e299: test   al,al
    0x277e29b: je     277e370
    0x277e2a1: mov    rdi,QWORD PTR [rsp+0x18]
    0x277e2a6: mov    rsi,rbp
    0x277e2a9: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x277e2ae: mov    r14d,eax
    0x277e2b1: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x277e2b6: mov    esi,DWORD PTR [rbx+0x4]
    0x277e2b9: mov    rdi,rax
    0x277e2bc: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x277e2c1: mov    rbp,rax
    0x277e2c4: test   rbp,rbp
    0x277e2c7: je     277e370
    0x277e2cd: mov    rdi,r13
    0x277e2d0: lea    rsi,[rip+0x7719c9]        # 2eefca0 <typeinfo name for GameCore::Game::Economic::Manager+0x180>
    0x277e2d7: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277e2dc: mov    rdi,rbp
    0x277e2df: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x277e2e4: mov    rdi,r13
    0x277e2e7: mov    rsi,rax
    0x277e2ea: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x277e2ef: mov    rdi,r13
    0x277e2f2: lea    rsi,[rip+0x789afb]        # 2f07df4 <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x34>
    0x277e2f9: call   1f065e0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::AppendLiteral<2ul>(char const (&) [2ul])@plt>
    0x277e2fe: mov    rdi,r15
    0x277e301: lea    rsi,[rip+0x78db9a]        # 2f0bea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>+0x2b2>
    0x277e308: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277e30d: lea    rdi,[rbx+0x8]
    0x277e311: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x277e316: mov    rdi,r15
    0x277e319: mov    esi,eax
    0x277e31b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x277e320: mov    rdi,r13
    0x277e323: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277e328: mov    rdi,r15
    0x277e32b: mov    rsi,rax
    0x277e32e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x277e333: mov    rdi,rbx
    0x277e336: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x277e33b: mov    rdi,r15
    0x277e33e: mov    esi,eax
    0x277e340: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x277e345: mov    rdi,r15
    0x277e348: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277e34d: lea    rdi,[rsp+0x38]
    0x277e352: mov    esi,r14d
    0x277e355: mov    rdx,rax
    0x277e358: call   1e75040 <void Lua::Table::SetField<char const*>(int, char const*)@plt>
    0x277e35d: mov    rdi,r15
    0x277e360: call   1e2f960 <Localization::String::~String()@plt>
    0x277e365: mov    rdi,r13
    0x277e368: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277e36d: nop    DWORD PTR [rax]
    0x277e370: add    rbx,0x20
    0x277e374: cmp    r12,rbx
    0x277e377: jne    277e270
    0x277e37d: lea    rdi,[rsp+0x38]
    0x277e382: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277e387: lea    rdi,[rsp+0xd0]
    0x277e38f: call   1fa5820 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x277e394: lea    rdi,[rsp+0x118]
    0x277e39c: call   1e27d60 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x277e3a1: mov    eax,0x1
    0x277e3a6: add    rsp,0x1a8
    0x277e3ad: pop    rbx
    0x277e3ae: pop    r12
    0x277e3b0: pop    r13
    0x277e3b2: pop    r14
    0x277e3b4: pop    r15
    0x277e3b6: pop    rbp
    0x277e3b7: ret
    0x277e3b8: mov    rbx,rax
    0x277e3bb: jmp    277e44a
    0x277e3c0: mov    rbx,rax
    0x277e3c3: jmp    277e44a
    0x277e3c8: mov    rbx,rax
    0x277e3cb: jmp    277e44a
    0x277e3cd: mov    rbx,rax
    0x277e3d0: jmp    277e44a
    0x277e3d2: jmp    277e43d
    0x277e3d4: mov    rbx,rax
    0x277e3d7: jmp    277e44a
    0x277e3d9: mov    rbx,rax
    0x277e3dc: jmp    277e454
    0x277e3de: mov    rbx,rax
    0x277e3e1: jmp    277e461
    0x277e3e3: mov    rbx,rax
    0x277e3e6: jmp    277e454
    0x277e3e8: mov    rbx,rax
    0x277e3eb: jmp    277e44a
    0x277e3ed: mov    rbx,rax
    0x277e3f0: jmp    277e44a
    0x277e3f2: mov    rbx,rax
    0x277e3f5: jmp    277e42c
    0x277e3f7: mov    rbx,rax
    0x277e3fa: jmp    277e44a
    0x277e3fc: mov    rbx,rax
    0x277e3ff: jmp    277e44a
    0x277e401: mov    rbx,rax
    0x277e404: jmp    277e42c
    0x277e406: mov    rbx,rax
    0x277e409: jmp    277e44a
    0x277e40b: mov    rbx,rax
    0x277e40e: jmp    277e44a
    0x277e410: mov    rbx,rax
    0x277e413: jmp    277e44a
    0x277e415: mov    rbx,rax
    0x277e418: jmp    277e44a
    0x277e41a: mov    rbx,rax
    0x277e41d: jmp    277e44a
    0x277e41f: mov    rbx,rax
    0x277e422: lea    rdi,[rsp+0x50]
    0x277e427: call   1e2f960 <Localization::String::~String()@plt>
    0x277e42c: lea    rdi,[rsp+0x8]
    0x277e431: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277e436: jmp    277e44a
    0x277e438: mov    rbx,rax
    0x277e43b: jmp    277e44a
    0x277e43d: mov    rbx,rax
    0x277e440: lea    rdi,[rsp+0x50]
    0x277e445: call   1e2f960 <Localization::String::~String()@plt>
    0x277e44a: lea    rdi,[rsp+0x38]
    0x277e44f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277e454: lea    rdi,[rsp+0xd0]
    0x277e45c: call   1fa5820 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x277e461: lea    rdi,[rsp+0x118]
    0x277e469: call   1e27d60 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x277e46e: mov    rdi,rbx
    0x277e471: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277df40";
}
// XP2 pending 0x277e480
int32 GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State * L) {
    /* XP2 assembly
    0x277e480: push   rbp
    0x277e481: push   r15
    0x277e483: push   r14
    0x277e485: push   r13
    0x277e487: push   r12
    0x277e489: push   rbx
    0x277e48a: sub    rsp,0x58
    0x277e48e: mov    rbx,rdi
    0x277e491: mov    esi,0x1
    0x277e496: mov    edx,0x1
    0x277e49b: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277e4a0: mov    r15,rax
    0x277e4a3: xor    esi,esi
    0x277e4a5: xor    edx,edx
    0x277e4a7: mov    rdi,rbx
    0x277e4aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277e4af: lea    rdi,[rsp+0x10]
    0x277e4b4: mov    edx,0xffffffff
    0x277e4b9: mov    rsi,rbx
    0x277e4bc: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277e4c1: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x277e4c6: mov    QWORD PTR [rsp+0x8],rax
    0x277e4cb: test   r15,r15
    0x277e4ce: je     277e65d
    0x277e4d4: mov    rdi,r15
    0x277e4d7: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e4dc: test   rax,rax
    0x277e4df: je     277e65d
    0x277e4e5: call   1f20d10 <GameCore::Definitions::GetBuilding_XP2Definitions()@plt>
    0x277e4ea: mov    rbx,rax
    0x277e4ed: mov    rdi,rbx
    0x277e4f0: call   1f27d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::begin() const@plt>
    0x277e4f5: mov    r14,rax
    0x277e4f8: mov    rdi,rbx
    0x277e4fb: call   1e58130 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::end() const@plt>
    0x277e500: mov    r12,rax
    0x277e503: cmp    r14,r12
    0x277e506: je     277e65d
    0x277e50c: nop    DWORD PTR [rax+0x0]
    0x277e510: mov    rbp,QWORD PTR [r14]
    0x277e513: test   rbp,rbp
    0x277e516: je     277e650
    0x277e51c: mov    rdi,rbp
    0x277e51f: call   1ef56d0 <GameCore::Definition::Building_XP2::GetResourceTypeConvertedToPowerReference() const@plt>
    0x277e524: test   rax,rax
    0x277e527: je     277e650
    0x277e52d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x277e532: mov    rbx,rax
    0x277e535: mov    rdi,rbp
    0x277e538: call   1f40780 <GameCore::Definition::Building_XP2::GetBuildingTypeHash() const@plt>
    0x277e53d: mov    rdi,rbx
    0x277e540: mov    esi,eax
    0x277e542: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x277e547: mov    rbp,rax
    0x277e54a: test   rbp,rbp
    0x277e54d: je     277e650
    0x277e553: mov    rdi,rbp
    0x277e556: call   1ee18d0 <GameCore::Definition::Building::GetRegionalRange() const@plt>
    0x277e55b: test   eax,eax
    0x277e55d: jle    277e650
    0x277e563: mov    rdi,rbp
    0x277e566: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x277e56b: mov    r13d,eax
    0x277e56e: mov    rdi,r15
    0x277e571: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e576: mov    rdi,rax
    0x277e579: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x277e57e: mov    rdi,rax
    0x277e581: mov    esi,r13d
    0x277e584: call   1fb9260 <GameCore::Cache::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x277e589: test   al,al
    0x277e58b: je     277e650
    0x277e591: mov    rdi,r15
    0x277e594: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e599: mov    rdi,rax
    0x277e59c: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x277e5a1: mov    rdi,rax
    0x277e5a4: mov    esi,r13d
    0x277e5a7: call   1eb8ca0 <GameCore::Cache::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x277e5ac: test   al,al
    0x277e5ae: jne    277e650
    0x277e5b4: mov    rdi,r15
    0x277e5b7: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e5bc: mov    rdi,rax
    0x277e5bf: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x277e5c4: mov    rdi,rax
    0x277e5c7: mov    esi,r13d
    0x277e5ca: call   1e10230 <GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x277e5cf: mov    r13d,eax
    0x277e5d2: mov    rdi,rbp
    0x277e5d5: call   1ee18d0 <GameCore::Definition::Building::GetRegionalRange() const@plt>
    0x277e5da: mov    ebp,eax
    0x277e5dc: mov    rdi,r15
    0x277e5df: call   1f13ed0 <GameCore::Cache::City::Power::GetCity() const@plt>
    0x277e5e4: mov    rdi,rax
    0x277e5e7: call   1e199e0 <GameCore::Cache::City::Instance::GetDistricts() const@plt>
    0x277e5ec: mov    rdi,rax
    0x277e5ef: mov    esi,r13d
    0x277e5f2: call   1e8a3d0 <GameCore::Cache::City::Districts::GetDistrictAt(int) const@plt>
    0x277e5f7: test   rax,rax
    0x277e5fa: je     277e650
    0x277e5fc: mov    rdi,rax
    0x277e5ff: call   1fb88b0 <GameCore::Cache::District::Instance::GetExtraRegionalRange() const@plt>
    0x277e604: mov    ebx,eax
    0x277e606: add    ebx,ebp
    0x277e608: jle    277e650
    0x277e60a: mov    rdi,QWORD PTR [rsp+0x8]
    0x277e60f: mov    rax,QWORD PTR [rdi]
    0x277e612: mov    esi,r13d
    0x277e615: call   QWORD PTR [rax+0x48]
    0x277e618: mov    rbp,rax
    0x277e61b: test   rbp,rbp
    0x277e61e: je     277e650
    0x277e620: lea    r13,[rsp+0x20]
    0x277e625: mov    rdi,r13
    0x277e628: lea    rsi,[rsp+0x10]
    0x277e62d: call   277e6c0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0, void>(GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0)>
    0x277e632: mov    rdi,QWORD PTR [rsp+0x8]
    0x277e637: mov    rsi,rbp
    0x277e63a: mov    edx,ebx
    0x277e63c: mov    rcx,r13
    0x277e63f: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x277e644: mov    rdi,r13
    0x277e647: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x277e64c: nop    DWORD PTR [rax+0x0]
    0x277e650: add    r14,0x8
    0x277e654: cmp    r12,r14
    0x277e657: jne    277e510
    0x277e65d: lea    rdi,[rsp+0x10]
    0x277e662: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277e667: mov    eax,0x1
    0x277e66c: add    rsp,0x58
    0x277e670: pop    rbx
    0x277e671: pop    r12
    0x277e673: pop    r13
    0x277e675: pop    r14
    0x277e677: pop    r15
    0x277e679: pop    rbp
    0x277e67a: ret
    0x277e67b: jmp    277e696
    0x277e67d: jmp    277e696
    0x277e67f: mov    rbx,rax
    0x277e682: lea    rdi,[rsp+0x20]
    0x277e687: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x277e68c: jmp    277e699
    0x277e68e: jmp    277e696
    0x277e690: jmp    277e696
    0x277e692: jmp    277e696
    0x277e694: jmp    277e696
    0x277e696: mov    rbx,rax
    0x277e699: lea    rdi,[rsp+0x10]
    0x277e69e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277e6a3: mov    rdi,rbx
    0x277e6a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277e480";
}
#endif // XP2 scaffold
