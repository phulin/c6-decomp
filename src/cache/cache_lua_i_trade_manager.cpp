
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ITradeManager
// XP2 pending 0x27ac5a0
GameCore::Cache::Lua::ITradeManager::ITradeManager() {
    /* XP2 assembly
    0x27ac5a0: mov    rax,QWORD PTR [rip+0x136e5c9]        # 3b1ab70 <vtable for GameCore::Cache::Lua::ITradeManager+0x63380>
    0x27ac5a7: add    rax,0x10
    0x27ac5ab: mov    QWORD PTR [rdi],rax
    0x27ac5ae: ret
    */
    throw "TODO: reconstruct 0x27ac5a0";
}
// XP2 pending 0x27ab340
void GameCore::Cache::Lua::ITradeManager::Register(lua_State * L) {
    /* XP2 assembly
    0x27ab340: push   r14
    0x27ab342: push   rbx
    0x27ab343: push   rax
    0x27ab344: mov    r14,QWORD PTR [rip+0x1360d6d]        # 3b0c0b8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::ms_pkInitializer-0xf6a28>
    0x27ab34b: cmp    QWORD PTR [r14],0x0
    0x27ab34f: je     27ab359
    0x27ab351: add    rsp,0x8
    0x27ab355: pop    rbx
    0x27ab356: pop    r14
    0x27ab358: ret
    0x27ab359: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27ab35e: lea    rdx,[rip+0x767dde]        # 2f13143 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x53>
    0x27ab365: mov    edi,0x8
    0x27ab36a: mov    ecx,0x1b
    0x27ab36f: mov    r8d,0x33
    0x27ab375: xor    r9d,r9d
    0x27ab378: mov    esi,eax
    0x27ab37a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27ab37f: mov    rbx,rax
    0x27ab382: mov    QWORD PTR [rbx],0x0
    0x27ab389: mov    rdi,rbx
    0x27ab38c: call   1f11310 <GameCore::Cache::Lua::ITradeManager::ITradeManager()@plt>
    0x27ab391: mov    rdi,QWORD PTR [r14]
    0x27ab394: mov    QWORD PTR [r14],rbx
    0x27ab397: test   rdi,rdi
    0x27ab39a: je     27ab351
    0x27ab39c: add    rsp,0x8
    0x27ab3a0: pop    rbx
    0x27ab3a1: pop    r14
    0x27ab3a3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27ab340";
}
// XP2 pending 0x27ab3c0
void GameCore::Cache::Lua::ITradeManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27ab3c0: push   rbp
    0x27ab3c1: push   rbx
    0x27ab3c2: push   rax
    0x27ab3c3: mov    ebp,edx
    0x27ab3c5: mov    rbx,rsi
    0x27ab3c8: mov    rsi,QWORD PTR [rip+0x135abf1]        # 3b05fc0 <GameCore::Cache::Lua::ITradeManager::lCanStartRoute(lua_State*)+0x135a7d0>
    0x27ab3cf: lea    rcx,[rip+0x767dc7]        # 2f1319d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xad>
    0x27ab3d6: xor    edx,edx
    0x27ab3d8: xor    r8d,r8d
    0x27ab3db: mov    rdi,rbx
    0x27ab3de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab3e3: lea    rdx,[rip+0x767db4]        # 2f1319e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xae>
    0x27ab3ea: mov    rdi,rbx
    0x27ab3ed: mov    esi,ebp
    0x27ab3ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab3f4: mov    rsi,QWORD PTR [rip+0x1376a3d]        # 3b21e38 <GameCore::Cache::Lua::ITradeManager::lCanStartRouteWithResource(lua_State*)+0x1375878>
    0x27ab3fb: lea    rcx,[rip+0x767daa]        # 2f131ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xbc>
    0x27ab402: xor    edx,edx
    0x27ab404: xor    r8d,r8d
    0x27ab407: mov    rdi,rbx
    0x27ab40a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab40f: lea    rdx,[rip+0x767d97]        # 2f131ad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xbd>
    0x27ab416: mov    rdi,rbx
    0x27ab419: mov    esi,ebp
    0x27ab41b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab420: mov    rsi,QWORD PTR [rip+0x1367581]        # 3b129a8 <GameCore::Cache::Lua::ITradeManager::lIsRouteAllowed(lua_State*)+0x1367108>
    0x27ab427: lea    rcx,[rip+0x767d99]        # 2f131c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xd7>
    0x27ab42e: xor    edx,edx
    0x27ab430: xor    r8d,r8d
    0x27ab433: mov    rdi,rbx
    0x27ab436: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab43b: lea    rdx,[rip+0x767d86]        # 2f131c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xd8>
    0x27ab442: mov    rdi,rbx
    0x27ab445: mov    esi,ebp
    0x27ab447: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab44c: mov    rsi,QWORD PTR [rip+0x136ca8d]        # 3b17ee0 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State*)+0x136b910>
    0x27ab453: lea    rcx,[rip+0x767d7d]        # 2f131d7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xe7>
    0x27ab45a: xor    edx,edx
    0x27ab45c: xor    r8d,r8d
    0x27ab45f: mov    rdi,rbx
    0x27ab462: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab467: lea    rdx,[rip+0x767d6a]        # 2f131d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0xe8>
    0x27ab46e: mov    rdi,rbx
    0x27ab471: mov    esi,ebp
    0x27ab473: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab478: mov    rsi,QWORD PTR [rip+0x135e509]        # 3b09988 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State*)+0x135e038>
    0x27ab47f: lea    rcx,[rip+0x767d79]        # 2f131ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x10f>
    0x27ab486: xor    edx,edx
    0x27ab488: xor    r8d,r8d
    0x27ab48b: mov    rdi,rbx
    0x27ab48e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab493: lea    rdx,[rip+0x767d66]        # 2f13200 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x110>
    0x27ab49a: mov    rdi,rbx
    0x27ab49d: mov    esi,ebp
    0x27ab49f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab4a4: mov    rsi,QWORD PTR [rip+0x1365665]        # 3b10b10 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State*)+0x1364530>
    0x27ab4ab: lea    rcx,[rip+0x767d76]        # 2f13228 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x138>
    0x27ab4b2: xor    edx,edx
    0x27ab4b4: xor    r8d,r8d
    0x27ab4b7: mov    rdi,rbx
    0x27ab4ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab4bf: lea    rdx,[rip+0x767d63]        # 2f13229 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x139>
    0x27ab4c6: mov    rdi,rbx
    0x27ab4c9: mov    esi,ebp
    0x27ab4cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab4d0: mov    rsi,QWORD PTR [rip+0x1366a89]        # 3b11f60 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State*)+0x1366510>
    0x27ab4d7: lea    rcx,[rip+0x767d77]        # 2f13255 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x165>
    0x27ab4de: xor    edx,edx
    0x27ab4e0: xor    r8d,r8d
    0x27ab4e3: mov    rdi,rbx
    0x27ab4e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab4eb: lea    rdx,[rip+0x767d64]        # 2f13256 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x166>
    0x27ab4f2: mov    rdi,rbx
    0x27ab4f5: mov    esi,ebp
    0x27ab4f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab4fc: mov    rsi,QWORD PTR [rip+0x135df15]        # 3b09418 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State*)+0x135ce28>
    0x27ab503: lea    rcx,[rip+0x767d79]        # 2f13283 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x193>
    0x27ab50a: xor    edx,edx
    0x27ab50c: xor    r8d,r8d
    0x27ab50f: mov    rdi,rbx
    0x27ab512: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab517: lea    rdx,[rip+0x767d66]        # 2f13284 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x194>
    0x27ab51e: mov    rdi,rbx
    0x27ab521: mov    esi,ebp
    0x27ab523: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab528: mov    rsi,QWORD PTR [rip+0x1372879]        # 3b1dda8 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State*)+0x1372258>
    0x27ab52f: lea    rcx,[rip+0x767d78]        # 2f132ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1be>
    0x27ab536: xor    edx,edx
    0x27ab538: xor    r8d,r8d
    0x27ab53b: mov    rdi,rbx
    0x27ab53e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab543: lea    rdx,[rip+0x767d65]        # 2f132af <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1bf>
    0x27ab54a: mov    rdi,rbx
    0x27ab54d: mov    esi,ebp
    0x27ab54f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab554: mov    rsi,QWORD PTR [rip+0x13676bd]        # 3b12c18 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State*)+0x1366618>
    0x27ab55b: lea    rcx,[rip+0x767d78]        # 2f132da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1ea>
    0x27ab562: xor    edx,edx
    0x27ab564: xor    r8d,r8d
    0x27ab567: mov    rdi,rbx
    0x27ab56a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab56f: lea    rdx,[rip+0x767d65]        # 2f132db <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x1eb>
    0x27ab576: mov    rdi,rbx
    0x27ab579: mov    esi,ebp
    0x27ab57b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab580: mov    rsi,QWORD PTR [rip+0x1367551]        # 3b12ad8 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State*)+0x1366e48>
    0x27ab587: lea    rcx,[rip+0x767d7c]        # 2f1330a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x21a>
    0x27ab58e: xor    edx,edx
    0x27ab590: xor    r8d,r8d
    0x27ab593: mov    rdi,rbx
    0x27ab596: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab59b: lea    rdx,[rip+0x767d69]        # 2f1330b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x21b>
    0x27ab5a2: mov    rdi,rbx
    0x27ab5a5: mov    esi,ebp
    0x27ab5a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab5ac: mov    rsi,QWORD PTR [rip+0x1369d8d]        # 3b15340 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromPath(lua_State*)+0x1368d30>
    0x27ab5b3: lea    rcx,[rip+0x767d81]        # 2f1333b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x24b>
    0x27ab5ba: xor    edx,edx
    0x27ab5bc: xor    r8d,r8d
    0x27ab5bf: mov    rdi,rbx
    0x27ab5c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab5c7: lea    rdx,[rip+0x767d6e]        # 2f1333c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x24c>
    0x27ab5ce: mov    rdi,rbx
    0x27ab5d1: mov    esi,ebp
    0x27ab5d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab5d8: mov    rsi,QWORD PTR [rip+0x1361091]        # 3b0c670 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromPath(lua_State*)+0x13608a0>
    0x27ab5df: lea    rcx,[rip+0x767d73]        # 2f13359 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x269>
    0x27ab5e6: xor    edx,edx
    0x27ab5e8: xor    r8d,r8d
    0x27ab5eb: mov    rdi,rbx
    0x27ab5ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab5f3: lea    rdx,[rip+0x767d60]        # 2f1335a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x26a>
    0x27ab5fa: mov    rdi,rbx
    0x27ab5fd: mov    esi,ebp
    0x27ab5ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab604: mov    rsi,QWORD PTR [rip+0x13695ed]        # 3b14bf8 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromPath(lua_State*)+0x13685d8>
    0x27ab60b: lea    rcx,[rip+0x767d66]        # 2f13378 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x288>
    0x27ab612: xor    edx,edx
    0x27ab614: xor    r8d,r8d
    0x27ab617: mov    rdi,rbx
    0x27ab61a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab61f: lea    rdx,[rip+0x767d53]        # 2f13379 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x289>
    0x27ab626: mov    rdi,rbx
    0x27ab629: mov    esi,ebp
    0x27ab62b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab630: mov    rsi,QWORD PTR [rip+0x1366d39]        # 3b12370 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromPath(lua_State*)+0x13664a0>
    0x27ab637: lea    rcx,[rip+0x767d5d]        # 2f1339b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2ab>
    0x27ab63e: xor    edx,edx
    0x27ab640: xor    r8d,r8d
    0x27ab643: mov    rdi,rbx
    0x27ab646: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab64b: lea    rdx,[rip+0x767d4a]        # 2f1339c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2ac>
    0x27ab652: mov    rdi,rbx
    0x27ab655: mov    esi,ebp
    0x27ab657: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab65c: mov    rsi,QWORD PTR [rip+0x136ad05]        # 3b16368 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromModifiers(lua_State*)+0x1369d38>
    0x27ab663: lea    rcx,[rip+0x767d55]        # 2f133bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2cf>
    0x27ab66a: xor    edx,edx
    0x27ab66c: xor    r8d,r8d
    0x27ab66f: mov    rdi,rbx
    0x27ab672: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab677: lea    rdx,[rip+0x767d42]        # 2f133c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2d0>
    0x27ab67e: mov    rdi,rbx
    0x27ab681: mov    esi,ebp
    0x27ab683: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab688: mov    rsi,QWORD PTR [rip+0x136d551]        # 3b18be0 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State*)+0x136cc10>
    0x27ab68f: lea    rcx,[rip+0x767d4c]        # 2f133e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2f2>
    0x27ab696: xor    edx,edx
    0x27ab698: xor    r8d,r8d
    0x27ab69b: mov    rdi,rbx
    0x27ab69e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab6a3: lea    rdx,[rip+0x767d39]        # 2f133e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x2f3>
    0x27ab6aa: mov    rdi,rbx
    0x27ab6ad: mov    esi,ebp
    0x27ab6af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab6b4: mov    rsi,QWORD PTR [rip+0x1364105]        # 3b0f7c0 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State*)+0x1363180>
    0x27ab6bb: lea    rcx,[rip+0x767d44]        # 2f13406 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x316>
    0x27ab6c2: xor    edx,edx
    0x27ab6c4: xor    r8d,r8d
    0x27ab6c7: mov    rdi,rbx
    0x27ab6ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab6cf: lea    rdx,[rip+0x767d31]        # 2f13407 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x317>
    0x27ab6d6: mov    rdi,rbx
    0x27ab6d9: mov    esi,ebp
    0x27ab6db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab6e0: mov    rsi,QWORD PTR [rip+0x136ef79]        # 3b1a660 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State*)+0x136e550>
    0x27ab6e7: lea    rcx,[rip+0x767d40]        # 2f1342e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x33e>
    0x27ab6ee: xor    edx,edx
    0x27ab6f0: xor    r8d,r8d
    0x27ab6f3: mov    rdi,rbx
    0x27ab6f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab6fb: lea    rdx,[rip+0x767d2d]        # 2f1342f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x33f>
    0x27ab702: mov    rdi,rbx
    0x27ab705: mov    esi,ebp
    0x27ab707: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab70c: mov    rsi,QWORD PTR [rip+0x135feb5]        # 3b0b5c8 <GameCore::Cache::Lua::ITradeManager::lCalculateOriginReligiousPressureFromPotentialRoute(lua_State*)+0x135ef78>
    0x27ab713: lea    rcx,[rip+0x767d3d]        # 2f13457 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x367>
    0x27ab71a: xor    edx,edx
    0x27ab71c: xor    r8d,r8d
    0x27ab71f: mov    rdi,rbx
    0x27ab722: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab727: lea    rdx,[rip+0x767d2a]        # 2f13458 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x368>
    0x27ab72e: mov    rdi,rbx
    0x27ab731: mov    esi,ebp
    0x27ab733: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab738: mov    rsi,QWORD PTR [rip+0x136f139]        # 3b1a878 <GameCore::Cache::Lua::ITradeManager::lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State*)+0x136e218>
    0x27ab73f: lea    rcx,[rip+0x767d45]        # 2f1348b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x39b>
    0x27ab746: xor    edx,edx
    0x27ab748: xor    r8d,r8d
    0x27ab74b: mov    rdi,rbx
    0x27ab74e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab753: lea    rdx,[rip+0x767d32]        # 2f1348c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x39c>
    0x27ab75a: mov    rdi,rbx
    0x27ab75d: mov    esi,ebp
    0x27ab75f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab764: mov    rsi,QWORD PTR [rip+0x13621e5]        # 3b0d950 <GameCore::Cache::Lua::ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State*)+0x13612e0>
    0x27ab76b: lea    rcx,[rip+0x767d52]        # 2f134c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3d4>
    0x27ab772: xor    edx,edx
    0x27ab774: xor    r8d,r8d
    0x27ab777: mov    rdi,rbx
    0x27ab77a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab77f: lea    rdx,[rip+0x767d3f]        # 2f134c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3d5>
    0x27ab786: mov    rdi,rbx
    0x27ab789: mov    esi,ebp
    0x27ab78b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab790: mov    rsi,QWORD PTR [rip+0x1365f19]        # 3b116b0 <GameCore::Cache::Lua::ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State*)+0x1365030>
    0x27ab797: lea    rcx,[rip+0x767d48]        # 2f134e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3f6>
    0x27ab79e: xor    edx,edx
    0x27ab7a0: xor    r8d,r8d
    0x27ab7a3: mov    rdi,rbx
    0x27ab7a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab7ab: lea    rdx,[rip+0x767d35]        # 2f134e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x3f7>
    0x27ab7b2: mov    rdi,rbx
    0x27ab7b5: mov    esi,ebp
    0x27ab7b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27ab7bc: mov    rsi,QWORD PTR [rip+0x13639ad]        # 3b0f170 <GameCore::Cache::Lua::ITradeManager::lGetTradeRoutePath(lua_State*)+0x1362f20>
    0x27ab7c3: lea    rcx,[rip+0x767d3e]        # 2f13508 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x418>
    0x27ab7ca: xor    edx,edx
    0x27ab7cc: xor    r8d,r8d
    0x27ab7cf: mov    rdi,rbx
    0x27ab7d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27ab7d7: lea    rdx,[rip+0x767d2b]        # 2f13509 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>+0x419>
    0x27ab7de: mov    rdi,rbx
    0x27ab7e1: mov    esi,ebp
    0x27ab7e3: add    rsp,0x8
    0x27ab7e7: pop    rbx
    0x27ab7e8: pop    rbp
    0x27ab7e9: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27ab3c0";
}
// XP2 pending 0x27ab3b0
void GameCore::Cache::Lua::ITradeManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ab3b0: jmp    1ec9f10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ab3b0";
}
// XP2 pending 0x278b1e0
const char * GameCore::Cache::Lua::ITradeManager::GetTypeName() {
    /* XP2 assembly
    0x278b1e0: lea    rax,[rip+0x7820de]        # 2f0d2c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x475>
    0x278b1e7: ret
    */
    throw "TODO: reconstruct 0x278b1e0";
}
// XP2 pending 0x27ab7f0
int32 GameCore::Cache::Lua::ITradeManager::lCanStartRoute(lua_State * L) {
    /* XP2 assembly
    0x27ab7f0: push   rbp
    0x27ab7f1: push   r15
    0x27ab7f3: push   r14
    0x27ab7f5: push   r13
    0x27ab7f7: push   r12
    0x27ab7f9: push   rbx
    0x27ab7fa: push   rax
    0x27ab7fb: mov    rbx,rdi
    0x27ab7fe: mov    esi,0x1
    0x27ab803: mov    edx,0x1
    0x27ab808: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab80d: mov    r14,rax
    0x27ab810: mov    esi,0x2
    0x27ab815: mov    rdi,rbx
    0x27ab818: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab81d: mov    r15d,eax
    0x27ab820: mov    esi,0x3
    0x27ab825: mov    rdi,rbx
    0x27ab828: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab82d: mov    r12d,eax
    0x27ab830: mov    esi,0x4
    0x27ab835: mov    rdi,rbx
    0x27ab838: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab83d: mov    r13d,eax
    0x27ab840: mov    esi,0x5
    0x27ab845: mov    rdi,rbx
    0x27ab848: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab84d: mov    ebp,eax
    0x27ab84f: mov    esi,0x6
    0x27ab854: xor    edx,edx
    0x27ab856: mov    rdi,rbx
    0x27ab859: call   1eed3b0 <GameCore::luaL_optbool(lua_State*, int, bool)@plt>
    0x27ab85e: movzx  r9d,al
    0x27ab862: mov    rdi,r14
    0x27ab865: mov    esi,r15d
    0x27ab868: mov    edx,r12d
    0x27ab86b: mov    ecx,r13d
    0x27ab86e: mov    r8d,ebp
    0x27ab871: call   1e06060 <GameCore::Cache::Trade::Manager::CanStartRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, bool) const@plt>
    0x27ab876: movzx  esi,al
    0x27ab879: mov    rdi,rbx
    0x27ab87c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27ab881: mov    eax,0x1
    0x27ab886: add    rsp,0x8
    0x27ab88a: pop    rbx
    0x27ab88b: pop    r12
    0x27ab88d: pop    r13
    0x27ab88f: pop    r14
    0x27ab891: pop    r15
    0x27ab893: pop    rbp
    0x27ab894: ret
    */
    throw "TODO: reconstruct 0x27ab7f0";
}
// XP2 pending 0x27ac5c0
int32 GameCore::Cache::Lua::ITradeManager::lCanStartRouteWithResource(lua_State * L) {
    /* XP2 assembly
    0x27ac5c0: mov    rsi,QWORD PTR [rip+0x1372891]        # 3b1ee58 <GameCore::Cache::Trade::Manager::CanStartRouteWithResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const+0x1325a48>
    0x27ac5c7: xor    edx,edx
    0x27ac5c9: jmp    1e4bea0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac5c0";
}
// XP2 pending 0x27ab8a0
int32 GameCore::Cache::Lua::ITradeManager::lIsRouteAllowed(lua_State * L) {
    /* XP2 assembly
    0x27ab8a0: push   rbp
    0x27ab8a1: push   r15
    0x27ab8a3: push   r14
    0x27ab8a5: push   r13
    0x27ab8a7: push   r12
    0x27ab8a9: push   rbx
    0x27ab8aa: push   rax
    0x27ab8ab: mov    rbx,rdi
    0x27ab8ae: mov    esi,0x1
    0x27ab8b3: mov    edx,0x1
    0x27ab8b8: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab8bd: mov    r14,rax
    0x27ab8c0: mov    esi,0x2
    0x27ab8c5: mov    rdi,rbx
    0x27ab8c8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab8cd: mov    r15d,eax
    0x27ab8d0: mov    esi,0x3
    0x27ab8d5: mov    rdi,rbx
    0x27ab8d8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab8dd: mov    r12d,eax
    0x27ab8e0: mov    esi,0x4
    0x27ab8e5: mov    rdi,rbx
    0x27ab8e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab8ed: mov    r13d,eax
    0x27ab8f0: mov    esi,0x5
    0x27ab8f5: mov    rdi,rbx
    0x27ab8f8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab8fd: mov    ebp,eax
    0x27ab8ff: mov    esi,0x6
    0x27ab904: xor    edx,edx
    0x27ab906: mov    rdi,rbx
    0x27ab909: call   1eed3b0 <GameCore::luaL_optbool(lua_State*, int, bool)@plt>
    0x27ab90e: movzx  r9d,al
    0x27ab912: mov    rdi,r14
    0x27ab915: mov    esi,r15d
    0x27ab918: mov    edx,r12d
    0x27ab91b: mov    ecx,r13d
    0x27ab91e: mov    r8d,ebp
    0x27ab921: call   1faae90 <GameCore::Cache::Trade::Manager::IsRouteAllowed(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, bool) const@plt>
    0x27ab926: movzx  esi,al
    0x27ab929: mov    rdi,rbx
    0x27ab92c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27ab931: mov    eax,0x1
    0x27ab936: add    rsp,0x8
    0x27ab93a: pop    rbx
    0x27ab93b: pop    r12
    0x27ab93d: pop    r13
    0x27ab93f: pop    r14
    0x27ab941: pop    r15
    0x27ab943: pop    rbp
    0x27ab944: ret
    */
    throw "TODO: reconstruct 0x27ab8a0";
}
// XP2 pending 0x27ac5d0
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x27ac5d0: mov    rsi,QWORD PTR [rip+0x13737d1]        # 3b1fda8 <GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const+0x1326898>
    0x27ac5d7: xor    edx,edx
    0x27ac5d9: jmp    1e46220 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac5d0";
}
// XP2 pending 0x27ab950
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x27ab950: push   rbp
    0x27ab951: mov    rbp,rsp
    0x27ab954: push   r15
    0x27ab956: push   r14
    0x27ab958: push   r13
    0x27ab95a: push   r12
    0x27ab95c: push   rbx
    0x27ab95d: sub    rsp,0x48
    0x27ab961: mov    r13,rdi
    0x27ab964: mov    esi,0x1
    0x27ab969: mov    edx,0x1
    0x27ab96e: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab973: mov    QWORD PTR [rbp-0x30],rax
    0x27ab977: lea    r12,[rbp-0x68]
    0x27ab97b: mov    rdi,r12
    0x27ab97e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27ab983: lea    r15,[rbp-0x60]
    0x27ab987: mov    rdi,r15
    0x27ab98a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27ab98f: mov    rdi,r13
    0x27ab992: mov    rsi,r12
    0x27ab995: mov    rdx,r15
    0x27ab998: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27ab99d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27ab9a2: mov    rdi,rax
    0x27ab9a5: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27ab9aa: mov    edx,eax
    0x27ab9ac: lea    rax,[rdx*4+0xf]
    0x27ab9b4: movabs rcx,0x7fffffff0
    0x27ab9be: and    rcx,rax
    0x27ab9c1: mov    rsi,rsp
    0x27ab9c4: sub    rsi,rcx
    0x27ab9c7: mov    rsp,rsi
    0x27ab9ca: lea    rdi,[rbp-0x58]
    0x27ab9ce: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27ab9d3: mov    rdi,r12
    0x27ab9d6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ab9db: mov    r14d,eax
    0x27ab9de: mov    rdi,r12
    0x27ab9e1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ab9e6: mov    r12d,eax
    0x27ab9e9: mov    rdi,r15
    0x27ab9ec: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ab9f1: mov    ebx,eax
    0x27ab9f3: mov    rdi,r15
    0x27ab9f6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ab9fb: mov    rdi,QWORD PTR [rbp-0x30]
    0x27ab9ff: mov    esi,r14d
    0x27aba02: mov    edx,r12d
    0x27aba05: mov    ecx,ebx
    0x27aba07: mov    r8d,eax
    0x27aba0a: lea    r9,[rbp-0x58]
    0x27aba0e: call   1f5e810 <GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x27aba13: lea    rsi,[rbp-0x58]
    0x27aba17: mov    rdi,r13
    0x27aba1a: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27aba1f: lea    rdi,[rbp-0x58]
    0x27aba23: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27aba28: mov    eax,0x1
    0x27aba2d: lea    rsp,[rbp-0x28]
    0x27aba31: pop    rbx
    0x27aba32: pop    r12
    0x27aba34: pop    r13
    0x27aba36: pop    r14
    0x27aba38: pop    r15
    0x27aba3a: pop    rbp
    0x27aba3b: ret
    0x27aba3c: mov    rbx,rax
    0x27aba3f: lea    rdi,[rbp-0x58]
    0x27aba43: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27aba48: mov    rdi,rbx
    0x27aba4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ab950";
}
// XP2 pending 0x27ac5e0
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x27ac5e0: mov    rsi,QWORD PTR [rip+0x1368ef1]        # 3b154d8 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const+0x131beb8>
    0x27ac5e7: xor    edx,edx
    0x27ac5e9: jmp    1e46220 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac5e0";
}
// XP2 pending 0x27aba50
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x27aba50: push   rbp
    0x27aba51: mov    rbp,rsp
    0x27aba54: push   r15
    0x27aba56: push   r14
    0x27aba58: push   r13
    0x27aba5a: push   r12
    0x27aba5c: push   rbx
    0x27aba5d: sub    rsp,0x48
    0x27aba61: mov    r13,rdi
    0x27aba64: mov    esi,0x1
    0x27aba69: mov    edx,0x1
    0x27aba6e: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27aba73: mov    QWORD PTR [rbp-0x30],rax
    0x27aba77: lea    r12,[rbp-0x68]
    0x27aba7b: mov    rdi,r12
    0x27aba7e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27aba83: lea    r15,[rbp-0x60]
    0x27aba87: mov    rdi,r15
    0x27aba8a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27aba8f: mov    rdi,r13
    0x27aba92: mov    rsi,r12
    0x27aba95: mov    rdx,r15
    0x27aba98: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27aba9d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27abaa2: mov    rdi,rax
    0x27abaa5: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27abaaa: mov    edx,eax
    0x27abaac: lea    rax,[rdx*4+0xf]
    0x27abab4: movabs rcx,0x7fffffff0
    0x27ababe: and    rcx,rax
    0x27abac1: mov    rsi,rsp
    0x27abac4: sub    rsi,rcx
    0x27abac7: mov    rsp,rsi
    0x27abaca: lea    rdi,[rbp-0x58]
    0x27abace: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27abad3: mov    rdi,r12
    0x27abad6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abadb: mov    r14d,eax
    0x27abade: mov    rdi,r12
    0x27abae1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abae6: mov    r12d,eax
    0x27abae9: mov    rdi,r15
    0x27abaec: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abaf1: mov    ebx,eax
    0x27abaf3: mov    rdi,r15
    0x27abaf6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abafb: mov    rdi,QWORD PTR [rbp-0x30]
    0x27abaff: mov    esi,r14d
    0x27abb02: mov    edx,r12d
    0x27abb05: mov    ecx,ebx
    0x27abb07: mov    r8d,eax
    0x27abb0a: lea    r9,[rbp-0x58]
    0x27abb0e: call   1e84b40 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x27abb13: lea    rsi,[rbp-0x58]
    0x27abb17: mov    rdi,r13
    0x27abb1a: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27abb1f: lea    rdi,[rbp-0x58]
    0x27abb23: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abb28: mov    eax,0x1
    0x27abb2d: lea    rsp,[rbp-0x28]
    0x27abb31: pop    rbx
    0x27abb32: pop    r12
    0x27abb34: pop    r13
    0x27abb36: pop    r14
    0x27abb38: pop    r15
    0x27abb3a: pop    rbp
    0x27abb3b: ret
    0x27abb3c: mov    rbx,rax
    0x27abb3f: lea    rdi,[rbp-0x58]
    0x27abb43: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abb48: mov    rdi,rbx
    0x27abb4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27aba50";
}
// XP2 pending 0x27ac5f0
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x27ac5f0: mov    rsi,QWORD PTR [rip+0x1371f99]        # 3b1e590 <GameCore::Cache::Trade::Manager::CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const+0x1324e40>
    0x27ac5f7: xor    edx,edx
    0x27ac5f9: jmp    1e896b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac5f0";
}
// XP2 pending 0x27abb50
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x27abb50: push   rbp
    0x27abb51: mov    rbp,rsp
    0x27abb54: push   r15
    0x27abb56: push   r14
    0x27abb58: push   r13
    0x27abb5a: push   r12
    0x27abb5c: push   rbx
    0x27abb5d: sub    rsp,0x48
    0x27abb61: mov    r13,rdi
    0x27abb64: mov    esi,0x1
    0x27abb69: mov    edx,0x1
    0x27abb6e: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27abb73: mov    QWORD PTR [rbp-0x38],rax
    0x27abb77: lea    r15,[rbp-0x48]
    0x27abb7b: mov    rdi,r15
    0x27abb7e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abb83: lea    rbx,[rbp-0x40]
    0x27abb87: mov    rdi,rbx
    0x27abb8a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abb8f: mov    rdi,r13
    0x27abb92: mov    rsi,r15
    0x27abb95: mov    rdx,rbx
    0x27abb98: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27abb9d: mov    rdi,r13
    0x27abba0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27abba5: mov    ecx,0xffffffff
    0x27abbaa: cmp    eax,0x6
    0x27abbad: jl     27abbbe
    0x27abbaf: mov    esi,0x6
    0x27abbb4: mov    rdi,r13
    0x27abbb7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27abbbc: mov    ecx,eax
    0x27abbbe: mov    QWORD PTR [rbp-0x30],rcx
    0x27abbc2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27abbc7: mov    rdi,rax
    0x27abbca: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27abbcf: mov    edx,eax
    0x27abbd1: lea    rax,[rdx*4+0xf]
    0x27abbd9: movabs rcx,0x7fffffff0
    0x27abbe3: and    rcx,rax
    0x27abbe6: mov    rsi,rsp
    0x27abbe9: sub    rsi,rcx
    0x27abbec: mov    rsp,rsi
    0x27abbef: lea    rdi,[rbp-0x70]
    0x27abbf3: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27abbf8: lea    rbx,[rbp-0x48]
    0x27abbfc: mov    rdi,rbx
    0x27abbff: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abc04: mov    r14d,eax
    0x27abc07: mov    rdi,rbx
    0x27abc0a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abc0f: mov    ebx,eax
    0x27abc11: lea    r12,[rbp-0x40]
    0x27abc15: mov    rdi,r12
    0x27abc18: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abc1d: mov    r15d,eax
    0x27abc20: mov    rdi,r12
    0x27abc23: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abc28: sub    rsp,0x8
    0x27abc2c: mov    rdi,QWORD PTR [rbp-0x38]
    0x27abc30: mov    esi,r14d
    0x27abc33: mov    edx,ebx
    0x27abc35: mov    ecx,r15d
    0x27abc38: mov    r8d,eax
    0x27abc3b: lea    r9,[rbp-0x70]
    0x27abc3f: push   QWORD PTR [rbp-0x30]
    0x27abc42: call   1f412f0 <GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const@plt>
    0x27abc47: add    rsp,0x10
    0x27abc4b: lea    rsi,[rbp-0x70]
    0x27abc4f: mov    rdi,r13
    0x27abc52: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27abc57: lea    rdi,[rbp-0x70]
    0x27abc5b: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abc60: mov    eax,0x1
    0x27abc65: lea    rsp,[rbp-0x28]
    0x27abc69: pop    rbx
    0x27abc6a: pop    r12
    0x27abc6c: pop    r13
    0x27abc6e: pop    r14
    0x27abc70: pop    r15
    0x27abc72: pop    rbp
    0x27abc73: ret
    0x27abc74: mov    rbx,rax
    0x27abc77: lea    rdi,[rbp-0x70]
    0x27abc7b: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abc80: mov    rdi,rbx
    0x27abc83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27abb50";
}
// XP2 pending 0x27ac600
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x27ac600: mov    rsi,QWORD PTR [rip+0x135a9c9]        # 3b06fd0 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const+0x130d760>
    0x27ac607: xor    edx,edx
    0x27ac609: jmp    1e896b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac600";
}
// XP2 pending 0x27abc90
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State * L) {
    /* XP2 assembly
    0x27abc90: push   rbp
    0x27abc91: mov    rbp,rsp
    0x27abc94: push   r15
    0x27abc96: push   r14
    0x27abc98: push   r13
    0x27abc9a: push   r12
    0x27abc9c: push   rbx
    0x27abc9d: sub    rsp,0x48
    0x27abca1: mov    r13,rdi
    0x27abca4: mov    esi,0x1
    0x27abca9: mov    edx,0x1
    0x27abcae: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27abcb3: mov    QWORD PTR [rbp-0x38],rax
    0x27abcb7: lea    r15,[rbp-0x48]
    0x27abcbb: mov    rdi,r15
    0x27abcbe: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abcc3: lea    rbx,[rbp-0x40]
    0x27abcc7: mov    rdi,rbx
    0x27abcca: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abccf: mov    rdi,r13
    0x27abcd2: mov    rsi,r15
    0x27abcd5: mov    rdx,rbx
    0x27abcd8: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27abcdd: mov    rdi,r13
    0x27abce0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27abce5: mov    ecx,0xffffffff
    0x27abcea: cmp    eax,0x6
    0x27abced: jl     27abcfe
    0x27abcef: mov    esi,0x6
    0x27abcf4: mov    rdi,r13
    0x27abcf7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27abcfc: mov    ecx,eax
    0x27abcfe: mov    QWORD PTR [rbp-0x30],rcx
    0x27abd02: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27abd07: mov    rdi,rax
    0x27abd0a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27abd0f: mov    edx,eax
    0x27abd11: lea    rax,[rdx*4+0xf]
    0x27abd19: movabs rcx,0x7fffffff0
    0x27abd23: and    rcx,rax
    0x27abd26: mov    rsi,rsp
    0x27abd29: sub    rsi,rcx
    0x27abd2c: mov    rsp,rsi
    0x27abd2f: lea    rdi,[rbp-0x70]
    0x27abd33: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27abd38: lea    rbx,[rbp-0x48]
    0x27abd3c: mov    rdi,rbx
    0x27abd3f: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abd44: mov    r14d,eax
    0x27abd47: mov    rdi,rbx
    0x27abd4a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abd4f: mov    ebx,eax
    0x27abd51: lea    r12,[rbp-0x40]
    0x27abd55: mov    rdi,r12
    0x27abd58: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abd5d: mov    r15d,eax
    0x27abd60: mov    rdi,r12
    0x27abd63: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abd68: sub    rsp,0x8
    0x27abd6c: mov    rdi,QWORD PTR [rbp-0x38]
    0x27abd70: mov    esi,r14d
    0x27abd73: mov    edx,ebx
    0x27abd75: mov    ecx,r15d
    0x27abd78: mov    r8d,eax
    0x27abd7b: lea    r9,[rbp-0x70]
    0x27abd7f: push   QWORD PTR [rbp-0x30]
    0x27abd82: call   1e71c30 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes) const@plt>
    0x27abd87: add    rsp,0x10
    0x27abd8b: lea    rsi,[rbp-0x70]
    0x27abd8f: mov    rdi,r13
    0x27abd92: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27abd97: lea    rdi,[rbp-0x70]
    0x27abd9b: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abda0: mov    eax,0x1
    0x27abda5: lea    rsp,[rbp-0x28]
    0x27abda9: pop    rbx
    0x27abdaa: pop    r12
    0x27abdac: pop    r13
    0x27abdae: pop    r14
    0x27abdb0: pop    r15
    0x27abdb2: pop    rbp
    0x27abdb3: ret
    0x27abdb4: mov    rbx,rax
    0x27abdb7: lea    rdi,[rbp-0x70]
    0x27abdbb: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abdc0: mov    rdi,rbx
    0x27abdc3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27abc90";
}
// XP2 pending 0x27ac610
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromPath(lua_State * L) {
    /* XP2 assembly
    0x27ac610: mov    rsi,QWORD PTR [rip+0x136b679]        # 3b17c90 <GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const+0x131e300>
    0x27ac617: xor    edx,edx
    0x27ac619: jmp    1e46220 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac610";
}
// XP2 pending 0x27abdd0
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromPath(lua_State * L) {
    /* XP2 assembly
    0x27abdd0: push   rbp
    0x27abdd1: mov    rbp,rsp
    0x27abdd4: push   r15
    0x27abdd6: push   r14
    0x27abdd8: push   r13
    0x27abdda: push   r12
    0x27abddc: push   rbx
    0x27abddd: sub    rsp,0x48
    0x27abde1: mov    r13,rdi
    0x27abde4: mov    esi,0x1
    0x27abde9: mov    edx,0x1
    0x27abdee: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27abdf3: mov    QWORD PTR [rbp-0x30],rax
    0x27abdf7: lea    r12,[rbp-0x68]
    0x27abdfb: mov    rdi,r12
    0x27abdfe: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abe03: lea    r15,[rbp-0x60]
    0x27abe07: mov    rdi,r15
    0x27abe0a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abe0f: mov    rdi,r13
    0x27abe12: mov    rsi,r12
    0x27abe15: mov    rdx,r15
    0x27abe18: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27abe1d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27abe22: mov    rdi,rax
    0x27abe25: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27abe2a: mov    edx,eax
    0x27abe2c: lea    rax,[rdx*4+0xf]
    0x27abe34: movabs rcx,0x7fffffff0
    0x27abe3e: and    rcx,rax
    0x27abe41: mov    rsi,rsp
    0x27abe44: sub    rsi,rcx
    0x27abe47: mov    rsp,rsi
    0x27abe4a: lea    rdi,[rbp-0x58]
    0x27abe4e: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27abe53: mov    rdi,r12
    0x27abe56: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abe5b: mov    r14d,eax
    0x27abe5e: mov    rdi,r12
    0x27abe61: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abe66: mov    r12d,eax
    0x27abe69: mov    rdi,r15
    0x27abe6c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abe71: mov    ebx,eax
    0x27abe73: mov    rdi,r15
    0x27abe76: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abe7b: mov    rdi,QWORD PTR [rbp-0x30]
    0x27abe7f: mov    esi,r14d
    0x27abe82: mov    edx,r12d
    0x27abe85: mov    ecx,ebx
    0x27abe87: mov    r8d,eax
    0x27abe8a: lea    r9,[rbp-0x58]
    0x27abe8e: call   1e627c0 <GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x27abe93: lea    rsi,[rbp-0x58]
    0x27abe97: mov    rdi,r13
    0x27abe9a: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27abe9f: lea    rdi,[rbp-0x58]
    0x27abea3: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abea8: mov    eax,0x1
    0x27abead: lea    rsp,[rbp-0x28]
    0x27abeb1: pop    rbx
    0x27abeb2: pop    r12
    0x27abeb4: pop    r13
    0x27abeb6: pop    r14
    0x27abeb8: pop    r15
    0x27abeba: pop    rbp
    0x27abebb: ret
    0x27abebc: mov    rbx,rax
    0x27abebf: lea    rdi,[rbp-0x58]
    0x27abec3: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abec8: mov    rdi,rbx
    0x27abecb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27abdd0";
}
// XP2 pending 0x27ac620
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromPath(lua_State * L) {
    /* XP2 assembly
    0x27ac620: mov    rsi,QWORD PTR [rip+0x13753b9]        # 3b219e0 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const+0x1327f40>
    0x27ac627: xor    edx,edx
    0x27ac629: jmp    1e46220 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac620";
}
// XP2 pending 0x27abed0
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromPath(lua_State * L) {
    /* XP2 assembly
    0x27abed0: push   rbp
    0x27abed1: mov    rbp,rsp
    0x27abed4: push   r15
    0x27abed6: push   r14
    0x27abed8: push   r13
    0x27abeda: push   r12
    0x27abedc: push   rbx
    0x27abedd: sub    rsp,0x48
    0x27abee1: mov    r13,rdi
    0x27abee4: mov    esi,0x1
    0x27abee9: mov    edx,0x1
    0x27abeee: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27abef3: mov    QWORD PTR [rbp-0x30],rax
    0x27abef7: lea    r12,[rbp-0x68]
    0x27abefb: mov    rdi,r12
    0x27abefe: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abf03: lea    r15,[rbp-0x60]
    0x27abf07: mov    rdi,r15
    0x27abf0a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27abf0f: mov    rdi,r13
    0x27abf12: mov    rsi,r12
    0x27abf15: mov    rdx,r15
    0x27abf18: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27abf1d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27abf22: mov    rdi,rax
    0x27abf25: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27abf2a: mov    edx,eax
    0x27abf2c: lea    rax,[rdx*4+0xf]
    0x27abf34: movabs rcx,0x7fffffff0
    0x27abf3e: and    rcx,rax
    0x27abf41: mov    rsi,rsp
    0x27abf44: sub    rsi,rcx
    0x27abf47: mov    rsp,rsi
    0x27abf4a: lea    rdi,[rbp-0x58]
    0x27abf4e: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27abf53: mov    rdi,r12
    0x27abf56: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abf5b: mov    r14d,eax
    0x27abf5e: mov    rdi,r12
    0x27abf61: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abf66: mov    r12d,eax
    0x27abf69: mov    rdi,r15
    0x27abf6c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27abf71: mov    ebx,eax
    0x27abf73: mov    rdi,r15
    0x27abf76: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27abf7b: mov    rdi,QWORD PTR [rbp-0x30]
    0x27abf7f: mov    esi,r14d
    0x27abf82: mov    edx,r12d
    0x27abf85: mov    ecx,ebx
    0x27abf87: mov    r8d,eax
    0x27abf8a: lea    r9,[rbp-0x58]
    0x27abf8e: call   1f18a10 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*) const@plt>
    0x27abf93: lea    rsi,[rbp-0x58]
    0x27abf97: mov    rdi,r13
    0x27abf9a: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27abf9f: lea    rdi,[rbp-0x58]
    0x27abfa3: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abfa8: mov    eax,0x1
    0x27abfad: lea    rsp,[rbp-0x28]
    0x27abfb1: pop    rbx
    0x27abfb2: pop    r12
    0x27abfb4: pop    r13
    0x27abfb6: pop    r14
    0x27abfb8: pop    r15
    0x27abfba: pop    rbp
    0x27abfbb: ret
    0x27abfbc: mov    rbx,rax
    0x27abfbf: lea    rdi,[rbp-0x58]
    0x27abfc3: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27abfc8: mov    rdi,rbx
    0x27abfcb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27abed0";
}
// XP2 pending 0x27ac630
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x27ac630: mov    rsi,QWORD PTR [rip+0x1371689]        # 3b1dcc0 <GameCore::Cache::Trade::Manager::CalculateOriginYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const+0x1324110>
    0x27ac637: xor    edx,edx
    0x27ac639: jmp    1e896b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac630";
}
// XP2 pending 0x27abfd0
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x27abfd0: push   rbp
    0x27abfd1: mov    rbp,rsp
    0x27abfd4: push   r15
    0x27abfd6: push   r14
    0x27abfd8: push   r13
    0x27abfda: push   r12
    0x27abfdc: push   rbx
    0x27abfdd: sub    rsp,0x48
    0x27abfe1: mov    r13,rdi
    0x27abfe4: mov    esi,0x1
    0x27abfe9: mov    edx,0x1
    0x27abfee: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27abff3: mov    QWORD PTR [rbp-0x38],rax
    0x27abff7: lea    r15,[rbp-0x48]
    0x27abffb: mov    rdi,r15
    0x27abffe: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27ac003: lea    rbx,[rbp-0x40]
    0x27ac007: mov    rdi,rbx
    0x27ac00a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27ac00f: mov    rdi,r13
    0x27ac012: mov    rsi,r15
    0x27ac015: mov    rdx,rbx
    0x27ac018: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27ac01d: mov    rdi,r13
    0x27ac020: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ac025: mov    ecx,0xffffffff
    0x27ac02a: cmp    eax,0x6
    0x27ac02d: jl     27ac03e
    0x27ac02f: mov    esi,0x6
    0x27ac034: mov    rdi,r13
    0x27ac037: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ac03c: mov    ecx,eax
    0x27ac03e: mov    QWORD PTR [rbp-0x30],rcx
    0x27ac042: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27ac047: mov    rdi,rax
    0x27ac04a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27ac04f: mov    edx,eax
    0x27ac051: lea    rax,[rdx*4+0xf]
    0x27ac059: movabs rcx,0x7fffffff0
    0x27ac063: and    rcx,rax
    0x27ac066: mov    rsi,rsp
    0x27ac069: sub    rsi,rcx
    0x27ac06c: mov    rsp,rsi
    0x27ac06f: lea    rdi,[rbp-0x70]
    0x27ac073: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27ac078: lea    rbx,[rbp-0x48]
    0x27ac07c: mov    rdi,rbx
    0x27ac07f: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ac084: mov    r14d,eax
    0x27ac087: mov    rdi,rbx
    0x27ac08a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ac08f: mov    ebx,eax
    0x27ac091: lea    r12,[rbp-0x40]
    0x27ac095: mov    rdi,r12
    0x27ac098: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ac09d: mov    r15d,eax
    0x27ac0a0: mov    rdi,r12
    0x27ac0a3: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ac0a8: sub    rsp,0x8
    0x27ac0ac: mov    rdi,QWORD PTR [rbp-0x38]
    0x27ac0b0: mov    esi,r14d
    0x27ac0b3: mov    edx,ebx
    0x27ac0b5: mov    ecx,r15d
    0x27ac0b8: mov    r8d,eax
    0x27ac0bb: lea    r9,[rbp-0x70]
    0x27ac0bf: push   0xffffffffffffffff
    0x27ac0c1: push   0x1
    0x27ac0c3: push   QWORD PTR [rbp-0x30]
    0x27ac0c6: call   1e5fda0 <GameCore::Cache::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)@plt>
    0x27ac0cb: add    rsp,0x20
    0x27ac0cf: lea    rsi,[rbp-0x70]
    0x27ac0d3: mov    rdi,r13
    0x27ac0d6: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27ac0db: lea    rdi,[rbp-0x70]
    0x27ac0df: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27ac0e4: mov    eax,0x1
    0x27ac0e9: lea    rsp,[rbp-0x28]
    0x27ac0ed: pop    rbx
    0x27ac0ee: pop    r12
    0x27ac0f0: pop    r13
    0x27ac0f2: pop    r14
    0x27ac0f4: pop    r15
    0x27ac0f6: pop    rbp
    0x27ac0f7: ret
    0x27ac0f8: mov    rbx,rax
    0x27ac0fb: lea    rdi,[rbp-0x70]
    0x27ac0ff: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27ac104: mov    rdi,rbx
    0x27ac107: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27abfd0";
}
// XP2 pending 0x27ac640
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x27ac640: mov    rsi,QWORD PTR [rip+0x1374141]        # 3b20788 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const+0x1326a98>
    0x27ac647: xor    edx,edx
    0x27ac649: jmp    1e896b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac640";
}
// XP2 pending 0x27ac110
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State * L) {
    /* XP2 assembly
    0x27ac110: push   rbp
    0x27ac111: mov    rbp,rsp
    0x27ac114: push   r15
    0x27ac116: push   r14
    0x27ac118: push   r13
    0x27ac11a: push   r12
    0x27ac11c: push   rbx
    0x27ac11d: sub    rsp,0x48
    0x27ac121: mov    r13,rdi
    0x27ac124: mov    esi,0x1
    0x27ac129: mov    edx,0x1
    0x27ac12e: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ac133: mov    QWORD PTR [rbp-0x38],rax
    0x27ac137: lea    r15,[rbp-0x48]
    0x27ac13b: mov    rdi,r15
    0x27ac13e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27ac143: lea    rbx,[rbp-0x40]
    0x27ac147: mov    rdi,rbx
    0x27ac14a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27ac14f: mov    rdi,r13
    0x27ac152: mov    rsi,r15
    0x27ac155: mov    rdx,rbx
    0x27ac158: call   27ac480 <GameCore::Cache::Lua::GetOriginAndDestination(lua_State*, int, GameCore::Player::CityID&, GameCore::Player::CityID&)>
    0x27ac15d: mov    rdi,r13
    0x27ac160: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27ac165: mov    ecx,0xffffffff
    0x27ac16a: cmp    eax,0x6
    0x27ac16d: jl     27ac17e
    0x27ac16f: mov    esi,0x6
    0x27ac174: mov    rdi,r13
    0x27ac177: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ac17c: mov    ecx,eax
    0x27ac17e: mov    QWORD PTR [rbp-0x30],rcx
    0x27ac182: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27ac187: mov    rdi,rax
    0x27ac18a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27ac18f: mov    edx,eax
    0x27ac191: lea    rax,[rdx*4+0xf]
    0x27ac199: movabs rcx,0x7fffffff0
    0x27ac1a3: and    rcx,rax
    0x27ac1a6: mov    rsi,rsp
    0x27ac1a9: sub    rsi,rcx
    0x27ac1ac: mov    rsp,rsi
    0x27ac1af: lea    rdi,[rbp-0x70]
    0x27ac1b3: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x27ac1b8: lea    rbx,[rbp-0x48]
    0x27ac1bc: mov    rdi,rbx
    0x27ac1bf: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ac1c4: mov    r14d,eax
    0x27ac1c7: mov    rdi,rbx
    0x27ac1ca: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ac1cf: mov    ebx,eax
    0x27ac1d1: lea    r12,[rbp-0x40]
    0x27ac1d5: mov    rdi,r12
    0x27ac1d8: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ac1dd: mov    r15d,eax
    0x27ac1e0: mov    rdi,r12
    0x27ac1e3: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ac1e8: sub    rsp,0x8
    0x27ac1ec: mov    rdi,QWORD PTR [rbp-0x38]
    0x27ac1f0: mov    esi,r14d
    0x27ac1f3: mov    edx,ebx
    0x27ac1f5: mov    ecx,r15d
    0x27ac1f8: mov    r8d,eax
    0x27ac1fb: lea    r9,[rbp-0x70]
    0x27ac1ff: push   0xffffffffffffffff
    0x27ac201: push   0x1
    0x27ac203: push   QWORD PTR [rbp-0x30]
    0x27ac206: call   1e74060 <GameCore::Cache::Trade::Manager::CalculateDestinationYieldsFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)@plt>
    0x27ac20b: add    rsp,0x20
    0x27ac20f: lea    rsi,[rbp-0x70]
    0x27ac213: mov    rdi,r13
    0x27ac216: call   27ac4f0 <GameCore::Cache::Lua::PushVector(lua_State*, Types::BufferVector<FixedPointT<8u> > const&)>
    0x27ac21b: lea    rdi,[rbp-0x70]
    0x27ac21f: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27ac224: mov    eax,0x1
    0x27ac229: lea    rsp,[rbp-0x28]
    0x27ac22d: pop    rbx
    0x27ac22e: pop    r12
    0x27ac230: pop    r13
    0x27ac232: pop    r14
    0x27ac234: pop    r15
    0x27ac236: pop    rbp
    0x27ac237: ret
    0x27ac238: mov    rbx,rax
    0x27ac23b: lea    rdi,[rbp-0x70]
    0x27ac23f: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x27ac244: mov    rdi,rbx
    0x27ac247: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ac110";
}
// XP2 pending 0x27ac650
int32 GameCore::Cache::Lua::ITradeManager::lCalculateOriginReligiousPressureFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x27ac650: mov    rsi,QWORD PTR [rip+0x1365871]        # 3b11ec8 <GameCore::Cache::Trade::Manager::CalculateOriginReligiousPressureFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const+0x1318098>
    0x27ac657: xor    edx,edx
    0x27ac659: jmp    1e35e80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac650";
}
// XP2 pending 0x27ac660
int32 GameCore::Cache::Lua::ITradeManager::lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State * L) {
    /* XP2 assembly
    0x27ac660: mov    rsi,QWORD PTR [rip+0x13734e1]        # 3b1fb48 <GameCore::Cache::Trade::Manager::CalculateDestinationReligiousPressureFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const+0x1325c78>
    0x27ac667: xor    edx,edx
    0x27ac669: jmp    1e35e80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac660";
}
// XP2 pending 0x27ac670
int32 GameCore::Cache::Lua::ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x27ac670: mov    rsi,QWORD PTR [rip+0x136c0b9]        # 3b18730 <GameCore::Cache::Trade::Manager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const+0x131e7c0>
    0x27ac677: xor    edx,edx
    0x27ac679: jmp    1f3bab0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac670";
}
// XP2 pending 0x27ac680
int32 GameCore::Cache::Lua::ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State * L) {
    /* XP2 assembly
    0x27ac680: mov    rsi,QWORD PTR [rip+0x136f4f1]        # 3b1bb78 <GameCore::Cache::Trade::Manager::CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const+0x1321b78>
    0x27ac687: xor    edx,edx
    0x27ac689: jmp    1f3bab0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8u>, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ac680";
}
// XP2 pending 0x27ac250
int32 GameCore::Cache::Lua::ITradeManager::lGetTradeRoutePath(lua_State * L) {
    /* XP2 assembly
    0x27ac250: push   rbp
    0x27ac251: push   r15
    0x27ac253: push   r14
    0x27ac255: push   r13
    0x27ac257: push   r12
    0x27ac259: push   rbx
    0x27ac25a: sub    rsp,0x38
    0x27ac25e: mov    r15,rdi
    0x27ac261: mov    esi,0x1
    0x27ac266: mov    edx,0x1
    0x27ac26b: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ac270: mov    QWORD PTR [rsp+0x30],rax
    0x27ac275: mov    esi,0x2
    0x27ac27a: mov    rdi,r15
    0x27ac27d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ac282: mov    r12d,eax
    0x27ac285: mov    esi,0x3
    0x27ac28a: mov    rdi,r15
    0x27ac28d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ac292: mov    r13d,eax
    0x27ac295: mov    esi,0x4
    0x27ac29a: mov    rdi,r15
    0x27ac29d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ac2a2: mov    ebp,eax
    0x27ac2a4: mov    esi,0x5
    0x27ac2a9: mov    rdi,r15
    0x27ac2ac: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ac2b1: mov    ebx,eax
    0x27ac2b3: lea    r14,[rsp+0x18]
    0x27ac2b8: mov    rdi,r14
    0x27ac2bb: call   1f0e550 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ac2c0: mov    rdi,QWORD PTR [rsp+0x30]
    0x27ac2c5: mov    esi,r12d
    0x27ac2c8: mov    edx,r13d
    0x27ac2cb: mov    ecx,ebp
    0x27ac2cd: mov    r8d,ebx
    0x27ac2d0: mov    r9,r14
    0x27ac2d3: call   1f572b0 <GameCore::Cache::Trade::Manager::GetTradeRoutePath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x27ac2d8: lea    rdi,[rsp+0x18]
    0x27ac2dd: call   1f7ebe0 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ac2e2: mov    r14d,eax
    0x27ac2e5: xor    edx,edx
    0x27ac2e7: mov    rdi,r15
    0x27ac2ea: mov    esi,r14d
    0x27ac2ed: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27ac2f2: lea    rbx,[rsp+0x18]
    0x27ac2f7: mov    rdi,rbx
    0x27ac2fa: call   1f972a0 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27ac2ff: mov    rbp,rax
    0x27ac302: mov    rdi,rbx
    0x27ac305: call   1ece040 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27ac30a: mov    r12,rax
    0x27ac30d: cmp    rbp,r12
    0x27ac310: je     27ac346
    0x27ac312: mov    ebx,0x1
    0x27ac317: nop    WORD PTR [rax+rax*1+0x0]
    0x27ac320: mov    esi,DWORD PTR [rbp+0x0]
    0x27ac323: mov    rdi,r15
    0x27ac326: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27ac32b: mov    esi,0xfffffffe
    0x27ac330: mov    rdi,r15
    0x27ac333: mov    edx,ebx
    0x27ac335: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27ac33a: add    ebx,0x1
    0x27ac33d: add    rbp,0x8
    0x27ac341: cmp    r12,rbp
    0x27ac344: jne    27ac320
    0x27ac346: lea    rdi,[rsp+0x8]
    0x27ac34b: xor    ecx,ecx
    0x27ac34d: mov    rsi,r15
    0x27ac350: mov    edx,r14d
    0x27ac353: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27ac358: lea    rbp,[rsp+0x18]
    0x27ac35d: mov    rdi,rbp
    0x27ac360: call   1f972a0 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27ac365: mov    rbx,rax
    0x27ac368: mov    rdi,rbp
    0x27ac36b: call   1ece040 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27ac370: mov    r12,rax
    0x27ac373: cmp    rbx,r12
    0x27ac376: je     27ac3aa
    0x27ac378: mov    ebp,0x1
    0x27ac37d: lea    r13,[rsp+0x8]
    0x27ac382: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27ac390: movsx  edx,WORD PTR [rbx+0x4]
    0x27ac394: mov    rdi,r13
    0x27ac397: mov    esi,ebp
    0x27ac399: call   1e344c0 <void Lua::Table::SetField<short>(int, short)@plt>
    0x27ac39e: add    ebp,0x1
    0x27ac3a1: add    rbx,0x8
    0x27ac3a5: cmp    r12,rbx
    0x27ac3a8: jne    27ac390
    0x27ac3aa: lea    rdi,[rsp+0x8]
    0x27ac3af: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27ac3b4: lea    rdi,[rsp+0x8]
    0x27ac3b9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ac3be: lea    rdi,[rsp+0x8]
    0x27ac3c3: xor    ecx,ecx
    0x27ac3c5: mov    rsi,r15
    0x27ac3c8: mov    edx,r14d
    0x27ac3cb: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27ac3d0: lea    rbp,[rsp+0x18]
    0x27ac3d5: mov    rdi,rbp
    0x27ac3d8: call   1f972a0 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27ac3dd: mov    rbx,rax
    0x27ac3e0: mov    rdi,rbp
    0x27ac3e3: call   1ece040 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27ac3e8: mov    r14,rax
    0x27ac3eb: cmp    rbx,r14
    0x27ac3ee: je     27ac41a
    0x27ac3f0: mov    ebp,0x1
    0x27ac3f5: lea    r15,[rsp+0x8]
    0x27ac3fa: nop    WORD PTR [rax+rax*1+0x0]
    0x27ac400: movsx  edx,WORD PTR [rbx+0x6]
    0x27ac404: mov    rdi,r15
    0x27ac407: mov    esi,ebp
    0x27ac409: call   1e344c0 <void Lua::Table::SetField<short>(int, short)@plt>
    0x27ac40e: add    ebp,0x1
    0x27ac411: add    rbx,0x8
    0x27ac415: cmp    r14,rbx
    0x27ac418: jne    27ac400
    0x27ac41a: lea    rdi,[rsp+0x8]
    0x27ac41f: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27ac424: lea    rdi,[rsp+0x8]
    0x27ac429: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ac42e: lea    rdi,[rsp+0x18]
    0x27ac433: call   1fb3930 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ac438: mov    eax,0x3
    0x27ac43d: add    rsp,0x38
    0x27ac441: pop    rbx
    0x27ac442: pop    r12
    0x27ac444: pop    r13
    0x27ac446: pop    r14
    0x27ac448: pop    r15
    0x27ac44a: pop    rbp
    0x27ac44b: ret
    0x27ac44c: jmp    27ac45a
    0x27ac44e: jmp    27ac469
    0x27ac450: jmp    27ac45a
    0x27ac452: jmp    27ac469
    0x27ac454: jmp    27ac469
    0x27ac456: jmp    27ac469
    0x27ac458: jmp    27ac45a
    0x27ac45a: mov    rbx,rax
    0x27ac45d: lea    rdi,[rsp+0x8]
    0x27ac462: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ac467: jmp    27ac46c
    0x27ac469: mov    rbx,rax
    0x27ac46c: lea    rdi,[rsp+0x18]
    0x27ac471: call   1fb3930 <Types::Vector<GameCore::Cache::Trade::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ac476: mov    rdi,rbx
    0x27ac479: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ac250";
}
#endif // XP2 scaffold
