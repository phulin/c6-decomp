
#if 0 // XP2 scaffold
// GameCore::Lua::IGameHeroesManager
// XP2 pending 0x2cbe0a0
GameCore::Lua::IGameHeroesManager::IGameHeroesManager() {
    /* XP2 assembly
    0x2cbe0a0: mov    rax,QWORD PTR [rip+0xe55db9]        # 3b13e60 <vtable for GameCore::Lua::IGameHeroesManager+0x20d80>
    0x2cbe0a7: add    rax,0x10
    0x2cbe0ab: mov    QWORD PTR [rdi],rax
    0x2cbe0ae: ret
    */
    throw "TODO: reconstruct 0x2cbe0a0";
}
// XP2 pending 0x2cbdcb0
void GameCore::Lua::IGameHeroesManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2cbdcb0: push   r14
    0x2cbdcb2: push   rbx
    0x2cbdcb3: push   rax
    0x2cbdcb4: mov    r14,QWORD PTR [rip+0xe51d35]        # 3b0f9f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>::ms_pkInitializer-0xf7738>
    0x2cbdcbb: cmp    QWORD PTR [r14],0x0
    0x2cbdcbf: je     2cbdcc9
    0x2cbdcc1: add    rsp,0x8
    0x2cbdcc5: pop    rbx
    0x2cbdcc6: pop    r14
    0x2cbdcc8: ret
    0x2cbdcc9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cbdcce: lea    rdx,[rip+0x2c2375]        # 2f8004a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x7a>
    0x2cbdcd5: mov    edi,0x8
    0x2cbdcda: mov    ecx,0x20
    0x2cbdcdf: mov    r8d,0x33
    0x2cbdce5: xor    r9d,r9d
    0x2cbdce8: mov    esi,eax
    0x2cbdcea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cbdcef: mov    rbx,rax
    0x2cbdcf2: mov    QWORD PTR [rbx],0x0
    0x2cbdcf9: mov    rdi,rbx
    0x2cbdcfc: call   1e79a70 <GameCore::Lua::IGameHeroesManager::IGameHeroesManager()@plt>
    0x2cbdd01: mov    rdi,QWORD PTR [r14]
    0x2cbdd04: mov    QWORD PTR [r14],rbx
    0x2cbdd07: test   rdi,rdi
    0x2cbdd0a: je     2cbdcc1
    0x2cbdd0c: add    rsp,0x8
    0x2cbdd10: pop    rbx
    0x2cbdd11: pop    r14
    0x2cbdd13: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cbdcb0";
}
// XP2 pending 0x2cbdd30
void GameCore::Lua::IGameHeroesManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cbdd30: push   rbp
    0x2cbdd31: push   rbx
    0x2cbdd32: push   rax
    0x2cbdd33: mov    ebp,edx
    0x2cbdd35: mov    rbx,rsi
    0x2cbdd38: mov    rsi,QWORD PTR [rip+0xe4c7c1]        # 3b0a500 <GameCore::Lua::IGameHeroesManager::lSetHeroDiscovered(lua_State*)+0xe4c710>
    0x2cbdd3f: lea    rcx,[rip+0x2c235b]        # 2f800a1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0xd1>
    0x2cbdd46: xor    edx,edx
    0x2cbdd48: xor    r8d,r8d
    0x2cbdd4b: mov    rdi,rbx
    0x2cbdd4e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbdd53: lea    rdx,[rip+0x2c2348]        # 2f800a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0xd2>
    0x2cbdd5a: mov    rdi,rbx
    0x2cbdd5d: mov    esi,ebp
    0x2cbdd5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbdd64: mov    rsi,QWORD PTR [rip+0xe62e6d]        # 3b20bd8 <GameCore::Lua::IGameHeroesManager::lIsHeroDiscovered(lua_State*)+0xe62d38>
    0x2cbdd6b: lea    rcx,[rip+0x250a67]        # 2f0e7d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xc9>
    0x2cbdd72: xor    edx,edx
    0x2cbdd74: xor    r8d,r8d
    0x2cbdd77: mov    rdi,rbx
    0x2cbdd7a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbdd7f: lea    rdx,[rip+0x250a54]        # 2f0e7da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xca>
    0x2cbdd86: mov    rdi,rbx
    0x2cbdd89: mov    esi,ebp
    0x2cbdd8b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbdd90: mov    rsi,QWORD PTR [rip+0xe512d9]        # 3b0f070 <GameCore::Lua::IGameHeroesManager::lCreateHero(lua_State*)+0xe51150>
    0x2cbdd97: lea    rcx,[rip+0x2c2316]        # 2f800b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0xe4>
    0x2cbdd9e: xor    edx,edx
    0x2cbdda0: xor    r8d,r8d
    0x2cbdda3: mov    rdi,rbx
    0x2cbdda6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbddab: lea    rdx,[rip+0x2c2303]        # 2f800b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0xe5>
    0x2cbddb2: mov    rdi,rbx
    0x2cbddb5: mov    esi,ebp
    0x2cbddb7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbddbc: mov    rsi,QWORD PTR [rip+0xe5c00d]        # 3b19dd0 <GameCore::Lua::IGameHeroesManager::lPlayerDiscoverNextHero(lua_State*)+0xe5be20>
    0x2cbddc3: lea    rcx,[rip+0x2c22f6]        # 2f800c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0xf0>
    0x2cbddca: xor    edx,edx
    0x2cbddcc: xor    r8d,r8d
    0x2cbddcf: mov    rdi,rbx
    0x2cbddd2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbddd7: lea    rdx,[rip+0x2c22e3]        # 2f800c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0xf1>
    0x2cbddde: mov    rdi,rbx
    0x2cbdde1: mov    esi,ebp
    0x2cbdde3: add    rsp,0x8
    0x2cbdde7: pop    rbx
    0x2cbdde8: pop    rbp
    0x2cbdde9: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cbdd30";
}
// XP2 pending 0x2cbdd20
void GameCore::Lua::IGameHeroesManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbdd20: jmp    1ef7b50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cbdd20";
}
// XP2 pending 0x2cb55e0
const char * GameCore::Lua::IGameHeroesManager::GetTypeName() {
    /* XP2 assembly
    0x2cb55e0: lea    rax,[rip+0x257d34]        # 2f0d31b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4cb>
    0x2cb55e7: ret
    */
    throw "TODO: reconstruct 0x2cb55e0";
}
// XP2 pending 0x2cbddf0
int32 GameCore::Lua::IGameHeroesManager::lSetHeroDiscovered(lua_State * L) {
    /* XP2 assembly
    0x2cbddf0: push   rbp
    0x2cbddf1: push   r15
    0x2cbddf3: push   r14
    0x2cbddf5: push   rbx
    0x2cbddf6: push   rax
    0x2cbddf7: mov    rbx,rdi
    0x2cbddfa: mov    esi,0x2
    0x2cbddff: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbde04: mov    ebp,eax
    0x2cbde06: mov    esi,0x3
    0x2cbde0b: mov    rdi,rbx
    0x2cbde0e: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbde13: mov    r15d,eax
    0x2cbde16: mov    esi,0x4
    0x2cbde1b: mov    rdi,rbx
    0x2cbde1e: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cbde23: mov    r14d,eax
    0x2cbde26: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2cbde2b: mov    rdi,rax
    0x2cbde2e: mov    esi,ebp
    0x2cbde30: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cbde35: cmp    r15d,0xffffffff
    0x2cbde39: je     2cbde7e
    0x2cbde3b: test   al,al
    0x2cbde3d: je     2cbde7e
    0x2cbde3f: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2cbde44: mov    rdi,rax
    0x2cbde47: mov    esi,ebp
    0x2cbde49: call   1f0a7f0 <GameCore::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2cbde4e: mov    rdi,rax
    0x2cbde51: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x2cbde56: mov    rbx,rax
    0x2cbde59: mov    rbp,rsp
    0x2cbde5c: mov    rdi,rbp
    0x2cbde5f: call   1eba520 <GameCore::Player::HeroDiscoverySourceData::HeroDiscoverySourceData()@plt>
    0x2cbde64: movzx  edx,r14b
    0x2cbde68: mov    rdi,rbx
    0x2cbde6b: mov    esi,r15d
    0x2cbde6e: mov    rcx,rbp
    0x2cbde71: call   1f4e050 <GameCore::Player::Heroes::SetHeroDiscovered(GameCore::HeroClassTypes, bool, GameCore::Player::HeroDiscoverySourceData)@plt>
    0x2cbde76: mov    rdi,rsp
    0x2cbde79: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x2cbde7e: xor    eax,eax
    0x2cbde80: add    rsp,0x8
    0x2cbde84: pop    rbx
    0x2cbde85: pop    r14
    0x2cbde87: pop    r15
    0x2cbde89: pop    rbp
    0x2cbde8a: ret
    0x2cbde8b: mov    rbx,rax
    0x2cbde8e: mov    rdi,rsp
    0x2cbde91: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x2cbde96: mov    rdi,rbx
    0x2cbde99: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbddf0";
}
// XP2 pending 0x2cbdea0
int32 GameCore::Lua::IGameHeroesManager::lIsHeroDiscovered(lua_State * L) {
    /* XP2 assembly
    0x2cbdea0: push   rbp
    0x2cbdea1: push   r14
    0x2cbdea3: push   rbx
    0x2cbdea4: mov    rbx,rdi
    0x2cbdea7: mov    esi,0x2
    0x2cbdeac: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbdeb1: mov    ebp,eax
    0x2cbdeb3: mov    esi,0x3
    0x2cbdeb8: mov    rdi,rbx
    0x2cbdebb: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbdec0: mov    r14d,eax
    0x2cbdec3: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2cbdec8: mov    rdi,rax
    0x2cbdecb: mov    esi,ebp
    0x2cbdecd: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cbded2: xor    esi,esi
    0x2cbded4: cmp    r14d,0xffffffff
    0x2cbded8: je     2cbdf03
    0x2cbdeda: test   al,al
    0x2cbdedc: je     2cbdf03
    0x2cbdede: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2cbdee3: mov    rdi,rax
    0x2cbdee6: mov    esi,ebp
    0x2cbdee8: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x2cbdeed: mov    rdi,rax
    0x2cbdef0: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x2cbdef5: mov    rdi,rax
    0x2cbdef8: mov    esi,r14d
    0x2cbdefb: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x2cbdf00: movzx  esi,al
    0x2cbdf03: mov    rdi,rbx
    0x2cbdf06: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cbdf0b: mov    eax,0x1
    0x2cbdf10: pop    rbx
    0x2cbdf11: pop    r14
    0x2cbdf13: pop    rbp
    0x2cbdf14: ret
    */
    throw "TODO: reconstruct 0x2cbdea0";
}
// XP2 pending 0x2cbdf20
int32 GameCore::Lua::IGameHeroesManager::lCreateHero(lua_State * L) {
    /* XP2 assembly
    0x2cbdf20: push   rbp
    0x2cbdf21: push   r15
    0x2cbdf23: push   r14
    0x2cbdf25: push   rbx
    0x2cbdf26: push   rax
    0x2cbdf27: mov    rbx,rdi
    0x2cbdf2a: mov    esi,0x2
    0x2cbdf2f: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbdf34: mov    r14d,eax
    0x2cbdf37: mov    esi,0x3
    0x2cbdf3c: mov    rdi,rbx
    0x2cbdf3f: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbdf44: mov    r15d,eax
    0x2cbdf47: mov    rbp,rsp
    0x2cbdf4a: mov    rdi,rbp
    0x2cbdf4d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cbdf52: mov    esi,0x4
    0x2cbdf57: mov    rdi,rbx
    0x2cbdf5a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbdf5f: mov    DWORD PTR [rsp],eax
    0x2cbdf62: mov    esi,0x5
    0x2cbdf67: mov    rdi,rbx
    0x2cbdf6a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbdf6f: mov    DWORD PTR [rsp+0x4],eax
    0x2cbdf73: mov    rdi,rbp
    0x2cbdf76: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2cbdf7b: test   al,al
    0x2cbdf7d: je     2cbdf9b
    0x2cbdf7f: call   1f297a0 <GameCore::Game::HeroesManager::Edit()@plt>
    0x2cbdf84: mov    rcx,rsp
    0x2cbdf87: mov    r8d,0xffffffff
    0x2cbdf8d: mov    rdi,rax
    0x2cbdf90: mov    esi,r14d
    0x2cbdf93: mov    edx,r15d
    0x2cbdf96: call   1e9c1b0 <GameCore::Game::HeroesManager::CreateHero(GameCore::PlayerTypes, GameCore::HeroClassTypes, GameCore::PlotCoord const&, GameCore::BuildingTypes)@plt>
    0x2cbdf9b: xor    eax,eax
    0x2cbdf9d: add    rsp,0x8
    0x2cbdfa1: pop    rbx
    0x2cbdfa2: pop    r14
    0x2cbdfa4: pop    r15
    0x2cbdfa6: pop    rbp
    0x2cbdfa7: ret
    */
    throw "TODO: reconstruct 0x2cbdf20";
}
// XP2 pending 0x2cbdfb0
int32 GameCore::Lua::IGameHeroesManager::lPlayerDiscoverNextHero(lua_State * L) {
    /* XP2 assembly
    0x2cbdfb0: push   rbp
    0x2cbdfb1: push   r15
    0x2cbdfb3: push   r14
    0x2cbdfb5: push   rbx
    0x2cbdfb6: sub    rsp,0x18
    0x2cbdfba: mov    esi,0x2
    0x2cbdfbf: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cbdfc4: mov    ebx,eax
    0x2cbdfc6: cmp    ebx,0xffffffff
    0x2cbdfc9: je     2cbe065
    0x2cbdfcf: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2cbdfd4: mov    rdi,rax
    0x2cbdfd7: mov    esi,ebx
    0x2cbdfd9: call   1f0a7f0 <GameCore::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2cbdfde: mov    rbp,rax
    0x2cbdfe1: mov    rdi,rbp
    0x2cbdfe4: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x2cbdfe9: mov    rdi,rax
    0x2cbdfec: call   1eaa0b0 <GameCore::Player::Heroes::GetNextHeroClassDiscovery() const@plt>
    0x2cbdff1: mov    r14d,eax
    0x2cbdff4: cmp    r14d,0xffffffff
    0x2cbdff8: je     2cbe065
    0x2cbdffa: mov    rdi,rbp
    0x2cbdffd: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x2cbe002: mov    rbp,rax
    0x2cbe005: lea    r15,[rsp+0x10]
    0x2cbe00a: mov    rdi,r15
    0x2cbe00d: call   1eba520 <GameCore::Player::HeroDiscoverySourceData::HeroDiscoverySourceData()@plt>
    0x2cbe012: mov    edx,0x1
    0x2cbe017: mov    rdi,rbp
    0x2cbe01a: mov    esi,r14d
    0x2cbe01d: mov    rcx,r15
    0x2cbe020: call   1f4e050 <GameCore::Player::Heroes::SetHeroDiscovered(GameCore::HeroClassTypes, bool, GameCore::Player::HeroDiscoverySourceData)@plt>
    0x2cbe025: lea    rdi,[rsp+0x10]
    0x2cbe02a: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x2cbe02f: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x2cbe034: mov    rbp,rax
    0x2cbe037: lea    rsi,[rip+0x2c209a]        # 2f800d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>+0x108>
    0x2cbe03e: lea    r15,[rsp+0x8]
    0x2cbe043: mov    rdi,r15
    0x2cbe046: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2cbe04b: mov    rdi,rbp
    0x2cbe04e: mov    esi,r14d
    0x2cbe051: mov    edx,ebx
    0x2cbe053: mov    rcx,r15
    0x2cbe056: call   1e5afc0 <GameCore::Game::HeroesManager::LogEvent(GameCore::HeroClassTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>) const@plt>
    0x2cbe05b: lea    rdi,[rsp+0x8]
    0x2cbe060: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cbe065: xor    eax,eax
    0x2cbe067: add    rsp,0x18
    0x2cbe06b: pop    rbx
    0x2cbe06c: pop    r14
    0x2cbe06e: pop    r15
    0x2cbe070: pop    rbp
    0x2cbe071: ret
    0x2cbe072: mov    rbx,rax
    0x2cbe075: lea    rdi,[rsp+0x8]
    0x2cbe07a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cbe07f: mov    rdi,rbx
    0x2cbe082: call   1f76d40 <_Unwind_Resume@plt>
    0x2cbe087: mov    rbx,rax
    0x2cbe08a: lea    rdi,[rsp+0x10]
    0x2cbe08f: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x2cbe094: mov    rdi,rbx
    0x2cbe097: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbdfb0";
}
#endif // XP2 scaffold
