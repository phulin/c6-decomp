
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IMap
// XP2 pending 0x280ebf0
GameCore::Cache::Lua::XP1::IMap::IMap() {
    /* XP2 assembly
    0x280ebf0: push   rbx
    0x280ebf1: mov    rbx,rdi
    0x280ebf4: call   1ee50b0 <GameCore::Cache::Lua::IMap::IMap()@plt>
    0x280ebf9: mov    rax,QWORD PTR [rip+0x130a8a8]        # 3b194a8 <vtable for GameCore::Cache::Lua::XP1::IMap+0x60ab8>
    0x280ec00: add    rax,0x10
    0x280ec04: mov    QWORD PTR [rbx],rax
    0x280ec07: pop    rbx
    0x280ec08: ret
    */
    throw "TODO: reconstruct 0x280ebf0";
}
// XP2 pending 0x280e970
void GameCore::Cache::Lua::XP1::IMap::Register(lua_State * L) {
    /* XP2 assembly
    0x280e970: push   r15
    0x280e972: push   r14
    0x280e974: push   rbx
    0x280e975: mov    r14,rdi
    0x280e978: mov    r15,QWORD PTR [rip+0x1311991]        # 3b20310 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::ms_pkInitializer-0xe2890>
    0x280e97f: cmp    QWORD PTR [r15],0x0
    0x280e983: jne    280e9cd
    0x280e985: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280e98a: lea    rdx,[rip+0x7078e9]        # 2f1627a <typeinfo name for GameCore::Cache::Lua::XP1::IGameDiplomacy+0x2a>
    0x280e991: mov    edi,0x8
    0x280e996: mov    ecx,0x18
    0x280e99b: mov    r8d,0x33
    0x280e9a1: xor    r9d,r9d
    0x280e9a4: mov    esi,eax
    0x280e9a6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280e9ab: mov    rbx,rax
    0x280e9ae: mov    QWORD PTR [rbx],0x0
    0x280e9b5: mov    rdi,rbx
    0x280e9b8: call   1f81bc0 <GameCore::Cache::Lua::XP1::IMap::IMap()@plt>
    0x280e9bd: mov    rdi,QWORD PTR [r15]
    0x280e9c0: mov    QWORD PTR [r15],rbx
    0x280e9c3: test   rdi,rdi
    0x280e9c6: je     280e9cd
    0x280e9c8: call   1e79f60 <operator delete(void*)@plt>
    0x280e9cd: mov    rdi,r14
    0x280e9d0: pop    rbx
    0x280e9d1: pop    r14
    0x280e9d3: pop    r15
    0x280e9d5: jmp    1f63410 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280e970";
}
// XP2 pending 0x280e9e0
void GameCore::Cache::Lua::XP1::IMap::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x280e9e0: push   rbx
    0x280e9e1: mov    rbx,rsi
    0x280e9e4: call   1fa46e0 <GameCore::Cache::Lua::IMap::RegisterMembers(lua_State*)@plt>
    0x280e9e9: mov    rsi,QWORD PTR [rip+0x1301130]        # 3b0fb20 <GameCore::Cache::Lua::XP1::IMap::lGetContinentPlotsLoyalty(lua_State*)+0x1301120>
    0x280e9f0: lea    rdx,[rip+0x7078d7]        # 2f162ce <typeinfo name for GameCore::Cache::Lua::XP1::IGameDiplomacy+0x7e>
    0x280e9f7: mov    rdi,rbx
    0x280e9fa: pop    rbx
    0x280e9fb: jmp    1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x280e9e0";
}
// XP2 pending 0x280ea00
int32 GameCore::Cache::Lua::XP1::IMap::lGetContinentPlotsLoyalty(lua_State * L) {
    /* XP2 assembly
    0x280ea00: push   rbp
    0x280ea01: push   r15
    0x280ea03: push   r14
    0x280ea05: push   r13
    0x280ea07: push   r12
    0x280ea09: push   rbx
    0x280ea0a: sub    rsp,0x48
    0x280ea0e: mov    rax,rdi
    0x280ea11: lea    rdi,[rsp+0x10]
    0x280ea16: xor    edx,edx
    0x280ea18: xor    ecx,ecx
    0x280ea1a: mov    rsi,rax
    0x280ea1d: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x280ea22: call   1f4e460 <GameCore::Cache::Context::GetLocalPlayer()@plt>
    0x280ea27: mov    ebx,eax
    0x280ea29: test   ebx,ebx
    0x280ea2b: js     280eb7f
    0x280ea31: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x280ea36: mov    rdi,rax
    0x280ea39: mov    esi,ebx
    0x280ea3b: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x280ea40: mov    QWORD PTR [rsp+0x8],rax
    0x280ea45: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x280ea4a: mov    rdi,rax
    0x280ea4d: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x280ea52: mov    DWORD PTR [rsp+0x4],eax
    0x280ea56: test   eax,eax
    0x280ea58: jle    280eb7f
    0x280ea5e: xor    r14d,r14d
    0x280ea61: lea    r15,[rsp+0x28]
    0x280ea66: cs nop WORD PTR [rax+rax*1+0x0]
    0x280ea70: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x280ea75: mov    rdi,rax
    0x280ea78: mov    esi,r14d
    0x280ea7b: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x280ea80: mov    r13,rax
    0x280ea83: mov    rdi,r13
    0x280ea86: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x280ea8b: mov    r12d,eax
    0x280ea8e: mov    rdi,r13
    0x280ea91: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x280ea96: mov    ebp,eax
    0x280ea98: mov    rdi,r13
    0x280ea9b: call   1f03b60 <GameCore::Cache::Map::Plot::Instance::IsValidFoundLocation() const@plt>
    0x280eaa0: test   al,al
    0x280eaa2: je     280eb40
    0x280eaa8: mov    rdi,QWORD PTR [rsp+0x8]
    0x280eaad: mov    esi,r12d
    0x280eab0: mov    edx,ebp
    0x280eab2: call   1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x280eab7: test   al,al
    0x280eab9: jne    280ead2
    0x280eabb: mov    rdi,QWORD PTR [rsp+0x8]
    0x280eac0: mov    esi,r12d
    0x280eac3: mov    edx,ebp
    0x280eac5: call   1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x280eaca: test   al,al
    0x280eacc: je     280eb70
    0x280ead2: mov    r12d,ebx
    0x280ead5: mov    rbx,r15
    0x280ead8: mov    rdi,rbx
    0x280eadb: mov    rsi,r13
    0x280eade: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x280eae3: lea    rbp,[rsp+0x20]
    0x280eae8: xor    ecx,ecx
    0x280eaea: mov    rdi,rbp
    0x280eaed: mov    esi,r12d
    0x280eaf0: mov    rdx,rbx
    0x280eaf3: call   1f516a0 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(GameCore::PlayerTypes, GameCore::PlotCoord, bool)@plt>
    0x280eaf8: mov    rdi,rbp
    0x280eafb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x280eb00: mov    ebx,eax
    0x280eb02: test   ebx,ebx
    0x280eb04: jns    280eb2d
    0x280eb06: lea    rbp,[rsp+0x30]
    0x280eb0b: mov    rdi,rbp
    0x280eb0e: lea    rsi,[rsp+0x10]
    0x280eb13: mov    edx,r14d
    0x280eb16: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x280eb1b: mov    rdi,rbp
    0x280eb1e: mov    esi,ebx
    0x280eb20: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x280eb25: mov    rdi,rbp
    0x280eb28: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x280eb2d: mov    ebx,r12d
    0x280eb30: jmp    280eb70
    0x280eb32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x280eb40: mov    rdi,r13
    0x280eb43: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x280eb48: cmp    eax,ebx
    0x280eb4a: jne    280eb70
    0x280eb4c: mov    edi,ebx
    0x280eb4e: mov    esi,r12d
    0x280eb51: mov    edx,ebp
    0x280eb53: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x280eb58: cmp    eax,0x1
    0x280eb5b: je     280eaa8
    0x280eb61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x280eb70: add    r14d,0x1
    0x280eb74: cmp    r14d,DWORD PTR [rsp+0x4]
    0x280eb79: jl     280ea70
    0x280eb7f: lea    rdi,[rsp+0x10]
    0x280eb84: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x280eb89: lea    rdi,[rsp+0x10]
    0x280eb8e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x280eb93: mov    eax,0x1
    0x280eb98: add    rsp,0x48
    0x280eb9c: pop    rbx
    0x280eb9d: pop    r12
    0x280eb9f: pop    r13
    0x280eba1: pop    r14
    0x280eba3: pop    r15
    0x280eba5: pop    rbp
    0x280eba6: ret
    0x280eba7: jmp    280ebc2
    0x280eba9: jmp    280ebc2
    0x280ebab: jmp    280ebc2
    0x280ebad: mov    rbx,rax
    0x280ebb0: lea    rdi,[rsp+0x30]
    0x280ebb5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x280ebba: jmp    280ebc5
    0x280ebbc: jmp    280ebc2
    0x280ebbe: jmp    280ebc2
    0x280ebc0: jmp    280ebc2
    0x280ebc2: mov    rbx,rax
    0x280ebc5: lea    rdi,[rsp+0x10]
    0x280ebca: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x280ebcf: mov    rdi,rbx
    0x280ebd2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280ea00";
}
#endif // XP2 scaffold
