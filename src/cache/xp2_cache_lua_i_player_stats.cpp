
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerStats
// XP2 pending 0x2814240
GameCore::Cache::Lua::XP2::IPlayerStats::IPlayerStats() {
    /* XP2 assembly
    0x2814240: push   rbx
    0x2814241: mov    rbx,rdi
    0x2814244: call   1e86b70 <GameCore::Cache::Lua::IPlayerStats::IPlayerStats()@plt>
    0x2814249: mov    rax,QWORD PTR [rip+0x12f7ab8]        # 3b0bd08 <vtable for GameCore::Cache::Lua::XP2::IPlayerStats+0x52e98>
    0x2814250: add    rax,0x10
    0x2814254: mov    QWORD PTR [rbx],rax
    0x2814257: pop    rbx
    0x2814258: ret
    */
    throw "TODO: reconstruct 0x2814240";
}
// XP2 pending 0x2813fe0
void GameCore::Cache::Lua::XP2::IPlayerStats::Register(lua_State * L) {
    /* XP2 assembly
    0x2813fe0: push   r14
    0x2813fe2: push   rbx
    0x2813fe3: push   rax
    0x2813fe4: mov    r14,QWORD PTR [rip+0x130570d]        # 3b196f8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::ms_pkInitializer-0xe95c8>
    0x2813feb: cmp    QWORD PTR [r14],0x0
    0x2813fef: je     2813ff9
    0x2813ff1: add    rsp,0x8
    0x2813ff5: pop    rbx
    0x2813ff6: pop    r14
    0x2813ff8: ret
    0x2813ff9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2813ffe: lea    rdx,[rip+0x703117]        # 2f1711c <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x2c>
    0x2814005: mov    edi,0x8
    0x281400a: mov    ecx,0x13
    0x281400f: mov    r8d,0x33
    0x2814015: xor    r9d,r9d
    0x2814018: mov    esi,eax
    0x281401a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281401f: mov    rbx,rax
    0x2814022: mov    QWORD PTR [rbx],0x0
    0x2814029: mov    rdi,rbx
    0x281402c: call   1e3c280 <GameCore::Cache::Lua::XP2::IPlayerStats::IPlayerStats()@plt>
    0x2814031: mov    rdi,QWORD PTR [r14]
    0x2814034: mov    QWORD PTR [r14],rbx
    0x2814037: test   rdi,rdi
    0x281403a: je     2813ff1
    0x281403c: add    rsp,0x8
    0x2814040: pop    rbx
    0x2814041: pop    r14
    0x2814043: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2813fe0";
}
// XP2 pending 0x2814050
void GameCore::Cache::Lua::XP2::IPlayerStats::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2814050: push   rbp
    0x2814051: push   rbx
    0x2814052: push   rax
    0x2814053: mov    ebp,edx
    0x2814055: mov    rbx,rsi
    0x2814058: call   1e4f3b0 <GameCore::Cache::Lua::IPlayerStats::PushMethods(lua_State*, int)@plt>
    0x281405d: mov    rsi,QWORD PTR [rip+0x130327c]        # 3b172e0 <GameCore::Cache::Lua::XP2::IPlayerStats::lGetDiplomaticVictoryPoints(lua_State*)+0x1303170>
    0x2814064: lea    rcx,[rip+0x70310d]        # 2f17178 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x88>
    0x281406b: xor    edx,edx
    0x281406d: xor    r8d,r8d
    0x2814070: mov    rdi,rbx
    0x2814073: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2814078: lea    rdx,[rip+0x7030fa]        # 2f17179 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x89>
    0x281407f: mov    rdi,rbx
    0x2814082: mov    esi,ebp
    0x2814084: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2814089: mov    rsi,QWORD PTR [rip+0x1306708]        # 3b1a798 <GameCore::Cache::Lua::XP2::IPlayerStats::lGetDiplomaticVictoryPointsTooltip(lua_State*)+0x13065d8>
    0x2814090: lea    rcx,[rip+0x7030fd]        # 2f17194 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0xa4>
    0x2814097: xor    edx,edx
    0x2814099: xor    r8d,r8d
    0x281409c: mov    rdi,rbx
    0x281409f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28140a4: lea    rdx,[rip+0x7030ea]        # 2f17195 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0xa5>
    0x28140ab: mov    rdi,rbx
    0x28140ae: mov    esi,ebp
    0x28140b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28140b5: mov    rsi,QWORD PTR [rip+0x1302ad4]        # 3b16b90 <GameCore::Cache::Lua::XP2::IPlayerStats::lGetScienceVictoryPoints(lua_State*)+0x1302930>
    0x28140bc: lea    rcx,[rip+0x7030f4]        # 2f171b7 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0xc7>
    0x28140c3: xor    edx,edx
    0x28140c5: xor    r8d,r8d
    0x28140c8: mov    rdi,rbx
    0x28140cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28140d0: lea    rdx,[rip+0x7030e1]        # 2f171b8 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0xc8>
    0x28140d7: mov    rdi,rbx
    0x28140da: mov    esi,ebp
    0x28140dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28140e1: mov    rsi,QWORD PTR [rip+0x12f2840]        # 3b06928 <GameCore::Cache::Lua::XP2::IPlayerStats::lGetScienceVictoryPointsPerTurn(lua_State*)+0x12f26b8>
    0x28140e8: lea    rcx,[rip+0x7030e1]        # 2f171d0 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0xe0>
    0x28140ef: xor    edx,edx
    0x28140f1: xor    r8d,r8d
    0x28140f4: mov    rdi,rbx
    0x28140f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28140fc: lea    rdx,[rip+0x7030ce]        # 2f171d1 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0xe1>
    0x2814103: mov    rdi,rbx
    0x2814106: mov    esi,ebp
    0x2814108: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x281410d: mov    rsi,QWORD PTR [rip+0x12f9dcc]        # 3b0dee0 <GameCore::Cache::Lua::XP2::IPlayerStats::lGetScienceVictoryPointsTotalNeeded(lua_State*)+0x12f9c60>
    0x2814114: lea    rcx,[rip+0x7030d5]        # 2f171f0 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x100>
    0x281411b: xor    edx,edx
    0x281411d: xor    r8d,r8d
    0x2814120: mov    rdi,rbx
    0x2814123: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2814128: lea    rdx,[rip+0x7030c2]        # 2f171f1 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x101>
    0x281412f: mov    rdi,rbx
    0x2814132: mov    esi,ebp
    0x2814134: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2814139: mov    rsi,QWORD PTR [rip+0x12f8040]        # 3b0c180 <GameCore::Cache::Lua::XP2::IPlayerStats::lGetHasRevivedPlayer(lua_State*)+0x12f7ef0>
    0x2814140: lea    rcx,[rip+0x7030cd]        # 2f17214 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x124>
    0x2814147: xor    edx,edx
    0x2814149: xor    r8d,r8d
    0x281414c: mov    rdi,rbx
    0x281414f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2814154: lea    rdx,[rip+0x7030ba]        # 2f17215 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerResources+0x125>
    0x281415b: mov    rdi,rbx
    0x281415e: mov    esi,ebp
    0x2814160: add    rsp,0x8
    0x2814164: pop    rbx
    0x2814165: pop    rbp
    0x2814166: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2814050";
}
// XP2 pending 0x2814170
int32 GameCore::Cache::Lua::XP2::IPlayerStats::lGetDiplomaticVictoryPoints(lua_State * L) {
    /* XP2 assembly
    0x2814170: push   r14
    0x2814172: push   rbx
    0x2814173: push   rax
    0x2814174: mov    rbx,rdi
    0x2814177: mov    esi,0x1
    0x281417c: mov    edx,0x1
    0x2814181: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2814186: mov    rdi,rax
    0x2814189: call   1e616d0 <GameCore::Cache::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x281418e: mov    r14,rsp
    0x2814191: mov    rdi,r14
    0x2814194: mov    rsi,rax
    0x2814197: call   1e59960 <TrackedValue::Value() const@plt>
    0x281419c: mov    rdi,r14
    0x281419f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x28141a4: mov    rdi,rbx
    0x28141a7: mov    esi,eax
    0x28141a9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28141ae: mov    eax,0x1
    0x28141b3: add    rsp,0x8
    0x28141b7: pop    rbx
    0x28141b8: pop    r14
    0x28141ba: ret
    */
    throw "TODO: reconstruct 0x2814170";
}
// XP2 pending 0x28141c0
int32 GameCore::Cache::Lua::XP2::IPlayerStats::lGetDiplomaticVictoryPointsTooltip(lua_State * L) {
    /* XP2 assembly
    0x28141c0: push   rbx
    0x28141c1: sub    rsp,0x20
    0x28141c5: mov    rbx,rdi
    0x28141c8: mov    esi,0x1
    0x28141cd: mov    edx,0x1
    0x28141d2: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x28141d7: xorps  xmm0,xmm0
    0x28141da: movaps XMMWORD PTR [rsp],xmm0
    0x28141de: mov    QWORD PTR [rsp+0x10],0x0
    0x28141e7: mov    rdi,rax
    0x28141ea: call   1e616d0 <GameCore::Cache::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x28141ef: mov    rdx,rsp
    0x28141f2: xor    esi,esi
    0x28141f4: mov    rdi,rax
    0x28141f7: call   1e890b0 <TrackedValue::GenerateToolTip(unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x28141fc: test   BYTE PTR [rsp],0x1
    0x2814200: je     2814209
    0x2814202: mov    rsi,QWORD PTR [rsp+0x10]
    0x2814207: jmp    281420e
    0x2814209: lea    rsi,[rsp+0x1]
    0x281420e: mov    rdi,rbx
    0x2814211: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2814216: mov    rdi,rsp
    0x2814219: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x281421e: mov    eax,0x1
    0x2814223: add    rsp,0x20
    0x2814227: pop    rbx
    0x2814228: ret
    0x2814229: mov    rbx,rax
    0x281422c: mov    rdi,rsp
    0x281422f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2814234: mov    rdi,rbx
    0x2814237: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28141c0";
}
// XP2 pending 0x2814260
int32 GameCore::Cache::Lua::XP2::IPlayerStats::lGetScienceVictoryPoints(lua_State * L) {
    /* XP2 assembly
    0x2814260: mov    rsi,QWORD PTR [rip+0x12fab89]        # 3b0edf0 <GameCore::Cache::Player::Stats::GetScienceVictoryPoints() const+0x1324670>
    0x2814267: xor    edx,edx
    0x2814269: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2814260";
}
// XP2 pending 0x2814270
int32 GameCore::Cache::Lua::XP2::IPlayerStats::lGetScienceVictoryPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2814270: mov    rsi,QWORD PTR [rip+0x12ff429]        # 3b136a0 <GameCore::Cache::Player::Stats::GetScienceVictoryPointsPerTurn() const+0x1328ef0>
    0x2814277: xor    edx,edx
    0x2814279: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2814270";
}
// XP2 pending 0x2814280
int32 GameCore::Cache::Lua::XP2::IPlayerStats::lGetScienceVictoryPointsTotalNeeded(lua_State * L) {
    /* XP2 assembly
    0x2814280: mov    rsi,QWORD PTR [rip+0x12f4f39]        # 3b091c0 <GameCore::Cache::Player::Stats::GetScienceVictoryPointsTotalNeeded() const+0x131e9e0>
    0x2814287: xor    edx,edx
    0x2814289: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2814280";
}
// XP2 pending 0x2814290
int32 GameCore::Cache::Lua::XP2::IPlayerStats::lGetHasRevivedPlayer(lua_State * L) {
    /* XP2 assembly
    0x2814290: mov    rsi,QWORD PTR [rip+0x13011c1]        # 3b15458 <GameCore::Cache::Player::Stats::GetHasRevivedPlayer(GameCore::PlayerTypes) const+0x132ade8>
    0x2814297: xor    edx,edx
    0x2814299: jmp    1eeee60 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Stats::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2814290";
}
#endif // XP2 scaffold
