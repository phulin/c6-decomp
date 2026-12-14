
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerTechs
// XP2 pending 0x2cdcc30
void GameCore::Lua::IPlayerTechs::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdcc30: push   rbp
    0x2cdcc31: push   rbx
    0x2cdcc32: push   rax
    0x2cdcc33: mov    ebp,esi
    0x2cdcc35: mov    rbx,rdi
    0x2cdcc38: mov    rsi,QWORD PTR [rip+0xe31de9]        # 3b0ea28 <GameCore::Lua::IPlayerTechs::lResearchQueue(lua_State*)+0xe31ac8>
    0x2cdcc3f: lea    rcx,[rip+0x235752]        # 2f12398 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xa8>
    0x2cdcc46: xor    edx,edx
    0x2cdcc48: xor    r8d,r8d
    0x2cdcc4b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcc50: lea    rdx,[rip+0x28b994]        # 2f685eb <Serialization::CurrentVersion+0x7>
    0x2cdcc57: mov    rdi,rbx
    0x2cdcc5a: mov    esi,ebp
    0x2cdcc5c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcc61: mov    rsi,QWORD PTR [rip+0xe2d748]        # 3b0a3b0 <GameCore::Lua::IPlayerTechs::lResearchQueueAux(lua_State*)+0xe2d400>
    0x2cdcc68: lea    rcx,[rip+0x235819]        # 2f12488 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x198>
    0x2cdcc6f: xor    edx,edx
    0x2cdcc71: xor    r8d,r8d
    0x2cdcc74: mov    rdi,rbx
    0x2cdcc77: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcc7c: lea    rdx,[rip+0x235806]        # 2f12489 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x199>
    0x2cdcc83: mov    rdi,rbx
    0x2cdcc86: mov    esi,ebp
    0x2cdcc88: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcc8d: mov    rsi,QWORD PTR [rip+0xe3ff84]        # 3b1cc18 <GameCore::Lua::IPlayerTechs::lGetScienceYield(lua_State*)+0xe3f9c8>
    0x2cdcc94: lea    rcx,[rip+0x23570c]        # 2f123a7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xb7>
    0x2cdcc9b: xor    edx,edx
    0x2cdcc9d: xor    r8d,r8d
    0x2cdcca0: mov    rdi,rbx
    0x2cdcca3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcca8: lea    rdx,[rip+0x2356f9]        # 2f123a8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xb8>
    0x2cdccaf: mov    rdi,rbx
    0x2cdccb2: mov    esi,ebp
    0x2cdccb4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdccb9: mov    rsi,QWORD PTR [rip+0xe3d340]        # 3b1a000 <GameCore::Lua::IPlayerTechs::lIsResearchingTech(lua_State*)+0xe3cda0>
    0x2cdccc0: lea    rcx,[rip+0x235709]        # 2f123d0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xe0>
    0x2cdccc7: xor    edx,edx
    0x2cdccc9: xor    r8d,r8d
    0x2cdcccc: mov    rdi,rbx
    0x2cdcccf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdccd4: lea    rdx,[rip+0x2356f6]        # 2f123d1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xe1>
    0x2cdccdb: mov    rdi,rbx
    0x2cdccde: mov    esi,ebp
    0x2cdcce0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcce5: mov    rsi,QWORD PTR [rip+0xe3772c]        # 3b14418 <GameCore::Lua::IPlayerTechs::lGetResearchingTech(lua_State*)+0xe371a8>
    0x2cdccec: lea    rcx,[rip+0x2356f0]        # 2f123e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xf3>
    0x2cdccf3: xor    edx,edx
    0x2cdccf5: xor    r8d,r8d
    0x2cdccf8: mov    rdi,rbx
    0x2cdccfb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcd00: lea    rdx,[rip+0x2356dd]        # 2f123e4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0xf4>
    0x2cdcd07: mov    rdi,rbx
    0x2cdcd0a: mov    esi,ebp
    0x2cdcd0c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcd11: mov    rsi,QWORD PTR [rip+0xe33d18]        # 3b10a30 <GameCore::Lua::IPlayerTechs::lGetResearchCost(lua_State*)+0xe337b0>
    0x2cdcd18: lea    rcx,[rip+0x2356d8]        # 2f123f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x107>
    0x2cdcd1f: xor    edx,edx
    0x2cdcd21: xor    r8d,r8d
    0x2cdcd24: mov    rdi,rbx
    0x2cdcd27: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcd2c: lea    rdx,[rip+0x2356c5]        # 2f123f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x108>
    0x2cdcd33: mov    rdi,rbx
    0x2cdcd36: mov    esi,ebp
    0x2cdcd38: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcd3d: mov    rsi,QWORD PTR [rip+0xe35d6c]        # 3b12ab0 <GameCore::Lua::IPlayerTechs::lGetResearchProgress(lua_State*)+0xe35820>
    0x2cdcd44: lea    rcx,[rip+0x2356bd]        # 2f12408 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x118>
    0x2cdcd4b: xor    edx,edx
    0x2cdcd4d: xor    r8d,r8d
    0x2cdcd50: mov    rdi,rbx
    0x2cdcd53: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcd58: lea    rdx,[rip+0x2356aa]        # 2f12409 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x119>
    0x2cdcd5f: mov    rdi,rbx
    0x2cdcd62: mov    esi,ebp
    0x2cdcd64: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcd69: mov    rsi,QWORD PTR [rip+0xe2bd08]        # 3b08a78 <GameCore::Lua::IPlayerTechs::lGetTurnsLeft(lua_State*)+0xe2b9f8>
    0x2cdcd70: lea    rcx,[rip+0x22d482]        # 2f0a1f9 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xe9>
    0x2cdcd77: xor    edx,edx
    0x2cdcd79: xor    r8d,r8d
    0x2cdcd7c: mov    rdi,rbx
    0x2cdcd7f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcd84: lea    rdx,[rip+0x22d46f]        # 2f0a1fa <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xea>
    0x2cdcd8b: mov    rdi,rbx
    0x2cdcd8e: mov    esi,ebp
    0x2cdcd90: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcd95: mov    rsi,QWORD PTR [rip+0xe2cdcc]        # 3b09b68 <GameCore::Lua::IPlayerTechs::lGetTurnsToResearch(lua_State*)+0xe2cab8>
    0x2cdcd9c: lea    rcx,[rip+0x23567a]        # 2f1241d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x12d>
    0x2cdcda3: xor    edx,edx
    0x2cdcda5: xor    r8d,r8d
    0x2cdcda8: mov    rdi,rbx
    0x2cdcdab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcdb0: lea    rdx,[rip+0x235667]        # 2f1241e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x12e>
    0x2cdcdb7: mov    rdi,rbx
    0x2cdcdba: mov    esi,ebp
    0x2cdcdbc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcdc1: mov    rsi,QWORD PTR [rip+0xe410e8]        # 3b1deb0 <GameCore::Lua::IPlayerTechs::lCanResearch(lua_State*)+0xe40c10>
    0x2cdcdc8: lea    rcx,[rip+0x235685]        # 2f12454 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x164>
    0x2cdcdcf: xor    edx,edx
    0x2cdcdd1: xor    r8d,r8d
    0x2cdcdd4: mov    rdi,rbx
    0x2cdcdd7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcddc: lea    rdx,[rip+0x235672]        # 2f12455 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x165>
    0x2cdcde3: mov    rdi,rbx
    0x2cdcde6: mov    esi,ebp
    0x2cdcde8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcded: mov    rsi,QWORD PTR [rip+0xe3f9d4]        # 3b1c7c8 <GameCore::Lua::IPlayerTechs::lHasTech(lua_State*)+0xe3f518>
    0x2cdcdf4: lea    rcx,[rip+0x235666]        # 2f12461 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x171>
    0x2cdcdfb: xor    edx,edx
    0x2cdcdfd: xor    r8d,r8d
    0x2cdce00: mov    rdi,rbx
    0x2cdce03: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdce08: lea    rdx,[rip+0x28b817]        # 2f68626 <Serialization::CurrentVersion+0x42>
    0x2cdce0f: mov    rdi,rbx
    0x2cdce12: mov    esi,ebp
    0x2cdce14: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdce19: mov    rsi,QWORD PTR [rip+0xe3fdd8]        # 3b1cbf8 <GameCore::Lua::IPlayerTechs::lSetTech(lua_State*)+0xe3f938>
    0x2cdce20: lea    rcx,[rip+0x2a59ae]        # 2f827d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x45>
    0x2cdce27: xor    edx,edx
    0x2cdce29: xor    r8d,r8d
    0x2cdce2c: mov    rdi,rbx
    0x2cdce2f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdce34: lea    rdx,[rip+0x2a599b]        # 2f827d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x46>
    0x2cdce3b: mov    rdi,rbx
    0x2cdce3e: mov    esi,ebp
    0x2cdce40: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdce45: mov    rsi,QWORD PTR [rip+0xe34104]        # 3b10f50 <GameCore::Lua::IPlayerTechs::lHasBoostBeenTriggered(lua_State*)+0xe33c80>
    0x2cdce4c: lea    rcx,[rip+0x233a7f]        # 2f108d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x382>
    0x2cdce53: xor    edx,edx
    0x2cdce55: xor    r8d,r8d
    0x2cdce58: mov    rdi,rbx
    0x2cdce5b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdce60: lea    rdx,[rip+0x233a6c]        # 2f108d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x383>
    0x2cdce67: mov    rdi,rbx
    0x2cdce6a: mov    esi,ebp
    0x2cdce6c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdce71: mov    rsi,QWORD PTR [rip+0xe37850]        # 3b146c8 <GameCore::Lua::IPlayerTechs::lTriggerBoost(lua_State*)+0xe373e8>
    0x2cdce78: lea    rcx,[rip+0x2a4d31]        # 2f81bb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x250>
    0x2cdce7f: xor    edx,edx
    0x2cdce81: xor    r8d,r8d
    0x2cdce84: mov    rdi,rbx
    0x2cdce87: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdce8c: lea    rdx,[rip+0x2a4d1e]        # 2f81bb1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x251>
    0x2cdce93: mov    rdi,rbx
    0x2cdce96: mov    esi,ebp
    0x2cdce98: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdce9d: mov    rsi,QWORD PTR [rip+0xe411dc]        # 3b1e080 <GameCore::Lua::IPlayerTechs::lReverseBoost(lua_State*)+0xe40d90>
    0x2cdcea4: lea    rcx,[rip+0x2a4d13]        # 2f81bbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x25e>
    0x2cdceab: xor    edx,edx
    0x2cdcead: xor    r8d,r8d
    0x2cdceb0: mov    rdi,rbx
    0x2cdceb3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdceb8: lea    rdx,[rip+0x2a4d00]        # 2f81bbf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x25f>
    0x2cdcebf: mov    rdi,rbx
    0x2cdcec2: mov    esi,ebp
    0x2cdcec4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcec9: mov    rsi,QWORD PTR [rip+0xe374f0]        # 3b143c0 <GameCore::Lua::IPlayerTechs::lSetResearchProgress(lua_State*)+0xe370c0>
    0x2cdced0: lea    rcx,[rip+0x2a5907]        # 2f827de <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x4e>
    0x2cdced7: xor    edx,edx
    0x2cdced9: xor    r8d,r8d
    0x2cdcedc: mov    rdi,rbx
    0x2cdcedf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcee4: lea    rdx,[rip+0x2a58f4]        # 2f827df <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x4f>
    0x2cdceeb: mov    rdi,rbx
    0x2cdceee: mov    esi,ebp
    0x2cdcef0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcef5: mov    rsi,QWORD PTR [rip+0xe3467c]        # 3b11578 <GameCore::Lua::IPlayerTechs::lSetResearchingTech(lua_State*)+0xe34478>
    0x2cdcefc: lea    rcx,[rip+0x2a58f0]        # 2f827f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x63>
    0x2cdcf03: xor    edx,edx
    0x2cdcf05: xor    r8d,r8d
    0x2cdcf08: mov    rdi,rbx
    0x2cdcf0b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcf10: lea    rdx,[rip+0x2a58dd]        # 2f827f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x64>
    0x2cdcf17: mov    rdi,rbx
    0x2cdcf1a: mov    esi,ebp
    0x2cdcf1c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdcf21: mov    rsi,QWORD PTR [rip+0xe2f8a0]        # 3b0c7c8 <GameCore::Lua::IPlayerTechs::lChangeCurrentResearchProgress(lua_State*)+0xe2f4b8>
    0x2cdcf28: lea    rcx,[rip+0x2a58d8]        # 2f82807 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x77>
    0x2cdcf2f: xor    edx,edx
    0x2cdcf31: xor    r8d,r8d
    0x2cdcf34: mov    rdi,rbx
    0x2cdcf37: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcf3c: lea    rdx,[rip+0x2a58c5]        # 2f82808 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x78>
    0x2cdcf43: mov    rdi,rbx
    0x2cdcf46: mov    esi,ebp
    0x2cdcf48: add    rsp,0x8
    0x2cdcf4c: pop    rbx
    0x2cdcf4d: pop    rbp
    0x2cdcf4e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdcc30";
}
// XP2 pending 0x2cdd240
void GameCore::Lua::IPlayerTechs::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdd240: jmp    1f98c20 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdd240";
}
// XP2 pending 0x2cd6220
const char * GameCore::Lua::IPlayerTechs::GetTypeName() {
    /* XP2 assembly
    0x2cd6220: lea    rax,[rip+0x239fe2]        # 2f10209 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x249>
    0x2cd6227: ret
    */
    throw "TODO: reconstruct 0x2cd6220";
}
// XP2 pending 0x2cdcf60
int32 GameCore::Lua::IPlayerTechs::lResearchQueue(lua_State * L) {
    /* XP2 assembly
    0x2cdcf60: push   rbx
    0x2cdcf61: mov    rbx,rdi
    0x2cdcf64: mov    esi,0x1
    0x2cdcf69: xor    edx,edx
    0x2cdcf6b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdcf70: mov    rsi,QWORD PTR [rip+0xe2d439]        # 3b0a3b0 <GameCore::Lua::IPlayerTechs::lResearchQueueAux(lua_State*)+0xe2d400>
    0x2cdcf77: lea    rcx,[rip+0x2354fc]        # 2f1247a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x18a>
    0x2cdcf7e: mov    edx,0x1
    0x2cdcf83: xor    r8d,r8d
    0x2cdcf86: mov    rdi,rbx
    0x2cdcf89: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcf8e: mov    esi,0x1
    0x2cdcf93: mov    rdi,rbx
    0x2cdcf96: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdcf9b: mov    eax,0x2
    0x2cdcfa0: pop    rbx
    0x2cdcfa1: ret
    */
    throw "TODO: reconstruct 0x2cdcf60";
}
// XP2 pending 0x2cdcfb0
int32 GameCore::Lua::IPlayerTechs::lResearchQueueAux(lua_State * L) {
    /* XP2 assembly
    0x2cdcfb0: push   rbp
    0x2cdcfb1: push   r15
    0x2cdcfb3: push   r14
    0x2cdcfb5: push   r12
    0x2cdcfb7: push   rbx
    0x2cdcfb8: mov    rbx,rdi
    0x2cdcfbb: mov    esi,0x1
    0x2cdcfc0: mov    edx,0x1
    0x2cdcfc5: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdcfca: mov    r15,rax
    0x2cdcfcd: mov    esi,0xffffd8ed
    0x2cdcfd2: mov    rdi,rbx
    0x2cdcfd5: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdcfda: mov    rdi,rbx
    0x2cdcfdd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdcfe2: mov    r12d,eax
    0x2cdcfe5: mov    edx,0x1
    0x2cdcfea: mov    rdi,rbx
    0x2cdcfed: mov    esi,r12d
    0x2cdcff0: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cdcff5: mov    esi,0xffffffff
    0x2cdcffa: mov    rdi,rbx
    0x2cdcffd: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdd002: xor    r14d,r14d
    0x2cdd005: mov    ebp,0x0
    0x2cdd00a: test   eax,eax
    0x2cdd00c: jle    2cdd020
    0x2cdd00e: mov    esi,0xffffffff
    0x2cdd013: mov    rdi,rbx
    0x2cdd016: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd01b: mov    ebp,eax
    0x2cdd01d: add    ebp,0x1
    0x2cdd020: mov    rdi,r15
    0x2cdd023: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x2cdd028: mov    rdi,rax
    0x2cdd02b: mov    esi,ebp
    0x2cdd02d: call   1f33f50 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetAt(unsigned int) const@plt>
    0x2cdd032: mov    r15,rax
    0x2cdd035: mov    esi,0x1
    0x2cdd03a: mov    rdi,rbx
    0x2cdd03d: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cdd042: mov    rdi,rbx
    0x2cdd045: mov    esi,ebp
    0x2cdd047: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd04c: mov    edx,0x1
    0x2cdd051: mov    rdi,rbx
    0x2cdd054: mov    esi,r12d
    0x2cdd057: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdd05c: test   r15,r15
    0x2cdd05f: je     2cdd072
    0x2cdd061: mov    esi,DWORD PTR [r15]
    0x2cdd064: mov    rdi,rbx
    0x2cdd067: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd06c: mov    r14d,0x1
    0x2cdd072: mov    eax,r14d
    0x2cdd075: pop    rbx
    0x2cdd076: pop    r12
    0x2cdd078: pop    r14
    0x2cdd07a: pop    r15
    0x2cdd07c: pop    rbp
    0x2cdd07d: ret
    */
    throw "TODO: reconstruct 0x2cdcfb0";
}
// XP2 pending 0x2cdd250
int32 GameCore::Lua::IPlayerTechs::lGetScienceYield(lua_State * L) {
    /* XP2 assembly
    0x2cdd250: mov    rsi,QWORD PTR [rip+0xe37c91]        # 3b14ee8 <GameCore::Player::Techs::GetScienceYield() const+0xf8a4e8>
    0x2cdd257: xor    edx,edx
    0x2cdd259: jmp    1ef0030 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Techs::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd250";
}
// XP2 pending 0x2cdd260
int32 GameCore::Lua::IPlayerTechs::lIsResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd260: mov    rsi,QWORD PTR [rip+0xe35aa9]        # 3b12d10 <GameCore::Player::Techs::IsResearchingTech(GameCore::TechTypes)+0xf87480>
    0x2cdd267: xor    edx,edx
    0x2cdd269: jmp    1e9e260 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cdd260";
}
// XP2 pending 0x2cdd270
int32 GameCore::Lua::IPlayerTechs::lGetResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd270: mov    rsi,QWORD PTR [rip+0xe3cc09]        # 3b19e80 <GameCore::Player::Techs::GetResearchingTech() const+0xf8f430>
    0x2cdd277: xor    edx,edx
    0x2cdd279: jmp    1efb240 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State*, GameCore::TechTypes (GameCore::Player::Techs::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd270";
}
// XP2 pending 0x2cdd280
int32 GameCore::Lua::IPlayerTechs::lGetResearchCost(lua_State * L) {
    /* XP2 assembly
    0x2cdd280: mov    rsi,QWORD PTR [rip+0xe39b59]        # 3b16de0 <GameCore::Player::Techs::GetResearchCost(GameCore::TechTypes) const+0xf8c130>
    0x2cdd287: xor    edx,edx
    0x2cdd289: jmp    1ede9e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<int, GameCore::TechTypes>(lua_State*, int (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd280";
}
// XP2 pending 0x2cdd290
int32 GameCore::Lua::IPlayerTechs::lGetResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x2cdd290: mov    rsi,QWORD PTR [rip+0xe33051]        # 3b102e8 <GameCore::Player::Techs::GetResearchProgress(GameCore::TechTypes) const+0xf85268>
    0x2cdd297: xor    edx,edx
    0x2cdd299: jmp    1e15b90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<FixedPointT<8u>, GameCore::TechTypes>(lua_State*, FixedPointT<8u> (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd290";
}
// XP2 pending 0x2cdd080
int32 GameCore::Lua::IPlayerTechs::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x2cdd080: push   rbx
    0x2cdd081: mov    rbx,rdi
    0x2cdd084: mov    esi,0x1
    0x2cdd089: mov    edx,0x1
    0x2cdd08e: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd093: mov    rdi,rax
    0x2cdd096: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x2cdd09b: mov    rdi,rbx
    0x2cdd09e: mov    esi,eax
    0x2cdd0a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd0a5: mov    eax,0x1
    0x2cdd0aa: pop    rbx
    0x2cdd0ab: ret
    */
    throw "TODO: reconstruct 0x2cdd080";
}
// XP2 pending 0x2cdd0b0
int32 GameCore::Lua::IPlayerTechs::lGetTurnsToResearch(lua_State * L) {
    /* XP2 assembly
    0x2cdd0b0: push   r14
    0x2cdd0b2: push   rbx
    0x2cdd0b3: push   rax
    0x2cdd0b4: mov    rbx,rdi
    0x2cdd0b7: mov    esi,0x1
    0x2cdd0bc: mov    edx,0x1
    0x2cdd0c1: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd0c6: mov    r14,rax
    0x2cdd0c9: mov    esi,0x2
    0x2cdd0ce: mov    rdi,rbx
    0x2cdd0d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd0d6: mov    rdi,r14
    0x2cdd0d9: mov    esi,eax
    0x2cdd0db: call   1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2cdd0e0: mov    rdi,rbx
    0x2cdd0e3: mov    esi,eax
    0x2cdd0e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd0ea: mov    eax,0x1
    0x2cdd0ef: add    rsp,0x8
    0x2cdd0f3: pop    rbx
    0x2cdd0f4: pop    r14
    0x2cdd0f6: ret
    */
    throw "TODO: reconstruct 0x2cdd0b0";
}
// XP2 pending 0x2cdd2a0
int32 GameCore::Lua::IPlayerTechs::lCanResearch(lua_State * L) {
    /* XP2 assembly
    0x2cdd2a0: mov    rsi,QWORD PTR [rip+0xe358b1]        # 3b12b58 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const+0xf86ba8>
    0x2cdd2a7: xor    edx,edx
    0x2cdd2a9: jmp    1f5ca50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd2a0";
}
// XP2 pending 0x2cdd2b0
int32 GameCore::Lua::IPlayerTechs::lHasTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd2b0: mov    rsi,QWORD PTR [rip+0xe2ae71]        # 3b08128 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const+0xf7d4c8>
    0x2cdd2b7: xor    edx,edx
    0x2cdd2b9: jmp    1f5ca50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd2b0";
}
// XP2 pending 0x2cdd2c0
int32 GameCore::Lua::IPlayerTechs::lSetTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd2c0: mov    rsi,QWORD PTR [rip+0xe2ab01]        # 3b07dc8 <GameCore::Player::Techs::SetTech(GameCore::TechTypes, bool)+0xf7ccd8>
    0x2cdd2c7: xor    edx,edx
    0x2cdd2c9: jmp    1f4dd50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes, bool>(lua_State*, void (GameCore::Player::Techs::*)(GameCore::TechTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cdd2c0";
}
// XP2 pending 0x2cdd2d0
int32 GameCore::Lua::IPlayerTechs::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x2cdd2d0: mov    rsi,QWORD PTR [rip+0xe2b741]        # 3b08a18 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const+0xf7c8a8>
    0x2cdd2d7: xor    edx,edx
    0x2cdd2d9: jmp    1f5ca50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdd2d0";
}
// XP2 pending 0x2cdd2e0
int32 GameCore::Lua::IPlayerTechs::lTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x2cdd2e0: mov    rsi,QWORD PTR [rip+0xe29e91]        # 3b07178 <GameCore::Player::Techs::TriggerBoost(GameCore::TechTypes, GameCore::BoostSource)+0xf7afb8>
    0x2cdd2e7: xor    edx,edx
    0x2cdd2e9: jmp    1fb2750 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes, GameCore::BoostSource>(lua_State*, void (GameCore::Player::Techs::*)(GameCore::TechTypes, GameCore::BoostSource))@plt>
    */
    throw "TODO: reconstruct 0x2cdd2e0";
}
// XP2 pending 0x2cdd2f0
int32 GameCore::Lua::IPlayerTechs::lReverseBoost(lua_State * L) {
    /* XP2 assembly
    0x2cdd2f0: mov    rsi,QWORD PTR [rip+0xe32be1]        # 3b0fed8 <GameCore::Player::Techs::ReverseBoost(GameCore::TechTypes)+0xf831c8>
    0x2cdd2f7: xor    edx,edx
    0x2cdd2f9: jmp    1f64430 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State*, void (GameCore::Player::Techs::*)(GameCore::TechTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cdd2f0";
}
// XP2 pending 0x2cdd300
int32 GameCore::Lua::IPlayerTechs::lSetResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x2cdd300: mov    rsi,QWORD PTR [rip+0xe2f461]        # 3b0c768 <GameCore::Player::Techs::SetResearchProgress(GameCore::TechTypes, FixedPointT<8u>)+0xf81a98>
    0x2cdd307: xor    edx,edx
    0x2cdd309: jmp    1f2e0b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes, FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cdd300";
}
// XP2 pending 0x2cdd100
int32 GameCore::Lua::IPlayerTechs::lSetResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd100: push   rbp
    0x2cdd101: push   r15
    0x2cdd103: push   r14
    0x2cdd105: push   rbx
    0x2cdd106: sub    rsp,0x58
    0x2cdd10a: mov    rbx,rdi
    0x2cdd10d: mov    esi,0x1
    0x2cdd112: mov    edx,0x1
    0x2cdd117: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd11c: mov    r14,rax
    0x2cdd11f: mov    esi,0x2
    0x2cdd124: mov    rdi,rbx
    0x2cdd127: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cdd12c: test   eax,eax
    0x2cdd12e: je     2cdd1c1
    0x2cdd134: mov    rbp,rsp
    0x2cdd137: mov    rdi,rbp
    0x2cdd13a: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cdd13f: mov    esi,0x2
    0x2cdd144: mov    rdi,rbx
    0x2cdd147: mov    rdx,rbp
    0x2cdd14a: call   1f78030 <GameCore::Lua::Utility::GetNumberOrHashArray(lua_State*, int, eastl::vector<int, eastl::allocator>&)@plt>
    0x2cdd14f: mov    rdi,rsp
    0x2cdd152: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cdd157: test   eax,eax
    0x2cdd159: je     2cdd1b7
    0x2cdd15b: mov    r15,rsp
    0x2cdd15e: mov    rdi,r15
    0x2cdd161: call   1ea0300 <eastl::vector<int, eastl::allocator>::data()@plt>
    0x2cdd166: mov    rbp,rax
    0x2cdd169: mov    rdi,r15
    0x2cdd16c: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cdd171: lea    rdi,[rsp+0x20]
    0x2cdd176: mov    rsi,rbp
    0x2cdd179: mov    edx,eax
    0x2cdd17b: call   1e8c610 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Queue(GameCore::TechTypes const*, unsigned int)@plt>
    0x2cdd180: mov    rdi,rbx
    0x2cdd183: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdd188: xor    ecx,ecx
    0x2cdd18a: cmp    eax,0x3
    0x2cdd18d: jl     2cdd19e
    0x2cdd18f: mov    esi,0x3
    0x2cdd194: mov    rdi,rbx
    0x2cdd197: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd19c: mov    ecx,eax
    0x2cdd19e: lea    rsi,[rsp+0x20]
    0x2cdd1a3: mov    rdi,r14
    0x2cdd1a6: mov    edx,ecx
    0x2cdd1a8: call   1f98340 <GameCore::Player::Techs::SetResearchingTech(GameCore::Utilities::Queue<GameCore::TechTypes, 4> const&, GameCore::Player::Techs::InsertMode)@plt>
    0x2cdd1ad: lea    rdi,[rsp+0x20]
    0x2cdd1b2: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x2cdd1b7: mov    rdi,rsp
    0x2cdd1ba: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cdd1bf: jmp    2cdd1f8
    0x2cdd1c1: mov    esi,0x2
    0x2cdd1c6: mov    rdi,rbx
    0x2cdd1c9: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdd1ce: mov    ebp,eax
    0x2cdd1d0: mov    rdi,rbx
    0x2cdd1d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdd1d8: xor    edx,edx
    0x2cdd1da: cmp    eax,0x3
    0x2cdd1dd: jl     2cdd1ee
    0x2cdd1df: mov    esi,0x3
    0x2cdd1e4: mov    rdi,rbx
    0x2cdd1e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd1ec: mov    edx,eax
    0x2cdd1ee: mov    rdi,r14
    0x2cdd1f1: mov    esi,ebp
    0x2cdd1f3: call   1fb7080 <GameCore::Player::Techs::SetResearchingTech(GameCore::TechTypes, GameCore::Player::Techs::InsertMode)@plt>
    0x2cdd1f8: mov    esi,0x2
    0x2cdd1fd: mov    rdi,rbx
    0x2cdd200: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd205: mov    eax,0x1
    0x2cdd20a: add    rsp,0x58
    0x2cdd20e: pop    rbx
    0x2cdd20f: pop    r14
    0x2cdd211: pop    r15
    0x2cdd213: pop    rbp
    0x2cdd214: ret
    0x2cdd215: jmp    2cdd217
    0x2cdd217: mov    rbx,rax
    0x2cdd21a: jmp    2cdd229
    0x2cdd21c: mov    rbx,rax
    0x2cdd21f: lea    rdi,[rsp+0x20]
    0x2cdd224: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x2cdd229: mov    rdi,rsp
    0x2cdd22c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cdd231: mov    rdi,rbx
    0x2cdd234: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cdd100";
}
// XP2 pending 0x2cdd310
int32 GameCore::Lua::IPlayerTechs::lChangeCurrentResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x2cdd310: mov    rsi,QWORD PTR [rip+0xe3d921]        # 3b1ac38 <GameCore::Player::Techs::ChangeCurrentResearchProgress(FixedPointT<8u>)+0xf90018>
    0x2cdd317: xor    edx,edx
    0x2cdd319: jmp    1ed4490 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Techs::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cdd310";
}
#endif // XP2 scaffold
