
#if 0 // XP2 scaffold
// GameCore::Lua::IGameClimate
// XP2 pending 0x2ce9dd0
const char * GameCore::Lua::IGameClimate::GetInstanceName() {
    /* XP2 assembly
    0x2ce9dd0: lea    rax,[rip+0x21eafa]        # 2f088d1 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0x141>
    0x2ce9dd7: ret
    */
    throw "TODO: reconstruct 0x2ce9dd0";
}
// XP2 pending 0x2cb5610
void GameCore::Lua::IGameClimate::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cb5610: push   rbx
    0x2cb5611: mov    rbx,rdi
    0x2cb5614: mov    rsi,QWORD PTR [rip+0xe532d5]        # 3b088f0 <GameCore::Lua::IGameClimate::lGetClimateChangeLevel(lua_State*)+0xe52e80>
    0x2cb561b: lea    rdx,[rip+0x2c99dc]        # 2f7effe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x3e>
    0x2cb5622: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5627: mov    rsi,QWORD PTR [rip+0xe6afaa]        # 3b205d8 <GameCore::Lua::IGameClimate::lGetClimateChangeFromRealism(lua_State*)+0xe6ab38>
    0x2cb562e: lea    rdx,[rip+0x2c99df]        # 2f7f014 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x54>
    0x2cb5635: mov    rdi,rbx
    0x2cb5638: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb563d: mov    rsi,QWORD PTR [rip+0xe5112c]        # 3b06770 <GameCore::Lua::IGameClimate::lGetClimateChangeFromTemperature(lua_State*)+0xe50ca0>
    0x2cb5644: lea    rdx,[rip+0x2c99e5]        # 2f7f030 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x70>
    0x2cb564b: mov    rdi,rbx
    0x2cb564e: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5653: mov    rsi,QWORD PTR [rip+0xe6b6ee]        # 3b20d48 <GameCore::Lua::IGameClimate::lGetClimateChangeForLastSeaLevelEvent(lua_State*)+0xe6b248>
    0x2cb565a: lea    rdx,[rip+0x2c99ef]        # 2f7f050 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x90>
    0x2cb5661: mov    rdi,rbx
    0x2cb5664: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5669: mov    rsi,QWORD PTR [rip+0xe57510]        # 3b0cb80 <GameCore::Lua::IGameClimate::lGetSeverityForLastSeaLevelEvent(lua_State*)+0xe57050>
    0x2cb5670: lea    rdx,[rip+0x2c99fe]        # 2f7f075 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0xb5>
    0x2cb5677: mov    rdi,rbx
    0x2cb567a: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb567f: mov    rsi,QWORD PTR [rip+0xe617ba]        # 3b16e40 <GameCore::Lua::IGameClimate::lGetTemperatureChange(lua_State*)+0xe612e0>
    0x2cb5686: lea    rdx,[rip+0x2c9a08]        # 2f7f095 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0xd5>
    0x2cb568d: mov    rdi,rbx
    0x2cb5690: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5695: mov    rsi,QWORD PTR [rip+0xe5408c]        # 3b09728 <GameCore::Lua::IGameClimate::lGetCurrentAverageTemperature(lua_State*)+0xe53b98>
    0x2cb569c: lea    rdx,[rip+0x2c9a07]        # 2f7f0aa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0xea>
    0x2cb56a3: mov    rdi,rbx
    0x2cb56a6: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb56ab: mov    rsi,QWORD PTR [rip+0xe60376]        # 3b15a28 <GameCore::Lua::IGameClimate::lGetTotalCO2Footprint(lua_State*)+0xe5fe48>
    0x2cb56b2: lea    rdx,[rip+0x2c9a0e]        # 2f7f0c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x107>
    0x2cb56b9: mov    rdi,rbx
    0x2cb56bc: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb56c1: mov    rsi,QWORD PTR [rip+0xe61ab0]        # 3b17178 <GameCore::Lua::IGameClimate::lGetPlayerCO2Footprint(lua_State*)+0xe61568>
    0x2cb56c8: lea    rdx,[rip+0x2c9a0d]        # 2f7f0dc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x11c>
    0x2cb56cf: mov    rdi,rbx
    0x2cb56d2: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb56d7: mov    rsi,QWORD PTR [rip+0xe5302a]        # 3b08708 <GameCore::Lua::IGameClimate::lGetCO2FootprintModifier(lua_State*)+0xe52a98>
    0x2cb56de: lea    rdx,[rip+0x2c9a0d]        # 2f7f0f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x132>
    0x2cb56e5: mov    rdi,rbx
    0x2cb56e8: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb56ed: mov    rsi,QWORD PTR [rip+0xe6455c]        # 3b19c50 <GameCore::Lua::IGameClimate::lGetDeforestationType(lua_State*)+0xe63fb0>
    0x2cb56f4: lea    rdx,[rip+0x2c9a0f]        # 2f7f10a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x14a>
    0x2cb56fb: mov    rdi,rbx
    0x2cb56fe: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5703: mov    rsi,QWORD PTR [rip+0xe5690e]        # 3b0c018 <GameCore::Lua::IGameClimate::lGetNextIceLossTurns(lua_State*)+0xe56348>
    0x2cb570a: lea    rdx,[rip+0x2c9a0e]        # 2f7f11f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x15f>
    0x2cb5711: mov    rdi,rbx
    0x2cb5714: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5719: mov    rsi,QWORD PTR [rip+0xe5d890]        # 3b12fb0 <GameCore::Lua::IGameClimate::lGetNextSeaLevelRiseTurns(lua_State*)+0xe5d2b0>
    0x2cb5720: lea    rdx,[rip+0x2c9a0c]        # 2f7f133 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x173>
    0x2cb5727: mov    rdi,rbx
    0x2cb572a: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb572f: mov    rsi,QWORD PTR [rip+0xe66e4a]        # 3b1c580 <GameCore::Lua::IGameClimate::lGetPlayerResourceConsumption(lua_State*)+0xe66850>
    0x2cb5736: lea    rdx,[rip+0x2c9a0f]        # 2f7f14c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x18c>
    0x2cb573d: mov    rdi,rbx
    0x2cb5740: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5745: mov    rsi,QWORD PTR [rip+0xe506bc]        # 3b05e08 <GameCore::Lua::IGameClimate::lGetPlayerRawResourceConsumption(lua_State*)+0xe50068>
    0x2cb574c: lea    rdx,[rip+0x2c9a16]        # 2f7f169 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x1a9>
    0x2cb5753: mov    rdi,rbx
    0x2cb5756: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb575b: mov    rsi,QWORD PTR [rip+0xe54646]        # 3b09da8 <GameCore::Lua::IGameClimate::lGetPlayerResourceCO2Footprint(lua_State*)+0xe53f98>
    0x2cb5762: lea    rdx,[rip+0x2c9a20]        # 2f7f189 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x1c9>
    0x2cb5769: mov    rdi,rbx
    0x2cb576c: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5771: mov    rsi,QWORD PTR [rip+0xe56558]        # 3b0bcd0 <GameCore::Lua::IGameClimate::lGetStormPercentChance(lua_State*)+0xe55e50>
    0x2cb5778: lea    rdx,[rip+0x2c9a28]        # 2f7f1a7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x1e7>
    0x2cb577f: mov    rdi,rbx
    0x2cb5782: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5787: mov    rsi,QWORD PTR [rip+0xe594ca]        # 3b0ec58 <GameCore::Lua::IGameClimate::lGetDroughtPercentChance(lua_State*)+0xe58d98>
    0x2cb578e: lea    rdx,[rip+0x2c9a28]        # 2f7f1bd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x1fd>
    0x2cb5795: mov    rdi,rbx
    0x2cb5798: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb579d: mov    rsi,QWORD PTR [rip+0xe55c04]        # 3b0b3a8 <GameCore::Lua::IGameClimate::lGetFloodPercentChance(lua_State*)+0xe554a8>
    0x2cb57a4: lea    rdx,[rip+0x2c9a2a]        # 2f7f1d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x215>
    0x2cb57ab: mov    rdi,rbx
    0x2cb57ae: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb57b3: mov    rsi,QWORD PTR [rip+0xe5ac06]        # 3b103c0 <GameCore::Lua::IGameClimate::lGetEruptionPercentChance(lua_State*)+0xe5a480>
    0x2cb57ba: lea    rdx,[rip+0x2c9a2a]        # 2f7f1eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x22b>
    0x2cb57c1: mov    rdi,rbx
    0x2cb57c4: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb57c9: mov    rsi,QWORD PTR [rip+0xe671f0]        # 3b1c9c0 <GameCore::Lua::IGameClimate::lGetFirePercentChance(lua_State*)+0xe66a40>
    0x2cb57d0: lea    rdx,[rip+0x2c9a2d]        # 2f7f204 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x244>
    0x2cb57d7: mov    rdi,rbx
    0x2cb57da: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb57df: mov    rsi,QWORD PTR [rip+0xe65b62]        # 3b1b348 <GameCore::Lua::IGameClimate::lGetStormClimateIncreasedChance(lua_State*)+0xe65388>
    0x2cb57e6: lea    rdx,[rip+0x2c9a2c]        # 2f7f219 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x259>
    0x2cb57ed: mov    rdi,rbx
    0x2cb57f0: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb57f5: mov    rsi,QWORD PTR [rip+0xe58964]        # 3b0e160 <GameCore::Lua::IGameClimate::lGetDroughtClimateIncreasedChance(lua_State*)+0xe58160>
    0x2cb57fc: lea    rdx,[rip+0x2c9a35]        # 2f7f238 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x278>
    0x2cb5803: mov    rdi,rbx
    0x2cb5806: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb580b: mov    rsi,QWORD PTR [rip+0xe65246]        # 3b1aa58 <GameCore::Lua::IGameClimate::lGetFloodClimateIncreasedChance(lua_State*)+0xe64a18>
    0x2cb5812: lea    rdx,[rip+0x2c9a40]        # 2f7f259 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x299>
    0x2cb5819: mov    rdi,rbx
    0x2cb581c: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5821: mov    rsi,QWORD PTR [rip+0xe5c598]        # 3b11dc0 <GameCore::Lua::IGameClimate::lGetEruptionClimateIncreasedChance(lua_State*)+0xe5bd40>
    0x2cb5828: lea    rdx,[rip+0x2c9a49]        # 2f7f278 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x2b8>
    0x2cb582f: mov    rdi,rbx
    0x2cb5832: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5837: mov    rsi,QWORD PTR [rip+0xe5dd82]        # 3b135c0 <GameCore::Lua::IGameClimate::lGetFireClimateIncreasedChance(lua_State*)+0xe5d500>
    0x2cb583e: lea    rdx,[rip+0x2c9a55]        # 2f7f29a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x2da>
    0x2cb5845: mov    rdi,rbx
    0x2cb5848: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb584d: mov    rsi,QWORD PTR [rip+0xe55c74]        # 3b0b4c8 <GameCore::Lua::IGameClimate::lGetTilesFlooded(lua_State*)+0xe553c8>
    0x2cb5854: lea    rdx,[rip+0x2c9a5d]        # 2f7f2b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x2f8>
    0x2cb585b: mov    rdi,rbx
    0x2cb585e: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5863: mov    rsi,QWORD PTR [rip+0xe67fae]        # 3b1d818 <GameCore::Lua::IGameClimate::lGetTilesSubmerged(lua_State*)+0xe676e8>
    0x2cb586a: lea    rdx,[rip+0x2c9a57]        # 2f7f2c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x308>
    0x2cb5871: mov    rdi,rbx
    0x2cb5874: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5879: mov    rsi,QWORD PTR [rip+0xe63f60]        # 3b197e0 <GameCore::Lua::IGameClimate::lGetNumActiveStorms(lua_State*)+0xe63680>
    0x2cb5880: lea    rdx,[rip+0x2c9a53]        # 2f7f2da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x31a>
    0x2cb5887: mov    rdi,rbx
    0x2cb588a: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb588f: mov    rsi,QWORD PTR [rip+0xe5919a]        # 3b0ea30 <GameCore::Lua::IGameClimate::lGetActiveStormByIndex(lua_State*)+0xe588a0>
    0x2cb5896: lea    rdx,[rip+0x2c9a50]        # 2f7f2ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x32d>
    0x2cb589d: mov    rdi,rbx
    0x2cb58a0: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb58a5: mov    rsi,QWORD PTR [rip+0xe5a51c]        # 3b0fdc8 <GameCore::Lua::IGameClimate::lGetActiveStormPlotsByIndex(lua_State*)+0xe59bd8>
    0x2cb58ac: lea    rdx,[rip+0x2c9a50]        # 2f7f303 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x343>
    0x2cb58b3: mov    rdi,rbx
    0x2cb58b6: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb58bb: mov    rsi,QWORD PTR [rip+0xe5c776]        # 3b12038 <GameCore::Lua::IGameClimate::lGetActiveStormAtPlot(lua_State*)+0xe5bd48>
    0x2cb58c2: lea    rdx,[rip+0x2c9a55]        # 2f7f31e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x35e>
    0x2cb58c9: mov    rdi,rbx
    0x2cb58cc: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb58d1: mov    rsi,QWORD PTR [rip+0xe59970]        # 3b0f248 <GameCore::Lua::IGameClimate::lGetActiveStormIDAtPlot(lua_State*)+0xe58ee8>
    0x2cb58d8: lea    rdx,[rip+0x2c9a54]        # 2f7f333 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x373>
    0x2cb58df: mov    rdi,rbx
    0x2cb58e2: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb58e7: mov    rsi,QWORD PTR [rip+0xe5b092]        # 3b10980 <GameCore::Lua::IGameClimate::lGetActiveStormTypeAtPlot(lua_State*)+0xe5a5a0>
    0x2cb58ee: lea    rdx,[rip+0x2c9a55]        # 2f7f34a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x38a>
    0x2cb58f5: mov    rdi,rbx
    0x2cb58f8: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb58fd: mov    rsi,QWORD PTR [rip+0xe50534]        # 3b05e38 <GameCore::Lua::IGameClimate::lGetStormByID(lua_State*)+0xe4f9f8>
    0x2cb5904: lea    rdx,[rip+0x2c9a58]        # 2f7f363 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x3a3>
    0x2cb590b: mov    rdi,rbx
    0x2cb590e: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5913: mov    rsi,QWORD PTR [rip+0xe56da6]        # 3b0c6c0 <GameCore::Lua::IGameClimate::lGetStormPlotsByID(lua_State*)+0xe56210>
    0x2cb591a: lea    rdx,[rip+0x2c9a4f]        # 2f7f370 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x3b0>
    0x2cb5921: mov    rdi,rbx
    0x2cb5924: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5929: mov    rsi,QWORD PTR [rip+0xe59128]        # 3b0ea58 <GameCore::Lua::IGameClimate::lGetNumActiveDroughts(lua_State*)+0xe58498>
    0x2cb5930: lea    rdx,[rip+0x2c9a4b]        # 2f7f382 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x3c2>
    0x2cb5937: mov    rdi,rbx
    0x2cb593a: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb593f: mov    rsi,QWORD PTR [rip+0xe693ba]        # 3b1ed00 <GameCore::Lua::IGameClimate::lGetActiveDroughtByIndex(lua_State*)+0xe68710>
    0x2cb5946: lea    rdx,[rip+0x2c9a4a]        # 2f7f397 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x3d7>
    0x2cb594d: mov    rdi,rbx
    0x2cb5950: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5955: mov    rsi,QWORD PTR [rip+0xe55154]        # 3b0aab0 <GameCore::Lua::IGameClimate::lGetActiveDroughtPlotsByIndex(lua_State*)+0xe54460>
    0x2cb595c: lea    rdx,[rip+0x2c9a4c]        # 2f7f3af <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x3ef>
    0x2cb5963: mov    rdi,rbx
    0x2cb5966: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb596b: mov    rsi,QWORD PTR [rip+0xe51b56]        # 3b074c8 <GameCore::Lua::IGameClimate::lGetActiveDroughtAtPlot(lua_State*)+0xe50d58>
    0x2cb5972: lea    rdx,[rip+0x2c9a53]        # 2f7f3cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x40c>
    0x2cb5979: mov    rdi,rbx
    0x2cb597c: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5981: mov    rsi,QWORD PTR [rip+0xe64700]        # 3b1a088 <GameCore::Lua::IGameClimate::lGetActiveDroughtIDAtPlot(lua_State*)+0xe638a8>
    0x2cb5988: lea    rdx,[rip+0x2c9a54]        # 2f7f3e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x423>
    0x2cb598f: mov    rdi,rbx
    0x2cb5992: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5997: mov    rsi,QWORD PTR [rip+0xe5da02]        # 3b133a0 <GameCore::Lua::IGameClimate::lGetActiveDroughtTypeAtPlot(lua_State*)+0xe5cb40>
    0x2cb599e: lea    rdx,[rip+0x2c9a57]        # 2f7f3fc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x43c>
    0x2cb59a5: mov    rdi,rbx
    0x2cb59a8: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb59ad: mov    rsi,QWORD PTR [rip+0xe5ff3c]        # 3b158f0 <GameCore::Lua::IGameClimate::lGetDroughtTurnsAtPlot(lua_State*)+0xe5f030>
    0x2cb59b4: lea    rdx,[rip+0x2c9a5c]        # 2f7f417 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x457>
    0x2cb59bb: mov    rdi,rbx
    0x2cb59be: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb59c3: mov    rsi,QWORD PTR [rip+0xe51eae]        # 3b07878 <GameCore::Lua::IGameClimate::lGetDroughtByID(lua_State*)+0xe50f38>
    0x2cb59ca: lea    rdx,[rip+0x2c9a5c]        # 2f7f42d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x46d>
    0x2cb59d1: mov    rdi,rbx
    0x2cb59d4: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb59d9: mov    rsi,QWORD PTR [rip+0xe59f38]        # 3b0f918 <GameCore::Lua::IGameClimate::lGetDroughtPlotsByID(lua_State*)+0xe58f68>
    0x2cb59e0: lea    rdx,[rip+0x2c9a55]        # 2f7f43c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x47c>
    0x2cb59e7: mov    rdi,rbx
    0x2cb59ea: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb59ef: mov    rsi,QWORD PTR [rip+0xe50f2a]        # 3b06920 <GameCore::Lua::IGameClimate::lIsStormRevealed(lua_State*)+0xe4fe60>
    0x2cb59f6: lea    rdx,[rip+0x2c9a53]        # 2f7f450 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x490>
    0x2cb59fd: mov    rdi,rbx
    0x2cb5a00: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5a05: mov    rsi,QWORD PTR [rip+0xe62424]        # 3b17e30 <GameCore::Lua::IGameClimate::lGetNumStorms(lua_State*)+0xe612b0>
    0x2cb5a0c: lea    rdx,[rip+0x2c9a4d]        # 2f7f460 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x4a0>
    0x2cb5a13: mov    rdi,rbx
    0x2cb5a16: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5a1b: mov    rsi,QWORD PTR [rip+0xe5f3ee]        # 3b14e10 <GameCore::Lua::IGameClimate::lGetLocationsForPossibleTriggerableEvents(lua_State*)+0xe5e260>
    0x2cb5a22: lea    rdx,[rip+0x2c9a44]        # 2f7f46d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x4ad>
    0x2cb5a29: mov    rdi,rbx
    0x2cb5a2c: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5a31: mov    rsi,QWORD PTR [rip+0xe63740]        # 3b19178 <GameCore::Lua::IGameClimate::lGetOneOffByID(lua_State*)+0xe624d8>
    0x2cb5a38: lea    rdx,[rip+0x2c9a57]        # 2f7f496 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x4d6>
    0x2cb5a3f: mov    rdi,rbx
    0x2cb5a42: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5a47: mov    rsi,QWORD PTR [rip+0xe5c442]        # 3b11e90 <GameCore::Lua::IGameClimate::lGetOneOffPlotsByID(lua_State*)+0xe5b180>
    0x2cb5a4e: lea    rdx,[rip+0x2c9a4f]        # 2f7f4a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x4e4>
    0x2cb5a55: mov    rdi,rbx
    0x2cb5a58: call   1ea3260 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb5a5d: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cb5a62: mov    rdi,rax
    0x2cb5a65: mov    rsi,rbx
    0x2cb5a68: pop    rbx
    0x2cb5a69: jmp    1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    */
    throw "TODO: reconstruct 0x2cb5610";
}
// XP2 pending 0x2cb5a70
int32 GameCore::Lua::IGameClimate::lGetClimateChangeLevel(lua_State * L) {
    /* XP2 assembly
    0x2cb5a70: push   rbx
    0x2cb5a71: mov    rbx,rdi
    0x2cb5a74: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5a79: mov    rdi,rax
    0x2cb5a7c: call   1e8b740 <GameCore::Game::Climate::ClimateDataModel::GetClimateChangeLevel() const@plt>
    0x2cb5a81: mov    rdi,rbx
    0x2cb5a84: mov    esi,eax
    0x2cb5a86: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5a8b: mov    eax,0x1
    0x2cb5a90: pop    rbx
    0x2cb5a91: ret
    */
    throw "TODO: reconstruct 0x2cb5a70";
}
// XP2 pending 0x2cb5aa0
int32 GameCore::Lua::IGameClimate::lGetClimateChangeFromRealism(lua_State * L) {
    /* XP2 assembly
    0x2cb5aa0: push   rbx
    0x2cb5aa1: mov    rbx,rdi
    0x2cb5aa4: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5aa9: mov    rdi,rax
    0x2cb5aac: call   1e5ef30 <GameCore::Game::Climate::ClimateDataModel::GetClimateChangeFromRealism() const@plt>
    0x2cb5ab1: mov    rdi,rbx
    0x2cb5ab4: mov    esi,eax
    0x2cb5ab6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5abb: mov    eax,0x1
    0x2cb5ac0: pop    rbx
    0x2cb5ac1: ret
    */
    throw "TODO: reconstruct 0x2cb5aa0";
}
// XP2 pending 0x2cb5ad0
int32 GameCore::Lua::IGameClimate::lGetClimateChangeFromTemperature(lua_State * L) {
    /* XP2 assembly
    0x2cb5ad0: push   rbx
    0x2cb5ad1: mov    rbx,rdi
    0x2cb5ad4: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5ad9: mov    rdi,rax
    0x2cb5adc: call   1e55070 <GameCore::Game::Climate::ClimateDataModel::GetClimateChangeFromTemperature() const@plt>
    0x2cb5ae1: mov    rdi,rbx
    0x2cb5ae4: mov    esi,eax
    0x2cb5ae6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5aeb: mov    eax,0x1
    0x2cb5af0: pop    rbx
    0x2cb5af1: ret
    */
    throw "TODO: reconstruct 0x2cb5ad0";
}
// XP2 pending 0x2cb5b00
int32 GameCore::Lua::IGameClimate::lGetClimateChangeForLastSeaLevelEvent(lua_State * L) {
    /* XP2 assembly
    0x2cb5b00: push   rbx
    0x2cb5b01: mov    rbx,rdi
    0x2cb5b04: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5b09: mov    rcx,QWORD PTR [rax]
    0x2cb5b0c: add    rax,QWORD PTR [rcx-0x20]
    0x2cb5b10: mov    rdi,rax
    0x2cb5b13: call   1f6bcd0 <GameCore::Game::Climate::SeaLevelModel::GetClimateChangeForLastSeaLevelEvent() const@plt>
    0x2cb5b18: mov    rdi,rbx
    0x2cb5b1b: mov    esi,eax
    0x2cb5b1d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5b22: mov    eax,0x1
    0x2cb5b27: pop    rbx
    0x2cb5b28: ret
    */
    throw "TODO: reconstruct 0x2cb5b00";
}
// XP2 pending 0x2cb5b30
int32 GameCore::Lua::IGameClimate::lGetSeverityForLastSeaLevelEvent(lua_State * L) {
    /* XP2 assembly
    0x2cb5b30: push   rbx
    0x2cb5b31: mov    rbx,rdi
    0x2cb5b34: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5b39: mov    rcx,QWORD PTR [rax]
    0x2cb5b3c: add    rax,QWORD PTR [rcx-0x20]
    0x2cb5b40: mov    rdi,rax
    0x2cb5b43: call   1f25e50 <GameCore::Game::Climate::SeaLevelModel::GetSeverityForLastSeaLevelEvent() const@plt>
    0x2cb5b48: mov    rdi,rbx
    0x2cb5b4b: mov    esi,eax
    0x2cb5b4d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5b52: mov    eax,0x1
    0x2cb5b57: pop    rbx
    0x2cb5b58: ret
    */
    throw "TODO: reconstruct 0x2cb5b30";
}
// XP2 pending 0x2cb5b60
int32 GameCore::Lua::IGameClimate::lGetTemperatureChange(lua_State * L) {
    /* XP2 assembly
    0x2cb5b60: push   rbx
    0x2cb5b61: mov    rbx,rdi
    0x2cb5b64: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5b69: mov    rcx,QWORD PTR [rax]
    0x2cb5b6c: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5b70: mov    rdi,rax
    0x2cb5b73: call   1e24c80 <GameCore::Game::Climate::AtmosphereModel::GetTemperatureChange() const@plt>
    0x2cb5b78: cvtss2sd xmm0,xmm0
    0x2cb5b7c: mov    rdi,rbx
    0x2cb5b7f: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cb5b84: mov    eax,0x1
    0x2cb5b89: pop    rbx
    0x2cb5b8a: ret
    */
    throw "TODO: reconstruct 0x2cb5b60";
}
// XP2 pending 0x2cb5b90
int32 GameCore::Lua::IGameClimate::lGetCurrentAverageTemperature(lua_State * L) {
    /* XP2 assembly
    0x2cb5b90: push   r14
    0x2cb5b92: push   rbx
    0x2cb5b93: push   rax
    0x2cb5b94: mov    rbx,rdi
    0x2cb5b97: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5b9c: mov    rcx,QWORD PTR [rax]
    0x2cb5b9f: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5ba3: mov    r14,rsp
    0x2cb5ba6: mov    rdi,r14
    0x2cb5ba9: mov    rsi,rax
    0x2cb5bac: call   1e594c0 <GameCore::Game::Climate::AtmosphereModel::GetCurrentAverageTemperature() const@plt>
    0x2cb5bb1: mov    rdi,r14
    0x2cb5bb4: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cb5bb9: cvtss2sd xmm0,xmm0
    0x2cb5bbd: mov    rdi,rbx
    0x2cb5bc0: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cb5bc5: mov    eax,0x1
    0x2cb5bca: add    rsp,0x8
    0x2cb5bce: pop    rbx
    0x2cb5bcf: pop    r14
    0x2cb5bd1: ret
    */
    throw "TODO: reconstruct 0x2cb5b90";
}
// XP2 pending 0x2cb5be0
int32 GameCore::Lua::IGameClimate::lGetTotalCO2Footprint(lua_State * L) {
    /* XP2 assembly
    0x2cb5be0: push   rbx
    0x2cb5be1: mov    rbx,rdi
    0x2cb5be4: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5be9: mov    rcx,QWORD PTR [rax]
    0x2cb5bec: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5bf0: mov    rdi,rax
    0x2cb5bf3: call   1ead3d0 <GameCore::Game::Climate::AtmosphereModel::GetTotalCO2Footprint() const@plt>
    0x2cb5bf8: mov    rdi,rbx
    0x2cb5bfb: mov    esi,eax
    0x2cb5bfd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5c02: mov    eax,0x1
    0x2cb5c07: pop    rbx
    0x2cb5c08: ret
    */
    throw "TODO: reconstruct 0x2cb5be0";
}
// XP2 pending 0x2cb5c10
int32 GameCore::Lua::IGameClimate::lGetPlayerCO2Footprint(lua_State * L) {
    /* XP2 assembly
    0x2cb5c10: push   rbp
    0x2cb5c11: push   r14
    0x2cb5c13: push   rbx
    0x2cb5c14: mov    r14,rdi
    0x2cb5c17: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5c1c: mov    rbx,rax
    0x2cb5c1f: mov    esi,0x3
    0x2cb5c24: mov    rdi,r14
    0x2cb5c27: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb5c2c: mov    ebp,eax
    0x2cb5c2e: mov    rax,QWORD PTR [rbx]
    0x2cb5c31: add    rbx,QWORD PTR [rax-0x28]
    0x2cb5c35: mov    esi,0x1
    0x2cb5c3a: mov    rdi,r14
    0x2cb5c3d: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cb5c42: movzx  edx,bpl
    0x2cb5c46: mov    rdi,rbx
    0x2cb5c49: mov    esi,eax
    0x2cb5c4b: call   1e734f0 <GameCore::Game::Climate::AtmosphereModel::GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const@plt>
    0x2cb5c50: mov    rdi,r14
    0x2cb5c53: mov    esi,eax
    0x2cb5c55: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5c5a: mov    eax,0x1
    0x2cb5c5f: pop    rbx
    0x2cb5c60: pop    r14
    0x2cb5c62: pop    rbp
    0x2cb5c63: ret
    */
    throw "TODO: reconstruct 0x2cb5c10";
}
// XP2 pending 0x2cb5c70
int32 GameCore::Lua::IGameClimate::lGetCO2FootprintModifier(lua_State * L) {
    /* XP2 assembly
    0x2cb5c70: push   rbx
    0x2cb5c71: mov    rbx,rdi
    0x2cb5c74: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5c79: mov    rcx,QWORD PTR [rax]
    0x2cb5c7c: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5c80: mov    rdi,rax
    0x2cb5c83: call   1f1dc00 <GameCore::Game::Climate::AtmosphereModel::GetCO2FootprintModifier() const@plt>
    0x2cb5c88: mov    rdi,rbx
    0x2cb5c8b: mov    esi,eax
    0x2cb5c8d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5c92: mov    eax,0x1
    0x2cb5c97: pop    rbx
    0x2cb5c98: ret
    */
    throw "TODO: reconstruct 0x2cb5c70";
}
// XP2 pending 0x2cb5ca0
int32 GameCore::Lua::IGameClimate::lGetDeforestationType(lua_State * L) {
    /* XP2 assembly
    0x2cb5ca0: push   rbx
    0x2cb5ca1: mov    rbx,rdi
    0x2cb5ca4: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5ca9: mov    rcx,QWORD PTR [rax]
    0x2cb5cac: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5cb0: mov    rdi,rax
    0x2cb5cb3: call   1e60900 <GameCore::Game::Climate::AtmosphereModel::GetDeforestationType() const@plt>
    0x2cb5cb8: mov    rdi,rbx
    0x2cb5cbb: mov    esi,eax
    0x2cb5cbd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5cc2: mov    eax,0x1
    0x2cb5cc7: pop    rbx
    0x2cb5cc8: ret
    */
    throw "TODO: reconstruct 0x2cb5ca0";
}
// XP2 pending 0x2cb5cd0
int32 GameCore::Lua::IGameClimate::lGetNextIceLossTurns(lua_State * L) {
    /* XP2 assembly
    0x2cb5cd0: push   rbx
    0x2cb5cd1: mov    rbx,rdi
    0x2cb5cd4: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5cd9: mov    rcx,QWORD PTR [rax]
    0x2cb5cdc: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5ce0: mov    rdi,rax
    0x2cb5ce3: call   1f4a9e0 <GameCore::Game::Climate::AtmosphereModel::GetNextIceLossTurns() const@plt>
    0x2cb5ce8: mov    rdi,rbx
    0x2cb5ceb: mov    esi,eax
    0x2cb5ced: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5cf2: mov    eax,0x1
    0x2cb5cf7: pop    rbx
    0x2cb5cf8: ret
    */
    throw "TODO: reconstruct 0x2cb5cd0";
}
// XP2 pending 0x2cb5d00
int32 GameCore::Lua::IGameClimate::lGetNextSeaLevelRiseTurns(lua_State * L) {
    /* XP2 assembly
    0x2cb5d00: push   rbx
    0x2cb5d01: mov    rbx,rdi
    0x2cb5d04: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5d09: mov    rcx,QWORD PTR [rax]
    0x2cb5d0c: add    rax,QWORD PTR [rcx-0x28]
    0x2cb5d10: mov    rdi,rax
    0x2cb5d13: call   1f6e3f0 <GameCore::Game::Climate::AtmosphereModel::GetNextSeaLevelRiseTurns() const@plt>
    0x2cb5d18: mov    rdi,rbx
    0x2cb5d1b: mov    esi,eax
    0x2cb5d1d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5d22: mov    eax,0x1
    0x2cb5d27: pop    rbx
    0x2cb5d28: ret
    */
    throw "TODO: reconstruct 0x2cb5d00";
}
// XP2 pending 0x2cb5d30
int32 GameCore::Lua::IGameClimate::lGetPlayerResourceConsumption(lua_State * L) {
    /* XP2 assembly
    0x2cb5d30: push   rbp
    0x2cb5d31: push   r15
    0x2cb5d33: push   r14
    0x2cb5d35: push   rbx
    0x2cb5d36: push   rax
    0x2cb5d37: mov    r14,rdi
    0x2cb5d3a: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5d3f: mov    rbx,rax
    0x2cb5d42: mov    esi,0x3
    0x2cb5d47: mov    rdi,r14
    0x2cb5d4a: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb5d4f: mov    r15d,eax
    0x2cb5d52: mov    rax,QWORD PTR [rbx]
    0x2cb5d55: add    rbx,QWORD PTR [rax-0x30]
    0x2cb5d59: mov    esi,0x1
    0x2cb5d5e: mov    rdi,r14
    0x2cb5d61: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cb5d66: mov    ebp,eax
    0x2cb5d68: mov    esi,0x2
    0x2cb5d6d: mov    rdi,r14
    0x2cb5d70: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cb5d75: movzx  ecx,r15b
    0x2cb5d79: mov    rdi,rbx
    0x2cb5d7c: mov    esi,ebp
    0x2cb5d7e: mov    edx,eax
    0x2cb5d80: call   1ecc190 <GameCore::Game::Climate::ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    0x2cb5d85: mov    rdi,r14
    0x2cb5d88: mov    esi,eax
    0x2cb5d8a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5d8f: mov    eax,0x1
    0x2cb5d94: add    rsp,0x8
    0x2cb5d98: pop    rbx
    0x2cb5d99: pop    r14
    0x2cb5d9b: pop    r15
    0x2cb5d9d: pop    rbp
    0x2cb5d9e: ret
    */
    throw "TODO: reconstruct 0x2cb5d30";
}
// XP2 pending 0x2cb5da0
int32 GameCore::Lua::IGameClimate::lGetPlayerRawResourceConsumption(lua_State * L) {
    /* XP2 assembly
    0x2cb5da0: push   rbp
    0x2cb5da1: push   r15
    0x2cb5da3: push   r14
    0x2cb5da5: push   rbx
    0x2cb5da6: push   rax
    0x2cb5da7: mov    r14,rdi
    0x2cb5daa: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5daf: mov    rbx,rax
    0x2cb5db2: mov    esi,0x3
    0x2cb5db7: mov    rdi,r14
    0x2cb5dba: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb5dbf: mov    r15d,eax
    0x2cb5dc2: mov    rax,QWORD PTR [rbx]
    0x2cb5dc5: add    rbx,QWORD PTR [rax-0x30]
    0x2cb5dc9: mov    esi,0x1
    0x2cb5dce: mov    rdi,r14
    0x2cb5dd1: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cb5dd6: mov    ebp,eax
    0x2cb5dd8: mov    esi,0x2
    0x2cb5ddd: mov    rdi,r14
    0x2cb5de0: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cb5de5: movzx  ecx,r15b
    0x2cb5de9: mov    rdi,rbx
    0x2cb5dec: mov    esi,ebp
    0x2cb5dee: mov    edx,eax
    0x2cb5df0: call   1e74b00 <GameCore::Game::Climate::ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    0x2cb5df5: mov    rdi,r14
    0x2cb5df8: mov    esi,eax
    0x2cb5dfa: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5dff: mov    eax,0x1
    0x2cb5e04: add    rsp,0x8
    0x2cb5e08: pop    rbx
    0x2cb5e09: pop    r14
    0x2cb5e0b: pop    r15
    0x2cb5e0d: pop    rbp
    0x2cb5e0e: ret
    */
    throw "TODO: reconstruct 0x2cb5da0";
}
// XP2 pending 0x2cb5e10
int32 GameCore::Lua::IGameClimate::lGetPlayerResourceCO2Footprint(lua_State * L) {
    /* XP2 assembly
    0x2cb5e10: push   rbp
    0x2cb5e11: push   r15
    0x2cb5e13: push   r14
    0x2cb5e15: push   rbx
    0x2cb5e16: push   rax
    0x2cb5e17: mov    r14,rdi
    0x2cb5e1a: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb5e1f: mov    rbx,rax
    0x2cb5e22: mov    esi,0x3
    0x2cb5e27: mov    rdi,r14
    0x2cb5e2a: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb5e2f: mov    r15d,eax
    0x2cb5e32: mov    rax,QWORD PTR [rbx]
    0x2cb5e35: add    rbx,QWORD PTR [rax-0x30]
    0x2cb5e39: mov    esi,0x1
    0x2cb5e3e: mov    rdi,r14
    0x2cb5e41: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cb5e46: mov    ebp,eax
    0x2cb5e48: mov    esi,0x2
    0x2cb5e4d: mov    rdi,r14
    0x2cb5e50: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cb5e55: movzx  ecx,r15b
    0x2cb5e59: mov    rdi,rbx
    0x2cb5e5c: mov    esi,ebp
    0x2cb5e5e: mov    edx,eax
    0x2cb5e60: call   1f700b0 <GameCore::Game::Climate::ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    0x2cb5e65: mov    rdi,r14
    0x2cb5e68: mov    esi,eax
    0x2cb5e6a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5e6f: mov    eax,0x1
    0x2cb5e74: add    rsp,0x8
    0x2cb5e78: pop    rbx
    0x2cb5e79: pop    r14
    0x2cb5e7b: pop    r15
    0x2cb5e7d: pop    rbp
    0x2cb5e7e: ret
    */
    throw "TODO: reconstruct 0x2cb5e10";
}
// XP2 pending 0x2cb5e80
int32 GameCore::Lua::IGameClimate::lGetStormPercentChance(lua_State * L) {
    /* XP2 assembly
    0x2cb5e80: push   r14
    0x2cb5e82: push   rbx
    0x2cb5e83: push   rax
    0x2cb5e84: mov    r14,rdi
    0x2cb5e87: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb5e8c: mov    rbx,rsp
    0x2cb5e8f: mov    rdi,rbx
    0x2cb5e92: mov    rsi,rax
    0x2cb5e95: call   1e032e0 <GameCore::Game::RandomEvents::GetStormPercentChance() const@plt>
    0x2cb5e9a: mov    rdi,rbx
    0x2cb5e9d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb5ea2: mov    rdi,r14
    0x2cb5ea5: mov    esi,eax
    0x2cb5ea7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5eac: mov    eax,0x1
    0x2cb5eb1: add    rsp,0x8
    0x2cb5eb5: pop    rbx
    0x2cb5eb6: pop    r14
    0x2cb5eb8: ret
    */
    throw "TODO: reconstruct 0x2cb5e80";
}
// XP2 pending 0x2cb5ec0
int32 GameCore::Lua::IGameClimate::lGetDroughtPercentChance(lua_State * L) {
    /* XP2 assembly
    0x2cb5ec0: push   r14
    0x2cb5ec2: push   rbx
    0x2cb5ec3: push   rax
    0x2cb5ec4: mov    r14,rdi
    0x2cb5ec7: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb5ecc: mov    rbx,rsp
    0x2cb5ecf: mov    rdi,rbx
    0x2cb5ed2: mov    rsi,rax
    0x2cb5ed5: call   1ed6b90 <GameCore::Game::RandomEvents::GetDroughtPercentChance() const@plt>
    0x2cb5eda: mov    rdi,rbx
    0x2cb5edd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb5ee2: mov    rdi,r14
    0x2cb5ee5: mov    esi,eax
    0x2cb5ee7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5eec: mov    eax,0x1
    0x2cb5ef1: add    rsp,0x8
    0x2cb5ef5: pop    rbx
    0x2cb5ef6: pop    r14
    0x2cb5ef8: ret
    */
    throw "TODO: reconstruct 0x2cb5ec0";
}
// XP2 pending 0x2cb5f00
int32 GameCore::Lua::IGameClimate::lGetFloodPercentChance(lua_State * L) {
    /* XP2 assembly
    0x2cb5f00: push   r14
    0x2cb5f02: push   rbx
    0x2cb5f03: push   rax
    0x2cb5f04: mov    r14,rdi
    0x2cb5f07: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb5f0c: mov    rbx,rsp
    0x2cb5f0f: mov    rdi,rbx
    0x2cb5f12: mov    rsi,rax
    0x2cb5f15: call   1e98740 <GameCore::Game::RandomEvents::GetFloodPercentChance() const@plt>
    0x2cb5f1a: mov    rdi,rbx
    0x2cb5f1d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb5f22: mov    rdi,r14
    0x2cb5f25: mov    esi,eax
    0x2cb5f27: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5f2c: mov    eax,0x1
    0x2cb5f31: add    rsp,0x8
    0x2cb5f35: pop    rbx
    0x2cb5f36: pop    r14
    0x2cb5f38: ret
    */
    throw "TODO: reconstruct 0x2cb5f00";
}
// XP2 pending 0x2cb5f40
int32 GameCore::Lua::IGameClimate::lGetEruptionPercentChance(lua_State * L) {
    /* XP2 assembly
    0x2cb5f40: push   r14
    0x2cb5f42: push   rbx
    0x2cb5f43: push   rax
    0x2cb5f44: mov    r14,rdi
    0x2cb5f47: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb5f4c: mov    rbx,rsp
    0x2cb5f4f: mov    rdi,rbx
    0x2cb5f52: mov    rsi,rax
    0x2cb5f55: call   1e25ff0 <GameCore::Game::RandomEvents::GetEruptionPercentChance() const@plt>
    0x2cb5f5a: mov    rdi,rbx
    0x2cb5f5d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb5f62: mov    rdi,r14
    0x2cb5f65: mov    esi,eax
    0x2cb5f67: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5f6c: mov    eax,0x1
    0x2cb5f71: add    rsp,0x8
    0x2cb5f75: pop    rbx
    0x2cb5f76: pop    r14
    0x2cb5f78: ret
    */
    throw "TODO: reconstruct 0x2cb5f40";
}
// XP2 pending 0x2cb5f80
int32 GameCore::Lua::IGameClimate::lGetFirePercentChance(lua_State * L) {
    /* XP2 assembly
    0x2cb5f80: push   r14
    0x2cb5f82: push   rbx
    0x2cb5f83: push   rax
    0x2cb5f84: mov    r14,rdi
    0x2cb5f87: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb5f8c: mov    rbx,rsp
    0x2cb5f8f: mov    rdi,rbx
    0x2cb5f92: mov    rsi,rax
    0x2cb5f95: call   1e839f0 <GameCore::Game::RandomEvents::GetFirePercentChance() const@plt>
    0x2cb5f9a: mov    rdi,rbx
    0x2cb5f9d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb5fa2: mov    rdi,r14
    0x2cb5fa5: mov    esi,eax
    0x2cb5fa7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5fac: mov    eax,0x1
    0x2cb5fb1: add    rsp,0x8
    0x2cb5fb5: pop    rbx
    0x2cb5fb6: pop    r14
    0x2cb5fb8: ret
    */
    throw "TODO: reconstruct 0x2cb5f80";
}
// XP2 pending 0x2cb5fc0
int32 GameCore::Lua::IGameClimate::lGetStormClimateIncreasedChance(lua_State * L) {
    /* XP2 assembly
    0x2cb5fc0: push   r14
    0x2cb5fc2: push   rbx
    0x2cb5fc3: push   rax
    0x2cb5fc4: mov    r14,rdi
    0x2cb5fc7: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb5fcc: mov    rbx,rsp
    0x2cb5fcf: mov    rdi,rbx
    0x2cb5fd2: mov    rsi,rax
    0x2cb5fd5: call   1e9c6b0 <GameCore::Game::RandomEvents::GetStormClimateIncreasedChance() const@plt>
    0x2cb5fda: mov    rdi,rbx
    0x2cb5fdd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb5fe2: mov    rdi,r14
    0x2cb5fe5: mov    esi,eax
    0x2cb5fe7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb5fec: mov    eax,0x1
    0x2cb5ff1: add    rsp,0x8
    0x2cb5ff5: pop    rbx
    0x2cb5ff6: pop    r14
    0x2cb5ff8: ret
    */
    throw "TODO: reconstruct 0x2cb5fc0";
}
// XP2 pending 0x2cb6000
int32 GameCore::Lua::IGameClimate::lGetDroughtClimateIncreasedChance(lua_State * L) {
    /* XP2 assembly
    0x2cb6000: push   r14
    0x2cb6002: push   rbx
    0x2cb6003: push   rax
    0x2cb6004: mov    r14,rdi
    0x2cb6007: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb600c: mov    rbx,rsp
    0x2cb600f: mov    rdi,rbx
    0x2cb6012: mov    rsi,rax
    0x2cb6015: call   1f11290 <GameCore::Game::RandomEvents::GetDroughtClimateIncreasedChance() const@plt>
    0x2cb601a: mov    rdi,rbx
    0x2cb601d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb6022: mov    rdi,r14
    0x2cb6025: mov    esi,eax
    0x2cb6027: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb602c: mov    eax,0x1
    0x2cb6031: add    rsp,0x8
    0x2cb6035: pop    rbx
    0x2cb6036: pop    r14
    0x2cb6038: ret
    */
    throw "TODO: reconstruct 0x2cb6000";
}
// XP2 pending 0x2cb6040
int32 GameCore::Lua::IGameClimate::lGetFloodClimateIncreasedChance(lua_State * L) {
    /* XP2 assembly
    0x2cb6040: push   r14
    0x2cb6042: push   rbx
    0x2cb6043: push   rax
    0x2cb6044: mov    r14,rdi
    0x2cb6047: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb604c: mov    rbx,rsp
    0x2cb604f: mov    rdi,rbx
    0x2cb6052: mov    rsi,rax
    0x2cb6055: call   1e0da30 <GameCore::Game::RandomEvents::GetFloodClimateIncreasedChance() const@plt>
    0x2cb605a: mov    rdi,rbx
    0x2cb605d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb6062: mov    rdi,r14
    0x2cb6065: mov    esi,eax
    0x2cb6067: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb606c: mov    eax,0x1
    0x2cb6071: add    rsp,0x8
    0x2cb6075: pop    rbx
    0x2cb6076: pop    r14
    0x2cb6078: ret
    */
    throw "TODO: reconstruct 0x2cb6040";
}
// XP2 pending 0x2cb6080
int32 GameCore::Lua::IGameClimate::lGetEruptionClimateIncreasedChance(lua_State * L) {
    /* XP2 assembly
    0x2cb6080: push   r14
    0x2cb6082: push   rbx
    0x2cb6083: push   rax
    0x2cb6084: mov    r14,rdi
    0x2cb6087: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb608c: mov    rbx,rsp
    0x2cb608f: mov    rdi,rbx
    0x2cb6092: mov    rsi,rax
    0x2cb6095: call   1f22400 <GameCore::Game::RandomEvents::GetEruptionClimateIncreasedChance() const@plt>
    0x2cb609a: mov    rdi,rbx
    0x2cb609d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb60a2: mov    rdi,r14
    0x2cb60a5: mov    esi,eax
    0x2cb60a7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb60ac: mov    eax,0x1
    0x2cb60b1: add    rsp,0x8
    0x2cb60b5: pop    rbx
    0x2cb60b6: pop    r14
    0x2cb60b8: ret
    */
    throw "TODO: reconstruct 0x2cb6080";
}
// XP2 pending 0x2cb60c0
int32 GameCore::Lua::IGameClimate::lGetFireClimateIncreasedChance(lua_State * L) {
    /* XP2 assembly
    0x2cb60c0: push   r14
    0x2cb60c2: push   rbx
    0x2cb60c3: push   rax
    0x2cb60c4: mov    r14,rdi
    0x2cb60c7: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb60cc: mov    rbx,rsp
    0x2cb60cf: mov    rdi,rbx
    0x2cb60d2: mov    rsi,rax
    0x2cb60d5: call   1f66a30 <GameCore::Game::RandomEvents::GetFireClimateIncreasedChance() const@plt>
    0x2cb60da: mov    rdi,rbx
    0x2cb60dd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2cb60e2: mov    rdi,r14
    0x2cb60e5: mov    esi,eax
    0x2cb60e7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb60ec: mov    eax,0x1
    0x2cb60f1: add    rsp,0x8
    0x2cb60f5: pop    rbx
    0x2cb60f6: pop    r14
    0x2cb60f8: ret
    */
    throw "TODO: reconstruct 0x2cb60c0";
}
// XP2 pending 0x2cb6100
int32 GameCore::Lua::IGameClimate::lGetTilesFlooded(lua_State * L) {
    /* XP2 assembly
    0x2cb6100: push   rbx
    0x2cb6101: mov    rbx,rdi
    0x2cb6104: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6109: mov    rcx,QWORD PTR [rax]
    0x2cb610c: add    rax,QWORD PTR [rcx-0x20]
    0x2cb6110: mov    rdi,rax
    0x2cb6113: call   1f9f4f0 <GameCore::Game::Climate::SeaLevelModel::GetTilesFlooded() const@plt>
    0x2cb6118: mov    rdi,rbx
    0x2cb611b: mov    esi,eax
    0x2cb611d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6122: mov    eax,0x1
    0x2cb6127: pop    rbx
    0x2cb6128: ret
    */
    throw "TODO: reconstruct 0x2cb6100";
}
// XP2 pending 0x2cb6130
int32 GameCore::Lua::IGameClimate::lGetTilesSubmerged(lua_State * L) {
    /* XP2 assembly
    0x2cb6130: push   rbx
    0x2cb6131: mov    rbx,rdi
    0x2cb6134: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6139: mov    rcx,QWORD PTR [rax]
    0x2cb613c: add    rax,QWORD PTR [rcx-0x20]
    0x2cb6140: mov    rdi,rax
    0x2cb6143: call   1f72730 <GameCore::Game::Climate::SeaLevelModel::GetTilesSubmerged() const@plt>
    0x2cb6148: mov    rdi,rbx
    0x2cb614b: mov    esi,eax
    0x2cb614d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6152: mov    eax,0x1
    0x2cb6157: pop    rbx
    0x2cb6158: ret
    */
    throw "TODO: reconstruct 0x2cb6130";
}
// XP2 pending 0x2cb6160
int32 GameCore::Lua::IGameClimate::lGetNumActiveStorms(lua_State * L) {
    /* XP2 assembly
    0x2cb6160: push   rbx
    0x2cb6161: mov    rbx,rdi
    0x2cb6164: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6169: mov    rcx,QWORD PTR [rax]
    0x2cb616c: add    rax,QWORD PTR [rcx-0x38]
    0x2cb6170: mov    rdi,rax
    0x2cb6173: call   1fb6c60 <GameCore::Game::Climate::StormModel::GetNumActiveStorms() const@plt>
    0x2cb6178: mov    rdi,rbx
    0x2cb617b: mov    esi,eax
    0x2cb617d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6182: mov    eax,0x1
    0x2cb6187: pop    rbx
    0x2cb6188: ret
    */
    throw "TODO: reconstruct 0x2cb6160";
}
// XP2 pending 0x2cb6190
int32 GameCore::Lua::IGameClimate::lGetActiveStormByIndex(lua_State * L) {
    /* XP2 assembly
    0x2cb6190: push   rbp
    0x2cb6191: push   r14
    0x2cb6193: push   rbx
    0x2cb6194: mov    rbx,rdi
    0x2cb6197: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb619c: mov    rbp,rax
    0x2cb619f: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb61a3: add    rbp,QWORD PTR [rax-0x38]
    0x2cb61a7: mov    r14d,0x1
    0x2cb61ad: mov    esi,0x1
    0x2cb61b2: mov    rdi,rbx
    0x2cb61b5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb61ba: mov    rdi,rbp
    0x2cb61bd: mov    esi,eax
    0x2cb61bf: call   1f59570 <GameCore::Game::Climate::StormModel::GetActiveStormByIndex(int) const@plt>
    0x2cb61c4: test   rax,rax
    0x2cb61c7: je     2cb61d6
    0x2cb61c9: mov    rdi,rbx
    0x2cb61cc: mov    rsi,rax
    0x2cb61cf: call   2cb6e60 <GameCore::Lua::PushStorm(lua_State*, GameCore::Game::Climate::Storm const*)>
    0x2cb61d4: jmp    2cb61d9
    0x2cb61d6: xor    r14d,r14d
    0x2cb61d9: mov    eax,r14d
    0x2cb61dc: pop    rbx
    0x2cb61dd: pop    r14
    0x2cb61df: pop    rbp
    0x2cb61e0: ret
    */
    throw "TODO: reconstruct 0x2cb6190";
}
// XP2 pending 0x2cb61f0
int32 GameCore::Lua::IGameClimate::lGetActiveStormPlotsByIndex(lua_State * L) {
    /* XP2 assembly
    0x2cb61f0: push   rbp
    0x2cb61f1: push   r15
    0x2cb61f3: push   r14
    0x2cb61f5: push   rbx
    0x2cb61f6: sub    rsp,0x28
    0x2cb61fa: mov    r14,rdi
    0x2cb61fd: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6202: mov    rbx,rax
    0x2cb6205: mov    rax,QWORD PTR [rbx]
    0x2cb6208: mov    rbp,QWORD PTR [rax-0x38]
    0x2cb620c: add    rbp,rbx
    0x2cb620f: mov    esi,0x1
    0x2cb6214: mov    rdi,r14
    0x2cb6217: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb621c: mov    rdi,rbp
    0x2cb621f: mov    esi,eax
    0x2cb6221: call   1f59570 <GameCore::Game::Climate::StormModel::GetActiveStormByIndex(int) const@plt>
    0x2cb6226: mov    rbp,rax
    0x2cb6229: test   rbp,rbp
    0x2cb622c: je     2cb62c6
    0x2cb6232: lea    r15,[rsp+0x8]
    0x2cb6237: mov    rdi,r15
    0x2cb623a: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cb623f: mov    rax,QWORD PTR [rbx]
    0x2cb6242: add    rbx,QWORD PTR [rax-0x38]
    0x2cb6246: mov    rdi,rbx
    0x2cb6249: mov    rsi,rbp
    0x2cb624c: mov    rdx,r15
    0x2cb624f: call   1ea20d0 <GameCore::Game::Climate::StormModel::GetStormPlots(GameCore::Game::Climate::Storm const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2cb6254: lea    rdi,[rsp+0x8]
    0x2cb6259: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cb625e: xor    edx,edx
    0x2cb6260: mov    rdi,r14
    0x2cb6263: mov    esi,eax
    0x2cb6265: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb626a: lea    rbp,[rsp+0x8]
    0x2cb626f: mov    rdi,rbp
    0x2cb6272: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cb6277: mov    rbx,rax
    0x2cb627a: mov    rdi,rbp
    0x2cb627d: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cb6282: mov    r15,rax
    0x2cb6285: cmp    rbx,r15
    0x2cb6288: je     2cb62b5
    0x2cb628a: mov    ebp,0x1
    0x2cb628f: nop
    0x2cb6290: mov    esi,DWORD PTR [rbx]
    0x2cb6292: mov    rdi,r14
    0x2cb6295: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb629a: mov    esi,0xfffffffe
    0x2cb629f: mov    rdi,r14
    0x2cb62a2: mov    edx,ebp
    0x2cb62a4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb62a9: add    ebp,0x1
    0x2cb62ac: add    rbx,0x4
    0x2cb62b0: cmp    r15,rbx
    0x2cb62b3: jne    2cb6290
    0x2cb62b5: lea    rdi,[rsp+0x8]
    0x2cb62ba: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb62bf: mov    eax,0x1
    0x2cb62c4: jmp    2cb62c8
    0x2cb62c6: xor    eax,eax
    0x2cb62c8: add    rsp,0x28
    0x2cb62cc: pop    rbx
    0x2cb62cd: pop    r14
    0x2cb62cf: pop    r15
    0x2cb62d1: pop    rbp
    0x2cb62d2: ret
    0x2cb62d3: jmp    2cb62d5
    0x2cb62d5: mov    rbx,rax
    0x2cb62d8: lea    rdi,[rsp+0x8]
    0x2cb62dd: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb62e2: mov    rdi,rbx
    0x2cb62e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb61f0";
}
// XP2 pending 0x2cb62f0
int32 GameCore::Lua::IGameClimate::lGetActiveStormAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb62f0: push   r15
    0x2cb62f2: push   r14
    0x2cb62f4: push   rbx
    0x2cb62f5: sub    rsp,0x10
    0x2cb62f9: mov    r15,rdi
    0x2cb62fc: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6301: mov    rbx,rax
    0x2cb6304: xor    r14d,r14d
    0x2cb6307: lea    rsi,[rsp+0xc]
    0x2cb630c: mov    edx,0x1
    0x2cb6311: xor    ecx,ecx
    0x2cb6313: xor    r8d,r8d
    0x2cb6316: mov    rdi,r15
    0x2cb6319: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb631e: test   al,al
    0x2cb6320: je     2cb634b
    0x2cb6322: mov    rax,QWORD PTR [rbx]
    0x2cb6325: add    rbx,QWORD PTR [rax-0x38]
    0x2cb6329: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb632d: mov    rdi,rbx
    0x2cb6330: call   1ea64c0 <GameCore::Game::Climate::StormModel::GetActiveStormAtPlot(int) const@plt>
    0x2cb6335: test   rax,rax
    0x2cb6338: je     2cb634b
    0x2cb633a: mov    rdi,r15
    0x2cb633d: mov    rsi,rax
    0x2cb6340: call   2cb6e60 <GameCore::Lua::PushStorm(lua_State*, GameCore::Game::Climate::Storm const*)>
    0x2cb6345: mov    r14d,0x1
    0x2cb634b: mov    eax,r14d
    0x2cb634e: add    rsp,0x10
    0x2cb6352: pop    rbx
    0x2cb6353: pop    r14
    0x2cb6355: pop    r15
    0x2cb6357: ret
    */
    throw "TODO: reconstruct 0x2cb62f0";
}
// XP2 pending 0x2cb6360
int32 GameCore::Lua::IGameClimate::lGetActiveStormIDAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb6360: push   r15
    0x2cb6362: push   r14
    0x2cb6364: push   rbx
    0x2cb6365: sub    rsp,0x10
    0x2cb6369: mov    r14,rdi
    0x2cb636c: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6371: mov    rbx,rax
    0x2cb6374: lea    rsi,[rsp+0x4]
    0x2cb6379: mov    edx,0x1
    0x2cb637e: xor    ecx,ecx
    0x2cb6380: xor    r8d,r8d
    0x2cb6383: mov    rdi,r14
    0x2cb6386: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb638b: test   al,al
    0x2cb638d: je     2cb63be
    0x2cb638f: mov    rax,QWORD PTR [rbx]
    0x2cb6392: add    rbx,QWORD PTR [rax-0x38]
    0x2cb6396: mov    edx,DWORD PTR [rsp+0x4]
    0x2cb639a: lea    r15,[rsp+0x8]
    0x2cb639f: mov    rdi,r15
    0x2cb63a2: mov    rsi,rbx
    0x2cb63a5: call   1f16fa0 <GameCore::Game::Climate::StormModel::GetActiveStormIDAtPlot(int) const@plt>
    0x2cb63aa: mov    rdi,r15
    0x2cb63ad: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cb63b2: mov    rdi,r14
    0x2cb63b5: mov    esi,eax
    0x2cb63b7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb63bc: jmp    2cb63c6
    0x2cb63be: mov    rdi,r14
    0x2cb63c1: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2cb63c6: mov    eax,0x1
    0x2cb63cb: add    rsp,0x10
    0x2cb63cf: pop    rbx
    0x2cb63d0: pop    r14
    0x2cb63d2: pop    r15
    0x2cb63d4: ret
    */
    throw "TODO: reconstruct 0x2cb6360";
}
// XP2 pending 0x2cb63e0
int32 GameCore::Lua::IGameClimate::lGetActiveStormTypeAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb63e0: push   r14
    0x2cb63e2: push   rbx
    0x2cb63e3: push   rax
    0x2cb63e4: mov    rbx,rdi
    0x2cb63e7: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb63ec: mov    r14,rax
    0x2cb63ef: lea    rsi,[rsp+0x4]
    0x2cb63f4: mov    edx,0x1
    0x2cb63f9: xor    ecx,ecx
    0x2cb63fb: xor    r8d,r8d
    0x2cb63fe: mov    rdi,rbx
    0x2cb6401: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb6406: test   al,al
    0x2cb6408: je     2cb6424
    0x2cb640a: mov    rax,QWORD PTR [r14]
    0x2cb640d: add    r14,QWORD PTR [rax-0x38]
    0x2cb6411: mov    esi,DWORD PTR [rsp+0x4]
    0x2cb6415: mov    rdi,r14
    0x2cb6418: call   1ee8e80 <GameCore::Game::Climate::StormModel::GetActiveStormTypeAtPlot(int) const@plt>
    0x2cb641d: mov    rdi,rbx
    0x2cb6420: mov    esi,eax
    0x2cb6422: jmp    2cb642c
    0x2cb6424: mov    esi,0xffffffff
    0x2cb6429: mov    rdi,rbx
    0x2cb642c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6431: mov    eax,0x1
    0x2cb6436: add    rsp,0x8
    0x2cb643a: pop    rbx
    0x2cb643b: pop    r14
    0x2cb643d: ret
    */
    throw "TODO: reconstruct 0x2cb63e0";
}
// XP2 pending 0x2cb6440
int32 GameCore::Lua::IGameClimate::lGetStormByID(lua_State * L) {
    /* XP2 assembly
    0x2cb6440: push   rbp
    0x2cb6441: push   r15
    0x2cb6443: push   r14
    0x2cb6445: push   rbx
    0x2cb6446: push   rax
    0x2cb6447: mov    rbx,rdi
    0x2cb644a: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb644f: mov    rbp,rax
    0x2cb6452: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb6456: add    rbp,QWORD PTR [rax-0x38]
    0x2cb645a: mov    r14d,0x1
    0x2cb6460: mov    esi,0x1
    0x2cb6465: mov    rdi,rbx
    0x2cb6468: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb646d: mov    r15,rsp
    0x2cb6470: mov    rdi,r15
    0x2cb6473: mov    esi,eax
    0x2cb6475: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x2cb647a: mov    rdi,rbp
    0x2cb647d: mov    rsi,r15
    0x2cb6480: call   1e26e70 <GameCore::Game::Climate::StormModel::GetStormByID(GameCore::StormID) const@plt>
    0x2cb6485: test   rax,rax
    0x2cb6488: je     2cb6497
    0x2cb648a: mov    rdi,rbx
    0x2cb648d: mov    rsi,rax
    0x2cb6490: call   2cb6e60 <GameCore::Lua::PushStorm(lua_State*, GameCore::Game::Climate::Storm const*)>
    0x2cb6495: jmp    2cb649a
    0x2cb6497: xor    r14d,r14d
    0x2cb649a: mov    eax,r14d
    0x2cb649d: add    rsp,0x8
    0x2cb64a1: pop    rbx
    0x2cb64a2: pop    r14
    0x2cb64a4: pop    r15
    0x2cb64a6: pop    rbp
    0x2cb64a7: ret
    */
    throw "TODO: reconstruct 0x2cb6440";
}
// XP2 pending 0x2cb64b0
int32 GameCore::Lua::IGameClimate::lGetStormPlotsByID(lua_State * L) {
    /* XP2 assembly
    0x2cb64b0: push   rbp
    0x2cb64b1: push   r15
    0x2cb64b3: push   r14
    0x2cb64b5: push   rbx
    0x2cb64b6: sub    rsp,0x28
    0x2cb64ba: mov    r14,rdi
    0x2cb64bd: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb64c2: mov    rbx,rax
    0x2cb64c5: mov    rax,QWORD PTR [rbx]
    0x2cb64c8: mov    rbp,QWORD PTR [rax-0x38]
    0x2cb64cc: add    rbp,rbx
    0x2cb64cf: mov    esi,0x1
    0x2cb64d4: mov    rdi,r14
    0x2cb64d7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb64dc: lea    r15,[rsp+0x20]
    0x2cb64e1: mov    rdi,r15
    0x2cb64e4: mov    esi,eax
    0x2cb64e6: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x2cb64eb: mov    rdi,rbp
    0x2cb64ee: mov    rsi,r15
    0x2cb64f1: call   1e26e70 <GameCore::Game::Climate::StormModel::GetStormByID(GameCore::StormID) const@plt>
    0x2cb64f6: mov    rbp,rax
    0x2cb64f9: test   rbp,rbp
    0x2cb64fc: je     2cb6594
    0x2cb6502: mov    r15,rsp
    0x2cb6505: mov    rdi,r15
    0x2cb6508: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cb650d: mov    rax,QWORD PTR [rbx]
    0x2cb6510: add    rbx,QWORD PTR [rax-0x38]
    0x2cb6514: mov    rdi,rbx
    0x2cb6517: mov    rsi,rbp
    0x2cb651a: mov    rdx,r15
    0x2cb651d: call   1ea20d0 <GameCore::Game::Climate::StormModel::GetStormPlots(GameCore::Game::Climate::Storm const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2cb6522: mov    rdi,rsp
    0x2cb6525: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cb652a: xor    edx,edx
    0x2cb652c: mov    rdi,r14
    0x2cb652f: mov    esi,eax
    0x2cb6531: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb6536: mov    rbp,rsp
    0x2cb6539: mov    rdi,rbp
    0x2cb653c: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cb6541: mov    rbx,rax
    0x2cb6544: mov    rdi,rbp
    0x2cb6547: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cb654c: mov    r15,rax
    0x2cb654f: cmp    rbx,r15
    0x2cb6552: je     2cb6585
    0x2cb6554: mov    ebp,0x1
    0x2cb6559: nop    DWORD PTR [rax+0x0]
    0x2cb6560: mov    esi,DWORD PTR [rbx]
    0x2cb6562: mov    rdi,r14
    0x2cb6565: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb656a: mov    esi,0xfffffffe
    0x2cb656f: mov    rdi,r14
    0x2cb6572: mov    edx,ebp
    0x2cb6574: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb6579: add    ebp,0x1
    0x2cb657c: add    rbx,0x4
    0x2cb6580: cmp    r15,rbx
    0x2cb6583: jne    2cb6560
    0x2cb6585: mov    rdi,rsp
    0x2cb6588: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb658d: mov    eax,0x1
    0x2cb6592: jmp    2cb6596
    0x2cb6594: xor    eax,eax
    0x2cb6596: add    rsp,0x28
    0x2cb659a: pop    rbx
    0x2cb659b: pop    r14
    0x2cb659d: pop    r15
    0x2cb659f: pop    rbp
    0x2cb65a0: ret
    0x2cb65a1: jmp    2cb65a3
    0x2cb65a3: mov    rbx,rax
    0x2cb65a6: mov    rdi,rsp
    0x2cb65a9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb65ae: mov    rdi,rbx
    0x2cb65b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb64b0";
}
// XP2 pending 0x2cb65c0
int32 GameCore::Lua::IGameClimate::lGetNumActiveDroughts(lua_State * L) {
    /* XP2 assembly
    0x2cb65c0: push   rbx
    0x2cb65c1: mov    rbx,rdi
    0x2cb65c4: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb65c9: mov    rcx,QWORD PTR [rax]
    0x2cb65cc: add    rax,QWORD PTR [rcx-0x40]
    0x2cb65d0: mov    rdi,rax
    0x2cb65d3: call   1eac240 <GameCore::Game::Climate::DroughtModel::GetNumActiveDroughts() const@plt>
    0x2cb65d8: mov    rdi,rbx
    0x2cb65db: mov    esi,eax
    0x2cb65dd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb65e2: mov    eax,0x1
    0x2cb65e7: pop    rbx
    0x2cb65e8: ret
    */
    throw "TODO: reconstruct 0x2cb65c0";
}
// XP2 pending 0x2cb65f0
int32 GameCore::Lua::IGameClimate::lGetActiveDroughtByIndex(lua_State * L) {
    /* XP2 assembly
    0x2cb65f0: push   rbp
    0x2cb65f1: push   r14
    0x2cb65f3: push   rbx
    0x2cb65f4: mov    rbx,rdi
    0x2cb65f7: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb65fc: mov    rbp,rax
    0x2cb65ff: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb6603: add    rbp,QWORD PTR [rax-0x40]
    0x2cb6607: mov    r14d,0x1
    0x2cb660d: mov    esi,0x1
    0x2cb6612: mov    rdi,rbx
    0x2cb6615: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb661a: mov    rdi,rbp
    0x2cb661d: mov    esi,eax
    0x2cb661f: call   1f4e5e0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtByIndex(int) const@plt>
    0x2cb6624: test   rax,rax
    0x2cb6627: je     2cb6636
    0x2cb6629: mov    rdi,rbx
    0x2cb662c: mov    rsi,rax
    0x2cb662f: call   2cb6ff0 <GameCore::Lua::PushDrought(lua_State*, GameCore::Game::Climate::Drought const*)>
    0x2cb6634: jmp    2cb6639
    0x2cb6636: xor    r14d,r14d
    0x2cb6639: mov    eax,r14d
    0x2cb663c: pop    rbx
    0x2cb663d: pop    r14
    0x2cb663f: pop    rbp
    0x2cb6640: ret
    */
    throw "TODO: reconstruct 0x2cb65f0";
}
// XP2 pending 0x2cb6650
int32 GameCore::Lua::IGameClimate::lGetActiveDroughtPlotsByIndex(lua_State * L) {
    /* XP2 assembly
    0x2cb6650: push   rbp
    0x2cb6651: push   r15
    0x2cb6653: push   r14
    0x2cb6655: push   rbx
    0x2cb6656: sub    rsp,0x28
    0x2cb665a: mov    r14,rdi
    0x2cb665d: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6662: mov    rbx,rax
    0x2cb6665: mov    rax,QWORD PTR [rbx]
    0x2cb6668: mov    rbp,QWORD PTR [rax-0x40]
    0x2cb666c: add    rbp,rbx
    0x2cb666f: mov    esi,0x1
    0x2cb6674: mov    rdi,r14
    0x2cb6677: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb667c: mov    rdi,rbp
    0x2cb667f: mov    esi,eax
    0x2cb6681: call   1f4e5e0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtByIndex(int) const@plt>
    0x2cb6686: mov    rbp,rax
    0x2cb6689: xor    r15d,r15d
    0x2cb668c: test   rbp,rbp
    0x2cb668f: je     2cb6745
    0x2cb6695: mov    rdi,rbp
    0x2cb6698: call   1f18370 <GameCore::Game::Climate::Drought::IsActive() const@plt>
    0x2cb669d: test   al,al
    0x2cb669f: je     2cb6745
    0x2cb66a5: lea    r15,[rsp+0x8]
    0x2cb66aa: mov    rdi,r15
    0x2cb66ad: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cb66b2: mov    rax,QWORD PTR [rbx]
    0x2cb66b5: add    rbx,QWORD PTR [rax-0x40]
    0x2cb66b9: mov    rdi,rbx
    0x2cb66bc: mov    rsi,rbp
    0x2cb66bf: mov    rdx,r15
    0x2cb66c2: call   1ea7740 <GameCore::Game::Climate::DroughtModel::GetDroughtPlots(GameCore::Game::Climate::Drought const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2cb66c7: lea    rdi,[rsp+0x8]
    0x2cb66cc: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cb66d1: xor    edx,edx
    0x2cb66d3: mov    rdi,r14
    0x2cb66d6: mov    esi,eax
    0x2cb66d8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb66dd: lea    rbp,[rsp+0x8]
    0x2cb66e2: mov    rdi,rbp
    0x2cb66e5: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cb66ea: mov    rbx,rax
    0x2cb66ed: mov    rdi,rbp
    0x2cb66f0: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cb66f5: mov    r15,rax
    0x2cb66f8: cmp    rbx,r15
    0x2cb66fb: je     2cb6735
    0x2cb66fd: mov    ebp,0x1
    0x2cb6702: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb6710: mov    esi,DWORD PTR [rbx]
    0x2cb6712: mov    rdi,r14
    0x2cb6715: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb671a: mov    esi,0xfffffffe
    0x2cb671f: mov    rdi,r14
    0x2cb6722: mov    edx,ebp
    0x2cb6724: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb6729: add    ebp,0x1
    0x2cb672c: add    rbx,0x4
    0x2cb6730: cmp    r15,rbx
    0x2cb6733: jne    2cb6710
    0x2cb6735: lea    rdi,[rsp+0x8]
    0x2cb673a: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb673f: mov    r15d,0x1
    0x2cb6745: mov    eax,r15d
    0x2cb6748: add    rsp,0x28
    0x2cb674c: pop    rbx
    0x2cb674d: pop    r14
    0x2cb674f: pop    r15
    0x2cb6751: pop    rbp
    0x2cb6752: ret
    0x2cb6753: jmp    2cb6755
    0x2cb6755: mov    rbx,rax
    0x2cb6758: lea    rdi,[rsp+0x8]
    0x2cb675d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb6762: mov    rdi,rbx
    0x2cb6765: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb6650";
}
// XP2 pending 0x2cb6770
int32 GameCore::Lua::IGameClimate::lGetActiveDroughtAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb6770: push   r15
    0x2cb6772: push   r14
    0x2cb6774: push   rbx
    0x2cb6775: sub    rsp,0x10
    0x2cb6779: mov    r15,rdi
    0x2cb677c: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6781: mov    rbx,rax
    0x2cb6784: xor    r14d,r14d
    0x2cb6787: lea    rsi,[rsp+0xc]
    0x2cb678c: mov    edx,0x1
    0x2cb6791: xor    ecx,ecx
    0x2cb6793: xor    r8d,r8d
    0x2cb6796: mov    rdi,r15
    0x2cb6799: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb679e: test   al,al
    0x2cb67a0: je     2cb67cb
    0x2cb67a2: mov    rax,QWORD PTR [rbx]
    0x2cb67a5: add    rbx,QWORD PTR [rax-0x40]
    0x2cb67a9: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb67ad: mov    rdi,rbx
    0x2cb67b0: call   1ebcbe0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtAtPlot(int) const@plt>
    0x2cb67b5: test   rax,rax
    0x2cb67b8: je     2cb67cb
    0x2cb67ba: mov    rdi,r15
    0x2cb67bd: mov    rsi,rax
    0x2cb67c0: call   2cb6ff0 <GameCore::Lua::PushDrought(lua_State*, GameCore::Game::Climate::Drought const*)>
    0x2cb67c5: mov    r14d,0x1
    0x2cb67cb: mov    eax,r14d
    0x2cb67ce: add    rsp,0x10
    0x2cb67d2: pop    rbx
    0x2cb67d3: pop    r14
    0x2cb67d5: pop    r15
    0x2cb67d7: ret
    */
    throw "TODO: reconstruct 0x2cb6770";
}
// XP2 pending 0x2cb67e0
int32 GameCore::Lua::IGameClimate::lGetActiveDroughtIDAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb67e0: push   r15
    0x2cb67e2: push   r14
    0x2cb67e4: push   rbx
    0x2cb67e5: sub    rsp,0x10
    0x2cb67e9: mov    r14,rdi
    0x2cb67ec: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb67f1: mov    rbx,rax
    0x2cb67f4: lea    rsi,[rsp+0x4]
    0x2cb67f9: mov    edx,0x1
    0x2cb67fe: xor    ecx,ecx
    0x2cb6800: xor    r8d,r8d
    0x2cb6803: mov    rdi,r14
    0x2cb6806: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb680b: test   al,al
    0x2cb680d: je     2cb683e
    0x2cb680f: mov    rax,QWORD PTR [rbx]
    0x2cb6812: add    rbx,QWORD PTR [rax-0x40]
    0x2cb6816: mov    edx,DWORD PTR [rsp+0x4]
    0x2cb681a: lea    r15,[rsp+0x8]
    0x2cb681f: mov    rdi,r15
    0x2cb6822: mov    rsi,rbx
    0x2cb6825: call   1fac400 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtIDAtPlot(int) const@plt>
    0x2cb682a: mov    rdi,r15
    0x2cb682d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cb6832: mov    rdi,r14
    0x2cb6835: mov    esi,eax
    0x2cb6837: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb683c: jmp    2cb6846
    0x2cb683e: mov    rdi,r14
    0x2cb6841: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2cb6846: mov    eax,0x1
    0x2cb684b: add    rsp,0x10
    0x2cb684f: pop    rbx
    0x2cb6850: pop    r14
    0x2cb6852: pop    r15
    0x2cb6854: ret
    */
    throw "TODO: reconstruct 0x2cb67e0";
}
// XP2 pending 0x2cb6860
int32 GameCore::Lua::IGameClimate::lGetActiveDroughtTypeAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb6860: push   r14
    0x2cb6862: push   rbx
    0x2cb6863: push   rax
    0x2cb6864: mov    rbx,rdi
    0x2cb6867: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb686c: mov    r14,rax
    0x2cb686f: lea    rsi,[rsp+0x4]
    0x2cb6874: mov    edx,0x1
    0x2cb6879: xor    ecx,ecx
    0x2cb687b: xor    r8d,r8d
    0x2cb687e: mov    rdi,rbx
    0x2cb6881: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb6886: test   al,al
    0x2cb6888: je     2cb68a4
    0x2cb688a: mov    rax,QWORD PTR [r14]
    0x2cb688d: add    r14,QWORD PTR [rax-0x40]
    0x2cb6891: mov    esi,DWORD PTR [rsp+0x4]
    0x2cb6895: mov    rdi,r14
    0x2cb6898: call   1f7bcb0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtTypeAtPlot(int) const@plt>
    0x2cb689d: mov    rdi,rbx
    0x2cb68a0: mov    esi,eax
    0x2cb68a2: jmp    2cb68ac
    0x2cb68a4: mov    esi,0xffffffff
    0x2cb68a9: mov    rdi,rbx
    0x2cb68ac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb68b1: mov    eax,0x1
    0x2cb68b6: add    rsp,0x8
    0x2cb68ba: pop    rbx
    0x2cb68bb: pop    r14
    0x2cb68bd: ret
    */
    throw "TODO: reconstruct 0x2cb6860";
}
// XP2 pending 0x2cb68c0
int32 GameCore::Lua::IGameClimate::lGetDroughtTurnsAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb68c0: push   r15
    0x2cb68c2: push   r14
    0x2cb68c4: push   rbx
    0x2cb68c5: sub    rsp,0x10
    0x2cb68c9: mov    r15,rdi
    0x2cb68cc: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb68d1: mov    rbx,rax
    0x2cb68d4: xor    r14d,r14d
    0x2cb68d7: lea    rsi,[rsp+0xc]
    0x2cb68dc: mov    edx,0x1
    0x2cb68e1: xor    ecx,ecx
    0x2cb68e3: xor    r8d,r8d
    0x2cb68e6: mov    rdi,r15
    0x2cb68e9: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb68ee: test   al,al
    0x2cb68f0: je     2cb692c
    0x2cb68f2: mov    rax,QWORD PTR [rbx]
    0x2cb68f5: add    rbx,QWORD PTR [rax-0x40]
    0x2cb68f9: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb68fd: mov    rdi,rbx
    0x2cb6900: call   1ebcbe0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtAtPlot(int) const@plt>
    0x2cb6905: test   rax,rax
    0x2cb6908: je     2cb692c
    0x2cb690a: mov    ebx,DWORD PTR [rax+0xc]
    0x2cb690d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cb6912: mov    rdi,rax
    0x2cb6915: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2cb691a: sub    ebx,eax
    0x2cb691c: mov    rdi,r15
    0x2cb691f: mov    esi,ebx
    0x2cb6921: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6926: mov    r14d,0x1
    0x2cb692c: mov    eax,r14d
    0x2cb692f: add    rsp,0x10
    0x2cb6933: pop    rbx
    0x2cb6934: pop    r14
    0x2cb6936: pop    r15
    0x2cb6938: ret
    */
    throw "TODO: reconstruct 0x2cb68c0";
}
// XP2 pending 0x2cb6940
int32 GameCore::Lua::IGameClimate::lGetDroughtByID(lua_State * L) {
    /* XP2 assembly
    0x2cb6940: push   rbp
    0x2cb6941: push   r15
    0x2cb6943: push   r14
    0x2cb6945: push   rbx
    0x2cb6946: push   rax
    0x2cb6947: mov    rbx,rdi
    0x2cb694a: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb694f: mov    rbp,rax
    0x2cb6952: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb6956: add    rbp,QWORD PTR [rax-0x40]
    0x2cb695a: mov    r14d,0x1
    0x2cb6960: mov    esi,0x1
    0x2cb6965: mov    rdi,rbx
    0x2cb6968: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb696d: mov    r15,rsp
    0x2cb6970: mov    rdi,r15
    0x2cb6973: mov    esi,eax
    0x2cb6975: call   1ee17d0 <GameCore::DroughtID::DroughtID(unsigned int)@plt>
    0x2cb697a: mov    rdi,rbp
    0x2cb697d: mov    rsi,r15
    0x2cb6980: call   1f87be0 <GameCore::Game::Climate::DroughtModel::GetDroughtByID(GameCore::DroughtID) const@plt>
    0x2cb6985: test   rax,rax
    0x2cb6988: je     2cb6997
    0x2cb698a: mov    rdi,rbx
    0x2cb698d: mov    rsi,rax
    0x2cb6990: call   2cb6ff0 <GameCore::Lua::PushDrought(lua_State*, GameCore::Game::Climate::Drought const*)>
    0x2cb6995: jmp    2cb699a
    0x2cb6997: xor    r14d,r14d
    0x2cb699a: mov    eax,r14d
    0x2cb699d: add    rsp,0x8
    0x2cb69a1: pop    rbx
    0x2cb69a2: pop    r14
    0x2cb69a4: pop    r15
    0x2cb69a6: pop    rbp
    0x2cb69a7: ret
    */
    throw "TODO: reconstruct 0x2cb6940";
}
// XP2 pending 0x2cb69b0
int32 GameCore::Lua::IGameClimate::lGetDroughtPlotsByID(lua_State * L) {
    /* XP2 assembly
    0x2cb69b0: push   rbp
    0x2cb69b1: push   r15
    0x2cb69b3: push   r14
    0x2cb69b5: push   rbx
    0x2cb69b6: sub    rsp,0x28
    0x2cb69ba: mov    r14,rdi
    0x2cb69bd: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb69c2: mov    rbx,rax
    0x2cb69c5: mov    rax,QWORD PTR [rbx]
    0x2cb69c8: mov    rbp,QWORD PTR [rax-0x40]
    0x2cb69cc: add    rbp,rbx
    0x2cb69cf: mov    esi,0x1
    0x2cb69d4: mov    rdi,r14
    0x2cb69d7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb69dc: lea    r15,[rsp+0x20]
    0x2cb69e1: mov    rdi,r15
    0x2cb69e4: mov    esi,eax
    0x2cb69e6: call   1ee17d0 <GameCore::DroughtID::DroughtID(unsigned int)@plt>
    0x2cb69eb: mov    rdi,rbp
    0x2cb69ee: mov    rsi,r15
    0x2cb69f1: call   1f87be0 <GameCore::Game::Climate::DroughtModel::GetDroughtByID(GameCore::DroughtID) const@plt>
    0x2cb69f6: mov    rbp,rax
    0x2cb69f9: test   rbp,rbp
    0x2cb69fc: je     2cb6a94
    0x2cb6a02: mov    r15,rsp
    0x2cb6a05: mov    rdi,r15
    0x2cb6a08: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cb6a0d: mov    rax,QWORD PTR [rbx]
    0x2cb6a10: add    rbx,QWORD PTR [rax-0x40]
    0x2cb6a14: mov    rdi,rbx
    0x2cb6a17: mov    rsi,rbp
    0x2cb6a1a: mov    rdx,r15
    0x2cb6a1d: call   1ea7740 <GameCore::Game::Climate::DroughtModel::GetDroughtPlots(GameCore::Game::Climate::Drought const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2cb6a22: mov    rdi,rsp
    0x2cb6a25: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cb6a2a: xor    edx,edx
    0x2cb6a2c: mov    rdi,r14
    0x2cb6a2f: mov    esi,eax
    0x2cb6a31: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb6a36: mov    rbp,rsp
    0x2cb6a39: mov    rdi,rbp
    0x2cb6a3c: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cb6a41: mov    rbx,rax
    0x2cb6a44: mov    rdi,rbp
    0x2cb6a47: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cb6a4c: mov    r15,rax
    0x2cb6a4f: cmp    rbx,r15
    0x2cb6a52: je     2cb6a85
    0x2cb6a54: mov    ebp,0x1
    0x2cb6a59: nop    DWORD PTR [rax+0x0]
    0x2cb6a60: mov    esi,DWORD PTR [rbx]
    0x2cb6a62: mov    rdi,r14
    0x2cb6a65: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6a6a: mov    esi,0xfffffffe
    0x2cb6a6f: mov    rdi,r14
    0x2cb6a72: mov    edx,ebp
    0x2cb6a74: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb6a79: add    ebp,0x1
    0x2cb6a7c: add    rbx,0x4
    0x2cb6a80: cmp    r15,rbx
    0x2cb6a83: jne    2cb6a60
    0x2cb6a85: mov    rdi,rsp
    0x2cb6a88: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb6a8d: mov    eax,0x1
    0x2cb6a92: jmp    2cb6a96
    0x2cb6a94: xor    eax,eax
    0x2cb6a96: add    rsp,0x28
    0x2cb6a9a: pop    rbx
    0x2cb6a9b: pop    r14
    0x2cb6a9d: pop    r15
    0x2cb6a9f: pop    rbp
    0x2cb6aa0: ret
    0x2cb6aa1: jmp    2cb6aa3
    0x2cb6aa3: mov    rbx,rax
    0x2cb6aa6: mov    rdi,rsp
    0x2cb6aa9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb6aae: mov    rdi,rbx
    0x2cb6ab1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb69b0";
}
// XP2 pending 0x2cb6ac0
int32 GameCore::Lua::IGameClimate::lIsStormRevealed(lua_State * L) {
    /* XP2 assembly
    0x2cb6ac0: push   rbp
    0x2cb6ac1: push   r15
    0x2cb6ac3: push   r14
    0x2cb6ac5: push   r12
    0x2cb6ac7: push   rbx
    0x2cb6ac8: sub    rsp,0x10
    0x2cb6acc: mov    r14,rdi
    0x2cb6acf: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6ad4: mov    rbx,rax
    0x2cb6ad7: mov    esi,0x1
    0x2cb6adc: mov    rdi,r14
    0x2cb6adf: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb6ae4: mov    ebp,eax
    0x2cb6ae6: mov    esi,0x2
    0x2cb6aeb: mov    rdi,r14
    0x2cb6aee: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb6af3: mov    r15d,eax
    0x2cb6af6: mov    rax,QWORD PTR [rbx]
    0x2cb6af9: mov    rdi,QWORD PTR [rax-0x38]
    0x2cb6afd: add    rdi,rbx
    0x2cb6b00: mov    esi,ebp
    0x2cb6b02: call   1e97bf0 <GameCore::Game::Climate::StormModel::GetStormByIndex(int) const@plt>
    0x2cb6b07: xor    ebp,ebp
    0x2cb6b09: test   rax,rax
    0x2cb6b0c: je     2cb6b66
    0x2cb6b0e: mov    rdi,rax
    0x2cb6b11: call   1e1a000 <GameCore::Game::Climate::Storm::GetTurnEndPlot() const@plt>
    0x2cb6b16: test   eax,eax
    0x2cb6b18: js     2cb6b66
    0x2cb6b1a: mov    rcx,QWORD PTR [rbx]
    0x2cb6b1d: mov    rsi,QWORD PTR [rcx-0x38]
    0x2cb6b21: add    rsi,rbx
    0x2cb6b24: lea    r12,[rsp+0x8]
    0x2cb6b29: mov    rdi,r12
    0x2cb6b2c: mov    edx,eax
    0x2cb6b2e: call   1f16fa0 <GameCore::Game::Climate::StormModel::GetActiveStormIDAtPlot(int) const@plt>
    0x2cb6b33: mov    rax,QWORD PTR [rbx]
    0x2cb6b36: add    rbx,QWORD PTR [rax-0x38]
    0x2cb6b3a: mov    rbp,rsp
    0x2cb6b3d: mov    rdi,rbp
    0x2cb6b40: mov    rsi,r12
    0x2cb6b43: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2cb6b48: mov    rdi,rbx
    0x2cb6b4b: mov    rsi,rbp
    0x2cb6b4e: mov    edx,r15d
    0x2cb6b51: call   1ea1160 <GameCore::Game::Climate::StormModel::IsStormRevealed(GameCore::StormID, GameCore::PlayerTypes) const@plt>
    0x2cb6b56: movzx  esi,al
    0x2cb6b59: mov    rdi,r14
    0x2cb6b5c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb6b61: mov    ebp,0x1
    0x2cb6b66: mov    eax,ebp
    0x2cb6b68: add    rsp,0x10
    0x2cb6b6c: pop    rbx
    0x2cb6b6d: pop    r12
    0x2cb6b6f: pop    r14
    0x2cb6b71: pop    r15
    0x2cb6b73: pop    rbp
    0x2cb6b74: ret
    */
    throw "TODO: reconstruct 0x2cb6ac0";
}
// XP2 pending 0x2cb6b80
int32 GameCore::Lua::IGameClimate::lGetNumStorms(lua_State * L) {
    /* XP2 assembly
    0x2cb6b80: push   rbx
    0x2cb6b81: mov    rbx,rdi
    0x2cb6b84: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6b89: mov    rcx,QWORD PTR [rax]
    0x2cb6b8c: add    rax,QWORD PTR [rcx-0x38]
    0x2cb6b90: mov    rdi,rax
    0x2cb6b93: call   1f0f240 <GameCore::Game::Climate::StormModel::GetNumStorms() const@plt>
    0x2cb6b98: mov    rdi,rbx
    0x2cb6b9b: mov    esi,eax
    0x2cb6b9d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6ba2: mov    eax,0x1
    0x2cb6ba7: pop    rbx
    0x2cb6ba8: ret
    */
    throw "TODO: reconstruct 0x2cb6b80";
}
// XP2 pending 0x2cb6bb0
int32 GameCore::Lua::IGameClimate::lGetLocationsForPossibleTriggerableEvents(lua_State * L) {
    /* XP2 assembly
    0x2cb6bb0: push   rbp
    0x2cb6bb1: push   r15
    0x2cb6bb3: push   r14
    0x2cb6bb5: push   rbx
    0x2cb6bb6: sub    rsp,0x18
    0x2cb6bba: mov    r14,rdi
    0x2cb6bbd: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2cb6bc2: mov    rbx,rax
    0x2cb6bc5: mov    esi,0x1
    0x2cb6bca: mov    rdi,r14
    0x2cb6bcd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb6bd2: mov    ebp,eax
    0x2cb6bd4: mov    r15,rsp
    0x2cb6bd7: mov    rdi,r15
    0x2cb6bda: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2cb6bdf: mov    ecx,0xffffffff
    0x2cb6be4: mov    rdi,rbx
    0x2cb6be7: mov    esi,ebp
    0x2cb6be9: mov    rdx,r15
    0x2cb6bec: call   1fb5560 <GameCore::Game::RandomEvents::GetLocationsForPossibleTriggerableEvents(GameCore::PlayerTypes, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x2cb6bf1: mov    rdi,rsp
    0x2cb6bf4: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2cb6bf9: test   eax,eax
    0x2cb6bfb: je     2cb6c67
    0x2cb6bfd: mov    rdi,rsp
    0x2cb6c00: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2cb6c05: xor    edx,edx
    0x2cb6c07: mov    rdi,r14
    0x2cb6c0a: mov    esi,eax
    0x2cb6c0c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb6c11: mov    rdi,rsp
    0x2cb6c14: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2cb6c19: test   eax,eax
    0x2cb6c1b: jle    2cb6c67
    0x2cb6c1d: xor    ebx,ebx
    0x2cb6c1f: mov    r15,rsp
    0x2cb6c22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb6c30: mov    rdi,r15
    0x2cb6c33: mov    rsi,rbx
    0x2cb6c36: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2cb6c3b: mov    esi,DWORD PTR [rax]
    0x2cb6c3d: mov    rdi,r14
    0x2cb6c40: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6c45: add    rbx,0x1
    0x2cb6c49: mov    esi,0xfffffffe
    0x2cb6c4e: mov    rdi,r14
    0x2cb6c51: mov    edx,ebx
    0x2cb6c53: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb6c58: mov    rdi,r15
    0x2cb6c5b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2cb6c60: cdqe
    0x2cb6c62: cmp    rbx,rax
    0x2cb6c65: jl     2cb6c30
    0x2cb6c67: mov    rdi,rsp
    0x2cb6c6a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2cb6c6f: mov    eax,0x1
    0x2cb6c74: add    rsp,0x18
    0x2cb6c78: pop    rbx
    0x2cb6c79: pop    r14
    0x2cb6c7b: pop    r15
    0x2cb6c7d: pop    rbp
    0x2cb6c7e: ret
    0x2cb6c7f: jmp    2cb6c81
    0x2cb6c81: mov    rbx,rax
    0x2cb6c84: mov    rdi,rsp
    0x2cb6c87: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2cb6c8c: mov    rdi,rbx
    0x2cb6c8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb6bb0";
}
// XP2 pending 0x2cb6ca0
int32 GameCore::Lua::IGameClimate::lGetOneOffByID(lua_State * L) {
    /* XP2 assembly
    0x2cb6ca0: push   rbp
    0x2cb6ca1: push   r15
    0x2cb6ca3: push   r14
    0x2cb6ca5: push   rbx
    0x2cb6ca6: push   rax
    0x2cb6ca7: mov    rbx,rdi
    0x2cb6caa: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6caf: mov    rbp,rax
    0x2cb6cb2: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb6cb6: add    rbp,QWORD PTR [rax-0x48]
    0x2cb6cba: mov    r14d,0x1
    0x2cb6cc0: mov    esi,0x1
    0x2cb6cc5: mov    rdi,rbx
    0x2cb6cc8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb6ccd: mov    r15,rsp
    0x2cb6cd0: mov    rdi,r15
    0x2cb6cd3: mov    esi,eax
    0x2cb6cd5: call   1e0b120 <GameCore::OneOffID::OneOffID(unsigned int)@plt>
    0x2cb6cda: mov    rdi,rbp
    0x2cb6cdd: mov    rsi,r15
    0x2cb6ce0: call   1efc940 <GameCore::Game::Climate::OneOffModel::GetOneOffByID(GameCore::OneOffID) const@plt>
    0x2cb6ce5: test   rax,rax
    0x2cb6ce8: je     2cb6cf7
    0x2cb6cea: mov    rdi,rbx
    0x2cb6ced: mov    rsi,rax
    0x2cb6cf0: call   2cb7130 <GameCore::Lua::PushOneOff(lua_State*, GameCore::Game::Climate::OneOff const*)>
    0x2cb6cf5: jmp    2cb6cfa
    0x2cb6cf7: xor    r14d,r14d
    0x2cb6cfa: mov    eax,r14d
    0x2cb6cfd: add    rsp,0x8
    0x2cb6d01: pop    rbx
    0x2cb6d02: pop    r14
    0x2cb6d04: pop    r15
    0x2cb6d06: pop    rbp
    0x2cb6d07: ret
    */
    throw "TODO: reconstruct 0x2cb6ca0";
}
// XP2 pending 0x2cb6d10
int32 GameCore::Lua::IGameClimate::lGetOneOffPlotsByID(lua_State * L) {
    /* XP2 assembly
    0x2cb6d10: push   rbp
    0x2cb6d11: push   r15
    0x2cb6d13: push   r14
    0x2cb6d15: push   rbx
    0x2cb6d16: sub    rsp,0x28
    0x2cb6d1a: mov    r14,rdi
    0x2cb6d1d: call   2cb6e20 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cb6d22: mov    rbx,rax
    0x2cb6d25: mov    rax,QWORD PTR [rbx]
    0x2cb6d28: mov    rbp,QWORD PTR [rax-0x48]
    0x2cb6d2c: add    rbp,rbx
    0x2cb6d2f: mov    esi,0x1
    0x2cb6d34: mov    rdi,r14
    0x2cb6d37: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb6d3c: lea    r15,[rsp+0x20]
    0x2cb6d41: mov    rdi,r15
    0x2cb6d44: mov    esi,eax
    0x2cb6d46: call   1e0b120 <GameCore::OneOffID::OneOffID(unsigned int)@plt>
    0x2cb6d4b: mov    rdi,rbp
    0x2cb6d4e: mov    rsi,r15
    0x2cb6d51: call   1efc940 <GameCore::Game::Climate::OneOffModel::GetOneOffByID(GameCore::OneOffID) const@plt>
    0x2cb6d56: mov    rbp,rax
    0x2cb6d59: test   rbp,rbp
    0x2cb6d5c: je     2cb6df4
    0x2cb6d62: mov    r15,rsp
    0x2cb6d65: mov    rdi,r15
    0x2cb6d68: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cb6d6d: mov    rax,QWORD PTR [rbx]
    0x2cb6d70: add    rbx,QWORD PTR [rax-0x48]
    0x2cb6d74: mov    rdi,rbx
    0x2cb6d77: mov    rsi,rbp
    0x2cb6d7a: mov    rdx,r15
    0x2cb6d7d: call   1f50c90 <GameCore::Game::Climate::OneOffModel::GetOneOffPlots(GameCore::Game::Climate::OneOff const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2cb6d82: mov    rdi,rsp
    0x2cb6d85: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cb6d8a: xor    edx,edx
    0x2cb6d8c: mov    rdi,r14
    0x2cb6d8f: mov    esi,eax
    0x2cb6d91: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb6d96: mov    rbp,rsp
    0x2cb6d99: mov    rdi,rbp
    0x2cb6d9c: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cb6da1: mov    rbx,rax
    0x2cb6da4: mov    rdi,rbp
    0x2cb6da7: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cb6dac: mov    r15,rax
    0x2cb6daf: cmp    rbx,r15
    0x2cb6db2: je     2cb6de5
    0x2cb6db4: mov    ebp,0x1
    0x2cb6db9: nop    DWORD PTR [rax+0x0]
    0x2cb6dc0: mov    esi,DWORD PTR [rbx]
    0x2cb6dc2: mov    rdi,r14
    0x2cb6dc5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb6dca: mov    esi,0xfffffffe
    0x2cb6dcf: mov    rdi,r14
    0x2cb6dd2: mov    edx,ebp
    0x2cb6dd4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb6dd9: add    ebp,0x1
    0x2cb6ddc: add    rbx,0x4
    0x2cb6de0: cmp    r15,rbx
    0x2cb6de3: jne    2cb6dc0
    0x2cb6de5: mov    rdi,rsp
    0x2cb6de8: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb6ded: mov    eax,0x1
    0x2cb6df2: jmp    2cb6df6
    0x2cb6df4: xor    eax,eax
    0x2cb6df6: add    rsp,0x28
    0x2cb6dfa: pop    rbx
    0x2cb6dfb: pop    r14
    0x2cb6dfd: pop    r15
    0x2cb6dff: pop    rbp
    0x2cb6e00: ret
    0x2cb6e01: jmp    2cb6e03
    0x2cb6e03: mov    rbx,rax
    0x2cb6e06: mov    rdi,rsp
    0x2cb6e09: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cb6e0e: mov    rdi,rbx
    0x2cb6e11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb6d10";
}
#endif // XP2 scaffold
