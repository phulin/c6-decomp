
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerCulture
// XP2 pending 0x27a0c00
GameCore::Cache::Lua::IPlayerCulture::IPlayerCulture() {
    /* XP2 assembly
    0x27a0c00: mov    rax,QWORD PTR [rip+0x136ce79]        # 3b0da80 <vtable for GameCore::Cache::Lua::IPlayerCulture+0x56ae0>
    0x27a0c07: add    rax,0x10
    0x27a0c0b: mov    QWORD PTR [rdi],rax
    0x27a0c0e: ret
    */
    throw "TODO: reconstruct 0x27a0c00";
}
// XP2 pending 0x279f370
void GameCore::Cache::Lua::IPlayerCulture::Register(lua_State * L) {
    /* XP2 assembly
    0x279f370: push   r14
    0x279f372: push   rbx
    0x279f373: push   rax
    0x279f374: mov    r14,QWORD PTR [rip+0x13704fd]        # 3b0f878 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::ms_pkInitializer-0xf3388>
    0x279f37b: cmp    QWORD PTR [r14],0x0
    0x279f37f: je     279f389
    0x279f381: add    rsp,0x8
    0x279f385: pop    rbx
    0x279f386: pop    r14
    0x279f388: ret
    0x279f389: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279f38e: lea    rdx,[rip+0x77121b]        # 2f105b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x60>
    0x279f395: mov    edi,0x8
    0x279f39a: mov    ecx,0x22
    0x279f39f: mov    r8d,0x33
    0x279f3a5: xor    r9d,r9d
    0x279f3a8: mov    esi,eax
    0x279f3aa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279f3af: mov    rbx,rax
    0x279f3b2: mov    QWORD PTR [rbx],0x0
    0x279f3b9: mov    rdi,rbx
    0x279f3bc: call   1e74770 <GameCore::Cache::Lua::IPlayerCulture::IPlayerCulture()@plt>
    0x279f3c1: mov    rdi,QWORD PTR [r14]
    0x279f3c4: mov    QWORD PTR [r14],rbx
    0x279f3c7: test   rdi,rdi
    0x279f3ca: je     279f381
    0x279f3cc: add    rsp,0x8
    0x279f3d0: pop    rbx
    0x279f3d1: pop    r14
    0x279f3d3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x279f370";
}
// XP2 pending 0x279f3f0
void GameCore::Cache::Lua::IPlayerCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x279f3f0: push   rbp
    0x279f3f1: push   rbx
    0x279f3f2: push   rax
    0x279f3f3: mov    ebp,edx
    0x279f3f5: mov    rbx,rsi
    0x279f3f8: mov    rsi,QWORD PTR [rip+0x136d1a9]        # 3b0c5a8 <GameCore::Cache::Lua::IPlayerCulture::lGetCultureYield(lua_State*)+0x136b988>
    0x279f3ff: lea    rcx,[rip+0x76bd05]        # 2f0b10b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x10b>
    0x279f406: xor    edx,edx
    0x279f408: xor    r8d,r8d
    0x279f40b: mov    rdi,rbx
    0x279f40e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f413: lea    rdx,[rip+0x76bcf2]        # 2f0b10c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x10c>
    0x279f41a: mov    rdi,rbx
    0x279f41d: mov    esi,ebp
    0x279f41f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f424: mov    rsi,QWORD PTR [rip+0x1377925]        # 3b16d50 <GameCore::Cache::Lua::IPlayerCulture::lGetCultureYieldToolTip(lua_State*)+0x1376120>
    0x279f42b: lea    rcx,[rip+0x7711d9]        # 2f1060b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xbb>
    0x279f432: xor    edx,edx
    0x279f434: xor    r8d,r8d
    0x279f437: mov    rdi,rbx
    0x279f43a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f43f: lea    rdx,[rip+0x7711c6]        # 2f1060c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xbc>
    0x279f446: mov    rdi,rbx
    0x279f449: mov    esi,ebp
    0x279f44b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f450: mov    rsi,QWORD PTR [rip+0x1371079]        # 3b104d0 <GameCore::Cache::Lua::IPlayerCulture::lGetLifetimeCulture(lua_State*)+0x136f890>
    0x279f457: lea    rcx,[rip+0x7711c5]        # 2f10623 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xd3>
    0x279f45e: xor    edx,edx
    0x279f460: xor    r8d,r8d
    0x279f463: mov    rdi,rbx
    0x279f466: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f46b: lea    rdx,[rip+0x7711b2]        # 2f10624 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xd4>
    0x279f472: mov    rdi,rbx
    0x279f475: mov    esi,ebp
    0x279f477: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f47c: mov    rsi,QWORD PTR [rip+0x1375d15]        # 3b15198 <GameCore::Cache::Lua::IPlayerCulture::lGetStaycationers(lua_State*)+0x1374548>
    0x279f483: lea    rcx,[rip+0x7711ad]        # 2f10637 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xe7>
    0x279f48a: xor    edx,edx
    0x279f48c: xor    r8d,r8d
    0x279f48f: mov    rdi,rbx
    0x279f492: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f497: lea    rdx,[rip+0x77119a]        # 2f10638 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xe8>
    0x279f49e: mov    rdi,rbx
    0x279f4a1: mov    esi,ebp
    0x279f4a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f4a8: mov    rsi,QWORD PTR [rip+0x1376e99]        # 3b16348 <GameCore::Cache::Lua::IPlayerCulture::lGetTouristsTo(lua_State*)+0x13756e8>
    0x279f4af: lea    rcx,[rip+0x771193]        # 2f10649 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xf9>
    0x279f4b6: xor    edx,edx
    0x279f4b8: xor    r8d,r8d
    0x279f4bb: mov    rdi,rbx
    0x279f4be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f4c3: lea    rdx,[rip+0x771180]        # 2f1064a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0xfa>
    0x279f4ca: mov    rdi,rbx
    0x279f4cd: mov    esi,ebp
    0x279f4cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f4d4: mov    rsi,QWORD PTR [rip+0x136cf0d]        # 3b0c3e8 <GameCore::Cache::Lua::IPlayerCulture::lGetTouristsFrom(lua_State*)+0x136b778>
    0x279f4db: lea    rcx,[rip+0x771176]        # 2f10658 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x108>
    0x279f4e2: xor    edx,edx
    0x279f4e4: xor    r8d,r8d
    0x279f4e7: mov    rdi,rbx
    0x279f4ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f4ef: lea    rdx,[rip+0x771163]        # 2f10659 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x109>
    0x279f4f6: mov    rdi,rbx
    0x279f4f9: mov    esi,ebp
    0x279f4fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f500: mov    rsi,QWORD PTR [rip+0x137a4b9]        # 3b199c0 <GameCore::Cache::Lua::IPlayerCulture::lGetTouristsFromTooltip(lua_State*)+0x1379b70>
    0x279f507: lea    rcx,[rip+0x77115b]        # 2f10669 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x119>
    0x279f50e: xor    edx,edx
    0x279f510: xor    r8d,r8d
    0x279f513: mov    rdi,rbx
    0x279f516: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f51b: lea    rdx,[rip+0x771148]        # 2f1066a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x11a>
    0x279f522: mov    rdi,rbx
    0x279f525: mov    esi,ebp
    0x279f527: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f52c: mov    rsi,QWORD PTR [rip+0x1376805]        # 3b15d38 <GameCore::Cache::Lua::IPlayerCulture::lGetCurrentGovernment(lua_State*)+0x13750b8>
    0x279f533: lea    rcx,[rip+0x771147]        # 2f10681 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x131>
    0x279f53a: xor    edx,edx
    0x279f53c: xor    r8d,r8d
    0x279f53f: mov    rdi,rbx
    0x279f542: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f547: lea    rdx,[rip+0x771134]        # 2f10682 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x132>
    0x279f54e: mov    rdi,rbx
    0x279f551: mov    esi,ebp
    0x279f553: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f558: mov    rsi,QWORD PTR [rip+0x1381f09]        # 3b21468 <GameCore::Cache::Lua::IPlayerCulture::lIsInAnarchy(lua_State*)+0x13807d8>
    0x279f55f: lea    rcx,[rip+0x771131]        # 2f10697 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x147>
    0x279f566: xor    edx,edx
    0x279f568: xor    r8d,r8d
    0x279f56b: mov    rdi,rbx
    0x279f56e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f573: lea    rdx,[rip+0x77111e]        # 2f10698 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x148>
    0x279f57a: mov    rdi,rbx
    0x279f57d: mov    esi,ebp
    0x279f57f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f584: mov    rsi,QWORD PTR [rip+0x137a4cd]        # 3b19a58 <GameCore::Cache::Lua::IPlayerCulture::lGetNumPolicySlots(lua_State*)+0x1378db8>
    0x279f58b: lea    rcx,[rip+0x771112]        # 2f106a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x154>
    0x279f592: xor    edx,edx
    0x279f594: xor    r8d,r8d
    0x279f597: mov    rdi,rbx
    0x279f59a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f59f: lea    rdx,[rip+0x7710ff]        # 2f106a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x155>
    0x279f5a6: mov    rdi,rbx
    0x279f5a9: mov    esi,ebp
    0x279f5ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f5b0: mov    rsi,QWORD PTR [rip+0x137b809]        # 3b1adc0 <GameCore::Cache::Lua::IPlayerCulture::lGetNumPolicySlotsOpen(lua_State*)+0x137a110>
    0x279f5b7: lea    rcx,[rip+0x7710f9]        # 2f106b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x167>
    0x279f5be: xor    edx,edx
    0x279f5c0: xor    r8d,r8d
    0x279f5c3: mov    rdi,rbx
    0x279f5c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f5cb: lea    rdx,[rip+0x7710e6]        # 2f106b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x168>
    0x279f5d2: mov    rdi,rbx
    0x279f5d5: mov    esi,ebp
    0x279f5d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f5dc: mov    rsi,QWORD PTR [rip+0x137c625]        # 3b1bc08 <GameCore::Cache::Lua::IPlayerCulture::lGetNumPoliciesUnlocked(lua_State*)+0x137af48>
    0x279f5e3: lea    rcx,[rip+0x7710e4]        # 2f106ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x17e>
    0x279f5ea: xor    edx,edx
    0x279f5ec: xor    r8d,r8d
    0x279f5ef: mov    rdi,rbx
    0x279f5f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f5f7: lea    rdx,[rip+0x7710d1]        # 2f106cf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x17f>
    0x279f5fe: mov    rdi,rbx
    0x279f601: mov    esi,ebp
    0x279f603: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f608: mov    rsi,QWORD PTR [rip+0x13825f9]        # 3b21c08 <GameCore::Cache::Lua::IPlayerCulture::lGetExtraTradeRouteTourismModifier(lua_State*)+0x1380f38>
    0x279f60f: lea    rcx,[rip+0x7710d0]        # 2f106e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x196>
    0x279f616: xor    edx,edx
    0x279f618: xor    r8d,r8d
    0x279f61b: mov    rdi,rbx
    0x279f61e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f623: lea    rdx,[rip+0x7710bd]        # 2f106e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x197>
    0x279f62a: mov    rdi,rbx
    0x279f62d: mov    esi,ebp
    0x279f62f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f634: mov    rsi,QWORD PTR [rip+0x13784cd]        # 3b17b08 <GameCore::Cache::Lua::IPlayerCulture::lGetSlotType(lua_State*)+0x1377bf8>
    0x279f63b: lea    rcx,[rip+0x7710c7]        # 2f10709 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1b9>
    0x279f642: xor    edx,edx
    0x279f644: xor    r8d,r8d
    0x279f647: mov    rdi,rbx
    0x279f64a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f64f: lea    rdx,[rip+0x7710b4]        # 2f1070a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1ba>
    0x279f656: mov    rdi,rbx
    0x279f659: mov    esi,ebp
    0x279f65b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f660: mov    rsi,QWORD PTR [rip+0x1367421]        # 3b06a88 <GameCore::Cache::Lua::IPlayerCulture::lGetSlotPolicy(lua_State*)+0x1366b28>
    0x279f667: lea    rcx,[rip+0x7710a8]        # 2f10716 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1c6>
    0x279f66e: xor    edx,edx
    0x279f670: xor    r8d,r8d
    0x279f673: mov    rdi,rbx
    0x279f676: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f67b: lea    rdx,[rip+0x771095]        # 2f10717 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1c7>
    0x279f682: mov    rdi,rbx
    0x279f685: mov    esi,ebp
    0x279f687: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f68c: mov    rsi,QWORD PTR [rip+0x137008d]        # 3b0f720 <GameCore::Cache::Lua::IPlayerCulture::lIsPolicyUnlocked(lua_State*)+0x136f770>
    0x279f693: lea    rcx,[rip+0x77108b]        # 2f10725 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1d5>
    0x279f69a: xor    edx,edx
    0x279f69c: xor    r8d,r8d
    0x279f69f: mov    rdi,rbx
    0x279f6a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f6a7: lea    rdx,[rip+0x771078]        # 2f10726 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1d6>
    0x279f6ae: mov    rdi,rbx
    0x279f6b1: mov    esi,ebp
    0x279f6b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f6b8: mov    rsi,QWORD PTR [rip+0x136f969]        # 3b0f028 <GameCore::Cache::Lua::IPlayerCulture::lIsPolicyObsolete(lua_State*)+0x136f018>
    0x279f6bf: lea    rcx,[rip+0x771071]        # 2f10737 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1e7>
    0x279f6c6: xor    edx,edx
    0x279f6c8: xor    r8d,r8d
    0x279f6cb: mov    rdi,rbx
    0x279f6ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f6d3: lea    rdx,[rip+0x77105e]        # 2f10738 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1e8>
    0x279f6da: mov    rdi,rbx
    0x279f6dd: mov    esi,ebp
    0x279f6df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f6e4: mov    rsi,QWORD PTR [rip+0x137e165]        # 3b1d850 <GameCore::Cache::Lua::IPlayerCulture::lIsPolicyActive(lua_State*)+0x137d7e0>
    0x279f6eb: lea    rcx,[rip+0x771057]        # 2f10749 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1f9>
    0x279f6f2: xor    edx,edx
    0x279f6f4: xor    r8d,r8d
    0x279f6f7: mov    rdi,rbx
    0x279f6fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f6ff: lea    rdx,[rip+0x771044]        # 2f1074a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1fa>
    0x279f706: mov    rdi,rbx
    0x279f709: mov    esi,ebp
    0x279f70b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f710: mov    rsi,QWORD PTR [rip+0x136bf51]        # 3b0b668 <GameCore::Cache::Lua::IPlayerCulture::lRequestEnactPolicy(lua_State*)+0x136b598>
    0x279f717: lea    rcx,[rip+0x77103b]        # 2f10759 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x209>
    0x279f71e: xor    edx,edx
    0x279f720: xor    r8d,r8d
    0x279f723: mov    rdi,rbx
    0x279f726: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f72b: lea    rdx,[rip+0x771028]        # 2f1075a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x20a>
    0x279f732: mov    rdi,rbx
    0x279f735: mov    esi,ebp
    0x279f737: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f73c: mov    rsi,QWORD PTR [rip+0x13722e5]        # 3b11a28 <GameCore::Cache::Lua::IPlayerCulture::lRequestPolicyChanges(lua_State*)+0x13718e8>
    0x279f743: lea    rcx,[rip+0x771023]        # 2f1076d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x21d>
    0x279f74a: xor    edx,edx
    0x279f74c: xor    r8d,r8d
    0x279f74f: mov    rdi,rbx
    0x279f752: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f757: lea    rdx,[rip+0x771010]        # 2f1076e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x21e>
    0x279f75e: mov    rdi,rbx
    0x279f761: mov    esi,ebp
    0x279f763: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f768: mov    rsi,QWORD PTR [rip+0x13723a9]        # 3b11b18 <GameCore::Cache::Lua::IPlayerCulture::lRequestClearSlot(lua_State*)+0x1371708>
    0x279f76f: lea    rcx,[rip+0x77100d]        # 2f10783 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x233>
    0x279f776: xor    edx,edx
    0x279f778: xor    r8d,r8d
    0x279f77b: mov    rdi,rbx
    0x279f77e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f783: lea    rdx,[rip+0x770ffa]        # 2f10784 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x234>
    0x279f78a: mov    rdi,rbx
    0x279f78d: mov    esi,ebp
    0x279f78f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f794: mov    rsi,QWORD PTR [rip+0x136bd75]        # 3b0b510 <GameCore::Cache::Lua::IPlayerCulture::lGetEnactPolicyCost(lua_State*)+0x136b0b0>
    0x279f79b: lea    rcx,[rip+0x770ff3]        # 2f10795 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x245>
    0x279f7a2: xor    edx,edx
    0x279f7a4: xor    r8d,r8d
    0x279f7a7: mov    rdi,rbx
    0x279f7aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f7af: lea    rdx,[rip+0x770fe0]        # 2f10796 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x246>
    0x279f7b6: mov    rdi,rbx
    0x279f7b9: mov    esi,ebp
    0x279f7bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f7c0: mov    rsi,QWORD PTR [rip+0x1381171]        # 3b20938 <GameCore::Cache::Lua::IPlayerCulture::lCanSlotPolicy(lua_State*)+0x1380478>
    0x279f7c7: lea    rcx,[rip+0x770fdb]        # 2f107a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x259>
    0x279f7ce: xor    edx,edx
    0x279f7d0: xor    r8d,r8d
    0x279f7d3: mov    rdi,rbx
    0x279f7d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f7db: lea    rdx,[rip+0x770fc8]        # 2f107aa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x25a>
    0x279f7e2: mov    rdi,rbx
    0x279f7e5: mov    esi,ebp
    0x279f7e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f7ec: mov    rsi,QWORD PTR [rip+0x137a0cd]        # 3b198c0 <GameCore::Cache::Lua::IPlayerCulture::lIsGovernmentUnlocked(lua_State*)+0x1379390>
    0x279f7f3: lea    rcx,[rip+0x770fbe]        # 2f107b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x268>
    0x279f7fa: xor    edx,edx
    0x279f7fc: xor    r8d,r8d
    0x279f7ff: mov    rdi,rbx
    0x279f802: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f807: lea    rdx,[rip+0x770fab]        # 2f107b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x269>
    0x279f80e: mov    rdi,rbx
    0x279f811: mov    esi,ebp
    0x279f813: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f818: mov    rsi,QWORD PTR [rip+0x13752a1]        # 3b14ac0 <GameCore::Cache::Lua::IPlayerCulture::lGetAnarchyTurns(lua_State*)+0x1373de0>
    0x279f81f: lea    rcx,[rip+0x770fa8]        # 2f107ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x27e>
    0x279f826: xor    edx,edx
    0x279f828: xor    r8d,r8d
    0x279f82b: mov    rdi,rbx
    0x279f82e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f833: lea    rdx,[rip+0x770f95]        # 2f107cf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x27f>
    0x279f83a: mov    rdi,rbx
    0x279f83d: mov    esi,ebp
    0x279f83f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f844: mov    rsi,QWORD PTR [rip+0x137e255]        # 3b1daa0 <GameCore::Cache::Lua::IPlayerCulture::lGetAnarchyEndTurn(lua_State*)+0x137cdb0>
    0x279f84b: lea    rcx,[rip+0x770f8d]        # 2f107df <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x28f>
    0x279f852: xor    edx,edx
    0x279f854: xor    r8d,r8d
    0x279f857: mov    rdi,rbx
    0x279f85a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f85f: lea    rdx,[rip+0x770f7a]        # 2f107e0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x290>
    0x279f866: mov    rdi,rbx
    0x279f869: mov    esi,ebp
    0x279f86b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f870: mov    rsi,QWORD PTR [rip+0x137e169]        # 3b1d9e0 <GameCore::Cache::Lua::IPlayerCulture::lCanChangeGovernment(lua_State*)+0x137d450>
    0x279f877: lea    rcx,[rip+0x770f74]        # 2f107f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2a2>
    0x279f87e: xor    edx,edx
    0x279f880: xor    r8d,r8d
    0x279f883: mov    rdi,rbx
    0x279f886: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f88b: lea    rdx,[rip+0x770f61]        # 2f107f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2a3>
    0x279f892: mov    rdi,rbx
    0x279f895: mov    esi,ebp
    0x279f897: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f89c: mov    rsi,QWORD PTR [rip+0x136816d]        # 3b07a10 <GameCore::Cache::Lua::IPlayerCulture::lCanChangeGovernmentAtAll(lua_State*)+0x1367420>
    0x279f8a3: lea    rcx,[rip+0x770f5d]        # 2f10807 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2b7>
    0x279f8aa: xor    edx,edx
    0x279f8ac: xor    r8d,r8d
    0x279f8af: mov    rdi,rbx
    0x279f8b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f8b7: lea    rdx,[rip+0x770f4a]        # 2f10808 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2b8>
    0x279f8be: mov    rdi,rbx
    0x279f8c1: mov    esi,ebp
    0x279f8c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f8c8: mov    rsi,QWORD PTR [rip+0x1374c29]        # 3b144f8 <GameCore::Cache::Lua::IPlayerCulture::lRequestChangeGovernment(lua_State*)+0x1373ed8>
    0x279f8cf: lea    rcx,[rip+0x770f4b]        # 2f10821 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2d1>
    0x279f8d6: xor    edx,edx
    0x279f8d8: xor    r8d,r8d
    0x279f8db: mov    rdi,rbx
    0x279f8de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f8e3: lea    rdx,[rip+0x770f38]        # 2f10822 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2d2>
    0x279f8ea: mov    rdi,rbx
    0x279f8ed: mov    esi,ebp
    0x279f8ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f8f4: mov    rsi,QWORD PTR [rip+0x13812d5]        # 3b20bd0 <GameCore::Cache::Lua::IPlayerCulture::lGetProgressingCivic(lua_State*)+0x1380550>
    0x279f8fb: lea    rcx,[rip+0x770f38]        # 2f1083a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2ea>
    0x279f902: xor    edx,edx
    0x279f904: xor    r8d,r8d
    0x279f907: mov    rdi,rbx
    0x279f90a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f90f: lea    rdx,[rip+0x770f25]        # 2f1083b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2eb>
    0x279f916: mov    rdi,rbx
    0x279f919: mov    esi,ebp
    0x279f91b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f920: mov    rsi,QWORD PTR [rip+0x137ff09]        # 3b1f830 <GameCore::Cache::Lua::IPlayerCulture::lGetTurnsLeft(lua_State*)+0x137f180>
    0x279f927: lea    rcx,[rip+0x76a8cb]        # 2f0a1f9 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xe9>
    0x279f92e: xor    edx,edx
    0x279f930: xor    r8d,r8d
    0x279f933: mov    rdi,rbx
    0x279f936: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f93b: lea    rdx,[rip+0x76a8b8]        # 2f0a1fa <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xea>
    0x279f942: mov    rdi,rbx
    0x279f945: mov    esi,ebp
    0x279f947: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f94c: mov    rsi,QWORD PTR [rip+0x1377ffd]        # 3b17950 <GameCore::Cache::Lua::IPlayerCulture::lGetTurnsToProgressCivic(lua_State*)+0x1377270>
    0x279f953: lea    rcx,[rip+0x770ef5]        # 2f1084f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2ff>
    0x279f95a: xor    edx,edx
    0x279f95c: xor    r8d,r8d
    0x279f95f: mov    rdi,rbx
    0x279f962: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f967: lea    rdx,[rip+0x770ee2]        # 2f10850 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x300>
    0x279f96e: mov    rdi,rbx
    0x279f971: mov    esi,ebp
    0x279f973: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f978: mov    rsi,QWORD PTR [rip+0x1373a71]        # 3b133f0 <GameCore::Cache::Lua::IPlayerCulture::lHasCivic(lua_State*)+0x13726f0>
    0x279f97f: lea    rcx,[rip+0x770ee2]        # 2f10868 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x318>
    0x279f986: xor    edx,edx
    0x279f988: xor    r8d,r8d
    0x279f98b: mov    rdi,rbx
    0x279f98e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f993: lea    rdx,[rip+0x7b875e]        # 2f580f8 <Serialization::CurrentVersion+0x19c>
    0x279f99a: mov    rdi,rbx
    0x279f99d: mov    esi,ebp
    0x279f99f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f9a4: mov    rsi,QWORD PTR [rip+0x137a4cd]        # 3b19e78 <GameCore::Cache::Lua::IPlayerCulture::lGetCulturalProgress(lua_State*)+0x1379168>
    0x279f9ab: lea    rcx,[rip+0x770ec0]        # 2f10872 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x322>
    0x279f9b2: xor    edx,edx
    0x279f9b4: xor    r8d,r8d
    0x279f9b7: mov    rdi,rbx
    0x279f9ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f9bf: lea    rdx,[rip+0x770ead]        # 2f10873 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x323>
    0x279f9c6: mov    rdi,rbx
    0x279f9c9: mov    esi,ebp
    0x279f9cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f9d0: mov    rsi,QWORD PTR [rip+0x13760e9]        # 3b15ac0 <GameCore::Cache::Lua::IPlayerCulture::lGetCultureCost(lua_State*)+0x1374da0>
    0x279f9d7: lea    rcx,[rip+0x770ea9]        # 2f10887 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x337>
    0x279f9de: xor    edx,edx
    0x279f9e0: xor    r8d,r8d
    0x279f9e3: mov    rdi,rbx
    0x279f9e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279f9eb: lea    rdx,[rip+0x770e96]        # 2f10888 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x338>
    0x279f9f2: mov    rdi,rbx
    0x279f9f5: mov    esi,ebp
    0x279f9f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279f9fc: mov    rsi,QWORD PTR [rip+0x136eb25]        # 3b0e528 <GameCore::Cache::Lua::IPlayerCulture::lGetCivicPath(lua_State*)+0x136ddf8>
    0x279fa03: lea    rcx,[rip+0x770e8d]        # 2f10897 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x347>
    0x279fa0a: xor    edx,edx
    0x279fa0c: xor    r8d,r8d
    0x279fa0f: mov    rdi,rbx
    0x279fa12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fa17: lea    rdx,[rip+0x770e7a]        # 2f10898 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x348>
    0x279fa1e: mov    rdi,rbx
    0x279fa21: mov    esi,ebp
    0x279fa23: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fa28: mov    rsi,QWORD PTR [rip+0x1376b09]        # 3b16538 <GameCore::Cache::Lua::IPlayerCulture::lGetCivicQueue(lua_State*)+0x1375c88>
    0x279fa2f: lea    rcx,[rip+0x770e6f]        # 2f108a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x355>
    0x279fa36: xor    edx,edx
    0x279fa38: xor    r8d,r8d
    0x279fa3b: mov    rdi,rbx
    0x279fa3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fa43: lea    rdx,[rip+0x770e5c]        # 2f108a6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x356>
    0x279fa4a: mov    rdi,rbx
    0x279fa4d: mov    esi,ebp
    0x279fa4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fa54: mov    rsi,QWORD PTR [rip+0x1371e0d]        # 3b11868 <GameCore::Cache::Lua::IPlayerCulture::lCanProgress(lua_State*)+0x1370b38>
    0x279fa5b: lea    rcx,[rip+0x770e52]        # 2f108b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x364>
    0x279fa62: xor    edx,edx
    0x279fa64: xor    r8d,r8d
    0x279fa67: mov    rdi,rbx
    0x279fa6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fa6f: lea    rdx,[rip+0x770e3f]        # 2f108b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x365>
    0x279fa76: mov    rdi,rbx
    0x279fa79: mov    esi,ebp
    0x279fa7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fa80: mov    rsi,QWORD PTR [rip+0x1378a01]        # 3b18488 <GameCore::Cache::Lua::IPlayerCulture::lCanTriggerBoost(lua_State*)+0x1377748>
    0x279fa87: lea    rcx,[rip+0x770e33]        # 2f108c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x371>
    0x279fa8e: xor    edx,edx
    0x279fa90: xor    r8d,r8d
    0x279fa93: mov    rdi,rbx
    0x279fa96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fa9b: lea    rdx,[rip+0x770e20]        # 2f108c2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x372>
    0x279faa2: mov    rdi,rbx
    0x279faa5: mov    esi,ebp
    0x279faa7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279faac: mov    rsi,QWORD PTR [rip+0x136f665]        # 3b0f118 <GameCore::Cache::Lua::IPlayerCulture::lHasBoostBeenTriggered(lua_State*)+0x136e3c8>
    0x279fab3: lea    rcx,[rip+0x770e18]        # 2f108d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x382>
    0x279faba: xor    edx,edx
    0x279fabc: xor    r8d,r8d
    0x279fabf: mov    rdi,rbx
    0x279fac2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fac7: lea    rdx,[rip+0x770e05]        # 2f108d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x383>
    0x279face: mov    rdi,rbx
    0x279fad1: mov    esi,ebp
    0x279fad3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fad8: mov    rsi,QWORD PTR [rip+0x1375169]        # 3b14c48 <GameCore::Cache::Lua::IPlayerCulture::lCivicCompletedThisTurn(lua_State*)+0x1373ee8>
    0x279fadf: lea    rcx,[rip+0x770e03]        # 2f108e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x399>
    0x279fae6: xor    edx,edx
    0x279fae8: xor    r8d,r8d
    0x279faeb: mov    rdi,rbx
    0x279faee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279faf3: lea    rdx,[rip+0x7b867c]        # 2f58176 <Serialization::CurrentVersion+0x21a>
    0x279fafa: mov    rdi,rbx
    0x279fafd: mov    esi,ebp
    0x279faff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fb04: mov    rsi,QWORD PTR [rip+0x1369245]        # 3b08d50 <GameCore::Cache::Lua::IPlayerCulture::lGetCivicCompletedThisTurn(lua_State*)+0x1367fe0>
    0x279fb0b: lea    rcx,[rip+0x770def]        # 2f10901 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3b1>
    0x279fb12: xor    edx,edx
    0x279fb14: xor    r8d,r8d
    0x279fb17: mov    rdi,rbx
    0x279fb1a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fb1f: lea    rdx,[rip+0x770ddc]        # 2f10902 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3b2>
    0x279fb26: mov    rdi,rbx
    0x279fb29: mov    esi,ebp
    0x279fb2b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fb30: mov    rsi,QWORD PTR [rip+0x1375139]        # 3b14c70 <GameCore::Cache::Lua::IPlayerCulture::lCivicUnlocksGovernment(lua_State*)+0x1373ef0>
    0x279fb37: lea    rcx,[rip+0x770dde]        # 2f1091c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3cc>
    0x279fb3e: xor    edx,edx
    0x279fb40: xor    r8d,r8d
    0x279fb43: mov    rdi,rbx
    0x279fb46: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fb4b: lea    rdx,[rip+0x770dcb]        # 2f1091d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3cd>
    0x279fb52: mov    rdi,rbx
    0x279fb55: mov    esi,ebp
    0x279fb57: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fb5c: mov    rsi,QWORD PTR [rip+0x13763c5]        # 3b15f28 <GameCore::Cache::Lua::IPlayerCulture::lPolicyChangeMade(lua_State*)+0x1375198>
    0x279fb63: lea    rcx,[rip+0x770dca]        # 2f10934 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3e4>
    0x279fb6a: xor    edx,edx
    0x279fb6c: xor    r8d,r8d
    0x279fb6f: mov    rdi,rbx
    0x279fb72: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fb77: lea    rdx,[rip+0x770db7]        # 2f10935 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3e5>
    0x279fb7e: mov    rdi,rbx
    0x279fb81: mov    esi,ebp
    0x279fb83: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fb88: mov    rsi,QWORD PTR [rip+0x13713e1]        # 3b10f70 <GameCore::Cache::Lua::IPlayerCulture::lGovernmentChangeMade(lua_State*)+0x13701d0>
    0x279fb8f: lea    rcx,[rip+0x770db0]        # 2f10946 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3f6>
    0x279fb96: xor    edx,edx
    0x279fb98: xor    r8d,r8d
    0x279fb9b: mov    rdi,rbx
    0x279fb9e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fba3: lea    rdx,[rip+0x770d9d]        # 2f10947 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3f7>
    0x279fbaa: mov    rdi,rbx
    0x279fbad: mov    esi,ebp
    0x279fbaf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fbb4: mov    rsi,QWORD PTR [rip+0x136e025]        # 3b0dbe0 <GameCore::Cache::Lua::IPlayerCulture::lGovernmentChangeConsidered(lua_State*)+0x136ce30>
    0x279fbbb: lea    rcx,[rip+0x770d9a]        # 2f1095c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x40c>
    0x279fbc2: xor    edx,edx
    0x279fbc4: xor    r8d,r8d
    0x279fbc7: mov    rdi,rbx
    0x279fbca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fbcf: lea    rdx,[rip+0x770d87]        # 2f1095d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x40d>
    0x279fbd6: mov    rdi,rbx
    0x279fbd9: mov    esi,ebp
    0x279fbdb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fbe0: mov    rsi,QWORD PTR [rip+0x136e9d9]        # 3b0e5c0 <GameCore::Cache::Lua::IPlayerCulture::lSetGovernmentChangeConsidered(lua_State*)+0x136d800>
    0x279fbe7: lea    rcx,[rip+0x770d8a]        # 2f10978 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x428>
    0x279fbee: xor    edx,edx
    0x279fbf0: xor    r8d,r8d
    0x279fbf3: mov    rdi,rbx
    0x279fbf6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fbfb: lea    rdx,[rip+0x770d77]        # 2f10979 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x429>
    0x279fc02: mov    rdi,rbx
    0x279fc05: mov    esi,ebp
    0x279fc07: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fc0c: mov    rsi,QWORD PTR [rip+0x137d0e5]        # 3b1ccf8 <GameCore::Cache::Lua::IPlayerCulture::lGetCostToUnlockPolicies(lua_State*)+0x137bf28>
    0x279fc13: lea    rcx,[rip+0x770d7d]        # 2f10997 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x447>
    0x279fc1a: xor    edx,edx
    0x279fc1c: xor    r8d,r8d
    0x279fc1f: mov    rdi,rbx
    0x279fc22: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fc27: lea    rdx,[rip+0x770d6a]        # 2f10998 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x448>
    0x279fc2e: mov    rdi,rbx
    0x279fc31: mov    esi,ebp
    0x279fc33: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fc38: mov    rsi,QWORD PTR [rip+0x1375369]        # 3b14fa8 <GameCore::Cache::Lua::IPlayerCulture::lGetFlatBonus(lua_State*)+0x13741c8>
    0x279fc3f: lea    rcx,[rip+0x770d6a]        # 2f109b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x460>
    0x279fc46: xor    edx,edx
    0x279fc48: xor    r8d,r8d
    0x279fc4b: mov    rdi,rbx
    0x279fc4e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fc53: lea    rdx,[rip+0x770d57]        # 2f109b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x461>
    0x279fc5a: mov    rdi,rbx
    0x279fc5d: mov    esi,ebp
    0x279fc5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fc64: mov    rsi,QWORD PTR [rip+0x1372e35]        # 3b12aa0 <GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonus(lua_State*)+0x1371cb0>
    0x279fc6b: lea    rcx,[rip+0x770d4c]        # 2f109be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x46e>
    0x279fc72: xor    edx,edx
    0x279fc74: xor    r8d,r8d
    0x279fc77: mov    rdi,rbx
    0x279fc7a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fc7f: lea    rdx,[rip+0x770d39]        # 2f109bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x46f>
    0x279fc86: mov    rdi,rbx
    0x279fc89: mov    esi,ebp
    0x279fc8b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fc90: mov    rsi,QWORD PTR [rip+0x137dc21]        # 3b1d8b8 <GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonusInterval(lua_State*)+0x137cab8>
    0x279fc97: lea    rcx,[rip+0x770d36]        # 2f109d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x484>
    0x279fc9e: xor    edx,edx
    0x279fca0: xor    r8d,r8d
    0x279fca3: mov    rdi,rbx
    0x279fca6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fcab: lea    rdx,[rip+0x770d23]        # 2f109d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x485>
    0x279fcb2: mov    rdi,rbx
    0x279fcb5: mov    esi,ebp
    0x279fcb7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fcbc: mov    rsi,QWORD PTR [rip+0x136f805]        # 3b0f4c8 <GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonusIncrement(lua_State*)+0x136e6b8>
    0x279fcc3: lea    rcx,[rip+0x770d28]        # 2f109f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4a2>
    0x279fcca: xor    edx,edx
    0x279fccc: xor    r8d,r8d
    0x279fccf: mov    rdi,rbx
    0x279fcd2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fcd7: lea    rdx,[rip+0x770d15]        # 2f109f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4a3>
    0x279fcde: mov    rdi,rbx
    0x279fce1: mov    esi,ebp
    0x279fce3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fce8: mov    rsi,QWORD PTR [rip+0x137f709]        # 3b1f3f8 <GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonusTurnsUntilNext(lua_State*)+0x137e5d8>
    0x279fcef: lea    rcx,[rip+0x770d1b]        # 2f10a11 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4c1>
    0x279fcf6: xor    edx,edx
    0x279fcf8: xor    r8d,r8d
    0x279fcfb: mov    rdi,rbx
    0x279fcfe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fd03: lea    rdx,[rip+0x770d08]        # 2f10a12 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4c2>
    0x279fd0a: mov    rdi,rbx
    0x279fd0d: mov    esi,ebp
    0x279fd0f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fd14: mov    rsi,QWORD PTR [rip+0x13803cd]        # 3b200e8 <GameCore::Cache::Lua::IPlayerCulture::lGetTouristsAt(lua_State*)+0x137f2b8>
    0x279fd1b: lea    rcx,[rip+0x770d13]        # 2f10a35 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4e5>
    0x279fd22: xor    edx,edx
    0x279fd24: xor    r8d,r8d
    0x279fd27: mov    rdi,rbx
    0x279fd2a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fd2f: lea    rdx,[rip+0x770d00]        # 2f10a36 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4e6>
    0x279fd36: mov    rdi,rbx
    0x279fd39: mov    esi,ebp
    0x279fd3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fd40: mov    rsi,QWORD PTR [rip+0x136cca1]        # 3b0c9e8 <GameCore::Cache::Lua::IPlayerCulture::lGetTourismTooltipAt(lua_State*)+0x136c068>
    0x279fd47: lea    rcx,[rip+0x770cf6]        # 2f10a44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4f4>
    0x279fd4e: xor    edx,edx
    0x279fd50: xor    r8d,r8d
    0x279fd53: mov    rdi,rbx
    0x279fd56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fd5b: lea    rdx,[rip+0x770ce3]        # 2f10a45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4f5>
    0x279fd62: mov    rdi,rbx
    0x279fd65: mov    esi,ebp
    0x279fd67: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fd6c: mov    rsi,QWORD PTR [rip+0x137fa35]        # 3b1f7a8 <GameCore::Cache::Lua::IPlayerCulture::lGetTourismAt(lua_State*)+0x137e968>
    0x279fd73: lea    rcx,[rip+0x770cdf]        # 2f10a59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x509>
    0x279fd7a: xor    edx,edx
    0x279fd7c: xor    r8d,r8d
    0x279fd7f: mov    rdi,rbx
    0x279fd82: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fd87: lea    rdx,[rip+0x770ccc]        # 2f10a5a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x50a>
    0x279fd8e: mov    rdi,rbx
    0x279fd91: mov    esi,ebp
    0x279fd93: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fd98: mov    rsi,QWORD PTR [rip+0x1379ad1]        # 3b19870 <GameCore::Cache::Lua::IPlayerCulture::lIsDominantOver(lua_State*)+0x1378a20>
    0x279fd9f: lea    rcx,[rip+0x770cc1]        # 2f10a67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x517>
    0x279fda6: xor    edx,edx
    0x279fda8: xor    r8d,r8d
    0x279fdab: mov    rdi,rbx
    0x279fdae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fdb3: lea    rdx,[rip+0x770cae]        # 2f10a68 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x518>
    0x279fdba: mov    rdi,rbx
    0x279fdbd: mov    esi,ebp
    0x279fdbf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fdc4: mov    rsi,QWORD PTR [rip+0x136b39d]        # 3b0b168 <GameCore::Cache::Lua::IPlayerCulture::lGetAutoThemedBuilding(lua_State*)+0x136a308>
    0x279fdcb: lea    rcx,[rip+0x770ca5]        # 2f10a77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x527>
    0x279fdd2: xor    edx,edx
    0x279fdd4: xor    r8d,r8d
    0x279fdd7: mov    rdi,rbx
    0x279fdda: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fddf: lea    rdx,[rip+0x770c92]        # 2f10a78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x528>
    0x279fde6: mov    rdi,rbx
    0x279fde9: mov    esi,ebp
    0x279fdeb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fdf0: mov    rsi,QWORD PTR [rip+0x1367129]        # 3b06f20 <GameCore::Cache::Lua::IPlayerCulture::lGetGreatWorksInCity(lua_State*)+0x13664e0>
    0x279fdf7: lea    rcx,[rip+0x770c90]        # 2f10a8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x53e>
    0x279fdfe: xor    edx,edx
    0x279fe00: xor    r8d,r8d
    0x279fe03: mov    rdi,rbx
    0x279fe06: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fe0b: lea    rdx,[rip+0x770c7d]        # 2f10a8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x53f>
    0x279fe12: mov    rdi,rbx
    0x279fe15: mov    esi,ebp
    0x279fe17: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279fe1c: mov    rsi,QWORD PTR [rip+0x136f0ad]        # 3b0eed0 <GameCore::Cache::Lua::IPlayerCulture::lIsCivicRevealed(lua_State*)+0x136e060>
    0x279fe23: lea    rcx,[rip+0x770c79]        # 2f10aa3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x553>
    0x279fe2a: xor    edx,edx
    0x279fe2c: xor    r8d,r8d
    0x279fe2f: mov    rdi,rbx
    0x279fe32: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279fe37: lea    rdx,[rip+0x770c66]        # 2f10aa4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x554>
    0x279fe3e: mov    rdi,rbx
    0x279fe41: mov    esi,ebp
    0x279fe43: add    rsp,0x8
    0x279fe47: pop    rbx
    0x279fe48: pop    rbp
    0x279fe49: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x279f3f0";
}
// XP2 pending 0x279f3e0
void GameCore::Cache::Lua::IPlayerCulture::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x279f3e0: jmp    1e04790 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279f3e0";
}
// XP2 pending 0x279e930
const char * GameCore::Cache::Lua::IPlayerCulture::GetTypeName() {
    /* XP2 assembly
    0x279e930: lea    rax,[rip+0x7718f3]        # 2f1022a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x26a>
    0x279e937: ret
    */
    throw "TODO: reconstruct 0x279e930";
}
// XP2 pending 0x27a0c20
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCultureYield(lua_State * L) {
    /* XP2 assembly
    0x27a0c20: mov    rsi,QWORD PTR [rip+0x136ba61]        # 3b0c688 <GameCore::Cache::Player::Culture::GetCultureYield() const+0x1342108>
    0x27a0c27: xor    edx,edx
    0x27a0c29: jmp    1fb01c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c20";
}
// XP2 pending 0x27a0c30
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCultureYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a0c30: mov    rsi,QWORD PTR [rip+0x136dfd9]        # 3b0ec10 <GameCore::Cache::Player::Culture::GetCultureYieldToolTip() const+0x1344670>
    0x27a0c37: xor    edx,edx
    0x27a0c39: jmp    1e1aaf0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c30";
}
// XP2 pending 0x27a0c40
int32 GameCore::Cache::Lua::IPlayerCulture::lGetLifetimeCulture(lua_State * L) {
    /* XP2 assembly
    0x27a0c40: mov    rsi,QWORD PTR [rip+0x1370c41]        # 3b11888 <GameCore::Cache::Player::Culture::GetLifetimeCulture() const+0x13472c8>
    0x27a0c47: xor    edx,edx
    0x27a0c49: jmp    1fb01c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c40";
}
// XP2 pending 0x27a0c50
int32 GameCore::Cache::Lua::IPlayerCulture::lGetStaycationers(lua_State * L) {
    /* XP2 assembly
    0x27a0c50: mov    rsi,QWORD PTR [rip+0x137fa59]        # 3b206b0 <GameCore::Cache::Player::Culture::GetStaycationers() const+0x13560d0>
    0x27a0c57: xor    edx,edx
    0x27a0c59: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c50";
}
// XP2 pending 0x27a0c60
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTouristsTo(lua_State * L) {
    /* XP2 assembly
    0x27a0c60: mov    rsi,QWORD PTR [rip+0x1379d31]        # 3b1a998 <GameCore::Cache::Player::Culture::GetTouristsTo() const+0x13503a8>
    0x27a0c67: xor    edx,edx
    0x27a0c69: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c60";
}
// XP2 pending 0x27a0c70
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTouristsFrom(lua_State * L) {
    /* XP2 assembly
    0x27a0c70: mov    rsi,QWORD PTR [rip+0x1366891]        # 3b07508 <GameCore::Cache::Player::Culture::GetTouristsFrom(GameCore::PlayerTypes) const+0x133cf08>
    0x27a0c77: xor    edx,edx
    0x27a0c79: jmp    1fb4380 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c70";
}
// XP2 pending 0x279fe50
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTouristsFromTooltip(lua_State * L) {
    /* XP2 assembly
    0x279fe50: push   rbp
    0x279fe51: push   r14
    0x279fe53: push   rbx
    0x279fe54: sub    rsp,0x100
    0x279fe5b: mov    r14,rdi
    0x279fe5e: mov    esi,0x1
    0x279fe63: mov    edx,0x1
    0x279fe68: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279fe6d: mov    rbx,rax
    0x279fe70: mov    esi,0x2
    0x279fe75: mov    rdi,r14
    0x279fe78: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279fe7d: mov    ebp,eax
    0x279fe7f: mov    rdi,rsp
    0x279fe82: call   1eeb740 <Localization::String::String()@plt>
    0x279fe87: lea    rdi,[rsp+0x80]
    0x279fe8f: mov    rsi,rbx
    0x279fe92: mov    edx,ebp
    0x279fe94: call   1e85f50 <GameCore::Cache::Player::Culture::GetTouristsFromTooltip(GameCore::PlayerTypes) const@plt>
    0x279fe99: mov    rdi,rsp
    0x279fe9c: lea    rsi,[rsp+0x80]
    0x279fea4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x279fea9: lea    rdi,[rsp+0x80]
    0x279feb1: call   1e2f960 <Localization::String::~String()@plt>
    0x279feb6: mov    rdi,rsp
    0x279feb9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x279febe: mov    rdi,r14
    0x279fec1: mov    rsi,rax
    0x279fec4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279fec9: mov    rdi,rsp
    0x279fecc: call   1e2f960 <Localization::String::~String()@plt>
    0x279fed1: mov    eax,0x1
    0x279fed6: add    rsp,0x100
    0x279fedd: pop    rbx
    0x279fede: pop    r14
    0x279fee0: pop    rbp
    0x279fee1: ret
    0x279fee2: mov    rbx,rax
    0x279fee5: lea    rdi,[rsp+0x80]
    0x279feed: call   1e2f960 <Localization::String::~String()@plt>
    0x279fef2: jmp    279fef9
    0x279fef4: jmp    279fef6
    0x279fef6: mov    rbx,rax
    0x279fef9: mov    rdi,rsp
    0x279fefc: call   1e2f960 <Localization::String::~String()@plt>
    0x279ff01: mov    rdi,rbx
    0x279ff04: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x279fe50";
}
// XP2 pending 0x27a0c80
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCurrentGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0c80: mov    rsi,QWORD PTR [rip+0x1372ac1]        # 3b13748 <GameCore::Cache::Player::Culture::GetCurrentGovernment() const+0x1349078>
    0x27a0c87: xor    edx,edx
    0x27a0c89: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c80";
}
// XP2 pending 0x27a0c90
int32 GameCore::Cache::Lua::IPlayerCulture::lIsInAnarchy(lua_State * L) {
    /* XP2 assembly
    0x27a0c90: mov    rsi,QWORD PTR [rip+0x137f261]        # 3b1fef8 <GameCore::Cache::Player::Culture::IsInAnarchy() const+0x1355818>
    0x27a0c97: xor    edx,edx
    0x27a0c99: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0c90";
}
// XP2 pending 0x27a0ca0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetNumPolicySlots(lua_State * L) {
    /* XP2 assembly
    0x27a0ca0: mov    rsi,QWORD PTR [rip+0x1378cc1]        # 3b19968 <GameCore::Cache::Player::Culture::GetNumPolicySlots() const+0x134f278>
    0x27a0ca7: xor    edx,edx
    0x27a0ca9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0ca0";
}
// XP2 pending 0x27a0cb0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetNumPolicySlotsOpen(lua_State * L) {
    /* XP2 assembly
    0x27a0cb0: mov    rsi,QWORD PTR [rip+0x13794f1]        # 3b1a1a8 <GameCore::Cache::Player::Culture::GetNumPolicySlotsOpen() const+0x134faa8>
    0x27a0cb7: xor    edx,edx
    0x27a0cb9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0cb0";
}
// XP2 pending 0x27a0cc0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetNumPoliciesUnlocked(lua_State * L) {
    /* XP2 assembly
    0x27a0cc0: mov    rsi,QWORD PTR [rip+0x137aa19]        # 3b1b6e0 <GameCore::Cache::Player::Culture::GetNumPoliciesUnlocked() const+0x1350fd0>
    0x27a0cc7: xor    edx,edx
    0x27a0cc9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0cc0";
}
// XP2 pending 0x27a0cd0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetExtraTradeRouteTourismModifier(lua_State * L) {
    /* XP2 assembly
    0x27a0cd0: mov    rsi,QWORD PTR [rip+0x137efb9]        # 3b1fc90 <GameCore::Cache::Player::Culture::GetExtraTradeRouteTourismModifier() const+0x137e9b0>
    0x27a0cd7: xor    edx,edx
    0x27a0cd9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0cd0";
}
// XP2 pending 0x279ffb0
int32 GameCore::Cache::Lua::IPlayerCulture::lIsPolicyUnlocked(lua_State * L) {
    /* XP2 assembly
    0x279ffb0: push   r14
    0x279ffb2: push   rbx
    0x279ffb3: push   rax
    0x279ffb4: mov    rbx,rdi
    0x279ffb7: mov    esi,0x1
    0x279ffbc: mov    edx,0x1
    0x279ffc1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279ffc6: mov    r14,rax
    0x279ffc9: mov    esi,0x2
    0x279ffce: mov    rdi,rbx
    0x279ffd1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x279ffd6: mov    rdi,rsp
    0x279ffd9: mov    esi,eax
    0x279ffdb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x279ffe0: mov    esi,DWORD PTR [rsp]
    0x279ffe3: mov    rdi,r14
    0x279ffe6: call   1e6b2f0 <GameCore::Cache::Player::Culture::IsPolicyUnlocked(GameCore::HashID) const@plt>
    0x279ffeb: movzx  esi,al
    0x279ffee: mov    rdi,rbx
    0x279fff1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279fff6: mov    eax,0x1
    0x279fffb: add    rsp,0x8
    0x279ffff: pop    rbx
    0x27a0000: pop    r14
    0x27a0002: ret
    */
    throw "TODO: reconstruct 0x279ffb0";
}
// XP2 pending 0x27a0010
int32 GameCore::Cache::Lua::IPlayerCulture::lIsPolicyObsolete(lua_State * L) {
    /* XP2 assembly
    0x27a0010: push   r14
    0x27a0012: push   rbx
    0x27a0013: push   rax
    0x27a0014: mov    rbx,rdi
    0x27a0017: mov    esi,0x1
    0x27a001c: mov    edx,0x1
    0x27a0021: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0026: mov    r14,rax
    0x27a0029: mov    esi,0x2
    0x27a002e: mov    rdi,rbx
    0x27a0031: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0036: mov    rdi,rsp
    0x27a0039: mov    esi,eax
    0x27a003b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0040: mov    esi,DWORD PTR [rsp]
    0x27a0043: mov    rdi,r14
    0x27a0046: call   1e198a0 <GameCore::Cache::Player::Culture::IsPolicyObsolete(GameCore::HashID) const@plt>
    0x27a004b: movzx  esi,al
    0x27a004e: mov    rdi,rbx
    0x27a0051: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0056: mov    eax,0x1
    0x27a005b: add    rsp,0x8
    0x27a005f: pop    rbx
    0x27a0060: pop    r14
    0x27a0062: ret
    */
    throw "TODO: reconstruct 0x27a0010";
}
// XP2 pending 0x27a0070
int32 GameCore::Cache::Lua::IPlayerCulture::lIsPolicyActive(lua_State * L) {
    /* XP2 assembly
    0x27a0070: push   r14
    0x27a0072: push   rbx
    0x27a0073: push   rax
    0x27a0074: mov    rbx,rdi
    0x27a0077: mov    esi,0x1
    0x27a007c: mov    edx,0x1
    0x27a0081: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0086: mov    r14,rax
    0x27a0089: mov    esi,0x2
    0x27a008e: mov    rdi,rbx
    0x27a0091: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0096: mov    rdi,rsp
    0x27a0099: mov    esi,eax
    0x27a009b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a00a0: mov    esi,DWORD PTR [rsp]
    0x27a00a3: mov    rdi,r14
    0x27a00a6: call   1e2ef70 <GameCore::Cache::Player::Culture::IsPolicyActive(GameCore::HashID) const@plt>
    0x27a00ab: movzx  esi,al
    0x27a00ae: mov    rdi,rbx
    0x27a00b1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a00b6: mov    eax,0x1
    0x27a00bb: add    rsp,0x8
    0x27a00bf: pop    rbx
    0x27a00c0: pop    r14
    0x27a00c2: ret
    */
    throw "TODO: reconstruct 0x27a0070";
}
// XP2 pending 0x279ff10
int32 GameCore::Cache::Lua::IPlayerCulture::lGetSlotType(lua_State * L) {
    /* XP2 assembly
    0x279ff10: push   r14
    0x279ff12: push   rbx
    0x279ff13: push   rax
    0x279ff14: mov    rbx,rdi
    0x279ff17: mov    esi,0x1
    0x279ff1c: mov    edx,0x1
    0x279ff21: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279ff26: mov    r14,rax
    0x279ff29: mov    esi,0x2
    0x279ff2e: mov    rdi,rbx
    0x279ff31: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ff36: mov    rdi,r14
    0x279ff39: mov    esi,eax
    0x279ff3b: call   1e58750 <GameCore::Cache::Player::Culture::GetSlotType(int) const@plt>
    0x279ff40: mov    rdi,rbx
    0x279ff43: mov    esi,eax
    0x279ff45: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ff4a: mov    eax,0x1
    0x279ff4f: add    rsp,0x8
    0x279ff53: pop    rbx
    0x279ff54: pop    r14
    0x279ff56: ret
    */
    throw "TODO: reconstruct 0x279ff10";
}
// XP2 pending 0x279ff60
int32 GameCore::Cache::Lua::IPlayerCulture::lGetSlotPolicy(lua_State * L) {
    /* XP2 assembly
    0x279ff60: push   r14
    0x279ff62: push   rbx
    0x279ff63: push   rax
    0x279ff64: mov    rbx,rdi
    0x279ff67: mov    esi,0x1
    0x279ff6c: mov    edx,0x1
    0x279ff71: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279ff76: mov    r14,rax
    0x279ff79: mov    esi,0x2
    0x279ff7e: mov    rdi,rbx
    0x279ff81: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ff86: mov    rdi,r14
    0x279ff89: mov    esi,eax
    0x279ff8b: call   1f112e0 <GameCore::Cache::Player::Culture::GetSlotPolicy(int) const@plt>
    0x279ff90: mov    rdi,rbx
    0x279ff93: mov    esi,eax
    0x279ff95: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ff9a: mov    eax,0x1
    0x279ff9f: add    rsp,0x8
    0x279ffa3: pop    rbx
    0x279ffa4: pop    r14
    0x279ffa6: ret
    */
    throw "TODO: reconstruct 0x279ff60";
}
// XP2 pending 0x27a00d0
int32 GameCore::Cache::Lua::IPlayerCulture::lRequestEnactPolicy(lua_State * L) {
    /* XP2 assembly
    0x27a00d0: push   rbp
    0x27a00d1: push   r15
    0x27a00d3: push   r14
    0x27a00d5: push   rbx
    0x27a00d6: push   rax
    0x27a00d7: mov    rbx,rdi
    0x27a00da: mov    esi,0x1
    0x27a00df: mov    edx,0x1
    0x27a00e4: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a00e9: mov    r14,rax
    0x27a00ec: mov    esi,0x2
    0x27a00f1: mov    rdi,rbx
    0x27a00f4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a00f9: mov    ebp,eax
    0x27a00fb: mov    esi,0x3
    0x27a0100: mov    rdi,rbx
    0x27a0103: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0108: mov    r15d,eax
    0x27a010b: mov    rdi,rsp
    0x27a010e: mov    esi,ebp
    0x27a0110: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0115: mov    esi,DWORD PTR [rsp]
    0x27a0118: mov    rdi,r14
    0x27a011b: mov    edx,r15d
    0x27a011e: call   1e9c950 <GameCore::Cache::Player::Culture::RequestEnactPolicy(GameCore::HashID, int) const@plt>
    0x27a0123: movzx  esi,al
    0x27a0126: mov    rdi,rbx
    0x27a0129: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a012e: mov    eax,0x1
    0x27a0133: add    rsp,0x8
    0x27a0137: pop    rbx
    0x27a0138: pop    r14
    0x27a013a: pop    r15
    0x27a013c: pop    rbp
    0x27a013d: ret
    */
    throw "TODO: reconstruct 0x27a00d0";
}
// XP2 pending 0x27a0410
int32 GameCore::Cache::Lua::IPlayerCulture::lRequestClearSlot(lua_State * L) {
    /* XP2 assembly
    0x27a0410: push   r14
    0x27a0412: push   rbx
    0x27a0413: push   rax
    0x27a0414: mov    rbx,rdi
    0x27a0417: mov    esi,0x1
    0x27a041c: mov    edx,0x1
    0x27a0421: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0426: mov    r14,rax
    0x27a0429: mov    esi,0x2
    0x27a042e: mov    rdi,rbx
    0x27a0431: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0436: mov    rdi,r14
    0x27a0439: mov    esi,eax
    0x27a043b: call   1f792b0 <GameCore::Cache::Player::Culture::RequestClearSlot(int) const@plt>
    0x27a0440: movzx  esi,al
    0x27a0443: mov    rdi,rbx
    0x27a0446: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a044b: mov    eax,0x1
    0x27a0450: add    rsp,0x8
    0x27a0454: pop    rbx
    0x27a0455: pop    r14
    0x27a0457: ret
    */
    throw "TODO: reconstruct 0x27a0410";
}
// XP2 pending 0x27a0140
int32 GameCore::Cache::Lua::IPlayerCulture::lRequestPolicyChanges(lua_State * L) {
    /* XP2 assembly
    0x27a0140: push   rbp
    0x27a0141: push   r15
    0x27a0143: push   r14
    0x27a0145: push   r13
    0x27a0147: push   r12
    0x27a0149: push   rbx
    0x27a014a: sub    rsp,0xa8
    0x27a0151: mov    r15,rdi
    0x27a0154: mov    esi,0x1
    0x27a0159: mov    edx,0x1
    0x27a015e: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0163: mov    rbx,rax
    0x27a0166: test   rbx,rbx
    0x27a0169: je     27a0233
    0x27a016f: lea    rdi,[rsp+0x40]
    0x27a0174: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a0179: lea    rdi,[rsp+0x28]
    0x27a017e: call   1f2efe0 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a0183: mov    esi,0x2
    0x27a0188: mov    rdi,r15
    0x27a018b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27a0190: test   eax,eax
    0x27a0192: mov    QWORD PTR [rsp+0x20],rbx
    0x27a0197: je     27a0253
    0x27a019d: lea    rdi,[rsp+0x8]
    0x27a01a2: mov    edx,0x2
    0x27a01a7: mov    rsi,r15
    0x27a01aa: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27a01af: lea    rdi,[rsp+0x58]
    0x27a01b4: lea    rsi,[rsp+0x8]
    0x27a01b9: call   1f58390 <Lua::Table::begin() const@plt>
    0x27a01be: lea    rbx,[rsp+0x80]
    0x27a01c6: lea    r12,[rsp+0x8]
    0x27a01cb: lea    rbp,[rsp+0x58]
    0x27a01d0: lea    r13,[rsp+0x40]
    0x27a01d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a01e0: mov    rdi,rbx
    0x27a01e3: mov    rsi,r12
    0x27a01e6: call   1eb4df0 <Lua::Table::end() const@plt>
    0x27a01eb: mov    rdi,rbp
    0x27a01ee: mov    rsi,rbx
    0x27a01f1: call   1e1e710 <Lua::Table::iterator::operator!=(Lua::Table::iterator const&) const@plt>
    0x27a01f6: mov    r14d,eax
    0x27a01f9: mov    rdi,rbx
    0x27a01fc: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a0201: test   r14b,r14b
    0x27a0204: je     27a023a
    0x27a0206: mov    rdi,rbp
    0x27a0209: call   1f79bc0 <Lua::Table::iterator::operator->() const@plt>
    0x27a020e: lea    rdi,[rax+0x10]
    0x27a0212: call   1fa6c90 <Lua::Value::operator int() const@plt>
    0x27a0217: mov    DWORD PTR [rsp+0x80],eax
    0x27a021e: mov    rdi,r13
    0x27a0221: mov    rsi,rbx
    0x27a0224: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x27a0229: mov    rdi,rbp
    0x27a022c: call   1e0c790 <Lua::Table::iterator::operator++()@plt>
    0x27a0231: jmp    27a01e0
    0x27a0233: xor    ebx,ebx
    0x27a0235: jmp    27a0379
    0x27a023a: lea    rdi,[rsp+0x58]
    0x27a023f: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a0244: lea    rdi,[rsp+0x8]
    0x27a0249: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27a024e: mov    rbx,QWORD PTR [rsp+0x20]
    0x27a0253: mov    esi,0x3
    0x27a0258: mov    rdi,r15
    0x27a025b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27a0260: test   eax,eax
    0x27a0262: je     27a0331
    0x27a0268: lea    rdi,[rsp+0x8]
    0x27a026d: mov    edx,0x3
    0x27a0272: mov    rsi,r15
    0x27a0275: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27a027a: lea    rdi,[rsp+0x58]
    0x27a027f: lea    rsi,[rsp+0x8]
    0x27a0284: call   1f58390 <Lua::Table::begin() const@plt>
    0x27a0289: lea    r14,[rsp+0x80]
    0x27a0291: lea    r12,[rsp+0x8]
    0x27a0296: lea    r13,[rsp+0x58]
    0x27a029b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a02a0: mov    rdi,r14
    0x27a02a3: mov    rsi,r12
    0x27a02a6: call   1eb4df0 <Lua::Table::end() const@plt>
    0x27a02ab: mov    rdi,r13
    0x27a02ae: mov    rsi,r14
    0x27a02b1: call   1e1e710 <Lua::Table::iterator::operator!=(Lua::Table::iterator const&) const@plt>
    0x27a02b6: mov    ebx,eax
    0x27a02b8: mov    rdi,r14
    0x27a02bb: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a02c0: test   bl,bl
    0x27a02c2: je     27a0318
    0x27a02c4: mov    rdi,r13
    0x27a02c7: call   1f79bc0 <Lua::Table::iterator::operator->() const@plt>
    0x27a02cc: mov    rdi,rax
    0x27a02cf: call   1fa6c90 <Lua::Value::operator int() const@plt>
    0x27a02d4: mov    ebp,eax
    0x27a02d6: mov    rdi,r13
    0x27a02d9: call   1f79bc0 <Lua::Table::iterator::operator->() const@plt>
    0x27a02de: lea    rdi,[rax+0x10]
    0x27a02e2: call   1fa6c90 <Lua::Value::operator int() const@plt>
    0x27a02e7: lea    rdi,[rsp+0x18]
    0x27a02ec: mov    esi,eax
    0x27a02ee: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x27a02f3: mov    esi,DWORD PTR [rsp+0x18]
    0x27a02f7: mov    rdi,r14
    0x27a02fa: mov    edx,ebp
    0x27a02fc: call   1ee1e70 <GameCore::PlayerCulture::Reflection::SlotValuePair::SlotValuePair(GameCore::HashID, int)@plt>
    0x27a0301: lea    rdi,[rsp+0x28]
    0x27a0306: mov    rsi,r14
    0x27a0309: call   1f4f650 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerCulture::Reflection::SlotValuePair&&)@plt>
    0x27a030e: mov    rdi,r13
    0x27a0311: call   1e0c790 <Lua::Table::iterator::operator++()@plt>
    0x27a0316: jmp    27a02a0
    0x27a0318: lea    rdi,[rsp+0x58]
    0x27a031d: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a0322: lea    rdi,[rsp+0x8]
    0x27a0327: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27a032c: mov    rbx,QWORD PTR [rsp+0x20]
    0x27a0331: lea    rdi,[rsp+0x28]
    0x27a0336: call   1f87c00 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a033b: test   eax,eax
    0x27a033d: je     27a0363
    0x27a033f: lea    rdi,[rsp+0x40]
    0x27a0344: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a0349: test   eax,eax
    0x27a034b: je     27a0363
    0x27a034d: lea    rsi,[rsp+0x40]
    0x27a0352: lea    rdx,[rsp+0x28]
    0x27a0357: mov    rdi,rbx
    0x27a035a: call   1ed6c30 <GameCore::Cache::Player::Culture::RequestPolicyChanges(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> > const&) const@plt>
    0x27a035f: mov    ebx,eax
    0x27a0361: jmp    27a0365
    0x27a0363: xor    ebx,ebx
    0x27a0365: lea    rdi,[rsp+0x28]
    0x27a036a: call   1ef0100 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a036f: lea    rdi,[rsp+0x40]
    0x27a0374: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a0379: movzx  esi,bl
    0x27a037c: mov    rdi,r15
    0x27a037f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0384: mov    eax,0x1
    0x27a0389: add    rsp,0xa8
    0x27a0390: pop    rbx
    0x27a0391: pop    r12
    0x27a0393: pop    r13
    0x27a0395: pop    r14
    0x27a0397: pop    r15
    0x27a0399: pop    rbp
    0x27a039a: ret
    0x27a039b: mov    rbx,rax
    0x27a039e: jmp    27a03de
    0x27a03a0: jmp    27a03ae
    0x27a03a2: mov    rbx,rax
    0x27a03a5: jmp    27a03de
    0x27a03a7: jmp    27a03ae
    0x27a03a9: mov    rbx,rax
    0x27a03ac: jmp    27a03f2
    0x27a03ae: mov    rbx,rax
    0x27a03b1: jmp    27a03e8
    0x27a03b3: jmp    27a03d1
    0x27a03b5: jmp    27a03d1
    0x27a03b7: jmp    27a03bd
    0x27a03b9: jmp    27a03d1
    0x27a03bb: jmp    27a03d1
    0x27a03bd: mov    rbx,rax
    0x27a03c0: lea    rdi,[rsp+0x80]
    0x27a03c8: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a03cd: jmp    27a03d4
    0x27a03cf: jmp    27a03d1
    0x27a03d1: mov    rbx,rax
    0x27a03d4: lea    rdi,[rsp+0x58]
    0x27a03d9: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a03de: lea    rdi,[rsp+0x8]
    0x27a03e3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27a03e8: lea    rdi,[rsp+0x28]
    0x27a03ed: call   1ef0100 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a03f2: lea    rdi,[rsp+0x40]
    0x27a03f7: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a03fc: mov    rdi,rbx
    0x27a03ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a0140";
}
// XP2 pending 0x27a0460
int32 GameCore::Cache::Lua::IPlayerCulture::lGetEnactPolicyCost(lua_State * L) {
    /* XP2 assembly
    0x27a0460: push   r14
    0x27a0462: push   rbx
    0x27a0463: push   rax
    0x27a0464: mov    rbx,rdi
    0x27a0467: mov    esi,0x1
    0x27a046c: mov    edx,0x1
    0x27a0471: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0476: mov    r14,rax
    0x27a0479: mov    esi,0x2
    0x27a047e: mov    rdi,rbx
    0x27a0481: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0486: mov    rdi,rsp
    0x27a0489: mov    esi,eax
    0x27a048b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0490: mov    esi,DWORD PTR [rsp]
    0x27a0493: mov    rdi,r14
    0x27a0496: call   1f84ed0 <GameCore::Cache::Player::Culture::GetEnactPolicyCost(GameCore::HashID) const@plt>
    0x27a049b: mov    rdi,rbx
    0x27a049e: mov    esi,eax
    0x27a04a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a04a5: mov    eax,0x1
    0x27a04aa: add    rsp,0x8
    0x27a04ae: pop    rbx
    0x27a04af: pop    r14
    0x27a04b1: ret
    */
    throw "TODO: reconstruct 0x27a0460";
}
// XP2 pending 0x27a04c0
int32 GameCore::Cache::Lua::IPlayerCulture::lCanSlotPolicy(lua_State * L) {
    /* XP2 assembly
    0x27a04c0: push   rbp
    0x27a04c1: push   r15
    0x27a04c3: push   r14
    0x27a04c5: push   rbx
    0x27a04c6: push   rax
    0x27a04c7: mov    rbx,rdi
    0x27a04ca: mov    esi,0x1
    0x27a04cf: mov    edx,0x1
    0x27a04d4: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a04d9: mov    r14,rax
    0x27a04dc: mov    esi,0x2
    0x27a04e1: mov    rdi,rbx
    0x27a04e4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a04e9: mov    ebp,eax
    0x27a04eb: mov    esi,0x3
    0x27a04f0: mov    rdi,rbx
    0x27a04f3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a04f8: mov    r15d,eax
    0x27a04fb: mov    rdi,rsp
    0x27a04fe: mov    esi,ebp
    0x27a0500: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0505: mov    esi,DWORD PTR [rsp]
    0x27a0508: mov    rdi,r14
    0x27a050b: mov    edx,r15d
    0x27a050e: call   1ec8cf0 <GameCore::Cache::Player::Culture::CanSlotPolicy(GameCore::HashID, int) const@plt>
    0x27a0513: movzx  esi,al
    0x27a0516: mov    rdi,rbx
    0x27a0519: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a051e: mov    eax,0x1
    0x27a0523: add    rsp,0x8
    0x27a0527: pop    rbx
    0x27a0528: pop    r14
    0x27a052a: pop    r15
    0x27a052c: pop    rbp
    0x27a052d: ret
    */
    throw "TODO: reconstruct 0x27a04c0";
}
// XP2 pending 0x27a0530
int32 GameCore::Cache::Lua::IPlayerCulture::lIsGovernmentUnlocked(lua_State * L) {
    /* XP2 assembly
    0x27a0530: push   r14
    0x27a0532: push   rbx
    0x27a0533: push   rax
    0x27a0534: mov    rbx,rdi
    0x27a0537: mov    esi,0x1
    0x27a053c: mov    edx,0x1
    0x27a0541: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0546: mov    r14,rax
    0x27a0549: mov    esi,0x2
    0x27a054e: mov    rdi,rbx
    0x27a0551: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0556: mov    rdi,rsp
    0x27a0559: mov    esi,eax
    0x27a055b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0560: mov    esi,DWORD PTR [rsp]
    0x27a0563: mov    rdi,r14
    0x27a0566: call   1fb20b0 <GameCore::Cache::Player::Culture::IsGovernmentUnlocked(GameCore::HashID) const@plt>
    0x27a056b: movzx  esi,al
    0x27a056e: mov    rdi,rbx
    0x27a0571: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0576: mov    eax,0x1
    0x27a057b: add    rsp,0x8
    0x27a057f: pop    rbx
    0x27a0580: pop    r14
    0x27a0582: ret
    */
    throw "TODO: reconstruct 0x27a0530";
}
// XP2 pending 0x27a0ce0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetAnarchyTurns(lua_State * L) {
    /* XP2 assembly
    0x27a0ce0: mov    rsi,QWORD PTR [rip+0x13725a9]        # 3b13290 <GameCore::Cache::Player::Culture::GetAnarchyTurns(GameCore::GovernmentTypes) const+0x13486a0>
    0x27a0ce7: xor    edx,edx
    0x27a0ce9: jmp    1e1af40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0ce0";
}
// XP2 pending 0x27a0cf0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetAnarchyEndTurn(lua_State * L) {
    /* XP2 assembly
    0x27a0cf0: mov    rsi,QWORD PTR [rip+0x1380271]        # 3b20f68 <GameCore::Cache::Player::Culture::GetAnarchyEndTurn() const+0x1356348>
    0x27a0cf7: xor    edx,edx
    0x27a0cf9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0cf0";
}
// XP2 pending 0x27a0590
int32 GameCore::Cache::Lua::IPlayerCulture::lCanChangeGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0590: push   r14
    0x27a0592: push   rbx
    0x27a0593: push   rax
    0x27a0594: mov    rbx,rdi
    0x27a0597: mov    esi,0x1
    0x27a059c: mov    edx,0x1
    0x27a05a1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a05a6: mov    r14,rax
    0x27a05a9: mov    esi,0x2
    0x27a05ae: mov    rdi,rbx
    0x27a05b1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a05b6: mov    rdi,rsp
    0x27a05b9: mov    esi,eax
    0x27a05bb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a05c0: mov    esi,DWORD PTR [rsp]
    0x27a05c3: mov    rdi,r14
    0x27a05c6: call   1f828f0 <GameCore::Cache::Player::Culture::CanChangeGovernment(GameCore::HashID) const@plt>
    0x27a05cb: movzx  esi,al
    0x27a05ce: mov    rdi,rbx
    0x27a05d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a05d6: mov    eax,0x1
    0x27a05db: add    rsp,0x8
    0x27a05df: pop    rbx
    0x27a05e0: pop    r14
    0x27a05e2: ret
    */
    throw "TODO: reconstruct 0x27a0590";
}
// XP2 pending 0x27a05f0
int32 GameCore::Cache::Lua::IPlayerCulture::lCanChangeGovernmentAtAll(lua_State * L) {
    /* XP2 assembly
    0x27a05f0: push   rbx
    0x27a05f1: mov    rbx,rdi
    0x27a05f4: mov    esi,0x1
    0x27a05f9: mov    edx,0x1
    0x27a05fe: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0603: mov    rdi,rax
    0x27a0606: call   1f36d80 <GameCore::Cache::Player::Culture::CanChangeGovernmentAtAll() const@plt>
    0x27a060b: movzx  esi,al
    0x27a060e: mov    rdi,rbx
    0x27a0611: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0616: mov    eax,0x1
    0x27a061b: pop    rbx
    0x27a061c: ret
    */
    throw "TODO: reconstruct 0x27a05f0";
}
// XP2 pending 0x27a0620
int32 GameCore::Cache::Lua::IPlayerCulture::lRequestChangeGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0620: push   r14
    0x27a0622: push   rbx
    0x27a0623: push   rax
    0x27a0624: mov    rbx,rdi
    0x27a0627: mov    esi,0x1
    0x27a062c: mov    edx,0x1
    0x27a0631: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0636: mov    r14,rax
    0x27a0639: mov    esi,0x2
    0x27a063e: mov    rdi,rbx
    0x27a0641: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0646: mov    rdi,rsp
    0x27a0649: mov    esi,eax
    0x27a064b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0650: mov    esi,DWORD PTR [rsp]
    0x27a0653: mov    rdi,r14
    0x27a0656: call   1e6dbe0 <GameCore::Cache::Player::Culture::RequestChangeGovernment(GameCore::HashID) const@plt>
    0x27a065b: movzx  esi,al
    0x27a065e: mov    rdi,rbx
    0x27a0661: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0666: mov    eax,0x1
    0x27a066b: add    rsp,0x8
    0x27a066f: pop    rbx
    0x27a0670: pop    r14
    0x27a0672: ret
    */
    throw "TODO: reconstruct 0x27a0620";
}
// XP2 pending 0x27a0680
int32 GameCore::Cache::Lua::IPlayerCulture::lGetProgressingCivic(lua_State * L) {
    /* XP2 assembly
    0x27a0680: push   rbx
    0x27a0681: mov    rbx,rdi
    0x27a0684: mov    esi,0x1
    0x27a0689: mov    edx,0x1
    0x27a068e: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0693: mov    rdi,rax
    0x27a0696: call   1e4aad0 <GameCore::Cache::Player::Culture::GetProgressingCivic() const@plt>
    0x27a069b: mov    rdi,rbx
    0x27a069e: mov    esi,eax
    0x27a06a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a06a5: mov    eax,0x1
    0x27a06aa: pop    rbx
    0x27a06ab: ret
    */
    throw "TODO: reconstruct 0x27a0680";
}
// XP2 pending 0x27a06b0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x27a06b0: push   rbx
    0x27a06b1: mov    rbx,rdi
    0x27a06b4: mov    esi,0x1
    0x27a06b9: mov    edx,0x1
    0x27a06be: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a06c3: mov    rdi,rax
    0x27a06c6: call   1f04750 <GameCore::Cache::Player::Culture::GetTurnsLeft() const@plt>
    0x27a06cb: mov    rdi,rbx
    0x27a06ce: mov    esi,eax
    0x27a06d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a06d5: mov    eax,0x1
    0x27a06da: pop    rbx
    0x27a06db: ret
    */
    throw "TODO: reconstruct 0x27a06b0";
}
// XP2 pending 0x27a06e0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTurnsToProgressCivic(lua_State * L) {
    /* XP2 assembly
    0x27a06e0: push   r14
    0x27a06e2: push   rbx
    0x27a06e3: push   rax
    0x27a06e4: mov    rbx,rdi
    0x27a06e7: mov    esi,0x1
    0x27a06ec: mov    edx,0x1
    0x27a06f1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a06f6: mov    r14,rax
    0x27a06f9: mov    esi,0x2
    0x27a06fe: mov    rdi,rbx
    0x27a0701: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0706: mov    rdi,r14
    0x27a0709: mov    esi,eax
    0x27a070b: call   1e00bf0 <GameCore::Cache::Player::Culture::GetTurnsLeft(GameCore::CivicTypes) const@plt>
    0x27a0710: mov    rdi,rbx
    0x27a0713: mov    esi,eax
    0x27a0715: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a071a: mov    eax,0x1
    0x27a071f: add    rsp,0x8
    0x27a0723: pop    rbx
    0x27a0724: pop    r14
    0x27a0726: ret
    */
    throw "TODO: reconstruct 0x27a06e0";
}
// XP2 pending 0x27a0730
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCivicPath(lua_State * L) {
    /* XP2 assembly
    0x27a0730: push   rbp
    0x27a0731: push   r15
    0x27a0733: push   r14
    0x27a0735: push   r12
    0x27a0737: push   rbx
    0x27a0738: sub    rsp,0x20
    0x27a073c: mov    r15,rdi
    0x27a073f: mov    esi,0x1
    0x27a0744: mov    edx,0x1
    0x27a0749: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a074e: mov    r12,rax
    0x27a0751: mov    rdi,r15
    0x27a0754: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a0759: xor    r14d,r14d
    0x27a075c: cmp    eax,0x2
    0x27a075f: jl     27a087a
    0x27a0765: mov    esi,0x2
    0x27a076a: mov    rdi,r15
    0x27a076d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a0772: mov    ebx,eax
    0x27a0774: mov    rbp,rsp
    0x27a0777: mov    rdi,rbp
    0x27a077a: call   1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    0x27a077f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27a0784: mov    rdi,rax
    0x27a0787: call   1ebcf00 <GameCore::Game::Instance::GetAnalysisManager() const@plt>
    0x27a078c: mov    rdi,rax
    0x27a078f: call   1f83ac0 <GameCore::Analysis::Manager::GetCivic() const@plt>
    0x27a0794: mov    rdi,rax
    0x27a0797: mov    esi,ebx
    0x27a0799: mov    rdx,rbp
    0x27a079c: call   1f4eb20 <GameCore::Analysis::Civic::FindFullCulturePath(GameCore::CivicTypes, eastl::vector<GameCore::CivicTypes, eastl::allocator>&) const@plt>
    0x27a07a1: mov    rbp,rsp
    0x27a07a4: mov    rdi,rbp
    0x27a07a7: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x27a07ac: mov    rbx,rax
    0x27a07af: mov    rdi,rbp
    0x27a07b2: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a07b7: cmp    rbx,rax
    0x27a07ba: je     27a07f1
    0x27a07bc: mov    rbp,rsp
    0x27a07bf: nop
    0x27a07c0: mov    esi,DWORD PTR [rbx]
    0x27a07c2: mov    rdi,r12
    0x27a07c5: call   1fb8be8 <GameCore::Cache::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x27a07ca: test   al,al
    0x27a07cc: je     27a07e0
    0x27a07ce: mov    rdi,rbp
    0x27a07d1: mov    rsi,rbx
    0x27a07d4: call   1ef8870 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::erase(GameCore::CivicTypes*)@plt>
    0x27a07d9: mov    rbx,rax
    0x27a07dc: jmp    27a07e4
    0x27a07de: xchg   ax,ax
    0x27a07e0: add    rbx,0x4
    0x27a07e4: mov    rdi,rbp
    0x27a07e7: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a07ec: cmp    rbx,rax
    0x27a07ef: jne    27a07c0
    0x27a07f1: mov    rdi,rsp
    0x27a07f4: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x27a07f9: mov    rdi,rsp
    0x27a07fc: test   eax,eax
    0x27a07fe: je     27a0875
    0x27a0800: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x27a0805: xor    edx,edx
    0x27a0807: mov    rdi,r15
    0x27a080a: mov    esi,eax
    0x27a080c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a0811: mov    rbp,rsp
    0x27a0814: mov    rdi,rbp
    0x27a0817: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x27a081c: mov    rbx,rax
    0x27a081f: mov    rdi,rbp
    0x27a0822: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a0827: mov    r14,rax
    0x27a082a: cmp    rbx,r14
    0x27a082d: je     27a0865
    0x27a082f: mov    ebp,0x1
    0x27a0834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a0840: mov    esi,DWORD PTR [rbx]
    0x27a0842: mov    rdi,r15
    0x27a0845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a084a: mov    esi,0xfffffffe
    0x27a084f: mov    rdi,r15
    0x27a0852: mov    edx,ebp
    0x27a0854: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a0859: add    ebp,0x1
    0x27a085c: add    rbx,0x4
    0x27a0860: cmp    r14,rbx
    0x27a0863: jne    27a0840
    0x27a0865: mov    rdi,rsp
    0x27a0868: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a086d: mov    r14d,0x1
    0x27a0873: jmp    27a087a
    0x27a0875: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a087a: mov    eax,r14d
    0x27a087d: add    rsp,0x20
    0x27a0881: pop    rbx
    0x27a0882: pop    r12
    0x27a0884: pop    r14
    0x27a0886: pop    r15
    0x27a0888: pop    rbp
    0x27a0889: ret
    0x27a088a: jmp    27a088e
    0x27a088c: jmp    27a088e
    0x27a088e: mov    rbx,rax
    0x27a0891: mov    rdi,rsp
    0x27a0894: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a0899: mov    rdi,rbx
    0x27a089c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a0730";
}
// XP2 pending 0x27a08b0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCivicQueue(lua_State * L) {
    /* XP2 assembly
    0x27a08b0: push   rbp
    0x27a08b1: push   r15
    0x27a08b3: push   r14
    0x27a08b5: push   rbx
    0x27a08b6: sub    rsp,0x28
    0x27a08ba: mov    r14,rdi
    0x27a08bd: mov    esi,0x1
    0x27a08c2: mov    edx,0x1
    0x27a08c7: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a08cc: mov    rdi,rax
    0x27a08cf: call   1ee0c40 <GameCore::Cache::Player::Culture::GetResearchQueue() const@plt>
    0x27a08d4: lea    rbx,[rsp+0x8]
    0x27a08d9: mov    rdi,rbx
    0x27a08dc: mov    rsi,rax
    0x27a08df: call   1e3a570 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x27a08e4: mov    rdi,rbx
    0x27a08e7: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x27a08ec: xor    edx,edx
    0x27a08ee: mov    rdi,r14
    0x27a08f1: mov    esi,eax
    0x27a08f3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a08f8: lea    rbp,[rsp+0x8]
    0x27a08fd: mov    rdi,rbp
    0x27a0900: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x27a0905: mov    rbx,rax
    0x27a0908: mov    rdi,rbp
    0x27a090b: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a0910: mov    r15,rax
    0x27a0913: cmp    rbx,r15
    0x27a0916: je     27a0945
    0x27a0918: mov    ebp,0x1
    0x27a091d: nop    DWORD PTR [rax]
    0x27a0920: mov    esi,DWORD PTR [rbx]
    0x27a0922: mov    rdi,r14
    0x27a0925: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a092a: mov    esi,0xfffffffe
    0x27a092f: mov    rdi,r14
    0x27a0932: mov    edx,ebp
    0x27a0934: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a0939: add    ebp,0x1
    0x27a093c: add    rbx,0x4
    0x27a0940: cmp    r15,rbx
    0x27a0943: jne    27a0920
    0x27a0945: lea    rdi,[rsp+0x8]
    0x27a094a: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a094f: mov    eax,0x1
    0x27a0954: add    rsp,0x28
    0x27a0958: pop    rbx
    0x27a0959: pop    r14
    0x27a095b: pop    r15
    0x27a095d: pop    rbp
    0x27a095e: ret
    0x27a095f: jmp    27a0961
    0x27a0961: mov    rbx,rax
    0x27a0964: lea    rdi,[rsp+0x8]
    0x27a0969: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a096e: mov    rdi,rbx
    0x27a0971: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a08b0";
}
// XP2 pending 0x27a0d00
int32 GameCore::Cache::Lua::IPlayerCulture::lHasCivic(lua_State * L) {
    /* XP2 assembly
    0x27a0d00: mov    rsi,QWORD PTR [rip+0x136c611]        # 3b0d318 <GameCore::Cache::Player::Culture::HasCivic(GameCore::CivicTypes) const+0x136c2a8>
    0x27a0d07: xor    edx,edx
    0x27a0d09: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d00";
}
// XP2 pending 0x27a0d10
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCulturalProgress(lua_State * L) {
    /* XP2 assembly
    0x27a0d10: mov    rsi,QWORD PTR [rip+0x13654a9]        # 3b061c0 <GameCore::Cache::Player::Culture::GetCulturalProgress(GameCore::CivicTypes) const+0x1364d50>
    0x27a0d17: xor    edx,edx
    0x27a0d19: jmp    1f64570 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<FixedPointT<8u>, GameCore::CivicTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d10";
}
// XP2 pending 0x27a0d20
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCultureCost(lua_State * L) {
    /* XP2 assembly
    0x27a0d20: mov    rsi,QWORD PTR [rip+0x1374c71]        # 3b15998 <GameCore::Cache::Player::Culture::GetCultureCost(GameCore::CivicTypes) const+0x134abb8>
    0x27a0d27: xor    edx,edx
    0x27a0d29: jmp    1f1af50 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::CivicTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d20";
}
// XP2 pending 0x27a0d30
int32 GameCore::Cache::Lua::IPlayerCulture::lCanProgress(lua_State * L) {
    /* XP2 assembly
    0x27a0d30: mov    rsi,QWORD PTR [rip+0x13793c9]        # 3b1a100 <GameCore::Cache::Player::Culture::CanProgress(GameCore::CivicTypes) const+0x134f2e0>
    0x27a0d37: xor    edx,edx
    0x27a0d39: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d30";
}
// XP2 pending 0x27a0d40
int32 GameCore::Cache::Lua::IPlayerCulture::lCanTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x27a0d40: mov    rsi,QWORD PTR [rip+0x136d399]        # 3b0e0e0 <GameCore::Cache::Player::Culture::CanTriggerBoost(GameCore::CivicTypes) const+0x136cbb0>
    0x27a0d47: xor    edx,edx
    0x27a0d49: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d40";
}
// XP2 pending 0x27a0d50
int32 GameCore::Cache::Lua::IPlayerCulture::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x27a0d50: mov    rsi,QWORD PTR [rip+0x13701a1]        # 3b10ef8 <GameCore::Cache::Player::Culture::HasBoostBeenTriggered(GameCore::TechTypes) const+0x136f918>
    0x27a0d57: xor    edx,edx
    0x27a0d59: jmp    1f48cc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d50";
}
// XP2 pending 0x27a0d60
int32 GameCore::Cache::Lua::IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x27a0d60: mov    rsi,QWORD PTR [rip+0x137c889]        # 3b1d5f0 <GameCore::Cache::Player::Culture::CivicCompletedThisTurn() const+0x13527a0>
    0x27a0d67: xor    edx,edx
    0x27a0d69: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d60";
}
// XP2 pending 0x27a0d70
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x27a0d70: mov    rsi,QWORD PTR [rip+0x1369cf9]        # 3b0aa70 <GameCore::Cache::Player::Culture::GetCivicCompletedThisTurn() const+0x133fbf0>
    0x27a0d77: xor    edx,edx
    0x27a0d79: jmp    1e4d920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d70";
}
// XP2 pending 0x27a0d80
int32 GameCore::Cache::Lua::IPlayerCulture::lCivicUnlocksGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0d80: mov    rsi,QWORD PTR [rip+0x136a1d1]        # 3b0af58 <GameCore::Cache::Player::Culture::CivicUnlocksGovernment(GameCore::CivicTypes) const+0x13400a8>
    0x27a0d87: xor    edx,edx
    0x27a0d89: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d80";
}
// XP2 pending 0x27a0d90
int32 GameCore::Cache::Lua::IPlayerCulture::lPolicyChangeMade(lua_State * L) {
    /* XP2 assembly
    0x27a0d90: mov    rsi,QWORD PTR [rip+0x137f0a9]        # 3b1fe40 <GameCore::Cache::Player::Culture::PolicyChangeMade() const+0x1354f60>
    0x27a0d97: xor    edx,edx
    0x27a0d99: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0d90";
}
// XP2 pending 0x27a0da0
int32 GameCore::Cache::Lua::IPlayerCulture::lGovernmentChangeMade(lua_State * L) {
    /* XP2 assembly
    0x27a0da0: mov    rsi,QWORD PTR [rip+0x136ec71]        # 3b0fa18 <GameCore::Cache::Player::Culture::GovernmentChangeMade() const+0x1344b08>
    0x27a0da7: xor    edx,edx
    0x27a0da9: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0da0";
}
// XP2 pending 0x27a0db0
int32 GameCore::Cache::Lua::IPlayerCulture::lGovernmentChangeConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a0db0: mov    rsi,QWORD PTR [rip+0x137d579]        # 3b1e330 <GameCore::Cache::Player::Culture::GovernmentChangeConsidered() const+0x13533c0>
    0x27a0db7: xor    edx,edx
    0x27a0db9: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0db0";
}
// XP2 pending 0x27a0dc0
int32 GameCore::Cache::Lua::IPlayerCulture::lSetGovernmentChangeConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a0dc0: mov    rsi,QWORD PTR [rip+0x136a3d9]        # 3b0b1a0 <GameCore::Cache::Player::Culture::SetGovernmentChangeConsidered(bool)+0x1340200>
    0x27a0dc7: xor    edx,edx
    0x27a0dc9: jmp    1ea5b80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Cache::Player::Culture::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x27a0dc0";
}
// XP2 pending 0x27a0dd0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetCostToUnlockPolicies(lua_State * L) {
    /* XP2 assembly
    0x27a0dd0: mov    rsi,QWORD PTR [rip+0x137b809]        # 3b1c5e0 <GameCore::Cache::Player::Culture::GetCostToUnlockPolicies() const+0x13516a0>
    0x27a0dd7: xor    edx,edx
    0x27a0dd9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0dd0";
}
// XP2 pending 0x27a0de0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetFlatBonus(lua_State * L) {
    /* XP2 assembly
    0x27a0de0: mov    rsi,QWORD PTR [rip+0x1380841]        # 3b21628 <GameCore::Cache::Player::Culture::GetFlatBonus(GameCore::GovernmentBonusTypes) const+0x1356658>
    0x27a0de7: xor    edx,edx
    0x27a0de9: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0de0";
}
// XP2 pending 0x27a0df0
int32 GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonus(lua_State * L) {
    /* XP2 assembly
    0x27a0df0: mov    rsi,QWORD PTR [rip+0x136dba1]        # 3b0e998 <GameCore::Cache::Player::Culture::GetIncrementingBonus(GameCore::GovernmentBonusTypes) const+0x13439a8>
    0x27a0df7: xor    edx,edx
    0x27a0df9: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0df0";
}
// XP2 pending 0x27a0e00
int32 GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonusInterval(lua_State * L) {
    /* XP2 assembly
    0x27a0e00: mov    rsi,QWORD PTR [rip+0x13776a1]        # 3b184a8 <GameCore::Cache::Player::Culture::GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes) const+0x134d4a8>
    0x27a0e07: xor    edx,edx
    0x27a0e09: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e00";
}
// XP2 pending 0x27a0e10
int32 GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonusIncrement(lua_State * L) {
    /* XP2 assembly
    0x27a0e10: mov    rsi,QWORD PTR [rip+0x136edd9]        # 3b0fbf0 <GameCore::Cache::Player::Culture::GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes) const+0x1344be0>
    0x27a0e17: xor    edx,edx
    0x27a0e19: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e10";
}
// XP2 pending 0x27a0e20
int32 GameCore::Cache::Lua::IPlayerCulture::lGetIncrementingBonusTurnsUntilNext(lua_State * L) {
    /* XP2 assembly
    0x27a0e20: mov    rsi,QWORD PTR [rip+0x136b929]        # 3b0c750 <GameCore::Cache::Player::Culture::GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes) const+0x1341730>
    0x27a0e27: xor    edx,edx
    0x27a0e29: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e20";
}
// XP2 pending 0x27a0e30
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTouristsAt(lua_State * L) {
    /* XP2 assembly
    0x27a0e30: mov    rsi,QWORD PTR [rip+0x136ae31]        # 3b0bc68 <GameCore::Cache::Player::Culture::GetTouristsAt(int) const+0x1340c18>
    0x27a0e37: xor    edx,edx
    0x27a0e39: jmp    1f21bf0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Player::Culture::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e30";
}
// XP2 pending 0x27a0980
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTourismTooltipAt(lua_State * L) {
    /* XP2 assembly
    0x27a0980: push   rbp
    0x27a0981: push   r14
    0x27a0983: push   rbx
    0x27a0984: sub    rsp,0x100
    0x27a098b: mov    r14,rdi
    0x27a098e: mov    esi,0x1
    0x27a0993: mov    edx,0x1
    0x27a0998: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a099d: mov    rbx,rax
    0x27a09a0: mov    esi,0x2
    0x27a09a5: mov    rdi,r14
    0x27a09a8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a09ad: mov    ebp,eax
    0x27a09af: mov    rdi,rsp
    0x27a09b2: call   1eeb740 <Localization::String::String()@plt>
    0x27a09b7: lea    rdi,[rsp+0x80]
    0x27a09bf: mov    rsi,rbx
    0x27a09c2: mov    edx,ebp
    0x27a09c4: call   1e04bc0 <GameCore::Cache::Player::Culture::GetTourismTooltipAt(int) const@plt>
    0x27a09c9: mov    rdi,rsp
    0x27a09cc: lea    rsi,[rsp+0x80]
    0x27a09d4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x27a09d9: lea    rdi,[rsp+0x80]
    0x27a09e1: call   1e2f960 <Localization::String::~String()@plt>
    0x27a09e6: mov    rdi,rsp
    0x27a09e9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27a09ee: mov    rdi,r14
    0x27a09f1: mov    rsi,rax
    0x27a09f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a09f9: mov    rdi,rsp
    0x27a09fc: call   1e2f960 <Localization::String::~String()@plt>
    0x27a0a01: mov    eax,0x1
    0x27a0a06: add    rsp,0x100
    0x27a0a0d: pop    rbx
    0x27a0a0e: pop    r14
    0x27a0a10: pop    rbp
    0x27a0a11: ret
    0x27a0a12: mov    rbx,rax
    0x27a0a15: lea    rdi,[rsp+0x80]
    0x27a0a1d: call   1e2f960 <Localization::String::~String()@plt>
    0x27a0a22: jmp    27a0a29
    0x27a0a24: jmp    27a0a26
    0x27a0a26: mov    rbx,rax
    0x27a0a29: mov    rdi,rsp
    0x27a0a2c: call   1e2f960 <Localization::String::~String()@plt>
    0x27a0a31: mov    rdi,rbx
    0x27a0a34: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a0980";
}
// XP2 pending 0x27a0e40
int32 GameCore::Cache::Lua::IPlayerCulture::lGetTourismAt(lua_State * L) {
    /* XP2 assembly
    0x27a0e40: mov    rsi,QWORD PTR [rip+0x136b489]        # 3b0c2d0 <GameCore::Cache::Player::Culture::GetTourismAt(int) const+0x1341210>
    0x27a0e47: xor    edx,edx
    0x27a0e49: jmp    1f21bf0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Player::Culture::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e40";
}
// XP2 pending 0x27a0e50
int32 GameCore::Cache::Lua::IPlayerCulture::lIsDominantOver(lua_State * L) {
    /* XP2 assembly
    0x27a0e50: mov    rsi,QWORD PTR [rip+0x137d621]        # 3b1e478 <GameCore::Cache::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const+0x1353388>
    0x27a0e57: xor    edx,edx
    0x27a0e59: jmp    1f61d70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e50";
}
// XP2 pending 0x27a0e60
int32 GameCore::Cache::Lua::IPlayerCulture::lGetAutoThemedBuilding(lua_State * L) {
    /* XP2 assembly
    0x27a0e60: mov    rsi,QWORD PTR [rip+0x1373af1]        # 3b14958 <GameCore::Cache::Player::Culture::GetAutoThemedBuilding() const+0x1349838>
    0x27a0e67: xor    edx,edx
    0x27a0e69: jmp    1f1d1c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<GameCore::BuildingTypes>(lua_State*, GameCore::BuildingTypes (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e60";
}
// XP2 pending 0x27a0a40
int32 GameCore::Cache::Lua::IPlayerCulture::lGetGreatWorksInCity(lua_State * L) {
    /* XP2 assembly
    0x27a0a40: push   rbp
    0x27a0a41: push   r15
    0x27a0a43: push   r14
    0x27a0a45: push   r13
    0x27a0a47: push   r12
    0x27a0a49: push   rbx
    0x27a0a4a: sub    rsp,0x28
    0x27a0a4e: mov    r14,rdi
    0x27a0a51: mov    esi,0x1
    0x27a0a56: mov    edx,0x1
    0x27a0a5b: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0a60: mov    rbx,rax
    0x27a0a63: mov    esi,0x2
    0x27a0a68: mov    rdi,r14
    0x27a0a6b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0a70: mov    ebp,eax
    0x27a0a72: lea    r15,[rsp+0x10]
    0x27a0a77: mov    rdi,r15
    0x27a0a7a: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a0a7f: mov    rdi,rbx
    0x27a0a82: mov    esi,ebp
    0x27a0a84: mov    rdx,r15
    0x27a0a87: call   1ea4d50 <GameCore::Cache::Player::Culture::GetGreatWorksInCity(unsigned int, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x27a0a8c: lea    rdi,[rsp+0x10]
    0x27a0a91: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a0a96: test   eax,eax
    0x27a0a98: je     27a0ba4
    0x27a0a9e: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27a0aa3: mov    rdi,rax
    0x27a0aa6: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x27a0aab: mov    r15,rax
    0x27a0aae: lea    rdi,[rsp+0x10]
    0x27a0ab3: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a0ab8: xor    edx,edx
    0x27a0aba: mov    rdi,r14
    0x27a0abd: mov    esi,eax
    0x27a0abf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a0ac4: lea    rbp,[rsp+0x10]
    0x27a0ac9: mov    rdi,rbp
    0x27a0acc: call   1ed5320 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a0ad1: mov    rbx,rax
    0x27a0ad4: mov    rdi,rbp
    0x27a0ad7: call   1f50b30 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a0adc: mov    r12,rax
    0x27a0adf: cmp    rbx,r12
    0x27a0ae2: je     27a0b9d
    0x27a0ae8: mov    DWORD PTR [rsp+0xc],0x1
    0x27a0af0: mov    ebp,DWORD PTR [rbx]
    0x27a0af2: mov    rdi,r15
    0x27a0af5: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x27a0afa: cmp    ebp,eax
    0x27a0afc: jge    27a0b90
    0x27a0b02: mov    esi,DWORD PTR [rbx]
    0x27a0b04: mov    rdi,r15
    0x27a0b07: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27a0b0c: mov    r13d,DWORD PTR [rax]
    0x27a0b0f: cmp    r13d,0xffffffff
    0x27a0b13: je     27a0b90
    0x27a0b15: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x27a0b1a: mov    rdi,rax
    0x27a0b1d: mov    esi,r13d
    0x27a0b20: call   1f08df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::Find(unsigned int) const@plt>
    0x27a0b25: test   rax,rax
    0x27a0b28: je     27a0b90
    0x27a0b2a: xor    esi,esi
    0x27a0b2c: mov    edx,0x2
    0x27a0b31: mov    rdi,r14
    0x27a0b34: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a0b39: mov    esi,DWORD PTR [rbx]
    0x27a0b3b: mov    rdi,r14
    0x27a0b3e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a0b43: mov    esi,0xfffffffe
    0x27a0b48: mov    rdi,r14
    0x27a0b4b: lea    rdx,[rip+0x76ff62]        # 2f10ab4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x564>
    0x27a0b52: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a0b57: mov    rdi,r14
    0x27a0b5a: mov    esi,r13d
    0x27a0b5d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a0b62: mov    esi,0xfffffffe
    0x27a0b67: mov    rdi,r14
    0x27a0b6a: lea    rdx,[rip+0x76ff53]        # 2f10ac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x574>
    0x27a0b71: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a0b76: mov    esi,0xfffffffe
    0x27a0b7b: mov    rdi,r14
    0x27a0b7e: mov    edx,DWORD PTR [rsp+0xc]
    0x27a0b82: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a0b87: add    DWORD PTR [rsp+0xc],0x1
    0x27a0b8c: nop    DWORD PTR [rax+0x0]
    0x27a0b90: add    rbx,0x4
    0x27a0b94: cmp    r12,rbx
    0x27a0b97: jne    27a0af0
    0x27a0b9d: mov    ebx,0x1
    0x27a0ba2: jmp    27a0ba6
    0x27a0ba4: xor    ebx,ebx
    0x27a0ba6: lea    rdi,[rsp+0x10]
    0x27a0bab: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a0bb0: mov    eax,ebx
    0x27a0bb2: add    rsp,0x28
    0x27a0bb6: pop    rbx
    0x27a0bb7: pop    r12
    0x27a0bb9: pop    r13
    0x27a0bbb: pop    r14
    0x27a0bbd: pop    r15
    0x27a0bbf: pop    rbp
    0x27a0bc0: ret
    0x27a0bc1: jmp    27a0bc5
    0x27a0bc3: jmp    27a0bc5
    0x27a0bc5: mov    rbx,rax
    0x27a0bc8: lea    rdi,[rsp+0x10]
    0x27a0bcd: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a0bd2: mov    rdi,rbx
    0x27a0bd5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a0a40";
}
// XP2 pending 0x27a0e70
int32 GameCore::Cache::Lua::IPlayerCulture::lIsCivicRevealed(lua_State * L) {
    /* XP2 assembly
    0x27a0e70: mov    rsi,QWORD PTR [rip+0x13751d1]        # 3b16048 <GameCore::Cache::Player::Culture::IsCivicRevealed(GameCore::CivicTypes) const+0x1374798>
    0x27a0e77: xor    edx,edx
    0x27a0e79: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a0e70";
}
#endif // XP2 scaffold
