
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerReligion
// XP2 pending 0x27a6a30
GameCore::Cache::Lua::IPlayerReligion::IPlayerReligion() {
    /* XP2 assembly
    0x27a6a30: mov    rax,QWORD PTR [rip+0x136de89]        # 3b148c0 <vtable for GameCore::Cache::Lua::IPlayerReligion+0x5d5a0>
    0x27a6a37: add    rax,0x10
    0x27a6a3b: mov    QWORD PTR [rdi],rax
    0x27a6a3e: ret
    */
    throw "TODO: reconstruct 0x27a6a30";
}
// XP2 pending 0x27a66c0
void GameCore::Cache::Lua::IPlayerReligion::Register(lua_State * L) {
    /* XP2 assembly
    0x27a66c0: push   r14
    0x27a66c2: push   rbx
    0x27a66c3: push   rax
    0x27a66c4: mov    r14,QWORD PTR [rip+0x1366565]        # 3b0cc30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::ms_pkInitializer-0xf5ff0>
    0x27a66cb: cmp    QWORD PTR [r14],0x0
    0x27a66cf: je     27a66d9
    0x27a66d1: add    rsp,0x8
    0x27a66d5: pop    rbx
    0x27a66d6: pop    r14
    0x27a66d8: ret
    0x27a66d9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a66de: lea    rdx,[rip+0x76b5de]        # 2f11cc3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x53>
    0x27a66e5: mov    edi,0x8
    0x27a66ea: mov    ecx,0x1b
    0x27a66ef: mov    r8d,0x33
    0x27a66f5: xor    r9d,r9d
    0x27a66f8: mov    esi,eax
    0x27a66fa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a66ff: mov    rbx,rax
    0x27a6702: mov    QWORD PTR [rbx],0x0
    0x27a6709: mov    rdi,rbx
    0x27a670c: call   1e44bd0 <GameCore::Cache::Lua::IPlayerReligion::IPlayerReligion()@plt>
    0x27a6711: mov    rdi,QWORD PTR [r14]
    0x27a6714: mov    QWORD PTR [r14],rbx
    0x27a6717: test   rdi,rdi
    0x27a671a: je     27a66d1
    0x27a671c: add    rsp,0x8
    0x27a6720: pop    rbx
    0x27a6721: pop    r14
    0x27a6723: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a66c0";
}
// XP2 pending 0x27a6740
void GameCore::Cache::Lua::IPlayerReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a6740: push   rbp
    0x27a6741: push   rbx
    0x27a6742: push   rax
    0x27a6743: mov    ebp,edx
    0x27a6745: mov    rbx,rsi
    0x27a6748: mov    rsi,QWORD PTR [rip+0x1370e31]        # 3b17580 <GameCore::Cache::Lua::IPlayerReligion::lGetFaithYield(lua_State*)+0x1370b30>
    0x27a674f: lea    rcx,[rip+0x76b5c9]        # 2f11d1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xaf>
    0x27a6756: xor    edx,edx
    0x27a6758: xor    r8d,r8d
    0x27a675b: mov    rdi,rbx
    0x27a675e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a6763: lea    rdx,[rip+0x76b5b6]        # 2f11d20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xb0>
    0x27a676a: mov    rdi,rbx
    0x27a676d: mov    esi,ebp
    0x27a676f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a6774: mov    rsi,QWORD PTR [rip+0x136585d]        # 3b0bfd8 <GameCore::Cache::Lua::IPlayerReligion::lGetFaithYieldToolTip(lua_State*)+0x1365578>
    0x27a677b: lea    rcx,[rip+0x76b5ac]        # 2f11d2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xbe>
    0x27a6782: xor    edx,edx
    0x27a6784: xor    r8d,r8d
    0x27a6787: mov    rdi,rbx
    0x27a678a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a678f: lea    rdx,[rip+0x76b599]        # 2f11d2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xbf>
    0x27a6796: mov    rdi,rbx
    0x27a6799: mov    esi,ebp
    0x27a679b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a67a0: mov    rsi,QWORD PTR [rip+0x136d009]        # 3b137b0 <GameCore::Cache::Lua::IPlayerReligion::lGetFaithBalance(lua_State*)+0x136cd40>
    0x27a67a7: lea    rcx,[rip+0x76b596]        # 2f11d44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xd4>
    0x27a67ae: xor    edx,edx
    0x27a67b0: xor    r8d,r8d
    0x27a67b3: mov    rdi,rbx
    0x27a67b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a67bb: lea    rdx,[rip+0x76b583]        # 2f11d45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xd5>
    0x27a67c2: mov    rdi,rbx
    0x27a67c5: mov    esi,ebp
    0x27a67c7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a67cc: mov    rsi,QWORD PTR [rip+0x136945d]        # 3b0fc30 <GameCore::Cache::Lua::IPlayerReligion::lGetReligionTypeCreated(lua_State*)+0x13691b0>
    0x27a67d3: lea    rcx,[rip+0x76b57b]        # 2f11d55 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xe5>
    0x27a67da: xor    edx,edx
    0x27a67dc: xor    r8d,r8d
    0x27a67df: mov    rdi,rbx
    0x27a67e2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a67e7: lea    rdx,[rip+0x76b568]        # 2f11d56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xe6>
    0x27a67ee: mov    rdi,rbx
    0x27a67f1: mov    esi,ebp
    0x27a67f3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a67f8: mov    rsi,QWORD PTR [rip+0x1361859]        # 3b08058 <GameCore::Cache::Lua::IPlayerReligion::lGetPantheon(lua_State*)+0x13615c8>
    0x27a67ff: lea    rcx,[rip+0x76b567]        # 2f11d6d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xfd>
    0x27a6806: xor    edx,edx
    0x27a6808: xor    r8d,r8d
    0x27a680b: mov    rdi,rbx
    0x27a680e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a6813: lea    rdx,[rip+0x76b554]        # 2f11d6e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xfe>
    0x27a681a: mov    rdi,rbx
    0x27a681d: mov    esi,ebp
    0x27a681f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a6824: mov    rsi,QWORD PTR [rip+0x1361825]        # 3b08050 <GameCore::Cache::Lua::IPlayerReligion::lCanCreatePantheon(lua_State*)+0x13615b0>
    0x27a682b: lea    rcx,[rip+0x76b548]        # 2f11d7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x10a>
    0x27a6832: xor    edx,edx
    0x27a6834: xor    r8d,r8d
    0x27a6837: mov    rdi,rbx
    0x27a683a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a683f: lea    rdx,[rip+0x76b535]        # 2f11d7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x10b>
    0x27a6846: mov    rdi,rbx
    0x27a6849: mov    esi,ebp
    0x27a684b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a6850: mov    rsi,QWORD PTR [rip+0x13640e1]        # 3b0a938 <GameCore::Cache::Lua::IPlayerReligion::lHasReligiousFoundingUnit(lua_State*)+0x1363e88>
    0x27a6857: lea    rcx,[rip+0x76b52f]        # 2f11d8d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x11d>
    0x27a685e: xor    edx,edx
    0x27a6860: xor    r8d,r8d
    0x27a6863: mov    rdi,rbx
    0x27a6866: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a686b: lea    rdx,[rip+0x76b51c]        # 2f11d8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x11e>
    0x27a6872: mov    rdi,rbx
    0x27a6875: mov    esi,ebp
    0x27a6877: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a687c: mov    rsi,QWORD PTR [rip+0x136dc65]        # 3b144e8 <GameCore::Cache::Lua::IPlayerReligion::lHasLaunchedInquisition(lua_State*)+0x136da28>
    0x27a6883: lea    rcx,[rip+0x76b51d]        # 2f11da7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x137>
    0x27a688a: xor    edx,edx
    0x27a688c: xor    r8d,r8d
    0x27a688f: mov    rdi,rbx
    0x27a6892: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a6897: lea    rdx,[rip+0x76b50a]        # 2f11da8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x138>
    0x27a689e: mov    rdi,rbx
    0x27a68a1: mov    esi,ebp
    0x27a68a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a68a8: mov    rsi,QWORD PTR [rip+0x1362449]        # 3b08cf8 <GameCore::Cache::Lua::IPlayerReligion::lGetReligionInMajorityOfCities(lua_State*)+0x1362228>
    0x27a68af: lea    rcx,[rip+0x76b509]        # 2f11dbf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x14f>
    0x27a68b6: xor    edx,edx
    0x27a68b8: xor    r8d,r8d
    0x27a68bb: mov    rdi,rbx
    0x27a68be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a68c3: lea    rdx,[rip+0x76b4f6]        # 2f11dc0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x150>
    0x27a68ca: mov    rdi,rbx
    0x27a68cd: mov    esi,ebp
    0x27a68cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a68d4: mov    rsi,QWORD PTR [rip+0x136de85]        # 3b14760 <GameCore::Cache::Lua::IPlayerReligion::lGetNumBeliefsEarned(lua_State*)+0x136dc80>
    0x27a68db: lea    rcx,[rip+0x76b4fc]        # 2f11dde <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x16e>
    0x27a68e2: xor    edx,edx
    0x27a68e4: xor    r8d,r8d
    0x27a68e7: mov    rdi,rbx
    0x27a68ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a68ef: lea    rdx,[rip+0x76b4e9]        # 2f11ddf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x16f>
    0x27a68f6: mov    rdi,rbx
    0x27a68f9: mov    esi,ebp
    0x27a68fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a6900: mov    rsi,QWORD PTR [rip+0x1363ea1]        # 3b0a7a8 <GameCore::Cache::Lua::IPlayerReligion::lGetHolyCityID(lua_State*)+0x1363e48>
    0x27a6907: lea    rcx,[rip+0x76b4e5]        # 2f11df3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x183>
    0x27a690e: xor    edx,edx
    0x27a6910: xor    r8d,r8d
    0x27a6913: mov    rdi,rbx
    0x27a6916: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a691b: lea    rdx,[rip+0x76b4d2]        # 2f11df4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x184>
    0x27a6922: mov    rdi,rbx
    0x27a6925: mov    esi,ebp
    0x27a6927: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a692c: mov    rsi,QWORD PTR [rip+0x1363fe5]        # 3b0a918 <GameCore::Cache::Lua::IPlayerReligion::lCanAfford(lua_State*)+0x1363f78>
    0x27a6933: lea    rcx,[rip+0x76b4c8]        # 2f11e02 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x192>
    0x27a693a: xor    edx,edx
    0x27a693c: xor    r8d,r8d
    0x27a693f: mov    rdi,rbx
    0x27a6942: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a6947: lea    rdx,[rip+0x76b4b5]        # 2f11e03 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x193>
    0x27a694e: mov    rdi,rbx
    0x27a6951: mov    esi,ebp
    0x27a6953: add    rsp,0x8
    0x27a6957: pop    rbx
    0x27a6958: pop    rbp
    0x27a6959: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a6740";
}
// XP2 pending 0x27a6730
void GameCore::Cache::Lua::IPlayerReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a6730: jmp    1f8ec40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a6730";
}
// XP2 pending 0x279e950
const char * GameCore::Cache::Lua::IPlayerReligion::GetTypeName() {
    /* XP2 assembly
    0x279e950: lea    rax,[rip+0x7718f9]        # 2f10250 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x290>
    0x279e957: ret
    */
    throw "TODO: reconstruct 0x279e950";
}
// XP2 pending 0x27a6a50
int32 GameCore::Cache::Lua::IPlayerReligion::lGetFaithYield(lua_State * L) {
    /* XP2 assembly
    0x27a6a50: mov    rsi,QWORD PTR [rip+0x1367e59]        # 3b0e8b0 <GameCore::Cache::Player::Religion::GetFaithYield() const+0x1328ff0>
    0x27a6a57: xor    edx,edx
    0x27a6a59: jmp    1ee7290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6a50";
}
// XP2 pending 0x27a6a60
int32 GameCore::Cache::Lua::IPlayerReligion::lGetFaithYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a6a60: mov    rsi,QWORD PTR [rip+0x136c4b1]        # 3b12f18 <GameCore::Cache::Player::Religion::GetFaithYieldToolTip() const+0x132d638>
    0x27a6a67: xor    edx,edx
    0x27a6a69: jmp    1f0f650 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6a60";
}
// XP2 pending 0x27a6a70
int32 GameCore::Cache::Lua::IPlayerReligion::lGetFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x27a6a70: mov    rsi,QWORD PTR [rip+0x136a341]        # 3b10db8 <GameCore::Cache::Player::Religion::GetFaithBalance() const+0x132b4b8>
    0x27a6a77: xor    edx,edx
    0x27a6a79: jmp    1ee7290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6a70";
}
// XP2 pending 0x27a6a80
int32 GameCore::Cache::Lua::IPlayerReligion::lGetReligionTypeCreated(lua_State * L) {
    /* XP2 assembly
    0x27a6a80: mov    rsi,QWORD PTR [rip+0x137a659]        # 3b210e0 <GameCore::Cache::Player::Religion::GetReligionTypeCreated() const+0x133b7c0>
    0x27a6a87: xor    edx,edx
    0x27a6a89: jmp    1e4ac20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6a80";
}
// XP2 pending 0x27a6a90
int32 GameCore::Cache::Lua::IPlayerReligion::lGetPantheon(lua_State * L) {
    /* XP2 assembly
    0x27a6a90: mov    rsi,QWORD PTR [rip+0x1378b99]        # 3b1f630 <GameCore::Cache::Player::Religion::GetPantheon() const+0x1339d00>
    0x27a6a97: xor    edx,edx
    0x27a6a99: jmp    1f0e290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6a90";
}
// XP2 pending 0x27a6aa0
int32 GameCore::Cache::Lua::IPlayerReligion::lCanCreatePantheon(lua_State * L) {
    /* XP2 assembly
    0x27a6aa0: mov    rsi,QWORD PTR [rip+0x1364a51]        # 3b0b4f8 <GameCore::Cache::Player::Religion::CanCreatePantheon() const+0x1325bb8>
    0x27a6aa7: xor    edx,edx
    0x27a6aa9: jmp    1e3b0d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6aa0";
}
// XP2 pending 0x27a6ab0
int32 GameCore::Cache::Lua::IPlayerReligion::lHasReligiousFoundingUnit(lua_State * L) {
    /* XP2 assembly
    0x27a6ab0: mov    rsi,QWORD PTR [rip+0x13627c9]        # 3b09280 <GameCore::Cache::Player::Religion::HasReligiousFoundingUnit() const+0x1323930>
    0x27a6ab7: xor    edx,edx
    0x27a6ab9: jmp    1e3b0d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6ab0";
}
// XP2 pending 0x27a6ac0
int32 GameCore::Cache::Lua::IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    /* XP2 assembly
    0x27a6ac0: mov    rsi,QWORD PTR [rip+0x1368611]        # 3b0f0d8 <GameCore::Cache::Player::Religion::HasLaunchedInquisition() const+0x1329778>
    0x27a6ac7: xor    edx,edx
    0x27a6ac9: jmp    1e3b0d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6ac0";
}
// XP2 pending 0x27a6ad0
int32 GameCore::Cache::Lua::IPlayerReligion::lGetReligionInMajorityOfCities(lua_State * L) {
    /* XP2 assembly
    0x27a6ad0: mov    rsi,QWORD PTR [rip+0x1363891]        # 3b0a368 <GameCore::Cache::Player::Religion::GetReligionInMajorityOfCities() const+0x13249f8>
    0x27a6ad7: xor    edx,edx
    0x27a6ad9: jmp    1e4ac20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6ad0";
}
// XP2 pending 0x27a6ae0
int32 GameCore::Cache::Lua::IPlayerReligion::lGetNumBeliefsEarned(lua_State * L) {
    /* XP2 assembly
    0x27a6ae0: mov    rsi,QWORD PTR [rip+0x13656a9]        # 3b0c190 <GameCore::Cache::Player::Religion::GetNumBeliefsEarned() const+0x1326810>
    0x27a6ae7: xor    edx,edx
    0x27a6ae9: jmp    1e3be00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6ae0";
}
// XP2 pending 0x27a6960
int32 GameCore::Cache::Lua::IPlayerReligion::lGetHolyCityID(lua_State * L) {
    /* XP2 assembly
    0x27a6960: push   r14
    0x27a6962: push   rbx
    0x27a6963: push   rax
    0x27a6964: mov    rbx,rdi
    0x27a6967: mov    esi,0x1
    0x27a696c: mov    edx,0x1
    0x27a6971: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6976: mov    r14,rsp
    0x27a6979: mov    rdi,r14
    0x27a697c: mov    rsi,rax
    0x27a697f: call   1e58e90 <GameCore::Cache::Player::Religion::GetHolyCityID() const@plt>
    0x27a6984: mov    rdi,rbx
    0x27a6987: mov    rsi,r14
    0x27a698a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27a698f: mov    eax,0x1
    0x27a6994: add    rsp,0x8
    0x27a6998: pop    rbx
    0x27a6999: pop    r14
    0x27a699b: ret
    */
    throw "TODO: reconstruct 0x27a6960";
}
// XP2 pending 0x27a69a0
int32 GameCore::Cache::Lua::IPlayerReligion::lCanAfford(lua_State * L) {
    /* XP2 assembly
    0x27a69a0: push   rbp
    0x27a69a1: push   r15
    0x27a69a3: push   r14
    0x27a69a5: push   rbx
    0x27a69a6: push   rax
    0x27a69a7: mov    rbx,rdi
    0x27a69aa: mov    esi,0x1
    0x27a69af: mov    edx,0x1
    0x27a69b4: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a69b9: mov    r14,rax
    0x27a69bc: mov    esi,0x2
    0x27a69c1: mov    rdi,rbx
    0x27a69c4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a69c9: mov    r15d,eax
    0x27a69cc: mov    esi,0x3
    0x27a69d1: mov    rdi,rbx
    0x27a69d4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a69d9: mov    ebp,eax
    0x27a69db: mov    esi,0x4
    0x27a69e0: mov    rdi,rbx
    0x27a69e3: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27a69e8: test   eax,eax
    0x27a69ea: je     27a69fd
    0x27a69ec: mov    esi,0x4
    0x27a69f1: mov    rdi,rbx
    0x27a69f4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a69f9: mov    ecx,eax
    0x27a69fb: jmp    27a69ff
    0x27a69fd: xor    ecx,ecx
    0x27a69ff: mov    rdi,r14
    0x27a6a02: mov    esi,r15d
    0x27a6a05: mov    edx,ebp
    0x27a6a07: call   1eb5c90 <GameCore::Cache::Player::Religion::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x27a6a0c: movzx  esi,al
    0x27a6a0f: mov    rdi,rbx
    0x27a6a12: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a6a17: mov    eax,0x1
    0x27a6a1c: add    rsp,0x8
    0x27a6a20: pop    rbx
    0x27a6a21: pop    r14
    0x27a6a23: pop    r15
    0x27a6a25: pop    rbp
    0x27a6a26: ret
    */
    throw "TODO: reconstruct 0x27a69a0";
}
#endif // XP2 scaffold
