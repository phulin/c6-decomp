
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICalendar
// XP2 pending 0x27703a0
void GameCore::Cache::Lua::ICalendar::Register(lua_State * L) {
    /* XP2 assembly
    0x27703a0: mov    rsi,QWORD PTR [rip+0x13a1411]        # 3b117b8 <GameCore::Cache::Lua::ICalendar::pRegister(lua_State*)+0x13a1408>
    0x27703a7: xor    edx,edx
    0x27703a9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27703a0";
}
// XP2 pending 0x27703b0
int GameCore::Cache::Lua::ICalendar::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27703b0: push   rbx
    0x27703b1: mov    rbx,rdi
    0x27703b4: xor    esi,esi
    0x27703b6: xor    edx,edx
    0x27703b8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27703bd: mov    esi,0xffffffff
    0x27703c2: mov    rdi,rbx
    0x27703c5: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27703ca: lea    rsi,[rip+0x7997d2]        # 2f09ba3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x53>
    0x27703d1: mov    rdi,rbx
    0x27703d4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27703d9: mov    rsi,QWORD PTR [rip+0x139b720]        # 3b0bb00 <GameCore::Cache::Lua::ICalendar::lMakeYearStr(lua_State*)+0x139b650>
    0x27703e0: lea    rcx,[rip+0x7997c5]        # 2f09bac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x5c>
    0x27703e7: xor    edx,edx
    0x27703e9: xor    r8d,r8d
    0x27703ec: mov    rdi,rbx
    0x27703ef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27703f4: lea    rdx,[rip+0x7997b2]        # 2f09bad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x5d>
    0x27703fb: mov    esi,0xfffffffe
    0x2770400: mov    rdi,rbx
    0x2770403: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2770408: mov    rsi,QWORD PTR [rip+0x13a7601]        # 3b17a10 <GameCore::Cache::Lua::ICalendar::lMakeDateStr(lua_State*)+0x13a7450>
    0x277040f: lea    rcx,[rip+0x7997a3]        # 2f09bb9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x69>
    0x2770416: xor    edx,edx
    0x2770418: xor    r8d,r8d
    0x277041b: mov    rdi,rbx
    0x277041e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2770423: lea    rdx,[rip+0x799790]        # 2f09bba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x6a>
    0x277042a: mov    esi,0xfffffffe
    0x277042f: mov    rdi,rbx
    0x2770432: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2770437: mov    rsi,QWORD PTR [rip+0x13a7c62]        # 3b180a0 <GameCore::Cache::Lua::ICalendar::lGetTurnYearForGame(lua_State*)+0x13a79d0>
    0x277043e: lea    rcx,[rip+0x799781]        # 2f09bc6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x76>
    0x2770445: xor    edx,edx
    0x2770447: xor    r8d,r8d
    0x277044a: mov    rdi,rbx
    0x277044d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2770452: lea    rdx,[rip+0x79976e]        # 2f09bc7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x77>
    0x2770459: mov    esi,0xfffffffe
    0x277045e: mov    rdi,rbx
    0x2770461: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2770466: mov    rsi,QWORD PTR [rip+0x139e6db]        # 3b0eb48 <GameCore::Cache::Lua::ICalendar::lGetTurnMonthForGame(lua_State*)+0x139e3b8>
    0x277046d: lea    rcx,[rip+0x799766]        # 2f09bda <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x8a>
    0x2770474: xor    edx,edx
    0x2770476: xor    r8d,r8d
    0x2770479: mov    rdi,rbx
    0x277047c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2770481: lea    rdx,[rip+0x799753]        # 2f09bdb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x8b>
    0x2770488: mov    esi,0xfffffffe
    0x277048d: mov    rdi,rbx
    0x2770490: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2770495: mov    esi,0x1
    0x277049a: mov    rdi,rbx
    0x277049d: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27704a2: xor    eax,eax
    0x27704a4: pop    rbx
    0x27704a5: ret
    */
    throw "TODO: reconstruct 0x27703b0";
}
// XP2 pending 0x27704b0
int32 GameCore::Cache::Lua::ICalendar::lMakeYearStr(lua_State * L) {
    /* XP2 assembly
    0x27704b0: push   rbp
    0x27704b1: push   r15
    0x27704b3: push   r14
    0x27704b5: push   r13
    0x27704b7: push   r12
    0x27704b9: push   rbx
    0x27704ba: sub    rsp,0x88
    0x27704c1: mov    rbx,rdi
    0x27704c4: mov    esi,0x1
    0x27704c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27704ce: mov    r14d,eax
    0x27704d1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27704d6: mov    rdi,rax
    0x27704d9: call   1f24240 <GameCore::Configuration::Game::Instance::GetCalendarType() const@plt>
    0x27704de: mov    esi,0x2
    0x27704e3: mov    rdi,rbx
    0x27704e6: mov    edx,eax
    0x27704e8: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27704ed: mov    r15d,eax
    0x27704f0: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27704f5: mov    rdi,rax
    0x27704f8: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x27704fd: mov    esi,0x3
    0x2770502: mov    rdi,rbx
    0x2770505: mov    edx,eax
    0x2770507: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x277050c: mov    r12d,eax
    0x277050f: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2770514: mov    rdi,rax
    0x2770517: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x277051c: mov    r13d,eax
    0x277051f: mov    rdi,rbx
    0x2770522: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2770527: cmp    eax,0x4
    0x277052a: jl     277054d
    0x277052c: mov    esi,0x4
    0x2770531: mov    rdi,rbx
    0x2770534: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2770539: test   eax,eax
    0x277053b: je     277054d
    0x277053d: mov    esi,0x4
    0x2770542: mov    rdi,rbx
    0x2770545: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277054a: mov    r13d,eax
    0x277054d: lea    rbp,[rsp+0x8]
    0x2770552: mov    rdi,rbp
    0x2770555: call   1eeb740 <Localization::String::String()@plt>
    0x277055a: xor    r9d,r9d
    0x277055d: mov    rdi,rbp
    0x2770560: mov    esi,r14d
    0x2770563: mov    edx,r15d
    0x2770566: mov    ecx,r12d
    0x2770569: mov    r8d,r13d
    0x277056c: call   1e705b0 <GameCore::Game::Calendar::MakeYearStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    0x2770571: lea    rdi,[rsp+0x8]
    0x2770576: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277057b: mov    rdi,rbx
    0x277057e: mov    rsi,rax
    0x2770581: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770586: lea    rdi,[rsp+0x8]
    0x277058b: call   1e2f960 <Localization::String::~String()@plt>
    0x2770590: mov    eax,0x1
    0x2770595: add    rsp,0x88
    0x277059c: pop    rbx
    0x277059d: pop    r12
    0x277059f: pop    r13
    0x27705a1: pop    r14
    0x27705a3: pop    r15
    0x27705a5: pop    rbp
    0x27705a6: ret
    0x27705a7: mov    rbx,rax
    0x27705aa: lea    rdi,[rsp+0x8]
    0x27705af: call   1e2f960 <Localization::String::~String()@plt>
    0x27705b4: mov    rdi,rbx
    0x27705b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27704b0";
}
// XP2 pending 0x27705c0
int32 GameCore::Cache::Lua::ICalendar::lMakeDateStr(lua_State * L) {
    /* XP2 assembly
    0x27705c0: push   rbp
    0x27705c1: push   r15
    0x27705c3: push   r14
    0x27705c5: push   r13
    0x27705c7: push   r12
    0x27705c9: push   rbx
    0x27705ca: sub    rsp,0x88
    0x27705d1: mov    rbx,rdi
    0x27705d4: mov    esi,0x1
    0x27705d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27705de: mov    r14d,eax
    0x27705e1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27705e6: mov    rdi,rax
    0x27705e9: call   1f24240 <GameCore::Configuration::Game::Instance::GetCalendarType() const@plt>
    0x27705ee: mov    esi,0x2
    0x27705f3: mov    rdi,rbx
    0x27705f6: mov    edx,eax
    0x27705f8: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27705fd: mov    r15d,eax
    0x2770600: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2770605: mov    rdi,rax
    0x2770608: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x277060d: mov    esi,0x3
    0x2770612: mov    rdi,rbx
    0x2770615: mov    edx,eax
    0x2770617: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x277061c: mov    r12d,eax
    0x277061f: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2770624: mov    rdi,rax
    0x2770627: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x277062c: mov    r13d,eax
    0x277062f: mov    rdi,rbx
    0x2770632: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2770637: cmp    eax,0x4
    0x277063a: jl     277065d
    0x277063c: mov    esi,0x4
    0x2770641: mov    rdi,rbx
    0x2770644: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2770649: test   eax,eax
    0x277064b: je     277065d
    0x277064d: mov    esi,0x4
    0x2770652: mov    rdi,rbx
    0x2770655: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277065a: mov    r13d,eax
    0x277065d: lea    rbp,[rsp+0x8]
    0x2770662: mov    rdi,rbp
    0x2770665: call   1eeb740 <Localization::String::String()@plt>
    0x277066a: xor    r9d,r9d
    0x277066d: mov    rdi,rbp
    0x2770670: mov    esi,r14d
    0x2770673: mov    edx,r15d
    0x2770676: mov    ecx,r12d
    0x2770679: mov    r8d,r13d
    0x277067c: call   1f53fa0 <GameCore::Game::Calendar::MakeDateStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    0x2770681: lea    rdi,[rsp+0x8]
    0x2770686: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277068b: mov    rdi,rbx
    0x277068e: mov    rsi,rax
    0x2770691: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2770696: lea    rdi,[rsp+0x8]
    0x277069b: call   1e2f960 <Localization::String::~String()@plt>
    0x27706a0: mov    eax,0x1
    0x27706a5: add    rsp,0x88
    0x27706ac: pop    rbx
    0x27706ad: pop    r12
    0x27706af: pop    r13
    0x27706b1: pop    r14
    0x27706b3: pop    r15
    0x27706b5: pop    rbp
    0x27706b6: ret
    0x27706b7: mov    rbx,rax
    0x27706ba: lea    rdi,[rsp+0x8]
    0x27706bf: call   1e2f960 <Localization::String::~String()@plt>
    0x27706c4: mov    rdi,rbx
    0x27706c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27705c0";
}
// XP2 pending 0x27706d0
int32 GameCore::Cache::Lua::ICalendar::lGetTurnYearForGame(lua_State * L) {
    /* XP2 assembly
    0x27706d0: push   rbp
    0x27706d1: push   r15
    0x27706d3: push   r14
    0x27706d5: push   r12
    0x27706d7: push   rbx
    0x27706d8: mov    rbx,rdi
    0x27706db: mov    esi,0x1
    0x27706e0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27706e5: mov    r14d,eax
    0x27706e8: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27706ed: mov    rdi,rax
    0x27706f0: call   1f24240 <GameCore::Configuration::Game::Instance::GetCalendarType() const@plt>
    0x27706f5: mov    esi,0x2
    0x27706fa: mov    rdi,rbx
    0x27706fd: mov    edx,eax
    0x27706ff: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2770704: mov    r15d,eax
    0x2770707: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x277070c: mov    rdi,rax
    0x277070f: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x2770714: mov    esi,0x3
    0x2770719: mov    rdi,rbx
    0x277071c: mov    edx,eax
    0x277071e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2770723: mov    r12d,eax
    0x2770726: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x277072b: mov    rdi,rax
    0x277072e: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x2770733: mov    ebp,eax
    0x2770735: mov    rdi,rbx
    0x2770738: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277073d: cmp    eax,0x4
    0x2770740: jl     2770762
    0x2770742: mov    esi,0x4
    0x2770747: mov    rdi,rbx
    0x277074a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277074f: test   eax,eax
    0x2770751: je     2770762
    0x2770753: mov    esi,0x4
    0x2770758: mov    rdi,rbx
    0x277075b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2770760: mov    ebp,eax
    0x2770762: mov    edi,r14d
    0x2770765: mov    esi,r15d
    0x2770768: mov    edx,r12d
    0x277076b: mov    ecx,ebp
    0x277076d: call   1efeda0 <GameCore::Game::Calendar::GetTurnYearForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    0x2770772: mov    rdi,rbx
    0x2770775: mov    esi,eax
    0x2770777: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277077c: mov    eax,0x1
    0x2770781: pop    rbx
    0x2770782: pop    r12
    0x2770784: pop    r14
    0x2770786: pop    r15
    0x2770788: pop    rbp
    0x2770789: ret
    */
    throw "TODO: reconstruct 0x27706d0";
}
// XP2 pending 0x2770790
int32 GameCore::Cache::Lua::ICalendar::lGetTurnMonthForGame(lua_State * L) {
    /* XP2 assembly
    0x2770790: push   rbp
    0x2770791: push   r15
    0x2770793: push   r14
    0x2770795: push   r12
    0x2770797: push   rbx
    0x2770798: mov    rbx,rdi
    0x277079b: mov    esi,0x1
    0x27707a0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27707a5: mov    r14d,eax
    0x27707a8: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27707ad: mov    rdi,rax
    0x27707b0: call   1f24240 <GameCore::Configuration::Game::Instance::GetCalendarType() const@plt>
    0x27707b5: mov    esi,0x2
    0x27707ba: mov    rdi,rbx
    0x27707bd: mov    edx,eax
    0x27707bf: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27707c4: mov    r15d,eax
    0x27707c7: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27707cc: mov    rdi,rax
    0x27707cf: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x27707d4: mov    esi,0x3
    0x27707d9: mov    rdi,rbx
    0x27707dc: mov    edx,eax
    0x27707de: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27707e3: mov    r12d,eax
    0x27707e6: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x27707eb: mov    rdi,rax
    0x27707ee: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x27707f3: mov    ebp,eax
    0x27707f5: mov    rdi,rbx
    0x27707f8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27707fd: cmp    eax,0x4
    0x2770800: jl     2770822
    0x2770802: mov    esi,0x4
    0x2770807: mov    rdi,rbx
    0x277080a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277080f: test   eax,eax
    0x2770811: je     2770822
    0x2770813: mov    esi,0x4
    0x2770818: mov    rdi,rbx
    0x277081b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2770820: mov    ebp,eax
    0x2770822: mov    edi,r14d
    0x2770825: mov    esi,r15d
    0x2770828: mov    edx,r12d
    0x277082b: mov    ecx,ebp
    0x277082d: call   1f66850 <GameCore::Game::Calendar::GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    0x2770832: mov    rdi,rbx
    0x2770835: mov    esi,eax
    0x2770837: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277083c: mov    eax,0x1
    0x2770841: pop    rbx
    0x2770842: pop    r12
    0x2770844: pop    r14
    0x2770846: pop    r15
    0x2770848: pop    rbp
    0x2770849: ret
    */
    throw "TODO: reconstruct 0x2770790";
}
#endif // XP2 scaffold
