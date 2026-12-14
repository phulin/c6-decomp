
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerManager
// XP2 pending 0x2cdbae0
GameCore::Lua::IPlayerManager::IPlayerManager() {
    /* XP2 assembly
    0x2cdbae0: mov    rax,QWORD PTR [rip+0xe3e2e1]        # 3b19dc8 <vtable for GameCore::Lua::IPlayerManager+0x268c8>
    0x2cdbae7: add    rax,0x10
    0x2cdbaeb: mov    QWORD PTR [rdi],rax
    0x2cdbaee: ret
    */
    throw "TODO: reconstruct 0x2cdbae0";
}
// XP2 pending 0x2cdaaf0
void GameCore::Lua::IPlayerManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2cdaaf0: push   r15
    0x2cdaaf2: push   r14
    0x2cdaaf4: push   rbx
    0x2cdaaf5: mov    r14,rdi
    0x2cdaaf8: mov    r15,QWORD PTR [rip+0xe33e81]        # 3b0e980 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::ms_pkInitializer-0xf8868>
    0x2cdaaff: cmp    QWORD PTR [r15],0x0
    0x2cdab03: jne    2cdab4d
    0x2cdab05: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cdab0a: lea    rdx,[rip+0x2a7782]        # 2f82293 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0xb3>
    0x2cdab11: mov    edi,0x8
    0x2cdab16: mov    ecx,0x22
    0x2cdab1b: mov    r8d,0x33
    0x2cdab21: xor    r9d,r9d
    0x2cdab24: mov    esi,eax
    0x2cdab26: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cdab2b: mov    rbx,rax
    0x2cdab2e: mov    QWORD PTR [rbx],0x0
    0x2cdab35: mov    rdi,rbx
    0x2cdab38: call   1e26d40 <GameCore::Lua::IPlayerManager::IPlayerManager()@plt>
    0x2cdab3d: mov    rdi,QWORD PTR [r15]
    0x2cdab40: mov    QWORD PTR [r15],rbx
    0x2cdab43: test   rdi,rdi
    0x2cdab46: je     2cdab4d
    0x2cdab48: call   1e79f60 <operator delete(void*)@plt>
    0x2cdab4d: mov    rdi,r14
    0x2cdab50: pop    rbx
    0x2cdab51: pop    r14
    0x2cdab53: pop    r15
    0x2cdab55: jmp    1ea9250 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdaaf0";
}
// XP2 pending 0x2cdbc90
const char * GameCore::Lua::IPlayerManager::GetInstanceName() {
    /* XP2 assembly
    0x2cdbc90: lea    rax,[rip+0x2abf4f]        # 2f87be6 <GameSummaryRepository_CurrentVersion+0x576>
    0x2cdbc97: ret
    */
    throw "TODO: reconstruct 0x2cdbc90";
}
// XP2 pending 0x2cdab60
GameCore::Player::Manager * GameCore::Lua::IPlayerManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cdab60: push   rax
    0x2cdab61: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdab66: pop    rcx
    0x2cdab67: ret
    */
    throw "TODO: reconstruct 0x2cdab60";
}
// XP2 pending 0x2cdab70
void GameCore::Lua::IPlayerManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cdab70: push   rbx
    0x2cdab71: mov    rbx,rsi
    0x2cdab74: mov    rsi,QWORD PTR [rip+0xe31005]        # 3b0bb80 <GameCore::Lua::IPlayerManager::lGetWasEverAliveCount(lua_State*)+0xe30040>
    0x2cdab7b: lea    rdx,[rip+0x236f20]        # 2f11aa2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xb2>
    0x2cdab82: mov    rdi,rbx
    0x2cdab85: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdab8a: mov    rsi,QWORD PTR [rip+0xe3f08f]        # 3b19c20 <GameCore::Lua::IPlayerManager::lGetAliveMajorsCount(lua_State*)+0xe3e0d0>
    0x2cdab91: lea    rdx,[rip+0x236f1f]        # 2f11ab7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xc7>
    0x2cdab98: mov    rdi,rbx
    0x2cdab9b: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdaba0: mov    rsi,QWORD PTR [rip+0xe34219]        # 3b0edc0 <GameCore::Lua::IPlayerManager::lGetWasEverAliveMajorsCount(lua_State*)+0xe33260>
    0x2cdaba7: lea    rdx,[rip+0x236f1d]        # 2f11acb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xdb>
    0x2cdabae: mov    rdi,rbx
    0x2cdabb1: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdabb6: mov    rsi,QWORD PTR [rip+0xe3d3d3]        # 3b17f90 <GameCore::Lua::IPlayerManager::lGetAliveMinorsCount(lua_State*)+0xe3c420>
    0x2cdabbd: lea    rdx,[rip+0x236f22]        # 2f11ae6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xf6>
    0x2cdabc4: mov    rdi,rbx
    0x2cdabc7: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdabcc: mov    rsi,QWORD PTR [rip+0xe3eb5d]        # 3b19730 <GameCore::Lua::IPlayerManager::lGetAliveBarbariansCount(lua_State*)+0xe3dbb0>
    0x2cdabd3: lea    rdx,[rip+0x236f20]        # 2f11afa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x10a>
    0x2cdabda: mov    rdi,rbx
    0x2cdabdd: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdabe2: mov    rsi,QWORD PTR [rip+0xe3d1ef]        # 3b17dd8 <GameCore::Lua::IPlayerManager::lIsValid(lua_State*)+0xe3cff8>
    0x2cdabe9: lea    rdx,[rip+0x2a0d56]        # 2f7b946 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd6>
    0x2cdabf0: mov    rdi,rbx
    0x2cdabf3: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdabf8: mov    rsi,QWORD PTR [rip+0xe3c5d1]        # 3b171d0 <GameCore::Lua::IPlayerManager::lIsValidID(lua_State*)+0xe3c390>
    0x2cdabff: lea    rdx,[rip+0x2a76e0]        # 2f822e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x106>
    0x2cdac06: mov    rdi,rbx
    0x2cdac09: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac0e: mov    rsi,QWORD PTR [rip+0xe401eb]        # 3b1ae00 <GameCore::Lua::IPlayerManager::lIsAlive(lua_State*)+0xe3ff60>
    0x2cdac15: lea    rdx,[rip+0x287bb9]        # 2f627d5 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x1f5>
    0x2cdac1c: mov    rdi,rbx
    0x2cdac1f: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac24: mov    rsi,QWORD PTR [rip+0xe370cd]        # 3b11cf8 <GameCore::Lua::IPlayerManager::lWasEverAlive(lua_State*)+0xe36df8>
    0x2cdac2b: lea    rdx,[rip+0x287bae]        # 2f627e0 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x200>
    0x2cdac32: mov    rdi,rbx
    0x2cdac35: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac3a: mov    rsi,QWORD PTR [rip+0xe2c287]        # 3b06ec8 <GameCore::Lua::IPlayerManager::lGetPlayer(lua_State*)+0xe2bf68>
    0x2cdac41: lea    rdx,[rip+0x2a76a8]        # 2f822f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x110>
    0x2cdac48: mov    rdi,rbx
    0x2cdac4b: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac50: mov    rsi,QWORD PTR [rip+0xe45249]        # 3b1fea0 <GameCore::Lua::IPlayerManager::lGetAlive(lua_State*)+0xe44ed0>
    0x2cdac57: lea    rdx,[rip+0x236eb4]        # 2f11b12 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x122>
    0x2cdac5e: mov    rdi,rbx
    0x2cdac61: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac66: mov    rsi,QWORD PTR [rip+0xe39623]        # 3b14290 <GameCore::Lua::IPlayerManager::lGetAliveIDs(lua_State*)+0xe39210>
    0x2cdac6d: lea    rdx,[rip+0x236ea7]        # 2f11b1b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x12b>
    0x2cdac74: mov    rdi,rbx
    0x2cdac77: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac7c: mov    rsi,QWORD PTR [rip+0xe3fb7d]        # 3b1a800 <GameCore::Lua::IPlayerManager::lGetWasEverAlive(lua_State*)+0xe3f6e0>
    0x2cdac83: lea    rdx,[rip+0x236e9d]        # 2f11b27 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x137>
    0x2cdac8a: mov    rdi,rbx
    0x2cdac8d: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdac92: mov    rsi,QWORD PTR [rip+0xe3d73f]        # 3b183d8 <GameCore::Lua::IPlayerManager::lGetWasEverAliveIDs(lua_State*)+0xe3d208>
    0x2cdac99: lea    rdx,[rip+0x236e97]        # 2f11b37 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x147>
    0x2cdaca0: mov    rdi,rbx
    0x2cdaca3: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdaca8: mov    rsi,QWORD PTR [rip+0xe44ab9]        # 3b1f768 <GameCore::Lua::IPlayerManager::lGetAliveMajors(lua_State*)+0xe444f8>
    0x2cdacaf: lea    rdx,[rip+0x236e94]        # 2f11b4a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x15a>
    0x2cdacb6: mov    rdi,rbx
    0x2cdacb9: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdacbe: mov    rsi,QWORD PTR [rip+0xe2c36b]        # 3b07030 <GameCore::Lua::IPlayerManager::lGetAliveMajorIDs(lua_State*)+0xe2bd10>
    0x2cdacc5: lea    rdx,[rip+0x236e8d]        # 2f11b59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x169>
    0x2cdaccc: mov    rdi,rbx
    0x2cdaccf: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdacd4: mov    rsi,QWORD PTR [rip+0xe323ad]        # 3b0d088 <GameCore::Lua::IPlayerManager::lGetWasEverAliveMajors(lua_State*)+0xe31cc8>
    0x2cdacdb: lea    rdx,[rip+0x236e88]        # 2f11b6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x17a>
    0x2cdace2: mov    rdi,rbx
    0x2cdace5: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdacea: mov    rsi,QWORD PTR [rip+0xe2d56f]        # 3b08260 <GameCore::Lua::IPlayerManager::lGetWasEverAliveMajorIDs(lua_State*)+0xe2cdf0>
    0x2cdacf1: lea    rdx,[rip+0x236e88]        # 2f11b80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x190>
    0x2cdacf8: mov    rdi,rbx
    0x2cdacfb: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad00: mov    rsi,QWORD PTR [rip+0xe37c01]        # 3b12908 <GameCore::Lua::IPlayerManager::lGetAliveMinors(lua_State*)+0xe373f8>
    0x2cdad07: lea    rdx,[rip+0x236e8a]        # 2f11b98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1a8>
    0x2cdad0e: mov    rdi,rbx
    0x2cdad11: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad16: mov    rsi,QWORD PTR [rip+0xe2ef3b]        # 3b09c58 <GameCore::Lua::IPlayerManager::lGetAliveMinorIDs(lua_State*)+0xe2e698>
    0x2cdad1d: lea    rdx,[rip+0x236e83]        # 2f11ba7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1b7>
    0x2cdad24: mov    rdi,rbx
    0x2cdad27: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad2c: mov    rsi,QWORD PTR [rip+0xe3060d]        # 3b0b340 <GameCore::Lua::IPlayerManager::lGetAliveBarbarians(lua_State*)+0xe2fce0>
    0x2cdad33: lea    rdx,[rip+0x236e7e]        # 2f11bb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1c8>
    0x2cdad3a: mov    rdi,rbx
    0x2cdad3d: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad42: mov    rsi,QWORD PTR [rip+0xe404ff]        # 3b1b248 <GameCore::Lua::IPlayerManager::lGetAliveBarbarianIDs(lua_State*)+0xe3fb38>
    0x2cdad49: lea    rdx,[rip+0x236e7b]        # 2f11bcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1db>
    0x2cdad50: mov    rdi,rbx
    0x2cdad53: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad58: mov    rsi,QWORD PTR [rip+0xe318e1]        # 3b0c640 <GameCore::Lua::IPlayerManager::lSetLocalObserverTo(lua_State*)+0xe30e90>
    0x2cdad5f: lea    rdx,[rip+0x2a7594]        # 2f822fa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x11a>
    0x2cdad66: mov    rdi,rbx
    0x2cdad69: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad6e: mov    rsi,QWORD PTR [rip+0xe350c3]        # 3b0fe38 <GameCore::Lua::IPlayerManager::lSetLocalPlayerAndObserver(lua_State*)+0xe34658>
    0x2cdad75: lea    rdx,[rip+0x2a7591]        # 2f8230d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x12d>
    0x2cdad7c: mov    rdi,rbx
    0x2cdad7f: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad84: mov    rsi,QWORD PTR [rip+0xe3b885]        # 3b16610 <GameCore::Lua::IPlayerManager::lGetProperty(lua_State*)+0xe3ade0>
    0x2cdad8b: lea    rdx,[rip+0x22f09d]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2cdad92: mov    rdi,rbx
    0x2cdad95: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdad9a: mov    rsi,QWORD PTR [rip+0xe36d87]        # 3b11b28 <GameCore::Lua::IPlayerManager::lGetDefaultProperty(lua_State*)+0xe36238>
    0x2cdada1: lea    rdx,[rip+0x2a757f]        # 2f82327 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x147>
    0x2cdada8: mov    rdi,rbx
    0x2cdadab: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdadb0: mov    rsi,QWORD PTR [rip+0xe2dd01]        # 3b08ab8 <GameCore::Lua::IPlayerManager::lSetProperty(lua_State*)+0xe2d128>
    0x2cdadb7: lea    rdx,[rip+0x2a0409]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2cdadbe: mov    rdi,rbx
    0x2cdadc1: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdadc6: mov    rsi,QWORD PTR [rip+0xe2bbc3]        # 3b06990 <GameCore::Lua::IPlayerManager::lSetDefaultProperty(lua_State*)+0xe2af00>
    0x2cdadcd: lea    rdx,[rip+0x2a7566]        # 2f8233a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x15a>
    0x2cdadd4: mov    rdi,rbx
    0x2cdadd7: pop    rbx
    0x2cdadd8: jmp    1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdab70";
}
// XP2 pending 0x2cdbb40
int32 GameCore::Lua::IPlayerManager::lGetWasEverAliveCount(lua_State * L) {
    /* XP2 assembly
    0x2cdbb40: mov    rsi,QWORD PTR [rip+0xe445e1]        # 3b20128 <GameCore::Player::Manager::GetWasEverAliveCount() const+0x1a66328>
    0x2cdbb47: xor    edx,edx
    0x2cdbb49: jmp    1e109f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbb40";
}
// XP2 pending 0x2cdbb50
int32 GameCore::Lua::IPlayerManager::lGetAliveMajorsCount(lua_State * L) {
    /* XP2 assembly
    0x2cdbb50: mov    rsi,QWORD PTR [rip+0xe46141]        # 3b21c98 <GameCore::Player::Manager::GetAliveMajorsCount() const+0x1ab3a98>
    0x2cdbb57: xor    edx,edx
    0x2cdbb59: jmp    1e109f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbb50";
}
// XP2 pending 0x2cdbb60
int32 GameCore::Lua::IPlayerManager::lGetWasEverAliveMajorsCount(lua_State * L) {
    /* XP2 assembly
    0x2cdbb60: mov    rsi,QWORD PTR [rip+0xe42301]        # 3b1de68 <GameCore::Player::Manager::GetWasEverAliveMajorsCount() const+0x1a04f78>
    0x2cdbb67: xor    edx,edx
    0x2cdbb69: jmp    1e109f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbb60";
}
// XP2 pending 0x2cdbb70
int32 GameCore::Lua::IPlayerManager::lGetAliveMinorsCount(lua_State * L) {
    /* XP2 assembly
    0x2cdbb70: mov    rsi,QWORD PTR [rip+0xe30891]        # 3b0c408 <GameCore::Player::Manager::GetAliveMinorsCount() const+0x1a2bd88>
    0x2cdbb77: xor    edx,edx
    0x2cdbb79: jmp    1e109f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbb70";
}
// XP2 pending 0x2cdbb80
int32 GameCore::Lua::IPlayerManager::lGetAliveBarbariansCount(lua_State * L) {
    /* XP2 assembly
    0x2cdbb80: mov    rsi,QWORD PTR [rip+0xe341f9]        # 3b0fd80 <GameCore::Player::Manager::GetAliveBarbariansCount() const+0xe34190>
    0x2cdbb87: xor    edx,edx
    0x2cdbb89: jmp    1e109f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbb80";
}
// XP2 pending 0x2cdade0
int32 GameCore::Lua::IPlayerManager::lIsValid(lua_State * L) {
    /* XP2 assembly
    0x2cdade0: push   rbp
    0x2cdade1: push   r14
    0x2cdade3: push   rbx
    0x2cdade4: mov    rbx,rdi
    0x2cdade7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdadec: xor    ebp,ebp
    0x2cdadee: test   eax,eax
    0x2cdadf0: jle    2cdae20
    0x2cdadf2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdadf7: mov    r14,rax
    0x2cdadfa: mov    rdi,r14
    0x2cdadfd: call   1e17030 <GameCore::Player::Manager::IsInitialized() const@plt>
    0x2cdae02: test   al,al
    0x2cdae04: je     2cdae20
    0x2cdae06: mov    esi,0x1
    0x2cdae0b: mov    rdi,rbx
    0x2cdae0e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdae13: mov    rdi,r14
    0x2cdae16: mov    esi,eax
    0x2cdae18: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cdae1d: movzx  ebp,al
    0x2cdae20: mov    rdi,rbx
    0x2cdae23: mov    esi,ebp
    0x2cdae25: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdae2a: mov    eax,0x1
    0x2cdae2f: pop    rbx
    0x2cdae30: pop    r14
    0x2cdae32: pop    rbp
    0x2cdae33: ret
    */
    throw "TODO: reconstruct 0x2cdade0";
}
// XP2 pending 0x2cdae40
int32 GameCore::Lua::IPlayerManager::lIsValidID(lua_State * L) {
    /* XP2 assembly
    0x2cdae40: push   rbp
    0x2cdae41: push   r14
    0x2cdae43: push   rbx
    0x2cdae44: mov    rbx,rdi
    0x2cdae47: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdae4c: xor    ebp,ebp
    0x2cdae4e: test   eax,eax
    0x2cdae50: jle    2cdae80
    0x2cdae52: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdae57: mov    r14,rax
    0x2cdae5a: mov    rdi,r14
    0x2cdae5d: call   1e17030 <GameCore::Player::Manager::IsInitialized() const@plt>
    0x2cdae62: test   al,al
    0x2cdae64: je     2cdae80
    0x2cdae66: mov    esi,0x1
    0x2cdae6b: mov    rdi,rbx
    0x2cdae6e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdae73: mov    rdi,r14
    0x2cdae76: mov    esi,eax
    0x2cdae78: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2cdae7d: movzx  ebp,al
    0x2cdae80: mov    rdi,rbx
    0x2cdae83: mov    esi,ebp
    0x2cdae85: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdae8a: mov    eax,0x1
    0x2cdae8f: pop    rbx
    0x2cdae90: pop    r14
    0x2cdae92: pop    rbp
    0x2cdae93: ret
    */
    throw "TODO: reconstruct 0x2cdae40";
}
// XP2 pending 0x2cdaea0
int32 GameCore::Lua::IPlayerManager::lIsAlive(lua_State * L) {
    /* XP2 assembly
    0x2cdaea0: push   rbp
    0x2cdaea1: push   r14
    0x2cdaea3: push   rbx
    0x2cdaea4: mov    rbx,rdi
    0x2cdaea7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdaeac: xor    ebp,ebp
    0x2cdaeae: test   eax,eax
    0x2cdaeb0: jle    2cdaee0
    0x2cdaeb2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdaeb7: mov    r14,rax
    0x2cdaeba: mov    rdi,r14
    0x2cdaebd: call   1e17030 <GameCore::Player::Manager::IsInitialized() const@plt>
    0x2cdaec2: test   al,al
    0x2cdaec4: je     2cdaee0
    0x2cdaec6: mov    esi,0x1
    0x2cdaecb: mov    rdi,rbx
    0x2cdaece: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdaed3: mov    rdi,r14
    0x2cdaed6: mov    esi,eax
    0x2cdaed8: call   1e89020 <GameCore::Player::Manager::IsAlive(GameCore::PlayerTypes) const@plt>
    0x2cdaedd: movzx  ebp,al
    0x2cdaee0: mov    rdi,rbx
    0x2cdaee3: mov    esi,ebp
    0x2cdaee5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdaeea: mov    eax,0x1
    0x2cdaeef: pop    rbx
    0x2cdaef0: pop    r14
    0x2cdaef2: pop    rbp
    0x2cdaef3: ret
    */
    throw "TODO: reconstruct 0x2cdaea0";
}
// XP2 pending 0x2cdaf00
int32 GameCore::Lua::IPlayerManager::lWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x2cdaf00: push   rbp
    0x2cdaf01: push   r14
    0x2cdaf03: push   rbx
    0x2cdaf04: mov    rbx,rdi
    0x2cdaf07: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdaf0c: xor    ebp,ebp
    0x2cdaf0e: test   eax,eax
    0x2cdaf10: jle    2cdaf40
    0x2cdaf12: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdaf17: mov    r14,rax
    0x2cdaf1a: mov    rdi,r14
    0x2cdaf1d: call   1e17030 <GameCore::Player::Manager::IsInitialized() const@plt>
    0x2cdaf22: test   al,al
    0x2cdaf24: je     2cdaf40
    0x2cdaf26: mov    esi,0x1
    0x2cdaf2b: mov    rdi,rbx
    0x2cdaf2e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdaf33: mov    rdi,r14
    0x2cdaf36: mov    esi,eax
    0x2cdaf38: call   1f05840 <GameCore::Player::Manager::WasEverAlive(GameCore::PlayerTypes) const@plt>
    0x2cdaf3d: movzx  ebp,al
    0x2cdaf40: mov    rdi,rbx
    0x2cdaf43: mov    esi,ebp
    0x2cdaf45: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdaf4a: mov    eax,0x1
    0x2cdaf4f: pop    rbx
    0x2cdaf50: pop    r14
    0x2cdaf52: pop    rbp
    0x2cdaf53: ret
    */
    throw "TODO: reconstruct 0x2cdaf00";
}
// XP2 pending 0x2cdaf60
int32 GameCore::Lua::IPlayerManager::lGetPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cdaf60: push   rbp
    0x2cdaf61: push   r15
    0x2cdaf63: push   r14
    0x2cdaf65: push   rbx
    0x2cdaf66: push   rax
    0x2cdaf67: mov    rbx,rdi
    0x2cdaf6a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdaf6f: xor    r14d,r14d
    0x2cdaf72: test   eax,eax
    0x2cdaf74: jle    2cdafba
    0x2cdaf76: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdaf7b: mov    rbp,rax
    0x2cdaf7e: mov    rdi,rbp
    0x2cdaf81: call   1e17030 <GameCore::Player::Manager::IsInitialized() const@plt>
    0x2cdaf86: test   al,al
    0x2cdaf88: je     2cdafba
    0x2cdaf8a: mov    esi,0x1
    0x2cdaf8f: mov    rdi,rbx
    0x2cdaf92: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdaf97: mov    r15d,eax
    0x2cdaf9a: mov    rdi,rbp
    0x2cdaf9d: mov    esi,r15d
    0x2cdafa0: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cdafa5: test   al,al
    0x2cdafa7: je     2cdafba
    0x2cdafa9: mov    rdi,rbx
    0x2cdafac: mov    esi,r15d
    0x2cdafaf: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdafb4: mov    r14d,0x1
    0x2cdafba: mov    eax,r14d
    0x2cdafbd: add    rsp,0x8
    0x2cdafc1: pop    rbx
    0x2cdafc2: pop    r14
    0x2cdafc4: pop    r15
    0x2cdafc6: pop    rbp
    0x2cdafc7: ret
    */
    throw "TODO: reconstruct 0x2cdaf60";
}
// XP2 pending 0x2cdafd0
int32 GameCore::Lua::IPlayerManager::lGetAlive(lua_State * L) {
    /* XP2 assembly
    0x2cdafd0: push   rbp
    0x2cdafd1: push   r15
    0x2cdafd3: push   r14
    0x2cdafd5: push   r12
    0x2cdafd7: push   rbx
    0x2cdafd8: mov    r14,rdi
    0x2cdafdb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdafe0: mov    rbx,rax
    0x2cdafe3: mov    rdi,rbx
    0x2cdafe6: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2cdafeb: mov    rdi,rax
    0x2cdafee: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdaff3: xor    edx,edx
    0x2cdaff5: mov    rdi,r14
    0x2cdaff8: mov    esi,eax
    0x2cdaffa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdafff: mov    rdi,rbx
    0x2cdb002: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2cdb007: mov    r15,rax
    0x2cdb00a: mov    rdi,r15
    0x2cdb00d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb012: mov    rbx,rax
    0x2cdb015: mov    rdi,r15
    0x2cdb018: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb01d: mov    r15,rax
    0x2cdb020: cmp    rbx,r15
    0x2cdb023: je     2cdb063
    0x2cdb025: mov    r12d,0x1
    0x2cdb02b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb030: mov    rdi,QWORD PTR [rbx]
    0x2cdb033: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdb038: mov    rdi,r14
    0x2cdb03b: mov    esi,eax
    0x2cdb03d: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdb042: lea    ebp,[r12+0x1]
    0x2cdb047: mov    esi,0xfffffffe
    0x2cdb04c: mov    rdi,r14
    0x2cdb04f: mov    edx,r12d
    0x2cdb052: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb057: add    rbx,0x8
    0x2cdb05b: mov    r12d,ebp
    0x2cdb05e: cmp    r15,rbx
    0x2cdb061: jne    2cdb030
    0x2cdb063: mov    eax,0x1
    0x2cdb068: pop    rbx
    0x2cdb069: pop    r12
    0x2cdb06b: pop    r14
    0x2cdb06d: pop    r15
    0x2cdb06f: pop    rbp
    0x2cdb070: ret
    */
    throw "TODO: reconstruct 0x2cdafd0";
}
// XP2 pending 0x2cdb080
int32 GameCore::Lua::IPlayerManager::lGetAliveIDs(lua_State * L) {
    /* XP2 assembly
    0x2cdb080: push   rbp
    0x2cdb081: push   r15
    0x2cdb083: push   r14
    0x2cdb085: push   r12
    0x2cdb087: push   rbx
    0x2cdb088: mov    r14,rdi
    0x2cdb08b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb090: mov    rbx,rax
    0x2cdb093: mov    rdi,rbx
    0x2cdb096: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2cdb09b: mov    rdi,rax
    0x2cdb09e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb0a3: xor    edx,edx
    0x2cdb0a5: mov    rdi,r14
    0x2cdb0a8: mov    esi,eax
    0x2cdb0aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb0af: mov    rdi,rbx
    0x2cdb0b2: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2cdb0b7: mov    r15,rax
    0x2cdb0ba: mov    rdi,r15
    0x2cdb0bd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb0c2: mov    rbx,rax
    0x2cdb0c5: mov    rdi,r15
    0x2cdb0c8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb0cd: mov    r15,rax
    0x2cdb0d0: cmp    rbx,r15
    0x2cdb0d3: je     2cdb10b
    0x2cdb0d5: mov    r12d,0x1
    0x2cdb0db: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb0e0: mov    esi,DWORD PTR [rbx]
    0x2cdb0e2: mov    rdi,r14
    0x2cdb0e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdb0ea: lea    ebp,[r12+0x1]
    0x2cdb0ef: mov    esi,0xfffffffe
    0x2cdb0f4: mov    rdi,r14
    0x2cdb0f7: mov    edx,r12d
    0x2cdb0fa: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb0ff: add    rbx,0x4
    0x2cdb103: mov    r12d,ebp
    0x2cdb106: cmp    r15,rbx
    0x2cdb109: jne    2cdb0e0
    0x2cdb10b: mov    eax,0x1
    0x2cdb110: pop    rbx
    0x2cdb111: pop    r12
    0x2cdb113: pop    r14
    0x2cdb115: pop    r15
    0x2cdb117: pop    rbp
    0x2cdb118: ret
    */
    throw "TODO: reconstruct 0x2cdb080";
}
// XP2 pending 0x2cdb120
int32 GameCore::Lua::IPlayerManager::lGetWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x2cdb120: push   rbp
    0x2cdb121: push   r15
    0x2cdb123: push   r14
    0x2cdb125: push   r12
    0x2cdb127: push   rbx
    0x2cdb128: mov    r14,rdi
    0x2cdb12b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb130: mov    rbx,rax
    0x2cdb133: mov    rdi,rbx
    0x2cdb136: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2cdb13b: mov    rdi,rax
    0x2cdb13e: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb143: xor    edx,edx
    0x2cdb145: mov    rdi,r14
    0x2cdb148: mov    esi,eax
    0x2cdb14a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb14f: mov    rdi,rbx
    0x2cdb152: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2cdb157: mov    r15,rax
    0x2cdb15a: mov    rdi,r15
    0x2cdb15d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb162: mov    rbx,rax
    0x2cdb165: mov    rdi,r15
    0x2cdb168: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb16d: mov    r15,rax
    0x2cdb170: cmp    rbx,r15
    0x2cdb173: je     2cdb1b3
    0x2cdb175: mov    r12d,0x1
    0x2cdb17b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb180: mov    rdi,QWORD PTR [rbx]
    0x2cdb183: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdb188: mov    rdi,r14
    0x2cdb18b: mov    esi,eax
    0x2cdb18d: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdb192: lea    ebp,[r12+0x1]
    0x2cdb197: mov    esi,0xfffffffe
    0x2cdb19c: mov    rdi,r14
    0x2cdb19f: mov    edx,r12d
    0x2cdb1a2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb1a7: add    rbx,0x8
    0x2cdb1ab: mov    r12d,ebp
    0x2cdb1ae: cmp    r15,rbx
    0x2cdb1b1: jne    2cdb180
    0x2cdb1b3: mov    eax,0x1
    0x2cdb1b8: pop    rbx
    0x2cdb1b9: pop    r12
    0x2cdb1bb: pop    r14
    0x2cdb1bd: pop    r15
    0x2cdb1bf: pop    rbp
    0x2cdb1c0: ret
    */
    throw "TODO: reconstruct 0x2cdb120";
}
// XP2 pending 0x2cdb1d0
int32 GameCore::Lua::IPlayerManager::lGetWasEverAliveIDs(lua_State * L) {
    /* XP2 assembly
    0x2cdb1d0: push   rbp
    0x2cdb1d1: push   r15
    0x2cdb1d3: push   r14
    0x2cdb1d5: push   r12
    0x2cdb1d7: push   rbx
    0x2cdb1d8: mov    r14,rdi
    0x2cdb1db: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb1e0: mov    rbx,rax
    0x2cdb1e3: mov    rdi,rbx
    0x2cdb1e6: call   1e8f900 <GameCore::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x2cdb1eb: mov    rdi,rax
    0x2cdb1ee: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb1f3: xor    edx,edx
    0x2cdb1f5: mov    rdi,r14
    0x2cdb1f8: mov    esi,eax
    0x2cdb1fa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb1ff: mov    rdi,rbx
    0x2cdb202: call   1e8f900 <GameCore::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x2cdb207: mov    r15,rax
    0x2cdb20a: mov    rdi,r15
    0x2cdb20d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb212: mov    rbx,rax
    0x2cdb215: mov    rdi,r15
    0x2cdb218: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb21d: mov    r15,rax
    0x2cdb220: cmp    rbx,r15
    0x2cdb223: je     2cdb25b
    0x2cdb225: mov    r12d,0x1
    0x2cdb22b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb230: mov    esi,DWORD PTR [rbx]
    0x2cdb232: mov    rdi,r14
    0x2cdb235: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdb23a: lea    ebp,[r12+0x1]
    0x2cdb23f: mov    esi,0xfffffffe
    0x2cdb244: mov    rdi,r14
    0x2cdb247: mov    edx,r12d
    0x2cdb24a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb24f: add    rbx,0x4
    0x2cdb253: mov    r12d,ebp
    0x2cdb256: cmp    r15,rbx
    0x2cdb259: jne    2cdb230
    0x2cdb25b: mov    eax,0x1
    0x2cdb260: pop    rbx
    0x2cdb261: pop    r12
    0x2cdb263: pop    r14
    0x2cdb265: pop    r15
    0x2cdb267: pop    rbp
    0x2cdb268: ret
    */
    throw "TODO: reconstruct 0x2cdb1d0";
}
// XP2 pending 0x2cdb270
int32 GameCore::Lua::IPlayerManager::lGetAliveMajors(lua_State * L) {
    /* XP2 assembly
    0x2cdb270: push   rbp
    0x2cdb271: push   r15
    0x2cdb273: push   r14
    0x2cdb275: push   r12
    0x2cdb277: push   rbx
    0x2cdb278: mov    r14,rdi
    0x2cdb27b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb280: mov    rbx,rax
    0x2cdb283: mov    rdi,rbx
    0x2cdb286: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2cdb28b: mov    rdi,rax
    0x2cdb28e: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb293: xor    edx,edx
    0x2cdb295: mov    rdi,r14
    0x2cdb298: mov    esi,eax
    0x2cdb29a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb29f: mov    rdi,rbx
    0x2cdb2a2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2cdb2a7: mov    r15,rax
    0x2cdb2aa: mov    rdi,r15
    0x2cdb2ad: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb2b2: mov    rbx,rax
    0x2cdb2b5: mov    rdi,r15
    0x2cdb2b8: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb2bd: mov    r15,rax
    0x2cdb2c0: cmp    rbx,r15
    0x2cdb2c3: je     2cdb303
    0x2cdb2c5: mov    r12d,0x1
    0x2cdb2cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb2d0: mov    rdi,QWORD PTR [rbx]
    0x2cdb2d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdb2d8: mov    rdi,r14
    0x2cdb2db: mov    esi,eax
    0x2cdb2dd: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdb2e2: lea    ebp,[r12+0x1]
    0x2cdb2e7: mov    esi,0xfffffffe
    0x2cdb2ec: mov    rdi,r14
    0x2cdb2ef: mov    edx,r12d
    0x2cdb2f2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb2f7: add    rbx,0x8
    0x2cdb2fb: mov    r12d,ebp
    0x2cdb2fe: cmp    r15,rbx
    0x2cdb301: jne    2cdb2d0
    0x2cdb303: mov    eax,0x1
    0x2cdb308: pop    rbx
    0x2cdb309: pop    r12
    0x2cdb30b: pop    r14
    0x2cdb30d: pop    r15
    0x2cdb30f: pop    rbp
    0x2cdb310: ret
    */
    throw "TODO: reconstruct 0x2cdb270";
}
// XP2 pending 0x2cdb320
int32 GameCore::Lua::IPlayerManager::lGetAliveMajorIDs(lua_State * L) {
    /* XP2 assembly
    0x2cdb320: push   rbp
    0x2cdb321: push   r15
    0x2cdb323: push   r14
    0x2cdb325: push   r12
    0x2cdb327: push   rbx
    0x2cdb328: mov    r14,rdi
    0x2cdb32b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb330: mov    rbx,rax
    0x2cdb333: mov    rdi,rbx
    0x2cdb336: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2cdb33b: mov    rdi,rax
    0x2cdb33e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb343: xor    edx,edx
    0x2cdb345: mov    rdi,r14
    0x2cdb348: mov    esi,eax
    0x2cdb34a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb34f: mov    rdi,rbx
    0x2cdb352: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2cdb357: mov    r15,rax
    0x2cdb35a: mov    rdi,r15
    0x2cdb35d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb362: mov    rbx,rax
    0x2cdb365: mov    rdi,r15
    0x2cdb368: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb36d: mov    r15,rax
    0x2cdb370: cmp    rbx,r15
    0x2cdb373: je     2cdb3ab
    0x2cdb375: mov    r12d,0x1
    0x2cdb37b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb380: mov    esi,DWORD PTR [rbx]
    0x2cdb382: mov    rdi,r14
    0x2cdb385: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdb38a: lea    ebp,[r12+0x1]
    0x2cdb38f: mov    esi,0xfffffffe
    0x2cdb394: mov    rdi,r14
    0x2cdb397: mov    edx,r12d
    0x2cdb39a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb39f: add    rbx,0x4
    0x2cdb3a3: mov    r12d,ebp
    0x2cdb3a6: cmp    r15,rbx
    0x2cdb3a9: jne    2cdb380
    0x2cdb3ab: mov    eax,0x1
    0x2cdb3b0: pop    rbx
    0x2cdb3b1: pop    r12
    0x2cdb3b3: pop    r14
    0x2cdb3b5: pop    r15
    0x2cdb3b7: pop    rbp
    0x2cdb3b8: ret
    */
    throw "TODO: reconstruct 0x2cdb320";
}
// XP2 pending 0x2cdb3c0
int32 GameCore::Lua::IPlayerManager::lGetWasEverAliveMajors(lua_State * L) {
    /* XP2 assembly
    0x2cdb3c0: push   rbp
    0x2cdb3c1: push   r15
    0x2cdb3c3: push   r14
    0x2cdb3c5: push   r12
    0x2cdb3c7: push   rbx
    0x2cdb3c8: mov    r14,rdi
    0x2cdb3cb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb3d0: mov    rbx,rax
    0x2cdb3d3: mov    rdi,rbx
    0x2cdb3d6: call   1e9cab0 <GameCore::Player::Manager::GetWasEverAliveMajors() const@plt>
    0x2cdb3db: mov    rdi,rax
    0x2cdb3de: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb3e3: xor    edx,edx
    0x2cdb3e5: mov    rdi,r14
    0x2cdb3e8: mov    esi,eax
    0x2cdb3ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb3ef: mov    rdi,rbx
    0x2cdb3f2: call   1e9cab0 <GameCore::Player::Manager::GetWasEverAliveMajors() const@plt>
    0x2cdb3f7: mov    r15,rax
    0x2cdb3fa: mov    rdi,r15
    0x2cdb3fd: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb402: mov    rbx,rax
    0x2cdb405: mov    rdi,r15
    0x2cdb408: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb40d: mov    r15,rax
    0x2cdb410: cmp    rbx,r15
    0x2cdb413: je     2cdb453
    0x2cdb415: mov    r12d,0x1
    0x2cdb41b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb420: mov    rdi,QWORD PTR [rbx]
    0x2cdb423: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdb428: mov    rdi,r14
    0x2cdb42b: mov    esi,eax
    0x2cdb42d: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdb432: lea    ebp,[r12+0x1]
    0x2cdb437: mov    esi,0xfffffffe
    0x2cdb43c: mov    rdi,r14
    0x2cdb43f: mov    edx,r12d
    0x2cdb442: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb447: add    rbx,0x8
    0x2cdb44b: mov    r12d,ebp
    0x2cdb44e: cmp    r15,rbx
    0x2cdb451: jne    2cdb420
    0x2cdb453: mov    eax,0x1
    0x2cdb458: pop    rbx
    0x2cdb459: pop    r12
    0x2cdb45b: pop    r14
    0x2cdb45d: pop    r15
    0x2cdb45f: pop    rbp
    0x2cdb460: ret
    */
    throw "TODO: reconstruct 0x2cdb3c0";
}
// XP2 pending 0x2cdb470
int32 GameCore::Lua::IPlayerManager::lGetWasEverAliveMajorIDs(lua_State * L) {
    /* XP2 assembly
    0x2cdb470: push   rbp
    0x2cdb471: push   r15
    0x2cdb473: push   r14
    0x2cdb475: push   r12
    0x2cdb477: push   rbx
    0x2cdb478: mov    r14,rdi
    0x2cdb47b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb480: mov    rbx,rax
    0x2cdb483: mov    rdi,rbx
    0x2cdb486: call   1e4ff40 <GameCore::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x2cdb48b: mov    rdi,rax
    0x2cdb48e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb493: xor    edx,edx
    0x2cdb495: mov    rdi,r14
    0x2cdb498: mov    esi,eax
    0x2cdb49a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb49f: mov    rdi,rbx
    0x2cdb4a2: call   1e4ff40 <GameCore::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x2cdb4a7: mov    r15,rax
    0x2cdb4aa: mov    rdi,r15
    0x2cdb4ad: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb4b2: mov    rbx,rax
    0x2cdb4b5: mov    rdi,r15
    0x2cdb4b8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb4bd: mov    r15,rax
    0x2cdb4c0: cmp    rbx,r15
    0x2cdb4c3: je     2cdb4fb
    0x2cdb4c5: mov    r12d,0x1
    0x2cdb4cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb4d0: mov    esi,DWORD PTR [rbx]
    0x2cdb4d2: mov    rdi,r14
    0x2cdb4d5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdb4da: lea    ebp,[r12+0x1]
    0x2cdb4df: mov    esi,0xfffffffe
    0x2cdb4e4: mov    rdi,r14
    0x2cdb4e7: mov    edx,r12d
    0x2cdb4ea: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb4ef: add    rbx,0x4
    0x2cdb4f3: mov    r12d,ebp
    0x2cdb4f6: cmp    r15,rbx
    0x2cdb4f9: jne    2cdb4d0
    0x2cdb4fb: mov    eax,0x1
    0x2cdb500: pop    rbx
    0x2cdb501: pop    r12
    0x2cdb503: pop    r14
    0x2cdb505: pop    r15
    0x2cdb507: pop    rbp
    0x2cdb508: ret
    */
    throw "TODO: reconstruct 0x2cdb470";
}
// XP2 pending 0x2cdb510
int32 GameCore::Lua::IPlayerManager::lGetAliveMinors(lua_State * L) {
    /* XP2 assembly
    0x2cdb510: push   rbp
    0x2cdb511: push   r15
    0x2cdb513: push   r14
    0x2cdb515: push   r12
    0x2cdb517: push   rbx
    0x2cdb518: mov    r14,rdi
    0x2cdb51b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb520: mov    rbx,rax
    0x2cdb523: mov    rdi,rbx
    0x2cdb526: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x2cdb52b: mov    rdi,rax
    0x2cdb52e: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb533: xor    edx,edx
    0x2cdb535: mov    rdi,r14
    0x2cdb538: mov    esi,eax
    0x2cdb53a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb53f: mov    rdi,rbx
    0x2cdb542: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x2cdb547: mov    r15,rax
    0x2cdb54a: mov    rdi,r15
    0x2cdb54d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb552: mov    rbx,rax
    0x2cdb555: mov    rdi,r15
    0x2cdb558: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb55d: mov    r15,rax
    0x2cdb560: cmp    rbx,r15
    0x2cdb563: je     2cdb5a3
    0x2cdb565: mov    r12d,0x1
    0x2cdb56b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb570: mov    rdi,QWORD PTR [rbx]
    0x2cdb573: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdb578: mov    rdi,r14
    0x2cdb57b: mov    esi,eax
    0x2cdb57d: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdb582: lea    ebp,[r12+0x1]
    0x2cdb587: mov    esi,0xfffffffe
    0x2cdb58c: mov    rdi,r14
    0x2cdb58f: mov    edx,r12d
    0x2cdb592: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb597: add    rbx,0x8
    0x2cdb59b: mov    r12d,ebp
    0x2cdb59e: cmp    r15,rbx
    0x2cdb5a1: jne    2cdb570
    0x2cdb5a3: mov    eax,0x1
    0x2cdb5a8: pop    rbx
    0x2cdb5a9: pop    r12
    0x2cdb5ab: pop    r14
    0x2cdb5ad: pop    r15
    0x2cdb5af: pop    rbp
    0x2cdb5b0: ret
    */
    throw "TODO: reconstruct 0x2cdb510";
}
// XP2 pending 0x2cdb5c0
int32 GameCore::Lua::IPlayerManager::lGetAliveMinorIDs(lua_State * L) {
    /* XP2 assembly
    0x2cdb5c0: push   rbp
    0x2cdb5c1: push   r15
    0x2cdb5c3: push   r14
    0x2cdb5c5: push   r12
    0x2cdb5c7: push   rbx
    0x2cdb5c8: mov    r14,rdi
    0x2cdb5cb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb5d0: mov    rbx,rax
    0x2cdb5d3: mov    rdi,rbx
    0x2cdb5d6: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x2cdb5db: mov    rdi,rax
    0x2cdb5de: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb5e3: xor    edx,edx
    0x2cdb5e5: mov    rdi,r14
    0x2cdb5e8: mov    esi,eax
    0x2cdb5ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb5ef: mov    rdi,rbx
    0x2cdb5f2: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x2cdb5f7: mov    r15,rax
    0x2cdb5fa: mov    rdi,r15
    0x2cdb5fd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb602: mov    rbx,rax
    0x2cdb605: mov    rdi,r15
    0x2cdb608: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb60d: mov    r15,rax
    0x2cdb610: cmp    rbx,r15
    0x2cdb613: je     2cdb64b
    0x2cdb615: mov    r12d,0x1
    0x2cdb61b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb620: mov    esi,DWORD PTR [rbx]
    0x2cdb622: mov    rdi,r14
    0x2cdb625: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdb62a: lea    ebp,[r12+0x1]
    0x2cdb62f: mov    esi,0xfffffffe
    0x2cdb634: mov    rdi,r14
    0x2cdb637: mov    edx,r12d
    0x2cdb63a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb63f: add    rbx,0x4
    0x2cdb643: mov    r12d,ebp
    0x2cdb646: cmp    r15,rbx
    0x2cdb649: jne    2cdb620
    0x2cdb64b: mov    eax,0x1
    0x2cdb650: pop    rbx
    0x2cdb651: pop    r12
    0x2cdb653: pop    r14
    0x2cdb655: pop    r15
    0x2cdb657: pop    rbp
    0x2cdb658: ret
    */
    throw "TODO: reconstruct 0x2cdb5c0";
}
// XP2 pending 0x2cdb660
int32 GameCore::Lua::IPlayerManager::lGetAliveBarbarians(lua_State * L) {
    /* XP2 assembly
    0x2cdb660: push   rbp
    0x2cdb661: push   r15
    0x2cdb663: push   r14
    0x2cdb665: push   r12
    0x2cdb667: push   rbx
    0x2cdb668: mov    r14,rdi
    0x2cdb66b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb670: mov    rbx,rax
    0x2cdb673: mov    rdi,rbx
    0x2cdb676: call   1f6f490 <GameCore::Player::Manager::GetAliveBarbarians() const@plt>
    0x2cdb67b: mov    rdi,rax
    0x2cdb67e: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb683: xor    edx,edx
    0x2cdb685: mov    rdi,r14
    0x2cdb688: mov    esi,eax
    0x2cdb68a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb68f: mov    rdi,rbx
    0x2cdb692: call   1f6f490 <GameCore::Player::Manager::GetAliveBarbarians() const@plt>
    0x2cdb697: mov    r15,rax
    0x2cdb69a: mov    rdi,r15
    0x2cdb69d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb6a2: mov    rbx,rax
    0x2cdb6a5: mov    rdi,r15
    0x2cdb6a8: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb6ad: mov    r15,rax
    0x2cdb6b0: cmp    rbx,r15
    0x2cdb6b3: je     2cdb6f3
    0x2cdb6b5: mov    r12d,0x1
    0x2cdb6bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb6c0: mov    rdi,QWORD PTR [rbx]
    0x2cdb6c3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdb6c8: mov    rdi,r14
    0x2cdb6cb: mov    esi,eax
    0x2cdb6cd: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdb6d2: lea    ebp,[r12+0x1]
    0x2cdb6d7: mov    esi,0xfffffffe
    0x2cdb6dc: mov    rdi,r14
    0x2cdb6df: mov    edx,r12d
    0x2cdb6e2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb6e7: add    rbx,0x8
    0x2cdb6eb: mov    r12d,ebp
    0x2cdb6ee: cmp    r15,rbx
    0x2cdb6f1: jne    2cdb6c0
    0x2cdb6f3: mov    eax,0x1
    0x2cdb6f8: pop    rbx
    0x2cdb6f9: pop    r12
    0x2cdb6fb: pop    r14
    0x2cdb6fd: pop    r15
    0x2cdb6ff: pop    rbp
    0x2cdb700: ret
    */
    throw "TODO: reconstruct 0x2cdb660";
}
// XP2 pending 0x2cdb710
int32 GameCore::Lua::IPlayerManager::lGetAliveBarbarianIDs(lua_State * L) {
    /* XP2 assembly
    0x2cdb710: push   rbp
    0x2cdb711: push   r15
    0x2cdb713: push   r14
    0x2cdb715: push   r12
    0x2cdb717: push   rbx
    0x2cdb718: mov    r14,rdi
    0x2cdb71b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb720: mov    rbx,rax
    0x2cdb723: mov    rdi,rbx
    0x2cdb726: call   1f05ea0 <GameCore::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x2cdb72b: mov    rdi,rax
    0x2cdb72e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cdb733: xor    edx,edx
    0x2cdb735: mov    rdi,r14
    0x2cdb738: mov    esi,eax
    0x2cdb73a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdb73f: mov    rdi,rbx
    0x2cdb742: call   1f05ea0 <GameCore::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x2cdb747: mov    r15,rax
    0x2cdb74a: mov    rdi,r15
    0x2cdb74d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cdb752: mov    rbx,rax
    0x2cdb755: mov    rdi,r15
    0x2cdb758: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cdb75d: mov    r15,rax
    0x2cdb760: cmp    rbx,r15
    0x2cdb763: je     2cdb79b
    0x2cdb765: mov    r12d,0x1
    0x2cdb76b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cdb770: mov    esi,DWORD PTR [rbx]
    0x2cdb772: mov    rdi,r14
    0x2cdb775: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdb77a: lea    ebp,[r12+0x1]
    0x2cdb77f: mov    esi,0xfffffffe
    0x2cdb784: mov    rdi,r14
    0x2cdb787: mov    edx,r12d
    0x2cdb78a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdb78f: add    rbx,0x4
    0x2cdb793: mov    r12d,ebp
    0x2cdb796: cmp    r15,rbx
    0x2cdb799: jne    2cdb770
    0x2cdb79b: mov    eax,0x1
    0x2cdb7a0: pop    rbx
    0x2cdb7a1: pop    r12
    0x2cdb7a3: pop    r14
    0x2cdb7a5: pop    r15
    0x2cdb7a7: pop    rbp
    0x2cdb7a8: ret
    */
    throw "TODO: reconstruct 0x2cdb710";
}
// XP2 pending 0x2cdb7b0
int32 GameCore::Lua::IPlayerManager::lSetLocalObserverTo(lua_State * L) {
    /* XP2 assembly
    0x2cdb7b0: push   r14
    0x2cdb7b2: push   rbx
    0x2cdb7b3: push   rax
    0x2cdb7b4: mov    rbx,rdi
    0x2cdb7b7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb7bc: mov    r14,rax
    0x2cdb7bf: mov    esi,0x1
    0x2cdb7c4: mov    rdi,rbx
    0x2cdb7c7: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb7cc: mov    rdi,r14
    0x2cdb7cf: mov    esi,eax
    0x2cdb7d1: call   1e93490 <GameCore::Player::Manager::SetLocalObserverTo(GameCore::PlayerTypes)@plt>
    0x2cdb7d6: xor    eax,eax
    0x2cdb7d8: add    rsp,0x8
    0x2cdb7dc: pop    rbx
    0x2cdb7dd: pop    r14
    0x2cdb7df: ret
    */
    throw "TODO: reconstruct 0x2cdb7b0";
}
// XP2 pending 0x2cdb7e0
int32 GameCore::Lua::IPlayerManager::lSetLocalPlayerAndObserver(lua_State * L) {
    /* XP2 assembly
    0x2cdb7e0: push   rbp
    0x2cdb7e1: push   r14
    0x2cdb7e3: push   rbx
    0x2cdb7e4: mov    rbx,rdi
    0x2cdb7e7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb7ec: mov    r14,rax
    0x2cdb7ef: mov    esi,0x1
    0x2cdb7f4: mov    rdi,rbx
    0x2cdb7f7: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb7fc: mov    ebp,eax
    0x2cdb7fe: mov    esi,0x2
    0x2cdb803: mov    rdi,rbx
    0x2cdb806: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb80b: mov    ecx,0x1
    0x2cdb810: mov    rdi,r14
    0x2cdb813: mov    esi,ebp
    0x2cdb815: mov    edx,eax
    0x2cdb817: call   1e55c60 <GameCore::Player::Manager::SetLocalPlayerAndObserver(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x2cdb81c: xor    eax,eax
    0x2cdb81e: pop    rbx
    0x2cdb81f: pop    r14
    0x2cdb821: pop    rbp
    0x2cdb822: ret
    */
    throw "TODO: reconstruct 0x2cdb7e0";
}
// XP2 pending 0x2cdb830
int32 GameCore::Lua::IPlayerManager::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cdb830: push   rbp
    0x2cdb831: push   r15
    0x2cdb833: push   r14
    0x2cdb835: push   r13
    0x2cdb837: push   r12
    0x2cdb839: push   rbx
    0x2cdb83a: push   rax
    0x2cdb83b: mov    rbx,rdi
    0x2cdb83e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb843: mov    r14,rax
    0x2cdb846: mov    rdi,rbx
    0x2cdb849: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdb84e: mov    ebp,eax
    0x2cdb850: xor    r12d,r12d
    0x2cdb853: cmp    ebp,0x2
    0x2cdb856: jl     2cdb8cf
    0x2cdb858: mov    esi,0x1
    0x2cdb85d: mov    rdi,rbx
    0x2cdb860: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb865: mov    r15d,eax
    0x2cdb868: mov    esi,0x2
    0x2cdb86d: mov    rdi,rbx
    0x2cdb870: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdb875: mov    r13d,eax
    0x2cdb878: cmp    ebp,0x2
    0x2cdb87b: jne    2cdb88d
    0x2cdb87d: mov    rdi,r14
    0x2cdb880: mov    esi,r15d
    0x2cdb883: mov    edx,r13d
    0x2cdb886: call   1f63da0 <GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes, unsigned int) const@plt>
    0x2cdb88b: jmp    2cdb8aa
    0x2cdb88d: mov    esi,0x3
    0x2cdb892: mov    rdi,rbx
    0x2cdb895: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdb89a: mov    rdi,r14
    0x2cdb89d: mov    esi,r15d
    0x2cdb8a0: mov    edx,r13d
    0x2cdb8a3: mov    ecx,eax
    0x2cdb8a5: call   1f41d20 <GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes, unsigned int, unsigned int) const@plt>
    0x2cdb8aa: mov    rbp,rax
    0x2cdb8ad: test   rbp,rbp
    0x2cdb8b0: je     2cdb8cf
    0x2cdb8b2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2cdb8b7: mov    rcx,QWORD PTR [rax]
    0x2cdb8ba: mov    rdi,rax
    0x2cdb8bd: mov    rsi,rbx
    0x2cdb8c0: mov    rdx,rbp
    0x2cdb8c3: call   QWORD PTR [rcx+0xa0]
    0x2cdb8c9: mov    r12d,0x1
    0x2cdb8cf: mov    eax,r12d
    0x2cdb8d2: add    rsp,0x8
    0x2cdb8d6: pop    rbx
    0x2cdb8d7: pop    r12
    0x2cdb8d9: pop    r13
    0x2cdb8db: pop    r14
    0x2cdb8dd: pop    r15
    0x2cdb8df: pop    rbp
    0x2cdb8e0: ret
    */
    throw "TODO: reconstruct 0x2cdb830";
}
// XP2 pending 0x2cdb8f0
int32 GameCore::Lua::IPlayerManager::lGetDefaultProperty(lua_State * L) {
    /* XP2 assembly
    0x2cdb8f0: push   rbp
    0x2cdb8f1: push   r15
    0x2cdb8f3: push   r14
    0x2cdb8f5: push   r12
    0x2cdb8f7: push   rbx
    0x2cdb8f8: mov    rbx,rdi
    0x2cdb8fb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb900: mov    r14,rax
    0x2cdb903: mov    rdi,rbx
    0x2cdb906: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdb90b: mov    ebp,eax
    0x2cdb90d: xor    r15d,r15d
    0x2cdb910: test   ebp,ebp
    0x2cdb912: jle    2cdb975
    0x2cdb914: mov    esi,0x1
    0x2cdb919: mov    rdi,rbx
    0x2cdb91c: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdb921: mov    r12d,eax
    0x2cdb924: cmp    ebp,0x3
    0x2cdb927: jl     2cdb945
    0x2cdb929: mov    esi,0x2
    0x2cdb92e: mov    rdi,rbx
    0x2cdb931: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdb936: mov    rdi,r14
    0x2cdb939: mov    esi,r12d
    0x2cdb93c: mov    edx,eax
    0x2cdb93e: call   1f16550 <GameCore::Player::Manager::FindDefaultProperty(unsigned int, unsigned int) const@plt>
    0x2cdb943: jmp    2cdb950
    0x2cdb945: mov    rdi,r14
    0x2cdb948: mov    esi,r12d
    0x2cdb94b: call   1e3f940 <GameCore::Player::Manager::FindDefaultProperty(unsigned int) const@plt>
    0x2cdb950: mov    rbp,rax
    0x2cdb953: test   rbp,rbp
    0x2cdb956: je     2cdb975
    0x2cdb958: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2cdb95d: mov    rcx,QWORD PTR [rax]
    0x2cdb960: mov    rdi,rax
    0x2cdb963: mov    rsi,rbx
    0x2cdb966: mov    rdx,rbp
    0x2cdb969: call   QWORD PTR [rcx+0xa0]
    0x2cdb96f: mov    r15d,0x1
    0x2cdb975: mov    eax,r15d
    0x2cdb978: pop    rbx
    0x2cdb979: pop    r12
    0x2cdb97b: pop    r14
    0x2cdb97d: pop    r15
    0x2cdb97f: pop    rbp
    0x2cdb980: ret
    */
    throw "TODO: reconstruct 0x2cdb8f0";
}
// XP2 pending 0x2cdb990
int32 GameCore::Lua::IPlayerManager::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cdb990: push   rbp
    0x2cdb991: push   r14
    0x2cdb993: push   rbx
    0x2cdb994: sub    rsp,0x50
    0x2cdb998: mov    rbx,rdi
    0x2cdb99b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb9a0: mov    r14,rax
    0x2cdb9a3: mov    rdi,rbx
    0x2cdb9a6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdb9ab: mov    ebp,eax
    0x2cdb9ad: cmp    ebp,0x2
    0x2cdb9b0: jl     2cdba61
    0x2cdb9b6: mov    esi,0x1
    0x2cdb9bb: mov    rdi,rbx
    0x2cdb9be: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb9c3: mov    rdi,r14
    0x2cdb9c6: mov    esi,eax
    0x2cdb9c8: call   1f767c0 <GameCore::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x2cdb9cd: mov    r14,rax
    0x2cdb9d0: cmp    ebp,0x3
    0x2cdb9d3: jg     2cdba61
    0x2cdb9d9: mov    rdi,r14
    0x2cdb9dc: call   1e35260 <GameCore::Player::Instance::EditDynamicProperties()@plt>
    0x2cdb9e1: lea    rcx,[rsp+0x4]
    0x2cdb9e6: mov    esi,0x2
    0x2cdb9eb: mov    rdi,rbx
    0x2cdb9ee: mov    rdx,rax
    0x2cdb9f1: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cdb9f6: add    eax,0xfffffffd
    0x2cdb9f9: cmp    eax,0x1
    0x2cdb9fc: ja     2cdba61
    0x2cdb9fe: lea    rdi,[rsp+0x8]
    0x2cdba03: mov    esi,0x153e72c2
    0x2cdba08: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2cdba0d: mov    rdi,r14
    0x2cdba10: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cdba15: lea    rdi,[rsp+0x30]
    0x2cdba1a: mov    esi,0xf06a2af2
    0x2cdba1f: mov    edx,eax
    0x2cdba21: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2cdba26: mov    edx,DWORD PTR [rsp+0x4]
    0x2cdba2a: lea    rdi,[rsp+0x10]
    0x2cdba2f: mov    esi,0xd6fcf3e4
    0x2cdba34: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2cdba39: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cdba3e: lea    rsi,[rsp+0x30]
    0x2cdba43: lea    rdx,[rsp+0x10]
    0x2cdba48: call   1e578a0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2cdba4d: lea    rdi,[rsp+0x10]
    0x2cdba52: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cdba57: lea    rdi,[rsp+0x30]
    0x2cdba5c: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cdba61: xor    eax,eax
    0x2cdba63: add    rsp,0x50
    0x2cdba67: pop    rbx
    0x2cdba68: pop    r14
    0x2cdba6a: pop    rbp
    0x2cdba6b: ret
    0x2cdba6c: mov    rbx,rax
    0x2cdba6f: lea    rdi,[rsp+0x10]
    0x2cdba74: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cdba79: jmp    2cdba7e
    0x2cdba7b: mov    rbx,rax
    0x2cdba7e: lea    rdi,[rsp+0x30]
    0x2cdba83: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cdba88: mov    rdi,rbx
    0x2cdba8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cdb990";
}
// XP2 pending 0x2cdba90
int32 GameCore::Lua::IPlayerManager::lSetDefaultProperty(lua_State * L) {
    /* XP2 assembly
    0x2cdba90: push   r14
    0x2cdba92: push   rbx
    0x2cdba93: push   rax
    0x2cdba94: mov    rbx,rdi
    0x2cdba97: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdba9c: mov    r14,rax
    0x2cdba9f: mov    rdi,rbx
    0x2cdbaa2: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdbaa7: and    eax,0xfffffffe
    0x2cdbaaa: cmp    eax,0x2
    0x2cdbaad: jne    2cdbacc
    0x2cdbaaf: mov    rdi,r14
    0x2cdbab2: call   1f0f330 <GameCore::Player::Manager::EditDefaultProperties()@plt>
    0x2cdbab7: lea    rcx,[rsp+0x4]
    0x2cdbabc: mov    esi,0x2
    0x2cdbac1: mov    rdi,rbx
    0x2cdbac4: mov    rdx,rax
    0x2cdbac7: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cdbacc: xor    eax,eax
    0x2cdbace: add    rsp,0x8
    0x2cdbad2: pop    rbx
    0x2cdbad3: pop    r14
    0x2cdbad5: ret
    */
    throw "TODO: reconstruct 0x2cdba90";
}
#endif // XP2 scaffold
