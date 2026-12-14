
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameReligion
// XP2 pending 0x2796570
GameCore::Cache::Lua::IGameReligion::IGameReligion() {
    /* XP2 assembly
    0x2796570: mov    rax,QWORD PTR [rip+0x137a9b9]        # 3b10f30 <vtable for GameCore::Cache::Lua::IGameReligion+0x5a390>
    0x2796577: add    rax,0x10
    0x279657b: mov    QWORD PTR [rdi],rax
    0x279657e: ret
    */
    throw "TODO: reconstruct 0x2796570";
}
// XP2 pending 0x27960e0
void GameCore::Cache::Lua::IGameReligion::Register(lua_State * L) {
    /* XP2 assembly
    0x27960e0: push   r14
    0x27960e2: push   rbx
    0x27960e3: push   rax
    0x27960e4: mov    r14,QWORD PTR [rip+0x1384195]        # 3b1a280 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::ms_pkInitializer-0xe88d0>
    0x27960eb: cmp    QWORD PTR [r14],0x0
    0x27960ef: je     27960f9
    0x27960f1: add    rsp,0x8
    0x27960f5: pop    rbx
    0x27960f6: pop    r14
    0x27960f8: ret
    0x27960f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27960fe: lea    rdx,[rip+0x779357]        # 2f0f45c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x5c>
    0x2796105: mov    edi,0x8
    0x279610a: mov    ecx,0x1e
    0x279610f: mov    r8d,0x33
    0x2796115: xor    r9d,r9d
    0x2796118: mov    esi,eax
    0x279611a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279611f: mov    rbx,rax
    0x2796122: mov    QWORD PTR [rbx],0x0
    0x2796129: mov    rdi,rbx
    0x279612c: call   1f5d9f0 <GameCore::Cache::Lua::IGameReligion::IGameReligion()@plt>
    0x2796131: mov    rdi,QWORD PTR [r14]
    0x2796134: mov    QWORD PTR [r14],rbx
    0x2796137: test   rdi,rdi
    0x279613a: je     27960f1
    0x279613c: add    rsp,0x8
    0x2796140: pop    rbx
    0x2796141: pop    r14
    0x2796143: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27960e0";
}
// XP2 pending 0x2796160
void GameCore::Cache::Lua::IGameReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2796160: push   rbp
    0x2796161: push   rbx
    0x2796162: push   rax
    0x2796163: mov    ebp,edx
    0x2796165: mov    rbx,rsi
    0x2796168: mov    rsi,QWORD PTR [rip+0x137b029]        # 3b11198 <GameCore::Cache::Lua::IGameReligion::lGetReligions(lua_State*)+0x137ae98>
    0x279616f: lea    rcx,[rip+0x779340]        # 2f0f4b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xb6>
    0x2796176: xor    edx,edx
    0x2796178: xor    r8d,r8d
    0x279617b: mov    rdi,rbx
    0x279617e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2796183: lea    rdx,[rip+0x77932d]        # 2f0f4b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xb7>
    0x279618a: mov    rdi,rbx
    0x279618d: mov    esi,ebp
    0x279618f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796194: mov    rsi,QWORD PTR [rip+0x1388905]        # 3b1eaa0 <GameCore::Cache::Lua::IGameReligion::lHasBeenFounded(lua_State*)+0x1388510>
    0x279619b: lea    rcx,[rip+0x779322]        # 2f0f4c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xc4>
    0x27961a2: xor    edx,edx
    0x27961a4: xor    r8d,r8d
    0x27961a7: mov    rdi,rbx
    0x27961aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27961af: lea    rdx,[rip+0x77930f]        # 2f0f4c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xc5>
    0x27961b6: mov    rdi,rbx
    0x27961b9: mov    esi,ebp
    0x27961bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27961c0: mov    rsi,QWORD PTR [rip+0x1379831]        # 3b0f9f8 <GameCore::Cache::Lua::IGameReligion::lHasBeliefEachType(lua_State*)+0x1379458>
    0x27961c7: lea    rcx,[rip+0x779306]        # 2f0f4d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xd4>
    0x27961ce: xor    edx,edx
    0x27961d0: xor    r8d,r8d
    0x27961d3: mov    rdi,rbx
    0x27961d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27961db: lea    rdx,[rip+0x7792f3]        # 2f0f4d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xd5>
    0x27961e2: mov    rdi,rbx
    0x27961e5: mov    esi,ebp
    0x27961e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27961ec: mov    rsi,QWORD PTR [rip+0x138a725]        # 3b20918 <GameCore::Cache::Lua::IGameReligion::lIsInSomePantheon(lua_State*)+0x138a368>
    0x27961f3: lea    rcx,[rip+0x7792ed]        # 2f0f4e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xe7>
    0x27961fa: xor    edx,edx
    0x27961fc: xor    r8d,r8d
    0x27961ff: mov    rdi,rbx
    0x2796202: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2796207: lea    rdx,[rip+0x7792da]        # 2f0f4e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xe8>
    0x279620e: mov    rdi,rbx
    0x2796211: mov    esi,ebp
    0x2796213: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796218: mov    rsi,QWORD PTR [rip+0x1372369]        # 3b08588 <GameCore::Cache::Lua::IGameReligion::lIsInSomeReligion(lua_State*)+0x1371fc8>
    0x279621f: lea    rcx,[rip+0x7792d3]        # 2f0f4f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xf9>
    0x2796226: xor    edx,edx
    0x2796228: xor    r8d,r8d
    0x279622b: mov    rdi,rbx
    0x279622e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2796233: lea    rdx,[rip+0x7792c0]        # 2f0f4fa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0xfa>
    0x279623a: mov    rdi,rbx
    0x279623d: mov    esi,ebp
    0x279623f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796244: mov    rsi,QWORD PTR [rip+0x1376c65]        # 3b0ceb0 <GameCore::Cache::Lua::IGameReligion::lIsNewTypeForReligion(lua_State*)+0x13768e0>
    0x279624b: lea    rcx,[rip+0x7792b9]        # 2f0f50b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x10b>
    0x2796252: xor    edx,edx
    0x2796254: xor    r8d,r8d
    0x2796257: mov    rdi,rbx
    0x279625a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279625f: lea    rdx,[rip+0x7792a6]        # 2f0f50c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x10c>
    0x2796266: mov    rdi,rbx
    0x2796269: mov    esi,ebp
    0x279626b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796270: mov    rsi,QWORD PTR [rip+0x1381c61]        # 3b17ed8 <GameCore::Cache::Lua::IGameReligion::lIsTooManyForReligion(lua_State*)+0x13818f8>
    0x2796277: lea    rcx,[rip+0x7792a3]        # 2f0f521 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x121>
    0x279627e: xor    edx,edx
    0x2796280: xor    r8d,r8d
    0x2796283: mov    rdi,rbx
    0x2796286: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279628b: lea    rdx,[rip+0x779290]        # 2f0f522 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x122>
    0x2796292: mov    rdi,rbx
    0x2796295: mov    esi,ebp
    0x2796297: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279629c: mov    rsi,QWORD PTR [rip+0x137b225]        # 3b114c8 <GameCore::Cache::Lua::IGameReligion::lGetMinimumFaithNextPantheon(lua_State*)+0x137aed8>
    0x27962a3: lea    rcx,[rip+0x77928d]        # 2f0f537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x137>
    0x27962aa: xor    edx,edx
    0x27962ac: xor    r8d,r8d
    0x27962af: mov    rdi,rbx
    0x27962b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27962b7: lea    rdx,[rip+0x77927a]        # 2f0f538 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x138>
    0x27962be: mov    rdi,rbx
    0x27962c1: mov    esi,ebp
    0x27962c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27962c8: mov    rsi,QWORD PTR [rip+0x137c911]        # 3b12be0 <GameCore::Cache::Lua::IGameReligion::lGetName(lua_State*)+0x137c710>
    0x27962cf: lea    rcx,[rip+0x773b4f]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x27962d6: xor    edx,edx
    0x27962d8: xor    r8d,r8d
    0x27962db: mov    rdi,rbx
    0x27962de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27962e3: lea    rdx,[rip+0x773b3c]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x27962ea: mov    rdi,rbx
    0x27962ed: mov    esi,ebp
    0x27962ef: add    rsp,0x8
    0x27962f3: pop    rbx
    0x27962f4: pop    rbp
    0x27962f5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2796160";
}
// XP2 pending 0x2796150
void GameCore::Cache::Lua::IGameReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2796150: jmp    1ec5850 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2796150";
}
// XP2 pending 0x278b250
const char * GameCore::Cache::Lua::IGameReligion::GetTypeName() {
    /* XP2 assembly
    0x278b250: lea    rax,[rip+0x782106]        # 2f0d35d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x50d>
    0x278b257: ret
    */
    throw "TODO: reconstruct 0x278b250";
}
// XP2 pending 0x2796300
int32 GameCore::Cache::Lua::IGameReligion::lGetReligions(lua_State * L) {
    /* XP2 assembly
    0x2796300: push   rbp
    0x2796301: push   r15
    0x2796303: push   r14
    0x2796305: push   r13
    0x2796307: push   r12
    0x2796309: push   rbx
    0x279630a: sub    rsp,0x28
    0x279630e: mov    rbx,rdi
    0x2796311: mov    esi,0x1
    0x2796316: mov    edx,0x1
    0x279631b: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2796320: mov    rbp,rax
    0x2796323: lea    r14,[rsp+0x8]
    0x2796328: mov    rdi,r14
    0x279632b: call   1f83000 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::vector()@plt>
    0x2796330: mov    rdi,rbp
    0x2796333: mov    rsi,r14
    0x2796336: call   1ee1410 <GameCore::Cache::Game::Religion::GetReligions(eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>&) const@plt>
    0x279633b: lea    rdi,[rsp+0x8]
    0x2796340: call   1e1f210 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::size() const@plt>
    0x2796345: xor    edx,edx
    0x2796347: mov    rdi,rbx
    0x279634a: mov    esi,eax
    0x279634c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2796351: lea    rbp,[rsp+0x8]
    0x2796356: mov    rdi,rbp
    0x2796359: call   1eab8c0 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::begin()@plt>
    0x279635e: mov    r14,rax
    0x2796361: mov    rdi,rbp
    0x2796364: call   1f5f470 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::end()@plt>
    0x2796369: mov    rbp,rax
    0x279636c: cmp    r14,rbp
    0x279636f: je     2796496
    0x2796375: mov    r15d,0x1
    0x279637b: lea    r12,[rip+0x69dba9]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2796382: lea    r13,[rip+0x7bcacd]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2796389: xor    esi,esi
    0x279638b: mov    edx,0x4
    0x2796390: mov    rdi,rbx
    0x2796393: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2796398: mov    esi,DWORD PTR [r14]
    0x279639b: mov    rdi,rbx
    0x279639e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27963a3: mov    esi,0xfffffffe
    0x27963a8: mov    rdi,rbx
    0x27963ab: mov    rdx,r12
    0x27963ae: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27963b3: mov    esi,DWORD PTR [r14+0x4]
    0x27963b7: mov    rdi,rbx
    0x27963ba: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27963bf: mov    esi,0xfffffffe
    0x27963c4: mov    rdi,rbx
    0x27963c7: mov    rdx,r13
    0x27963ca: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27963cf: lea    rdi,[r14+0x10]
    0x27963d3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27963d8: mov    rdi,rbx
    0x27963db: mov    rsi,rax
    0x27963de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27963e3: mov    esi,0xfffffffe
    0x27963e8: mov    rdi,rbx
    0x27963eb: lea    rdx,[rip+0x779162]        # 2f0f554 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x154>
    0x27963f2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27963f7: lea    r13,[r14+0x18]
    0x27963fb: mov    rdi,r13
    0x27963fe: call   1e6c270 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::size() const@plt>
    0x2796403: mov    r12d,eax
    0x2796406: xor    edx,edx
    0x2796408: mov    rdi,rbx
    0x279640b: mov    esi,r12d
    0x279640e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2796413: mov    DWORD PTR [rsp+0x4],r15d
    0x2796418: test   r12d,r12d
    0x279641b: jle    279644e
    0x279641d: xor    r15d,r15d
    0x2796420: mov    rdi,r13
    0x2796423: mov    esi,r15d
    0x2796426: call   1f13c00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x279642b: mov    esi,DWORD PTR [rax]
    0x279642d: mov    rdi,rbx
    0x2796430: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2796435: add    r15d,0x1
    0x2796439: mov    esi,0xfffffffe
    0x279643e: mov    rdi,rbx
    0x2796441: mov    edx,r15d
    0x2796444: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2796449: cmp    r15d,r12d
    0x279644c: jl     2796420
    0x279644e: mov    esi,0xfffffffe
    0x2796453: mov    rdi,rbx
    0x2796456: lea    rdx,[rip+0x6a0824]        # 2e36c81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1061>
    0x279645d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796462: mov    r15d,DWORD PTR [rsp+0x4]
    0x2796467: mov    esi,0xfffffffe
    0x279646c: mov    rdi,rbx
    0x279646f: mov    edx,r15d
    0x2796472: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2796477: add    r15d,0x1
    0x279647b: add    r14,0x38
    0x279647f: cmp    r14,rbp
    0x2796482: lea    r12,[rip+0x69daa2]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2796489: lea    r13,[rip+0x7bc9c6]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2796490: jne    2796389
    0x2796496: lea    rdi,[rsp+0x8]
    0x279649b: call   1e91c60 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::~vector()@plt>
    0x27964a0: mov    eax,0x1
    0x27964a5: add    rsp,0x28
    0x27964a9: pop    rbx
    0x27964aa: pop    r12
    0x27964ac: pop    r13
    0x27964ae: pop    r14
    0x27964b0: pop    r15
    0x27964b2: pop    rbp
    0x27964b3: ret
    0x27964b4: jmp    27964ba
    0x27964b6: jmp    27964ba
    0x27964b8: jmp    27964ba
    0x27964ba: mov    rbx,rax
    0x27964bd: lea    rdi,[rsp+0x8]
    0x27964c2: call   1e91c60 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::~vector()@plt>
    0x27964c7: mov    rdi,rbx
    0x27964ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2796300";
}
// XP2 pending 0x2796590
int32 GameCore::Cache::Lua::IGameReligion::lHasBeenFounded(lua_State * L) {
    /* XP2 assembly
    0x2796590: mov    rsi,QWORD PTR [rip+0x1375199]        # 3b0b730 <GameCore::Cache::Game::Religion::HasBeenFounded(GameCore::ReligionTypes) const+0x13a47d0>
    0x2796597: xor    edx,edx
    0x2796599: jmp    1e212b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2796590";
}
// XP2 pending 0x27965a0
int32 GameCore::Cache::Lua::IGameReligion::lHasBeliefEachType(lua_State * L) {
    /* XP2 assembly
    0x27965a0: mov    rsi,QWORD PTR [rip+0x137f789]        # 3b15d30 <GameCore::Cache::Game::Religion::HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const+0x13aedb0>
    0x27965a7: xor    edx,edx
    0x27965a9: jmp    1e2f3f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27965a0";
}
// XP2 pending 0x27965b0
int32 GameCore::Cache::Lua::IGameReligion::lIsInSomePantheon(lua_State * L) {
    /* XP2 assembly
    0x27965b0: mov    rsi,QWORD PTR [rip+0x1389281]        # 3b1f838 <GameCore::Cache::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const+0x13b8898>
    0x27965b7: xor    edx,edx
    0x27965b9: jmp    1f631a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27965b0";
}
// XP2 pending 0x27965c0
int32 GameCore::Cache::Lua::IGameReligion::lIsInSomeReligion(lua_State * L) {
    /* XP2 assembly
    0x27965c0: mov    rsi,QWORD PTR [rip+0x1380ab1]        # 3b17078 <GameCore::Cache::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes) const+0x13b00b8>
    0x27965c7: xor    edx,edx
    0x27965c9: jmp    1f631a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27965c0";
}
// XP2 pending 0x27965d0
int32 GameCore::Cache::Lua::IGameReligion::lIsNewTypeForReligion(lua_State * L) {
    /* XP2 assembly
    0x27965d0: mov    rsi,QWORD PTR [rip+0x137e4d9]        # 3b14ab0 <GameCore::Cache::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x13ada60>
    0x27965d7: xor    edx,edx
    0x27965d9: jmp    1e992c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27965d0";
}
// XP2 pending 0x27965e0
int32 GameCore::Cache::Lua::IGameReligion::lIsTooManyForReligion(lua_State * L) {
    /* XP2 assembly
    0x27965e0: mov    rsi,QWORD PTR [rip+0x13782e1]        # 3b0e8c8 <GameCore::Cache::Game::Religion::IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x13a7858>
    0x27965e7: xor    edx,edx
    0x27965e9: jmp    1e992c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27965e0";
}
// XP2 pending 0x27965f0
int32 GameCore::Cache::Lua::IGameReligion::lGetMinimumFaithNextPantheon(lua_State * L) {
    /* XP2 assembly
    0x27965f0: mov    rsi,QWORD PTR [rip+0x138b3a1]        # 3b21998 <GameCore::Cache::Game::Religion::GetMinimumFaithNextPantheon() const+0x13ba908>
    0x27965f7: xor    edx,edx
    0x27965f9: jmp    1e18860 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27965f0";
}
// XP2 pending 0x27964d0
int32 GameCore::Cache::Lua::IGameReligion::lGetName(lua_State * L) {
    /* XP2 assembly
    0x27964d0: push   r15
    0x27964d2: push   r14
    0x27964d4: push   rbx
    0x27964d5: sub    rsp,0x80
    0x27964dc: mov    rbx,rdi
    0x27964df: mov    esi,0x1
    0x27964e4: mov    edx,0x1
    0x27964e9: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27964ee: mov    r14,rax
    0x27964f1: mov    esi,0x2
    0x27964f6: mov    rdi,rbx
    0x27964f9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27964fe: cmp    eax,0xffffffff
    0x2796501: je     2796530
    0x2796503: mov    r15,rsp
    0x2796506: mov    rdi,r15
    0x2796509: mov    rsi,r14
    0x279650c: mov    edx,eax
    0x279650e: call   1e35a20 <GameCore::Cache::Game::Religion::GetName(GameCore::ReligionTypes) const@plt>
    0x2796513: mov    rdi,r15
    0x2796516: call   1e68110 <Localization::String::toUTF8()@plt>
    0x279651b: mov    rdi,rbx
    0x279651e: mov    rsi,rax
    0x2796521: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2796526: mov    rdi,rsp
    0x2796529: call   1e2f960 <Localization::String::~String()@plt>
    0x279652e: jmp    279653f
    0x2796530: lea    rsi,[rip+0x66681b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2796537: mov    rdi,rbx
    0x279653a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279653f: mov    eax,0x1
    0x2796544: add    rsp,0x80
    0x279654b: pop    rbx
    0x279654c: pop    r14
    0x279654e: pop    r15
    0x2796550: ret
    0x2796551: mov    rbx,rax
    0x2796554: mov    rdi,rsp
    0x2796557: call   1e2f960 <Localization::String::~String()@plt>
    0x279655c: mov    rdi,rbx
    0x279655f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27964d0";
}
#endif // XP2 scaffold
