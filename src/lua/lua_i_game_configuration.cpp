
#if 0 // XP2 scaffold
// GameCore::Lua::IGameConfiguration
// XP2 pending 0x2ce96e0
const char * GameCore::Lua::IGameConfiguration::GetInstanceName() {
    /* XP2 assembly
    0x2ce96e0: lea    rax,[rip+0x2998ca]        # 2f82fb1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6b1>
    0x2ce96e7: ret
    */
    throw "TODO: reconstruct 0x2ce96e0";
}
// XP2 pending 0x2cb7530
GameCore::Configuration::Game::Instance * GameCore::Lua::IGameConfiguration::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cb7530: push   rax
    0x2cb7531: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7536: mov    rdi,rax
    0x2cb7539: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb753e: pop    rcx
    0x2cb753f: ret
    */
    throw "TODO: reconstruct 0x2cb7530";
}
// XP2 pending 0x2cb7540
void GameCore::Lua::IGameConfiguration::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cb7540: push   rbx
    0x2cb7541: mov    rbx,rdi
    0x2cb7544: mov    rsi,QWORD PTR [rip+0xe4f8f5]        # 3b06e40 <GameCore::Lua::IGameConfiguration::lGetValue(lua_State*)+0xe4f830>
    0x2cb754b: lea    rdx,[rip+0x2ca146]        # 2f81698 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xed8>
    0x2cb7552: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7557: mov    rsi,QWORD PTR [rip+0xe69c4a]        # 3b211a8 <GameCore::Lua::IGameConfiguration::lGetStartTurn(lua_State*)+0xe69af8>
    0x2cb755e: lea    rdx,[rip+0x2c7f97]        # 2f7f4fc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x53c>
    0x2cb7565: mov    rdi,rbx
    0x2cb7568: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb756d: mov    rsi,QWORD PTR [rip+0xe504e4]        # 3b07a58 <GameCore::Lua::IGameConfiguration::lGetStartYear(lua_State*)+0xe50378>
    0x2cb7574: lea    rdx,[rip+0x2c7f8e]        # 2f7f509 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x549>
    0x2cb757b: mov    rdi,rbx
    0x2cb757e: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7583: mov    rsi,QWORD PTR [rip+0xe67cd6]        # 3b1f260 <GameCore::Lua::IGameConfiguration::lGetMaxTurns(lua_State*)+0xe67b50>
    0x2cb758a: lea    rdx,[rip+0x2c7f85]        # 2f7f516 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x556>
    0x2cb7591: mov    rdi,rbx
    0x2cb7594: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7599: mov    rsi,QWORD PTR [rip+0xe63bc8]        # 3b1b168 <GameCore::Lua::IGameConfiguration::lGetTurnTimerType(lua_State*)+0xe63a28>
    0x2cb75a0: lea    rdx,[rip+0x2c7f7b]        # 2f7f522 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x562>
    0x2cb75a7: mov    rdi,rbx
    0x2cb75aa: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb75af: mov    rsi,QWORD PTR [rip+0xe53b6a]        # 3b0b120 <GameCore::Lua::IGameConfiguration::lGetGameSpeedType(lua_State*)+0xe539b0>
    0x2cb75b6: lea    rdx,[rip+0x2c7f76]        # 2f7f533 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x573>
    0x2cb75bd: mov    rdi,rbx
    0x2cb75c0: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb75c5: mov    rsi,QWORD PTR [rip+0xe567cc]        # 3b0dd98 <GameCore::Lua::IGameConfiguration::lGetStartEra(lua_State*)+0xe565f8>
    0x2cb75cc: lea    rdx,[rip+0x2c7f71]        # 2f7f544 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x584>
    0x2cb75d3: mov    rdi,rbx
    0x2cb75d6: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb75db: mov    rsi,QWORD PTR [rip+0xe59bce]        # 3b111b0 <GameCore::Lua::IGameConfiguration::lIsAnyMultiplayer(lua_State*)+0xe599e0>
    0x2cb75e2: lea    rdx,[rip+0x2c7f67]        # 2f7f550 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x590>
    0x2cb75e9: mov    rdi,rbx
    0x2cb75ec: call   1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb75f1: mov    rsi,QWORD PTR [rip+0xe4f3c8]        # 3b069c0 <GameCore::Lua::IGameConfiguration::lIsNetworkMultiplayer(lua_State*)+0xe4f1c0>
    0x2cb75f8: lea    rdx,[rip+0x2c7f62]        # 2f7f561 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x5a1>
    0x2cb75ff: mov    rdi,rbx
    0x2cb7602: pop    rbx
    0x2cb7603: jmp    1f9b5e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb7540";
}
// XP2 pending 0x2cb7610
int32 GameCore::Lua::IGameConfiguration::lGetValue(lua_State * L) {
    /* XP2 assembly
    0x2cb7610: push   rbp
    0x2cb7611: push   r14
    0x2cb7613: push   rbx
    0x2cb7614: mov    rbx,rdi
    0x2cb7617: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb761c: mov    rdi,rax
    0x2cb761f: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7624: mov    r14,rax
    0x2cb7627: mov    esi,0x1
    0x2cb762c: mov    rdi,rbx
    0x2cb762f: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cb7634: mov    esi,0x1
    0x2cb7639: mov    rdi,rbx
    0x2cb763c: test   eax,eax
    0x2cb763e: je     2cb7647
    0x2cb7640: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb7645: jmp    2cb766c
    0x2cb7647: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2cb764c: xor    ebp,ebp
    0x2cb764e: test   eax,eax
    0x2cb7650: je     2cb76a9
    0x2cb7652: mov    esi,0x1
    0x2cb7657: mov    rdi,rbx
    0x2cb765a: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb765f: cmp    BYTE PTR [rax],0x0
    0x2cb7662: je     2cb76a9
    0x2cb7664: mov    rdi,rax
    0x2cb7667: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb766c: mov    ebp,eax
    0x2cb766e: mov    rdi,r14
    0x2cb7671: call   1f56080 <GameCore::Configuration::Game::Instance::GetGameValues() const@plt>
    0x2cb7676: mov    rcx,QWORD PTR [rax]
    0x2cb7679: mov    rdi,rax
    0x2cb767c: mov    esi,ebp
    0x2cb767e: call   QWORD PTR [rcx+0x60]
    0x2cb7681: mov    rbp,rax
    0x2cb7684: test   rbp,rbp
    0x2cb7687: je     2cb76a7
    0x2cb7689: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2cb768e: mov    rcx,QWORD PTR [rax]
    0x2cb7691: mov    rdi,rax
    0x2cb7694: mov    rsi,rbx
    0x2cb7697: mov    rdx,rbp
    0x2cb769a: call   QWORD PTR [rcx+0xa0]
    0x2cb76a0: mov    ebp,0x1
    0x2cb76a5: jmp    2cb76a9
    0x2cb76a7: xor    ebp,ebp
    0x2cb76a9: mov    eax,ebp
    0x2cb76ab: pop    rbx
    0x2cb76ac: pop    r14
    0x2cb76ae: pop    rbp
    0x2cb76af: ret
    */
    throw "TODO: reconstruct 0x2cb7610";
}
// XP2 pending 0x2cb76b0
int32 GameCore::Lua::IGameConfiguration::lGetStartTurn(lua_State * L) {
    /* XP2 assembly
    0x2cb76b0: push   rbx
    0x2cb76b1: mov    rbx,rdi
    0x2cb76b4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb76b9: mov    rdi,rax
    0x2cb76bc: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb76c1: mov    rdi,rax
    0x2cb76c4: call   1f7e670 <GameCore::Configuration::Game::Instance::GetStartTurn() const@plt>
    0x2cb76c9: mov    rdi,rbx
    0x2cb76cc: mov    esi,eax
    0x2cb76ce: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb76d3: mov    eax,0x1
    0x2cb76d8: pop    rbx
    0x2cb76d9: ret
    */
    throw "TODO: reconstruct 0x2cb76b0";
}
// XP2 pending 0x2cb76e0
int32 GameCore::Lua::IGameConfiguration::lGetStartYear(lua_State * L) {
    /* XP2 assembly
    0x2cb76e0: push   rbx
    0x2cb76e1: mov    rbx,rdi
    0x2cb76e4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb76e9: mov    rdi,rax
    0x2cb76ec: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb76f1: mov    rdi,rax
    0x2cb76f4: call   1f80960 <GameCore::Configuration::Game::Instance::GetStartYear() const@plt>
    0x2cb76f9: mov    rdi,rbx
    0x2cb76fc: mov    esi,eax
    0x2cb76fe: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7703: mov    eax,0x1
    0x2cb7708: pop    rbx
    0x2cb7709: ret
    */
    throw "TODO: reconstruct 0x2cb76e0";
}
// XP2 pending 0x2cb7710
int32 GameCore::Lua::IGameConfiguration::lGetMaxTurns(lua_State * L) {
    /* XP2 assembly
    0x2cb7710: push   rbx
    0x2cb7711: mov    rbx,rdi
    0x2cb7714: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7719: mov    rdi,rax
    0x2cb771c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7721: mov    rdi,rax
    0x2cb7724: call   1e94db0 <GameCore::Configuration::Game::Instance::GetMaxTurns() const@plt>
    0x2cb7729: mov    rdi,rbx
    0x2cb772c: mov    esi,eax
    0x2cb772e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7733: mov    eax,0x1
    0x2cb7738: pop    rbx
    0x2cb7739: ret
    */
    throw "TODO: reconstruct 0x2cb7710";
}
// XP2 pending 0x2cb7740
int32 GameCore::Lua::IGameConfiguration::lGetTurnTimerType(lua_State * L) {
    /* XP2 assembly
    0x2cb7740: push   rbx
    0x2cb7741: mov    rbx,rdi
    0x2cb7744: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7749: mov    rdi,rax
    0x2cb774c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7751: mov    rdi,rax
    0x2cb7754: call   1e28330 <GameCore::Configuration::Game::Instance::GetTurnTimerType() const@plt>
    0x2cb7759: mov    rdi,rbx
    0x2cb775c: mov    esi,eax
    0x2cb775e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7763: mov    eax,0x1
    0x2cb7768: pop    rbx
    0x2cb7769: ret
    */
    throw "TODO: reconstruct 0x2cb7740";
}
// XP2 pending 0x2cb7770
int32 GameCore::Lua::IGameConfiguration::lGetGameSpeedType(lua_State * L) {
    /* XP2 assembly
    0x2cb7770: push   rbx
    0x2cb7771: mov    rbx,rdi
    0x2cb7774: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7779: mov    rdi,rax
    0x2cb777c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7781: mov    rdi,rax
    0x2cb7784: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x2cb7789: mov    rdi,rbx
    0x2cb778c: mov    esi,eax
    0x2cb778e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7793: mov    eax,0x1
    0x2cb7798: pop    rbx
    0x2cb7799: ret
    */
    throw "TODO: reconstruct 0x2cb7770";
}
// XP2 pending 0x2cb77a0
int32 GameCore::Lua::IGameConfiguration::lGetStartEra(lua_State * L) {
    /* XP2 assembly
    0x2cb77a0: push   rbx
    0x2cb77a1: mov    rbx,rdi
    0x2cb77a4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb77a9: mov    rdi,rax
    0x2cb77ac: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb77b1: mov    rdi,rax
    0x2cb77b4: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x2cb77b9: mov    rdi,rbx
    0x2cb77bc: mov    esi,eax
    0x2cb77be: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb77c3: mov    eax,0x1
    0x2cb77c8: pop    rbx
    0x2cb77c9: ret
    */
    throw "TODO: reconstruct 0x2cb77a0";
}
// XP2 pending 0x2cb77d0
int32 GameCore::Lua::IGameConfiguration::lIsAnyMultiplayer(lua_State * L) {
    /* XP2 assembly
    0x2cb77d0: push   rbx
    0x2cb77d1: mov    rbx,rdi
    0x2cb77d4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb77d9: mov    rdi,rax
    0x2cb77dc: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb77e1: mov    rdi,rax
    0x2cb77e4: call   1f1e8d0 <GameCore::Configuration::Game::Instance::IsAnyMultiplayer() const@plt>
    0x2cb77e9: movzx  esi,al
    0x2cb77ec: mov    rdi,rbx
    0x2cb77ef: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb77f4: mov    eax,0x1
    0x2cb77f9: pop    rbx
    0x2cb77fa: ret
    */
    throw "TODO: reconstruct 0x2cb77d0";
}
// XP2 pending 0x2cb7800
int32 GameCore::Lua::IGameConfiguration::lIsNetworkMultiplayer(lua_State * L) {
    /* XP2 assembly
    0x2cb7800: push   rbx
    0x2cb7801: mov    rbx,rdi
    0x2cb7804: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7809: mov    rdi,rax
    0x2cb780c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7811: mov    rdi,rax
    0x2cb7814: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x2cb7819: movzx  esi,al
    0x2cb781c: mov    rdi,rbx
    0x2cb781f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb7824: mov    eax,0x1
    0x2cb7829: pop    rbx
    0x2cb782a: ret
    */
    throw "TODO: reconstruct 0x2cb7800";
}
// XP2 pending 0x2cb7830
int32 GameCore::Lua::IGameConfiguration::lIsHotseat(lua_State * L) {
    /* XP2 assembly
    0x2cb7830: push   rbx
    0x2cb7831: mov    rbx,rdi
    0x2cb7834: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7839: mov    rdi,rax
    0x2cb783c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7841: mov    rdi,rax
    0x2cb7844: call   1f4b900 <GameCore::Configuration::Game::Instance::IsHotseat() const@plt>
    0x2cb7849: movzx  esi,al
    0x2cb784c: mov    rdi,rbx
    0x2cb784f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb7854: mov    eax,0x1
    0x2cb7859: pop    rbx
    0x2cb785a: ret
    */
    throw "TODO: reconstruct 0x2cb7830";
}
// XP2 pending 0x2cb7860
int32 GameCore::Lua::IGameConfiguration::lIsLAN(lua_State * L) {
    /* XP2 assembly
    0x2cb7860: push   rbx
    0x2cb7861: mov    rbx,rdi
    0x2cb7864: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7869: mov    rdi,rax
    0x2cb786c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7871: mov    rdi,rax
    0x2cb7874: call   1e58040 <GameCore::Configuration::Game::Instance::IsLAN() const@plt>
    0x2cb7879: movzx  esi,al
    0x2cb787c: mov    rdi,rbx
    0x2cb787f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb7884: mov    eax,0x1
    0x2cb7889: pop    rbx
    0x2cb788a: ret
    */
    throw "TODO: reconstruct 0x2cb7860";
}
#endif // XP2 scaffold
