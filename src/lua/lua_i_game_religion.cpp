
#if 0 // XP2 scaffold
// GameCore::Lua::IGameReligion
// XP2 pending 0x2cbf1c0
GameCore::Lua::IGameReligion::IGameReligion() {
    /* XP2 assembly
    0x2cbf1c0: mov    rax,QWORD PTR [rip+0xe5c9e1]        # 3b1bba8 <vtable for GameCore::Lua::IGameReligion+0x28a58>
    0x2cbf1c7: add    rax,0x10
    0x2cbf1cb: mov    QWORD PTR [rdi],rax
    0x2cbf1ce: ret
    */
    throw "TODO: reconstruct 0x2cbf1c0";
}
// XP2 pending 0x2cbec80
void GameCore::Lua::IGameReligion::Register(lua_State * L) {
    /* XP2 assembly
    0x2cbec80: push   r14
    0x2cbec82: push   rbx
    0x2cbec83: push   rax
    0x2cbec84: mov    r14,QWORD PTR [rip+0xe61255]        # 3b1fee0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::ms_pkInitializer-0xe7258>
    0x2cbec8b: cmp    QWORD PTR [r14],0x0
    0x2cbec8f: je     2cbec99
    0x2cbec91: add    rsp,0x8
    0x2cbec95: pop    rbx
    0x2cbec96: pop    r14
    0x2cbec98: ret
    0x2cbec99: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cbec9e: lea    rdx,[rip+0x2c15dc]        # 2f80281 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0xf1>
    0x2cbeca5: mov    edi,0x8
    0x2cbecaa: mov    ecx,0x1e
    0x2cbecaf: mov    r8d,0x33
    0x2cbecb5: xor    r9d,r9d
    0x2cbecb8: mov    esi,eax
    0x2cbecba: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cbecbf: mov    rbx,rax
    0x2cbecc2: mov    QWORD PTR [rbx],0x0
    0x2cbecc9: mov    rdi,rbx
    0x2cbeccc: call   1e508a0 <GameCore::Lua::IGameReligion::IGameReligion()@plt>
    0x2cbecd1: mov    rdi,QWORD PTR [r14]
    0x2cbecd4: mov    QWORD PTR [r14],rbx
    0x2cbecd7: test   rdi,rdi
    0x2cbecda: je     2cbec91
    0x2cbecdc: add    rsp,0x8
    0x2cbece0: pop    rbx
    0x2cbece1: pop    r14
    0x2cbece3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cbec80";
}
// XP2 pending 0x2cbed00
void GameCore::Lua::IGameReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cbed00: push   rbp
    0x2cbed01: push   rbx
    0x2cbed02: push   rax
    0x2cbed03: mov    ebp,edx
    0x2cbed05: mov    rbx,rsi
    0x2cbed08: mov    rsi,QWORD PTR [rip+0xe5c471]        # 3b1b180 <GameCore::Lua::IGameReligion::lGetReligions(lua_State*)+0xe5c230>
    0x2cbed0f: lea    rcx,[rip+0x2507a0]        # 2f0f4b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xb6>
    0x2cbed16: xor    edx,edx
    0x2cbed18: xor    r8d,r8d
    0x2cbed1b: mov    rdi,rbx
    0x2cbed1e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbed23: lea    rdx,[rip+0x25078d]        # 2f0f4b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xb7>
    0x2cbed2a: mov    rdi,rbx
    0x2cbed2d: mov    esi,ebp
    0x2cbed2f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbed34: mov    rsi,QWORD PTR [rip+0xe62a95]        # 3b217d0 <GameCore::Lua::IGameReligion::lHasBeenFounded(lua_State*)+0xe625f0>
    0x2cbed3b: lea    rcx,[rip+0x250782]        # 2f0f4c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xc4>
    0x2cbed42: xor    edx,edx
    0x2cbed44: xor    r8d,r8d
    0x2cbed47: mov    rdi,rbx
    0x2cbed4a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbed4f: lea    rdx,[rip+0x25076f]        # 2f0f4c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xc5>
    0x2cbed56: mov    rdi,rbx
    0x2cbed59: mov    esi,ebp
    0x2cbed5b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbed60: mov    rsi,QWORD PTR [rip+0xe4b771]        # 3b0a4d8 <GameCore::Lua::IGameReligion::lHasBeliefEachType(lua_State*)+0xe4b2e8>
    0x2cbed67: lea    rcx,[rip+0x250766]        # 2f0f4d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xd4>
    0x2cbed6e: xor    edx,edx
    0x2cbed70: xor    r8d,r8d
    0x2cbed73: mov    rdi,rbx
    0x2cbed76: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbed7b: lea    rdx,[rip+0x250753]        # 2f0f4d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xd5>
    0x2cbed82: mov    rdi,rbx
    0x2cbed85: mov    esi,ebp
    0x2cbed87: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbed8c: mov    rsi,QWORD PTR [rip+0xe5e115]        # 3b1cea8 <GameCore::Lua::IGameReligion::lIsInSomePantheon(lua_State*)+0xe5dca8>
    0x2cbed93: lea    rcx,[rip+0x25074d]        # 2f0f4e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xe7>
    0x2cbed9a: xor    edx,edx
    0x2cbed9c: xor    r8d,r8d
    0x2cbed9f: mov    rdi,rbx
    0x2cbeda2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbeda7: lea    rdx,[rip+0x25073a]        # 2f0f4e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xe8>
    0x2cbedae: mov    rdi,rbx
    0x2cbedb1: mov    esi,ebp
    0x2cbedb3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbedb8: mov    rsi,QWORD PTR [rip+0xe50b51]        # 3b0f910 <GameCore::Lua::IGameReligion::lIsInSomeReligion(lua_State*)+0xe50700>
    0x2cbedbf: lea    rcx,[rip+0x250733]        # 2f0f4f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xf9>
    0x2cbedc6: xor    edx,edx
    0x2cbedc8: xor    r8d,r8d
    0x2cbedcb: mov    rdi,rbx
    0x2cbedce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbedd3: lea    rdx,[rip+0x250720]        # 2f0f4fa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xfa>
    0x2cbedda: mov    rdi,rbx
    0x2cbeddd: mov    esi,ebp
    0x2cbeddf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbede4: mov    rsi,QWORD PTR [rip+0xe56e6d]        # 3b15c58 <GameCore::Lua::IGameReligion::lIsNewTypeForReligion(lua_State*)+0xe56a38>
    0x2cbedeb: lea    rcx,[rip+0x250719]        # 2f0f50b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x10b>
    0x2cbedf2: xor    edx,edx
    0x2cbedf4: xor    r8d,r8d
    0x2cbedf7: mov    rdi,rbx
    0x2cbedfa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbedff: lea    rdx,[rip+0x250706]        # 2f0f50c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x10c>
    0x2cbee06: mov    rdi,rbx
    0x2cbee09: mov    esi,ebp
    0x2cbee0b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbee10: mov    rsi,QWORD PTR [rip+0xe4ebc9]        # 3b0d9e0 <GameCore::Lua::IGameReligion::lIsTooManyForReligion(lua_State*)+0xe4e7b0>
    0x2cbee17: lea    rcx,[rip+0x250703]        # 2f0f521 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x121>
    0x2cbee1e: xor    edx,edx
    0x2cbee20: xor    r8d,r8d
    0x2cbee23: mov    rdi,rbx
    0x2cbee26: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbee2b: lea    rdx,[rip+0x2506f0]        # 2f0f522 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x122>
    0x2cbee32: mov    rdi,rbx
    0x2cbee35: mov    esi,ebp
    0x2cbee37: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbee3c: mov    rsi,QWORD PTR [rip+0xe54865]        # 3b136a8 <GameCore::Lua::IGameReligion::lFoundPantheon(lua_State*)+0xe54468>
    0x2cbee43: lea    rcx,[rip+0x2c1489]        # 2f802d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x143>
    0x2cbee4a: xor    edx,edx
    0x2cbee4c: xor    r8d,r8d
    0x2cbee4f: mov    rdi,rbx
    0x2cbee52: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbee57: lea    rdx,[rip+0x2c1476]        # 2f802d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x144>
    0x2cbee5e: mov    rdi,rbx
    0x2cbee61: mov    esi,ebp
    0x2cbee63: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbee68: mov    rsi,QWORD PTR [rip+0xe50c11]        # 3b0fa80 <GameCore::Lua::IGameReligion::lFoundReligion(lua_State*)+0xe50830>
    0x2cbee6f: lea    rcx,[rip+0x2c146c]        # 2f802e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x152>
    0x2cbee76: xor    edx,edx
    0x2cbee78: xor    r8d,r8d
    0x2cbee7b: mov    rdi,rbx
    0x2cbee7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbee83: lea    rdx,[rip+0x2c1459]        # 2f802e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x153>
    0x2cbee8a: mov    rdi,rbx
    0x2cbee8d: mov    esi,ebp
    0x2cbee8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbee94: mov    rsi,QWORD PTR [rip+0xe506e5]        # 3b0f580 <GameCore::Lua::IGameReligion::lAddBelief(lua_State*)+0xe50320>
    0x2cbee9b: lea    rcx,[rip+0x2c144f]        # 2f802f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x161>
    0x2cbeea2: xor    edx,edx
    0x2cbeea4: xor    r8d,r8d
    0x2cbeea7: mov    rdi,rbx
    0x2cbeeaa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbeeaf: lea    rdx,[rip+0x2c143c]        # 2f802f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x162>
    0x2cbeeb6: mov    rdi,rbx
    0x2cbeeb9: mov    esi,ebp
    0x2cbeebb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbeec0: mov    rsi,QWORD PTR [rip+0xe551e9]        # 3b140b0 <GameCore::Lua::IGameReligion::lAddBuilding(lua_State*)+0xe54e40>
    0x2cbeec7: lea    rcx,[rip+0x2c142e]        # 2f802fc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x16c>
    0x2cbeece: xor    edx,edx
    0x2cbeed0: xor    r8d,r8d
    0x2cbeed3: mov    rdi,rbx
    0x2cbeed6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbeedb: lea    rdx,[rip+0x2c141b]        # 2f802fd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x16d>
    0x2cbeee2: mov    rdi,rbx
    0x2cbeee5: mov    esi,ebp
    0x2cbeee7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbeeec: mov    rsi,QWORD PTR [rip+0xe4ba65]        # 3b0a958 <GameCore::Lua::IGameReligion::lFoundPantheonHash(lua_State*)+0xe4b878>
    0x2cbeef3: lea    rcx,[rip+0x2c140f]        # 2f80309 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x179>
    0x2cbeefa: xor    edx,edx
    0x2cbeefc: xor    r8d,r8d
    0x2cbeeff: mov    rdi,rbx
    0x2cbef02: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbef07: lea    rdx,[rip+0x2c13fc]        # 2f8030a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x17a>
    0x2cbef0e: mov    rdi,rbx
    0x2cbef11: mov    esi,ebp
    0x2cbef13: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbef18: mov    rsi,QWORD PTR [rip+0xe4a641]        # 3b09560 <GameCore::Lua::IGameReligion::lAddBeliefHash(lua_State*)+0xe4a410>
    0x2cbef1f: lea    rcx,[rip+0x2c13f6]        # 2f8031c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x18c>
    0x2cbef26: xor    edx,edx
    0x2cbef28: xor    r8d,r8d
    0x2cbef2b: mov    rdi,rbx
    0x2cbef2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbef33: lea    rdx,[rip+0x2c13e3]        # 2f8031d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x18d>
    0x2cbef3a: mov    rdi,rbx
    0x2cbef3d: mov    esi,ebp
    0x2cbef3f: add    rsp,0x8
    0x2cbef43: pop    rbx
    0x2cbef44: pop    rbp
    0x2cbef45: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cbed00";
}
// XP2 pending 0x2cbecf0
void GameCore::Lua::IGameReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbecf0: jmp    1f2e5c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cbecf0";
}
// XP2 pending 0x2cb55f0
const char * GameCore::Lua::IGameReligion::GetTypeName() {
    /* XP2 assembly
    0x2cb55f0: lea    rax,[rip+0x257d6b]        # 2f0d362 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x512>
    0x2cb55f7: ret
    */
    throw "TODO: reconstruct 0x2cb55f0";
}
// XP2 pending 0x2cbef50
int32 GameCore::Lua::IGameReligion::lGetReligions(lua_State * L) {
    /* XP2 assembly
    0x2cbef50: push   rbp
    0x2cbef51: push   r15
    0x2cbef53: push   r14
    0x2cbef55: push   r13
    0x2cbef57: push   r12
    0x2cbef59: push   rbx
    0x2cbef5a: push   rax
    0x2cbef5b: mov    rbx,rdi
    0x2cbef5e: mov    r14d,0x1
    0x2cbef64: mov    esi,0x1
    0x2cbef69: mov    edx,0x1
    0x2cbef6e: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbef73: mov    rdi,rax
    0x2cbef76: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x2cbef7b: mov    rbp,rax
    0x2cbef7e: mov    rdi,rbp
    0x2cbef81: call   1f52610 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::size() const@plt>
    0x2cbef86: xor    edx,edx
    0x2cbef88: mov    rdi,rbx
    0x2cbef8b: mov    esi,eax
    0x2cbef8d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbef92: mov    rdi,rbp
    0x2cbef95: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2cbef9a: mov    r15,rax
    0x2cbef9d: mov    rdi,rbp
    0x2cbefa0: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2cbefa5: mov    QWORD PTR [rsp],rax
    0x2cbefa9: cmp    r15,rax
    0x2cbefac: je     2cbf0ca
    0x2cbefb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cbefc0: xor    esi,esi
    0x2cbefc2: mov    edx,0x4
    0x2cbefc7: mov    rdi,rbx
    0x2cbefca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbefcf: mov    esi,DWORD PTR [r15]
    0x2cbefd2: mov    rdi,rbx
    0x2cbefd5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbefda: mov    esi,0xfffffffe
    0x2cbefdf: mov    rdi,rbx
    0x2cbefe2: lea    rdx,[rip+0x174f42]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2cbefe9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbefee: mov    esi,DWORD PTR [r15+0x4]
    0x2cbeff2: mov    rdi,rbx
    0x2cbeff5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbeffa: mov    esi,0xfffffffe
    0x2cbefff: mov    rdi,rbx
    0x2cbf002: lea    rdx,[rip+0x293e4d]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2cbf009: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbf00e: lea    rdi,[r15+0x18]
    0x2cbf012: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cbf017: mov    rdi,rbx
    0x2cbf01a: mov    rsi,rax
    0x2cbf01d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cbf022: mov    esi,0xfffffffe
    0x2cbf027: mov    rdi,rbx
    0x2cbf02a: lea    rdx,[rip+0x250523]        # 2f0f554 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x154>
    0x2cbf031: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbf036: lea    r13,[r15+0x20]
    0x2cbf03a: mov    rdi,r13
    0x2cbf03d: call   1e6c270 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::size() const@plt>
    0x2cbf042: mov    ebp,eax
    0x2cbf044: xor    edx,edx
    0x2cbf046: mov    rdi,rbx
    0x2cbf049: mov    esi,ebp
    0x2cbf04b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbf050: test   ebp,ebp
    0x2cbf052: jle    2cbf08e
    0x2cbf054: xor    r12d,r12d
    0x2cbf057: nop    WORD PTR [rax+rax*1+0x0]
    0x2cbf060: mov    rdi,r13
    0x2cbf063: mov    esi,r12d
    0x2cbf066: call   1f13c00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2cbf06b: mov    esi,DWORD PTR [rax]
    0x2cbf06d: mov    rdi,rbx
    0x2cbf070: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbf075: add    r12d,0x1
    0x2cbf079: mov    esi,0xfffffffe
    0x2cbf07e: mov    rdi,rbx
    0x2cbf081: mov    edx,r12d
    0x2cbf084: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbf089: cmp    ebp,r12d
    0x2cbf08c: jne    2cbf060
    0x2cbf08e: mov    esi,0xfffffffe
    0x2cbf093: mov    rdi,rbx
    0x2cbf096: lea    rdx,[rip+0x177be4]        # 2e36c81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1061>
    0x2cbf09d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbf0a2: lea    ebp,[r14+0x1]
    0x2cbf0a6: mov    esi,0xfffffffe
    0x2cbf0ab: mov    rdi,rbx
    0x2cbf0ae: mov    edx,r14d
    0x2cbf0b1: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbf0b6: add    r15,0x90
    0x2cbf0bd: mov    r14d,ebp
    0x2cbf0c0: cmp    r15,QWORD PTR [rsp]
    0x2cbf0c4: jne    2cbefc0
    0x2cbf0ca: mov    eax,0x1
    0x2cbf0cf: add    rsp,0x8
    0x2cbf0d3: pop    rbx
    0x2cbf0d4: pop    r12
    0x2cbf0d6: pop    r13
    0x2cbf0d8: pop    r14
    0x2cbf0da: pop    r15
    0x2cbf0dc: pop    rbp
    0x2cbf0dd: ret
    */
    throw "TODO: reconstruct 0x2cbef50";
}
// XP2 pending 0x2cbf1e0
int32 GameCore::Lua::IGameReligion::lHasBeenFounded(lua_State * L) {
    /* XP2 assembly
    0x2cbf1e0: mov    rsi,QWORD PTR [rip+0xe4fd11]        # 3b0eef8 <GameCore::Game::Religion::HasBeenFounded(GameCore::ReligionTypes) const+0x10f8088>
    0x2cbf1e7: xor    edx,edx
    0x2cbf1e9: jmp    1f62160 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbf1e0";
}
// XP2 pending 0x2cbf1f0
int32 GameCore::Lua::IGameReligion::lHasBeliefEachType(lua_State * L) {
    /* XP2 assembly
    0x2cbf1f0: mov    rsi,QWORD PTR [rip+0xe49da1]        # 3b08f98 <GameCore::Game::Religion::HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const+0x10f20c8>
    0x2cbf1f7: xor    edx,edx
    0x2cbf1f9: jmp    1f2cd70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbf1f0";
}
// XP2 pending 0x2cbf200
int32 GameCore::Lua::IGameReligion::lIsInSomePantheon(lua_State * L) {
    /* XP2 assembly
    0x2cbf200: mov    rsi,QWORD PTR [rip+0xe58889]        # 3b17a90 <GameCore::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const+0x1101610>
    0x2cbf207: xor    edx,edx
    0x2cbf209: jmp    1e756c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbf200";
}
// XP2 pending 0x2cbf210
int32 GameCore::Lua::IGameReligion::lIsInSomeReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf210: mov    rsi,QWORD PTR [rip+0xe5a031]        # 3b19248 <GameCore::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes) const+0x1102338>
    0x2cbf217: xor    edx,edx
    0x2cbf219: jmp    1e756c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbf210";
}
// XP2 pending 0x2cbf220
int32 GameCore::Lua::IGameReligion::lIsNewTypeForReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf220: mov    rsi,QWORD PTR [rip+0xe5d951]        # 3b1cb78 <GameCore::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x1105bd8>
    0x2cbf227: xor    edx,edx
    0x2cbf229: jmp    1f13400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbf220";
}
// XP2 pending 0x2cbf230
int32 GameCore::Lua::IGameReligion::lIsTooManyForReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf230: mov    rsi,QWORD PTR [rip+0xe54c91]        # 3b13ec8 <GameCore::Game::Religion::IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x10fce28>
    0x2cbf237: xor    edx,edx
    0x2cbf239: jmp    1f13400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cbf230";
}
// XP2 pending 0x2cbf240
int32 GameCore::Lua::IGameReligion::lFoundPantheon(lua_State * L) {
    /* XP2 assembly
    0x2cbf240: mov    rsi,QWORD PTR [rip+0xe4dc59]        # 3b0cea0 <GameCore::Game::Religion::FoundPantheon(GameCore::PlayerTypes, GameCore::BeliefTypes)+0x10f6c70>
    0x2cbf247: xor    edx,edx
    0x2cbf249: jmp    1ec6770 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::BeliefTypes>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::BeliefTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cbf240";
}
// XP2 pending 0x2cbf250
int32 GameCore::Lua::IGameReligion::lFoundReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf250: mov    rsi,QWORD PTR [rip+0xe4c4a1]        # 3b0b6f8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)+0x10f50a8>
    0x2cbf257: xor    edx,edx
    0x2cbf259: jmp    1e91730 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::ReligionTypes, char const*>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*))@plt>
    */
    throw "TODO: reconstruct 0x2cbf250";
}
// XP2 pending 0x2cbf260
int32 GameCore::Lua::IGameReligion::lAddBelief(lua_State * L) {
    /* XP2 assembly
    0x2cbf260: mov    rsi,QWORD PTR [rip+0xe4b721]        # 3b0a988 <GameCore::Game::Religion::AddBelief(GameCore::PlayerTypes, GameCore::BeliefTypes)+0x10f4078>
    0x2cbf267: xor    edx,edx
    0x2cbf269: jmp    1ec6770 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::BeliefTypes>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::BeliefTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cbf260";
}
// XP2 pending 0x2cbf270
int32 GameCore::Lua::IGameReligion::lAddBuilding(lua_State * L) {
    /* XP2 assembly
    0x2cbf270: mov    rsi,QWORD PTR [rip+0xe5cb29]        # 3b1bda0 <GameCore::Game::Religion::AddBuilding(GameCore::ReligionTypes, GameCore::BuildingTypes)+0x11050e0>
    0x2cbf277: xor    edx,edx
    0x2cbf279: jmp    1ec3200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::ReligionTypes, GameCore::BuildingTypes>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::BuildingTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cbf270";
}
// XP2 pending 0x2cbf0e0
int32 GameCore::Lua::IGameReligion::lFoundPantheonHash(lua_State * L) {
    /* XP2 assembly
    0x2cbf0e0: push   rbp
    0x2cbf0e1: push   r14
    0x2cbf0e3: push   rbx
    0x2cbf0e4: mov    rbx,rdi
    0x2cbf0e7: mov    esi,0x1
    0x2cbf0ec: mov    edx,0x1
    0x2cbf0f1: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf0f6: mov    r14,rax
    0x2cbf0f9: mov    esi,0x2
    0x2cbf0fe: mov    rdi,rbx
    0x2cbf101: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf106: mov    ebp,eax
    0x2cbf108: mov    esi,0x3
    0x2cbf10d: mov    rdi,rbx
    0x2cbf110: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf115: mov    ebx,eax
    0x2cbf117: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2cbf11c: mov    rdi,rax
    0x2cbf11f: mov    esi,ebx
    0x2cbf121: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x2cbf126: mov    rdi,rax
    0x2cbf129: call   1eb8f60 <GameCore::Definition::Belief::GetCollectionIndex() const@plt>
    0x2cbf12e: cmp    eax,0xffffffff
    0x2cbf131: je     2cbf13f
    0x2cbf133: mov    rdi,r14
    0x2cbf136: mov    esi,ebp
    0x2cbf138: mov    edx,eax
    0x2cbf13a: call   1fb8bd8 <GameCore::Game::Religion::FoundPantheon(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x2cbf13f: xor    eax,eax
    0x2cbf141: pop    rbx
    0x2cbf142: pop    r14
    0x2cbf144: pop    rbp
    0x2cbf145: ret
    */
    throw "TODO: reconstruct 0x2cbf0e0";
}
// XP2 pending 0x2cbf150
int32 GameCore::Lua::IGameReligion::lAddBeliefHash(lua_State * L) {
    /* XP2 assembly
    0x2cbf150: push   rbp
    0x2cbf151: push   r14
    0x2cbf153: push   rbx
    0x2cbf154: mov    rbx,rdi
    0x2cbf157: mov    esi,0x1
    0x2cbf15c: mov    edx,0x1
    0x2cbf161: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf166: mov    r14,rax
    0x2cbf169: mov    esi,0x2
    0x2cbf16e: mov    rdi,rbx
    0x2cbf171: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf176: mov    ebp,eax
    0x2cbf178: mov    esi,0x3
    0x2cbf17d: mov    rdi,rbx
    0x2cbf180: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf185: mov    ebx,eax
    0x2cbf187: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2cbf18c: mov    rdi,rax
    0x2cbf18f: mov    esi,ebx
    0x2cbf191: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x2cbf196: mov    rdi,rax
    0x2cbf199: call   1eb8f60 <GameCore::Definition::Belief::GetCollectionIndex() const@plt>
    0x2cbf19e: cmp    eax,0xffffffff
    0x2cbf1a1: je     2cbf1af
    0x2cbf1a3: mov    rdi,r14
    0x2cbf1a6: mov    esi,ebp
    0x2cbf1a8: mov    edx,eax
    0x2cbf1aa: call   1fb8a78 <GameCore::Game::Religion::AddBelief(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x2cbf1af: xor    eax,eax
    0x2cbf1b1: pop    rbx
    0x2cbf1b2: pop    r14
    0x2cbf1b4: pop    rbp
    0x2cbf1b5: ret
    */
    throw "TODO: reconstruct 0x2cbf150";
}
#endif // XP2 scaffold
