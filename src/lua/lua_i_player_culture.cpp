
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerCulture
// XP2 pending 0x2cd7c70
GameCore::Lua::IPlayerCulture::IPlayerCulture() {
    /* XP2 assembly
    0x2cd7c70: mov    rax,QWORD PTR [rip+0xe3a099]        # 3b11d10 <vtable for GameCore::Lua::IPlayerCulture+0x1e9d0>
    0x2cd7c77: add    rax,0x10
    0x2cd7c7b: mov    QWORD PTR [rdi],rax
    0x2cd7c7e: ret
    */
    throw "TODO: reconstruct 0x2cd7c70";
}
// XP2 pending 0x2cd75d0
void GameCore::Lua::IPlayerCulture::Register(lua_State * L) {
    /* XP2 assembly
    0x2cd75d0: push   r14
    0x2cd75d2: push   rbx
    0x2cd75d3: push   rax
    0x2cd75d4: mov    r14,QWORD PTR [rip+0xe433fd]        # 3b1a9d8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::ms_pkInitializer-0xec7d0>
    0x2cd75db: cmp    QWORD PTR [r14],0x0
    0x2cd75df: je     2cd75e9
    0x2cd75e1: add    rsp,0x8
    0x2cd75e5: pop    rbx
    0x2cd75e6: pop    r14
    0x2cd75e8: ret
    0x2cd75e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cd75ee: lea    rdx,[rip+0x2aa534]        # 2f81b29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x1c9>
    0x2cd75f5: mov    edi,0x8
    0x2cd75fa: mov    ecx,0x1b
    0x2cd75ff: mov    r8d,0x33
    0x2cd7605: xor    r9d,r9d
    0x2cd7608: mov    esi,eax
    0x2cd760a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cd760f: mov    rbx,rax
    0x2cd7612: mov    QWORD PTR [rbx],0x0
    0x2cd7619: mov    rdi,rbx
    0x2cd761c: call   1e93240 <GameCore::Lua::IPlayerCulture::IPlayerCulture()@plt>
    0x2cd7621: mov    rdi,QWORD PTR [r14]
    0x2cd7624: mov    QWORD PTR [r14],rbx
    0x2cd7627: test   rdi,rdi
    0x2cd762a: je     2cd75e1
    0x2cd762c: add    rsp,0x8
    0x2cd7630: pop    rbx
    0x2cd7631: pop    r14
    0x2cd7633: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cd75d0";
}
// XP2 pending 0x2cd7650
void GameCore::Lua::IPlayerCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd7650: push   rbp
    0x2cd7651: push   rbx
    0x2cd7652: push   rax
    0x2cd7653: mov    ebp,edx
    0x2cd7655: mov    rbx,rsi
    0x2cd7658: mov    rsi,QWORD PTR [rip+0xe37951]        # 3b0efb0 <GameCore::Lua::IPlayerCulture::lGetCultureYield(lua_State*)+0xe37320>
    0x2cd765f: lea    rcx,[rip+0x233aa5]        # 2f0b10b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x10b>
    0x2cd7666: xor    edx,edx
    0x2cd7668: xor    r8d,r8d
    0x2cd766b: mov    rdi,rbx
    0x2cd766e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7673: lea    rdx,[rip+0x233a92]        # 2f0b10c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x10c>
    0x2cd767a: mov    rdi,rbx
    0x2cd767d: mov    esi,ebp
    0x2cd767f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7684: mov    rsi,QWORD PTR [rip+0xe39bad]        # 3b11238 <GameCore::Lua::IPlayerCulture::lChangeCurrentCulturalProgress(lua_State*)+0xe39598>
    0x2cd768b: lea    rcx,[rip+0x2aa4ea]        # 2f81b7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x21c>
    0x2cd7692: xor    edx,edx
    0x2cd7694: xor    r8d,r8d
    0x2cd7697: mov    rdi,rbx
    0x2cd769a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd769f: lea    rdx,[rip+0x2aa4d7]        # 2f81b7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x21d>
    0x2cd76a6: mov    rdi,rbx
    0x2cd76a9: mov    esi,ebp
    0x2cd76ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd76b0: mov    rsi,QWORD PTR [rip+0xe46541]        # 3b1dbf8 <GameCore::Lua::IPlayerCulture::lSetCulturalProgress(lua_State*)+0xe45f48>
    0x2cd76b7: lea    rcx,[rip+0x2aa4dd]        # 2f81b9b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x23b>
    0x2cd76be: xor    edx,edx
    0x2cd76c0: xor    r8d,r8d
    0x2cd76c3: mov    rdi,rbx
    0x2cd76c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd76cb: lea    rdx,[rip+0x2aa4ca]        # 2f81b9c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x23c>
    0x2cd76d2: mov    rdi,rbx
    0x2cd76d5: mov    esi,ebp
    0x2cd76d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd76dc: mov    rsi,QWORD PTR [rip+0xe3d56d]        # 3b14c50 <GameCore::Lua::IPlayerCulture::lGetCultureCost(lua_State*)+0xe3cf90>
    0x2cd76e3: lea    rcx,[rip+0x23919d]        # 2f10887 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x337>
    0x2cd76ea: xor    edx,edx
    0x2cd76ec: xor    r8d,r8d
    0x2cd76ef: mov    rdi,rbx
    0x2cd76f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd76f7: lea    rdx,[rip+0x23918a]        # 2f10888 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x338>
    0x2cd76fe: mov    rdi,rbx
    0x2cd7701: mov    esi,ebp
    0x2cd7703: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7708: mov    rsi,QWORD PTR [rip+0xe3ea41]        # 3b16150 <GameCore::Lua::IPlayerCulture::lHasCivic(lua_State*)+0xe3e480>
    0x2cd770f: lea    rcx,[rip+0x239152]        # 2f10868 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x318>
    0x2cd7716: xor    edx,edx
    0x2cd7718: xor    r8d,r8d
    0x2cd771b: mov    rdi,rbx
    0x2cd771e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7723: lea    rdx,[rip+0x2809ce]        # 2f580f8 <Serialization::CurrentVersion+0x19c>
    0x2cd772a: mov    rdi,rbx
    0x2cd772d: mov    esi,ebp
    0x2cd772f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7734: mov    rsi,QWORD PTR [rip+0xe41715]        # 3b18e50 <GameCore::Lua::IPlayerCulture::lHasBoostBeenTriggered(lua_State*)+0xe41170>
    0x2cd773b: lea    rcx,[rip+0x239190]        # 2f108d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x382>
    0x2cd7742: xor    edx,edx
    0x2cd7744: xor    r8d,r8d
    0x2cd7747: mov    rdi,rbx
    0x2cd774a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd774f: lea    rdx,[rip+0x23917d]        # 2f108d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x383>
    0x2cd7756: mov    rdi,rbx
    0x2cd7759: mov    esi,ebp
    0x2cd775b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7760: mov    rsi,QWORD PTR [rip+0xe47819]        # 3b1ef80 <GameCore::Lua::IPlayerCulture::lTriggerBoost(lua_State*)+0xe47290>
    0x2cd7767: lea    rcx,[rip+0x2aa442]        # 2f81bb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x250>
    0x2cd776e: xor    edx,edx
    0x2cd7770: xor    r8d,r8d
    0x2cd7773: mov    rdi,rbx
    0x2cd7776: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd777b: lea    rdx,[rip+0x2aa42f]        # 2f81bb1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x251>
    0x2cd7782: mov    rdi,rbx
    0x2cd7785: mov    esi,ebp
    0x2cd7787: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd778c: mov    rsi,QWORD PTR [rip+0xe3e675]        # 3b15e08 <GameCore::Lua::IPlayerCulture::lReverseBoost(lua_State*)+0xe3e108>
    0x2cd7793: lea    rcx,[rip+0x2aa424]        # 2f81bbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x25e>
    0x2cd779a: xor    edx,edx
    0x2cd779c: xor    r8d,r8d
    0x2cd779f: mov    rdi,rbx
    0x2cd77a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd77a7: lea    rdx,[rip+0x2aa411]        # 2f81bbf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x25f>
    0x2cd77ae: mov    rdi,rbx
    0x2cd77b1: mov    esi,ebp
    0x2cd77b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd77b8: mov    rsi,QWORD PTR [rip+0xe35569]        # 3b0cd28 <GameCore::Lua::IPlayerCulture::lIsPolicyUnlocked(lua_State*)+0xe35018>
    0x2cd77bf: lea    rcx,[rip+0x238f5f]        # 2f10725 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1d5>
    0x2cd77c6: xor    edx,edx
    0x2cd77c8: xor    r8d,r8d
    0x2cd77cb: mov    rdi,rbx
    0x2cd77ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd77d3: lea    rdx,[rip+0x238f4c]        # 2f10726 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1d6>
    0x2cd77da: mov    rdi,rbx
    0x2cd77dd: mov    esi,ebp
    0x2cd77df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd77e4: mov    rsi,QWORD PTR [rip+0xe397e5]        # 3b10fd0 <GameCore::Lua::IPlayerCulture::lIsPolicyActive(lua_State*)+0xe392b0>
    0x2cd77eb: lea    rcx,[rip+0x238f57]        # 2f10749 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1f9>
    0x2cd77f2: xor    edx,edx
    0x2cd77f4: xor    r8d,r8d
    0x2cd77f7: mov    rdi,rbx
    0x2cd77fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd77ff: lea    rdx,[rip+0x238f44]        # 2f1074a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1fa>
    0x2cd7806: mov    rdi,rbx
    0x2cd7809: mov    esi,ebp
    0x2cd780b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7810: mov    rsi,QWORD PTR [rip+0xe2e591]        # 3b05da8 <GameCore::Lua::IPlayerCulture::lGetSlotPolicy(lua_State*)+0xe2e078>
    0x2cd7817: lea    rcx,[rip+0x238ef8]        # 2f10716 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1c6>
    0x2cd781e: xor    edx,edx
    0x2cd7820: xor    r8d,r8d
    0x2cd7823: mov    rdi,rbx
    0x2cd7826: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd782b: lea    rdx,[rip+0x238ee5]        # 2f10717 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1c7>
    0x2cd7832: mov    rdi,rbx
    0x2cd7835: mov    esi,ebp
    0x2cd7837: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd783c: mov    rsi,QWORD PTR [rip+0xe301ad]        # 3b079f0 <GameCore::Lua::IPlayerCulture::lClearPolicySlot(lua_State*)+0xe2fcb0>
    0x2cd7843: lea    rcx,[rip+0x2aa382]        # 2f81bcc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x26c>
    0x2cd784a: xor    edx,edx
    0x2cd784c: xor    r8d,r8d
    0x2cd784f: mov    rdi,rbx
    0x2cd7852: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7857: lea    rdx,[rip+0x2aa36f]        # 2f81bcd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x26d>
    0x2cd785e: mov    rdi,rbx
    0x2cd7861: mov    esi,ebp
    0x2cd7863: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7868: mov    rsi,QWORD PTR [rip+0xe46b09]        # 3b1e378 <GameCore::Lua::IPlayerCulture::lIsGovernmentUnlocked(lua_State*)+0xe46628>
    0x2cd786f: lea    rcx,[rip+0x238f42]        # 2f107b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x268>
    0x2cd7876: xor    edx,edx
    0x2cd7878: xor    r8d,r8d
    0x2cd787b: mov    rdi,rbx
    0x2cd787e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7883: lea    rdx,[rip+0x238f2f]        # 2f107b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x269>
    0x2cd788a: mov    rdi,rbx
    0x2cd788d: mov    esi,ebp
    0x2cd788f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7894: mov    rsi,QWORD PTR [rip+0xe2e6a5]        # 3b05f40 <GameCore::Lua::IPlayerCulture::lGetAnarchyTurns(lua_State*)+0xe2e1e0>
    0x2cd789b: lea    rcx,[rip+0x238f2c]        # 2f107ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x27e>
    0x2cd78a2: xor    edx,edx
    0x2cd78a4: xor    r8d,r8d
    0x2cd78a7: mov    rdi,rbx
    0x2cd78aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd78af: lea    rdx,[rip+0x238f19]        # 2f107cf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x27f>
    0x2cd78b6: mov    rdi,rbx
    0x2cd78b9: mov    esi,ebp
    0x2cd78bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd78c0: mov    rsi,QWORD PTR [rip+0xe47511]        # 3b1edd8 <GameCore::Lua::IPlayerCulture::lIsPolicyObsolete(lua_State*)+0xe47068>
    0x2cd78c7: lea    rcx,[rip+0x238e69]        # 2f10737 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1e7>
    0x2cd78ce: xor    edx,edx
    0x2cd78d0: xor    r8d,r8d
    0x2cd78d3: mov    rdi,rbx
    0x2cd78d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd78db: lea    rdx,[rip+0x238e56]        # 2f10738 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x1e8>
    0x2cd78e2: mov    rdi,rbx
    0x2cd78e5: mov    esi,ebp
    0x2cd78e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd78ec: mov    rsi,QWORD PTR [rip+0xe37465]        # 3b0ed58 <GameCore::Lua::IPlayerCulture::lSetCivic(lua_State*)+0xe36fd8>
    0x2cd78f3: lea    rcx,[rip+0x2aa2e3]        # 2f81bdd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x27d>
    0x2cd78fa: xor    edx,edx
    0x2cd78fc: xor    r8d,r8d
    0x2cd78ff: mov    rdi,rbx
    0x2cd7902: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7907: lea    rdx,[rip+0x2aa2d0]        # 2f81bde <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x27e>
    0x2cd790e: mov    rdi,rbx
    0x2cd7911: mov    esi,ebp
    0x2cd7913: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7918: mov    rsi,QWORD PTR [rip+0xe41819]        # 3b19138 <GameCore::Lua::IPlayerCulture::lUnlockGovernment(lua_State*)+0xe413a8>
    0x2cd791f: lea    rcx,[rip+0x2aa2c1]        # 2f81be7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x287>
    0x2cd7926: xor    edx,edx
    0x2cd7928: xor    r8d,r8d
    0x2cd792b: mov    rdi,rbx
    0x2cd792e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7933: lea    rdx,[rip+0x2aa2ae]        # 2f81be8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x288>
    0x2cd793a: mov    rdi,rbx
    0x2cd793d: mov    esi,ebp
    0x2cd793f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7944: mov    rsi,QWORD PTR [rip+0xe41035]        # 3b18980 <GameCore::Lua::IPlayerCulture::lUnlockPolicy(lua_State*)+0xe40be0>
    0x2cd794b: lea    rcx,[rip+0x2aa2a7]        # 2f81bf9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x299>
    0x2cd7952: xor    edx,edx
    0x2cd7954: xor    r8d,r8d
    0x2cd7957: mov    rdi,rbx
    0x2cd795a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd795f: lea    rdx,[rip+0x2aa294]        # 2f81bfa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x29a>
    0x2cd7966: mov    rdi,rbx
    0x2cd7969: mov    esi,ebp
    0x2cd796b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7970: mov    rsi,QWORD PTR [rip+0xe3d4a1]        # 3b14e18 <GameCore::Lua::IPlayerCulture::lGetProgressingCivic(lua_State*)+0xe3d068>
    0x2cd7977: lea    rcx,[rip+0x238ebc]        # 2f1083a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2ea>
    0x2cd797e: xor    edx,edx
    0x2cd7980: xor    r8d,r8d
    0x2cd7983: mov    rdi,rbx
    0x2cd7986: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd798b: lea    rdx,[rip+0x238ea9]        # 2f1083b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2eb>
    0x2cd7992: mov    rdi,rbx
    0x2cd7995: mov    esi,ebp
    0x2cd7997: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd799c: mov    rsi,QWORD PTR [rip+0xe3d485]        # 3b14e28 <GameCore::Lua::IPlayerCulture::lSetProgressingCivic(lua_State*)+0xe3d2f8>
    0x2cd79a3: lea    rcx,[rip+0x2aa25d]        # 2f81c07 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2a7>
    0x2cd79aa: xor    edx,edx
    0x2cd79ac: xor    r8d,r8d
    0x2cd79af: mov    rdi,rbx
    0x2cd79b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd79b7: lea    rdx,[rip+0x2aa24a]        # 2f81c08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2a8>
    0x2cd79be: mov    rdi,rbx
    0x2cd79c1: mov    esi,ebp
    0x2cd79c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd79c8: mov    rsi,QWORD PTR [rip+0xe33be9]        # 3b0b5b8 <GameCore::Lua::IPlayerCulture::lGetTurnsLeftOnCurrentCivic(lua_State*)+0xe337f8>
    0x2cd79cf: lea    rcx,[rip+0x2aa246]        # 2f81c1c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2bc>
    0x2cd79d6: xor    edx,edx
    0x2cd79d8: xor    r8d,r8d
    0x2cd79db: mov    rdi,rbx
    0x2cd79de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd79e3: lea    rdx,[rip+0x2aa233]        # 2f81c1d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2bd>
    0x2cd79ea: mov    rdi,rbx
    0x2cd79ed: mov    esi,ebp
    0x2cd79ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd79f4: mov    rsi,QWORD PTR [rip+0xe3d9fd]        # 3b153f8 <GameCore::Lua::IPlayerCulture::lSetCurrentGovernment(lua_State*)+0xe3d628>
    0x2cd79fb: lea    rcx,[rip+0x2aa236]        # 2f81c38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2d8>
    0x2cd7a02: xor    edx,edx
    0x2cd7a04: xor    r8d,r8d
    0x2cd7a07: mov    rdi,rbx
    0x2cd7a0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7a0f: lea    rdx,[rip+0x2aa223]        # 2f81c39 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2d9>
    0x2cd7a16: mov    rdi,rbx
    0x2cd7a19: mov    esi,ebp
    0x2cd7a1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7a20: mov    rsi,QWORD PTR [rip+0xe3cfe9]        # 3b14a10 <GameCore::Lua::IPlayerCulture::lCivicCompletedThisTurn(lua_State*)+0xe3cc30>
    0x2cd7a27: lea    rcx,[rip+0x238ebb]        # 2f108e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x399>
    0x2cd7a2e: xor    edx,edx
    0x2cd7a30: xor    r8d,r8d
    0x2cd7a33: mov    rdi,rbx
    0x2cd7a36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7a3b: lea    rdx,[rip+0x280734]        # 2f58176 <Serialization::CurrentVersion+0x21a>
    0x2cd7a42: mov    rdi,rbx
    0x2cd7a45: mov    esi,ebp
    0x2cd7a47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7a4c: mov    rsi,QWORD PTR [rip+0xe32ad5]        # 3b0a528 <GameCore::Lua::IPlayerCulture::lGetCivicCompletedThisTurn(lua_State*)+0xe32738>
    0x2cd7a53: lea    rcx,[rip+0x238ea7]        # 2f10901 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3b1>
    0x2cd7a5a: xor    edx,edx
    0x2cd7a5c: xor    r8d,r8d
    0x2cd7a5f: mov    rdi,rbx
    0x2cd7a62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7a67: lea    rdx,[rip+0x238e94]        # 2f10902 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x3b2>
    0x2cd7a6e: mov    rdi,rbx
    0x2cd7a71: mov    esi,ebp
    0x2cd7a73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7a78: mov    rsi,QWORD PTR [rip+0xe32ed1]        # 3b0a950 <GameCore::Lua::IPlayerCulture::lSetCivicCompletedThisTurn(lua_State*)+0xe32b50>
    0x2cd7a7f: lea    rcx,[rip+0x2aa1c8]        # 2f81c4e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2ee>
    0x2cd7a86: xor    edx,edx
    0x2cd7a88: xor    r8d,r8d
    0x2cd7a8b: mov    rdi,rbx
    0x2cd7a8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7a93: lea    rdx,[rip+0x2aa1b5]        # 2f81c4f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2ef>
    0x2cd7a9a: mov    rdi,rbx
    0x2cd7a9d: mov    esi,ebp
    0x2cd7a9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7aa4: mov    rsi,QWORD PTR [rip+0xe44c25]        # 3b1c6d0 <GameCore::Lua::IPlayerCulture::lGetNumPolicySlots(lua_State*)+0xe448c0>
    0x2cd7aab: lea    rcx,[rip+0x238bf2]        # 2f106a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x154>
    0x2cd7ab2: xor    edx,edx
    0x2cd7ab4: xor    r8d,r8d
    0x2cd7ab7: mov    rdi,rbx
    0x2cd7aba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7abf: lea    rdx,[rip+0x238bdf]        # 2f106a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x155>
    0x2cd7ac6: mov    rdi,rbx
    0x2cd7ac9: mov    esi,ebp
    0x2cd7acb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7ad0: mov    rsi,QWORD PTR [rip+0xe3bdf9]        # 3b138d0 <GameCore::Lua::IPlayerCulture::lIsDominantOver(lua_State*)+0xe3bab0>
    0x2cd7ad7: lea    rcx,[rip+0x238f89]        # 2f10a67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x517>
    0x2cd7ade: xor    edx,edx
    0x2cd7ae0: xor    r8d,r8d
    0x2cd7ae3: mov    rdi,rbx
    0x2cd7ae6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7aeb: lea    rdx,[rip+0x238f76]        # 2f10a68 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x518>
    0x2cd7af2: mov    rdi,rbx
    0x2cd7af5: mov    esi,ebp
    0x2cd7af7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd7afc: mov    rsi,QWORD PTR [rip+0xe4905d]        # 3b20b60 <GameCore::Lua::IPlayerCulture::lReset(lua_State*)+0xe48d30>
    0x2cd7b03: lea    rcx,[rip+0x2aa15f]        # 2f81c69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x309>
    0x2cd7b0a: xor    edx,edx
    0x2cd7b0c: xor    r8d,r8d
    0x2cd7b0f: mov    rdi,rbx
    0x2cd7b12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd7b17: lea    rdx,[rip+0x2aa14c]        # 2f81c6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x30a>
    0x2cd7b1e: mov    rdi,rbx
    0x2cd7b21: mov    esi,ebp
    0x2cd7b23: add    rsp,0x8
    0x2cd7b27: pop    rbx
    0x2cd7b28: pop    rbp
    0x2cd7b29: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd7650";
}
// XP2 pending 0x2cd7640
void GameCore::Lua::IPlayerCulture::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd7640: jmp    1e12c00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd7640";
}
// XP2 pending 0x2cd6260
const char * GameCore::Lua::IPlayerCulture::GetTypeName() {
    /* XP2 assembly
    0x2cd6260: lea    rax,[rip+0x239fc8]        # 2f1022f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x26f>
    0x2cd6267: ret
    */
    throw "TODO: reconstruct 0x2cd6260";
}
// XP2 pending 0x2cd7c90
int32 GameCore::Lua::IPlayerCulture::lGetCultureYield(lua_State * L) {
    /* XP2 assembly
    0x2cd7c90: mov    rsi,QWORD PTR [rip+0xe46f69]        # 3b1ec00 <GameCore::Player::Culture::GetCultureYield() const+0x10ac830>
    0x2cd7c97: xor    edx,edx
    0x2cd7c99: jmp    1f875a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7c90";
}
// XP2 pending 0x2cd7ca0
int32 GameCore::Lua::IPlayerCulture::lChangeCurrentCulturalProgress(lua_State * L) {
    /* XP2 assembly
    0x2cd7ca0: mov    rsi,QWORD PTR [rip+0xe416f1]        # 3b19398 <GameCore::Player::Culture::ChangeCurrentCulturalProgress(FixedPointT<8u>)+0x10a1ed8>
    0x2cd7ca7: xor    edx,edx
    0x2cd7ca9: jmp    1f05da0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Culture::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cd7ca0";
}
// XP2 pending 0x2cd7cb0
int32 GameCore::Lua::IPlayerCulture::lSetCulturalProgress(lua_State * L) {
    /* XP2 assembly
    0x2cd7cb0: mov    rsi,QWORD PTR [rip+0xe3b651]        # 3b13308 <GameCore::Player::Culture::SetCulturalProgress(GameCore::CivicTypes, FixedPointT<8u>)+0x109c578>
    0x2cd7cb7: xor    edx,edx
    0x2cd7cb9: jmp    1edbf20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::CivicTypes, FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cd7cb0";
}
// XP2 pending 0x2cd7cc0
int32 GameCore::Lua::IPlayerCulture::lGetCultureCost(lua_State * L) {
    /* XP2 assembly
    0x2cd7cc0: mov    rsi,QWORD PTR [rip+0xe3aac9]        # 3b12790 <GameCore::Player::Culture::GetCultureCost(GameCore::CivicTypes) const+0x109ea90>
    0x2cd7cc7: xor    edx,edx
    0x2cd7cc9: jmp    1f09000 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int, GameCore::CivicTypes>(lua_State*, int (GameCore::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7cc0";
}
// XP2 pending 0x2cd7cd0
int32 GameCore::Lua::IPlayerCulture::lHasCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7cd0: mov    rsi,QWORD PTR [rip+0xe3ccb9]        # 3b14990 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const+0x10a0b20>
    0x2cd7cd7: xor    edx,edx
    0x2cd7cd9: jmp    1f662b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7cd0";
}
// XP2 pending 0x2cd7ce0
int32 GameCore::Lua::IPlayerCulture::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x2cd7ce0: mov    rsi,QWORD PTR [rip+0xe326d9]        # 3b0a3c0 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const+0x1093cb0>
    0x2cd7ce7: xor    edx,edx
    0x2cd7ce9: jmp    1f662b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7ce0";
}
// XP2 pending 0x2cd7cf0
int32 GameCore::Lua::IPlayerCulture::lTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x2cd7cf0: mov    rsi,QWORD PTR [rip+0xe44ed9]        # 3b1cbd0 <GameCore::Player::Culture::TriggerBoost(GameCore::CivicTypes, GameCore::BoostSource)+0x10a6460>
    0x2cd7cf7: xor    edx,edx
    0x2cd7cf9: jmp    1f8ceb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes, GameCore::BoostSource>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::CivicTypes, GameCore::BoostSource))@plt>
    */
    throw "TODO: reconstruct 0x2cd7cf0";
}
// XP2 pending 0x2cd7d00
int32 GameCore::Lua::IPlayerCulture::lReverseBoost(lua_State * L) {
    /* XP2 assembly
    0x2cd7d00: mov    rsi,QWORD PTR [rip+0xe39581]        # 3b11288 <GameCore::Player::Culture::ReverseBoost(GameCore::CivicTypes)+0x1099ba8>
    0x2cd7d07: xor    edx,edx
    0x2cd7d09: jmp    1f3ea30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::CivicTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd7d00";
}
// XP2 pending 0x2cd7d10
int32 GameCore::Lua::IPlayerCulture::lIsPolicyUnlocked(lua_State * L) {
    /* XP2 assembly
    0x2cd7d10: mov    rsi,QWORD PTR [rip+0xe40a09]        # 3b18720 <GameCore::Player::Culture::IsPolicyUnlocked(GameCore::PolicyTypes) const+0x10a2d50>
    0x2cd7d17: xor    edx,edx
    0x2cd7d19: jmp    1e3fdf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7d10";
}
// XP2 pending 0x2cd7d20
int32 GameCore::Lua::IPlayerCulture::lIsPolicyActive(lua_State * L) {
    /* XP2 assembly
    0x2cd7d20: mov    rsi,QWORD PTR [rip+0xe34599]        # 3b0c2c0 <GameCore::Player::Culture::IsPolicyActive(GameCore::PolicyTypes) const+0x1098d90>
    0x2cd7d27: xor    edx,edx
    0x2cd7d29: jmp    1e3fdf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7d20";
}
// XP2 pending 0x2cd7d30
int32 GameCore::Lua::IPlayerCulture::lGetSlotPolicy(lua_State * L) {
    /* XP2 assembly
    0x2cd7d30: mov    rsi,QWORD PTR [rip+0xe333b1]        # 3b0b0e8 <GameCore::Player::Culture::GetSlotPolicy(int) const+0x10951c8>
    0x2cd7d37: xor    edx,edx
    0x2cd7d39: jmp    1f9b870 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::PolicyTypes, int>(lua_State*, GameCore::PolicyTypes (GameCore::Player::Culture::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7d30";
}
// XP2 pending 0x2cd7d40
int32 GameCore::Lua::IPlayerCulture::lClearPolicySlot(lua_State * L) {
    /* XP2 assembly
    0x2cd7d40: mov    rsi,QWORD PTR [rip+0xe301f1]        # 3b07f38 <GameCore::Player::Culture::ClearPolicySlot(int)+0x1091d08>
    0x2cd7d47: xor    edx,edx
    0x2cd7d49: jmp    1fb6a50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, int>(lua_State*, bool (GameCore::Player::Culture::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cd7d40";
}
// XP2 pending 0x2cd7d50
int32 GameCore::Lua::IPlayerCulture::lIsGovernmentUnlocked(lua_State * L) {
    /* XP2 assembly
    0x2cd7d50: mov    rsi,QWORD PTR [rip+0xe3ce11]        # 3b14b68 <GameCore::Player::Culture::IsGovernmentUnlocked(GameCore::GovernmentTypes) const+0x10a0728>
    0x2cd7d57: xor    edx,edx
    0x2cd7d59: jmp    1f8fe70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7d50";
}
// XP2 pending 0x2cd7d60
int32 GameCore::Lua::IPlayerCulture::lGetAnarchyTurns(lua_State * L) {
    /* XP2 assembly
    0x2cd7d60: mov    rsi,QWORD PTR [rip+0xe357f1]        # 3b0d558 <GameCore::Player::Culture::GetAnarchyTurns(GameCore::GovernmentTypes) const+0x1098c88>
    0x2cd7d67: xor    edx,edx
    0x2cd7d69: jmp    1f23650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State*, int (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7d60";
}
// XP2 pending 0x2cd7d70
int32 GameCore::Lua::IPlayerCulture::lIsPolicyObsolete(lua_State * L) {
    /* XP2 assembly
    0x2cd7d70: mov    rsi,QWORD PTR [rip+0xe44a21]        # 3b1c798 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const+0x10a9228>
    0x2cd7d77: xor    edx,edx
    0x2cd7d79: jmp    1e3fdf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7d70";
}
// XP2 pending 0x2cd7d80
int32 GameCore::Lua::IPlayerCulture::lSetCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7d80: mov    rsi,QWORD PTR [rip+0xe479e9]        # 3b1f770 <GameCore::Player::Culture::SetCivic(GameCore::CivicTypes, bool)+0x10a92c0>
    0x2cd7d87: xor    edx,edx
    0x2cd7d89: jmp    1fa4830 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes, bool>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::CivicTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd7d80";
}
// XP2 pending 0x2cd7d90
int32 GameCore::Lua::IPlayerCulture::lUnlockGovernment(lua_State * L) {
    /* XP2 assembly
    0x2cd7d90: mov    rsi,QWORD PTR [rip+0xe3b751]        # 3b134e8 <GameCore::Player::Culture::UnlockGovernment(GameCore::GovernmentTypes)+0x109d888>
    0x2cd7d97: xor    edx,edx
    0x2cd7d99: jmp    1f469d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::GovernmentTypes>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::GovernmentTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd7d90";
}
// XP2 pending 0x2cd7da0
int32 GameCore::Lua::IPlayerCulture::lUnlockPolicy(lua_State * L) {
    /* XP2 assembly
    0x2cd7da0: mov    rsi,QWORD PTR [rip+0xe46871]        # 3b1e618 <GameCore::Player::Culture::UnlockPolicy(GameCore::PolicyTypes)+0x10a8a58>
    0x2cd7da7: xor    edx,edx
    0x2cd7da9: jmp    1ed5940 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::PolicyTypes>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::PolicyTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd7da0";
}
// XP2 pending 0x2cd7db0
int32 GameCore::Lua::IPlayerCulture::lGetProgressingCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7db0: mov    rsi,QWORD PTR [rip+0xe32999]        # 3b0a750 <GameCore::Player::Culture::GetProgressingCivic() const+0x1098330>
    0x2cd7db7: xor    edx,edx
    0x2cd7db9: jmp    1e0fd60 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes (GameCore::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7db0";
}
// XP2 pending 0x2cd7b30
int32 GameCore::Lua::IPlayerCulture::lSetProgressingCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7b30: push   rbp
    0x2cd7b31: push   r15
    0x2cd7b33: push   r14
    0x2cd7b35: push   rbx
    0x2cd7b36: sub    rsp,0x58
    0x2cd7b3a: mov    rbx,rdi
    0x2cd7b3d: mov    esi,0x1
    0x2cd7b42: mov    edx,0x1
    0x2cd7b47: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd7b4c: mov    r14,rax
    0x2cd7b4f: mov    esi,0x2
    0x2cd7b54: mov    rdi,rbx
    0x2cd7b57: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cd7b5c: test   eax,eax
    0x2cd7b5e: je     2cd7bf1
    0x2cd7b64: mov    rbp,rsp
    0x2cd7b67: mov    rdi,rbp
    0x2cd7b6a: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cd7b6f: mov    esi,0x2
    0x2cd7b74: mov    rdi,rbx
    0x2cd7b77: mov    rdx,rbp
    0x2cd7b7a: call   1f78030 <GameCore::Lua::Utility::GetNumberOrHashArray(lua_State*, int, eastl::vector<int, eastl::allocator>&)@plt>
    0x2cd7b7f: mov    rdi,rsp
    0x2cd7b82: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cd7b87: test   eax,eax
    0x2cd7b89: je     2cd7be7
    0x2cd7b8b: mov    r15,rsp
    0x2cd7b8e: mov    rdi,r15
    0x2cd7b91: call   1ea0300 <eastl::vector<int, eastl::allocator>::data()@plt>
    0x2cd7b96: mov    rbp,rax
    0x2cd7b99: mov    rdi,r15
    0x2cd7b9c: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cd7ba1: lea    rdi,[rsp+0x20]
    0x2cd7ba6: mov    rsi,rbp
    0x2cd7ba9: mov    edx,eax
    0x2cd7bab: call   1e8c3b0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Queue(GameCore::CivicTypes const*, unsigned int)@plt>
    0x2cd7bb0: mov    rdi,rbx
    0x2cd7bb3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd7bb8: xor    ecx,ecx
    0x2cd7bba: cmp    eax,0x3
    0x2cd7bbd: jl     2cd7bce
    0x2cd7bbf: mov    esi,0x3
    0x2cd7bc4: mov    rdi,rbx
    0x2cd7bc7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd7bcc: mov    ecx,eax
    0x2cd7bce: lea    rsi,[rsp+0x20]
    0x2cd7bd3: mov    rdi,r14
    0x2cd7bd6: mov    edx,ecx
    0x2cd7bd8: call   1f1c320 <GameCore::Player::Culture::SetProgressingCivic(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> const&, GameCore::Player::Culture::InsertMode)@plt>
    0x2cd7bdd: lea    rdi,[rsp+0x20]
    0x2cd7be2: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x2cd7be7: mov    rdi,rsp
    0x2cd7bea: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cd7bef: jmp    2cd7c28
    0x2cd7bf1: mov    esi,0x2
    0x2cd7bf6: mov    rdi,rbx
    0x2cd7bf9: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd7bfe: mov    ebp,eax
    0x2cd7c00: mov    rdi,rbx
    0x2cd7c03: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd7c08: xor    edx,edx
    0x2cd7c0a: cmp    eax,0x3
    0x2cd7c0d: jl     2cd7c1e
    0x2cd7c0f: mov    esi,0x3
    0x2cd7c14: mov    rdi,rbx
    0x2cd7c17: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd7c1c: mov    edx,eax
    0x2cd7c1e: mov    rdi,r14
    0x2cd7c21: mov    esi,ebp
    0x2cd7c23: call   1e8edd0 <GameCore::Player::Culture::SetProgressingCivic(GameCore::CivicTypes, GameCore::Player::Culture::InsertMode)@plt>
    0x2cd7c28: mov    esi,0x2
    0x2cd7c2d: mov    rdi,rbx
    0x2cd7c30: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd7c35: mov    eax,0x1
    0x2cd7c3a: add    rsp,0x58
    0x2cd7c3e: pop    rbx
    0x2cd7c3f: pop    r14
    0x2cd7c41: pop    r15
    0x2cd7c43: pop    rbp
    0x2cd7c44: ret
    0x2cd7c45: jmp    2cd7c47
    0x2cd7c47: mov    rbx,rax
    0x2cd7c4a: jmp    2cd7c59
    0x2cd7c4c: mov    rbx,rax
    0x2cd7c4f: lea    rdi,[rsp+0x20]
    0x2cd7c54: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x2cd7c59: mov    rdi,rsp
    0x2cd7c5c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cd7c61: mov    rdi,rbx
    0x2cd7c64: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd7b30";
}
// XP2 pending 0x2cd7dc0
int32 GameCore::Lua::IPlayerCulture::lGetTurnsLeftOnCurrentCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7dc0: mov    rsi,QWORD PTR [rip+0xe3dde9]        # 3b15bb0 <GameCore::Player::Culture::GetTurnsLeftOnCurrentCivic() const+0x10a1f70>
    0x2cd7dc7: xor    edx,edx
    0x2cd7dc9: jmp    1efa5d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7dc0";
}
// XP2 pending 0x2cd7dd0
int32 GameCore::Lua::IPlayerCulture::lSetCurrentGovernment(lua_State * L) {
    /* XP2 assembly
    0x2cd7dd0: mov    rsi,QWORD PTR [rip+0xe3d4c9]        # 3b152a0 <GameCore::Player::Culture::SetCurrentGovernment(GameCore::GovernmentTypes)+0x10a31a0>
    0x2cd7dd7: xor    edx,edx
    0x2cd7dd9: jmp    1f52f20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cd7dd0";
}
// XP2 pending 0x2cd7de0
int32 GameCore::Lua::IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd7de0: mov    rsi,QWORD PTR [rip+0xe32f09]        # 3b0acf0 <GameCore::Player::Culture::CivicCompletedThisTurn() const+0x133f740>
    0x2cd7de7: xor    edx,edx
    0x2cd7de9: jmp    1f264f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7de0";
}
// XP2 pending 0x2cd7df0
int32 GameCore::Lua::IPlayerCulture::lGetCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd7df0: mov    rsi,QWORD PTR [rip+0xe46461]        # 3b1e258 <GameCore::Player::Culture::GetCivicCompletedThisTurn() const+0x1352c98>
    0x2cd7df7: xor    edx,edx
    0x2cd7df9: jmp    1e0fd60 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes (GameCore::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7df0";
}
// XP2 pending 0x2cd7e00
int32 GameCore::Lua::IPlayerCulture::lSetCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd7e00: mov    rsi,QWORD PTR [rip+0xe3df91]        # 3b15d98 <GameCore::Player::Culture::SetCivicCompletedThisTurn(bool)+0x10a0b68>
    0x2cd7e07: xor    edx,edx
    0x2cd7e09: jmp    1ed4960 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Player::Culture::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2cd7e00";
}
// XP2 pending 0x2cd7e10
int32 GameCore::Lua::IPlayerCulture::lGetNumPolicySlots(lua_State * L) {
    /* XP2 assembly
    0x2cd7e10: mov    rsi,QWORD PTR [rip+0xe314f1]        # 3b09308 <GameCore::Player::Culture::GetNumPolicySlots() const+0x10941e8>
    0x2cd7e17: xor    edx,edx
    0x2cd7e19: jmp    1efa5d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7e10";
}
// XP2 pending 0x2cd7e20
int32 GameCore::Lua::IPlayerCulture::lIsDominantOver(lua_State * L) {
    /* XP2 assembly
    0x2cd7e20: mov    rsi,QWORD PTR [rip+0xe49181]        # 3b20fa8 <GameCore::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const+0x1a42c68>
    0x2cd7e27: xor    edx,edx
    0x2cd7e29: jmp    1fb0cf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd7e20";
}
// XP2 pending 0x2cd7e30
int32 GameCore::Lua::IPlayerCulture::lReset(lua_State * L) {
    /* XP2 assembly
    0x2cd7e30: mov    rsi,QWORD PTR [rip+0xe3f4b9]        # 3b172f0 <GameCore::Player::Culture::Reset()+0x10a7d10>
    0x2cd7e37: xor    edx,edx
    0x2cd7e39: jmp    1e1f100 <GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod(lua_State*, void (GameCore::Player::Culture::*)())@plt>
    */
    throw "TODO: reconstruct 0x2cd7e30";
}
#endif // XP2 scaffold
