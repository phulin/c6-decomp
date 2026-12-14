
#if 0 // XP2 scaffold
// GameCore::Lua::ICityBuildQueue
// XP2 pending 0x2ca30c0
void GameCore::Lua::ICityBuildQueue::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca30c0: push   rbp
    0x2ca30c1: push   rbx
    0x2ca30c2: push   rax
    0x2ca30c3: mov    ebp,esi
    0x2ca30c5: mov    rbx,rdi
    0x2ca30c8: mov    rsi,QWORD PTR [rip+0xe69039]        # 3b0c108 <GameCore::Lua::ICityBuildQueue::lGetTurnsLeft(lua_State*)+0xe68cf8>
    0x2ca30cf: lea    rcx,[rip+0x267123]        # 2f0a1f9 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xe9>
    0x2ca30d6: xor    edx,edx
    0x2ca30d8: xor    r8d,r8d
    0x2ca30db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca30e0: lea    rdx,[rip+0x267113]        # 2f0a1fa <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xea>
    0x2ca30e7: mov    rdi,rbx
    0x2ca30ea: mov    esi,ebp
    0x2ca30ec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca30f1: mov    rsi,QWORD PTR [rip+0xe63918]        # 3b06a10 <GameCore::Lua::ICityBuildQueue::lCanProduce(lua_State*)+0xe635e0>
    0x2ca30f8: lea    rcx,[rip+0x2670ee]        # 2f0a1ed <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xdd>
    0x2ca30ff: xor    edx,edx
    0x2ca3101: xor    r8d,r8d
    0x2ca3104: mov    rdi,rbx
    0x2ca3107: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca310c: lea    rdx,[rip+0x2670db]        # 2f0a1ee <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xde>
    0x2ca3113: mov    rdi,rbx
    0x2ca3116: mov    esi,ebp
    0x2ca3118: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca311d: mov    rsi,QWORD PTR [rip+0xe795d4]        # 3b1c6f8 <GameCore::Lua::ICityBuildQueue::lGetAvailableProductionTypes(lua_State*)+0xe792a8>
    0x2ca3124: lea    rcx,[rip+0x2d8185]        # 2f7b2b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x50>
    0x2ca312b: xor    edx,edx
    0x2ca312d: xor    r8d,r8d
    0x2ca3130: mov    rdi,rbx
    0x2ca3133: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3138: lea    rdx,[rip+0x2d8172]        # 2f7b2b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x51>
    0x2ca313f: mov    rdi,rbx
    0x2ca3142: mov    esi,ebp
    0x2ca3144: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3149: mov    rsi,QWORD PTR [rip+0xe71a98]        # 3b14be8 <GameCore::Lua::ICityBuildQueue::lHasProductionProgress(lua_State*)+0xe71778>
    0x2ca3150: lea    rcx,[rip+0x2670b0]        # 2f0a207 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xf7>
    0x2ca3157: xor    edx,edx
    0x2ca3159: xor    r8d,r8d
    0x2ca315c: mov    rdi,rbx
    0x2ca315f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3164: lea    rdx,[rip+0x26709d]        # 2f0a208 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xf8>
    0x2ca316b: mov    rdi,rbx
    0x2ca316e: mov    esi,ebp
    0x2ca3170: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3175: mov    rsi,QWORD PTR [rip+0xe645f4]        # 3b07770 <GameCore::Lua::ICityBuildQueue::lHasBuildingProductionProgress(lua_State*)+0xe64240>
    0x2ca317c: lea    rcx,[rip+0x2d814a]        # 2f7b2cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x6d>
    0x2ca3183: xor    edx,edx
    0x2ca3185: xor    r8d,r8d
    0x2ca3188: mov    rdi,rbx
    0x2ca318b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3190: lea    rdx,[rip+0x2d8137]        # 2f7b2ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x6e>
    0x2ca3197: mov    rdi,rbx
    0x2ca319a: mov    esi,ebp
    0x2ca319c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca31a1: mov    rsi,QWORD PTR [rip+0xe73db8]        # 3b16f60 <GameCore::Lua::ICityBuildQueue::lHasDistrictProductionProgress(lua_State*)+0xe739e0>
    0x2ca31a8: lea    rcx,[rip+0x2d813d]        # 2f7b2ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x8c>
    0x2ca31af: xor    edx,edx
    0x2ca31b1: xor    r8d,r8d
    0x2ca31b4: mov    rdi,rbx
    0x2ca31b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca31bc: lea    rdx,[rip+0x2d812a]        # 2f7b2ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x8d>
    0x2ca31c3: mov    rdi,rbx
    0x2ca31c6: mov    esi,ebp
    0x2ca31c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca31cd: mov    rsi,QWORD PTR [rip+0xe6a1dc]        # 3b0d3b0 <GameCore::Lua::ICityBuildQueue::lHasBeenPlaced(lua_State*)+0xe69de0>
    0x2ca31d4: lea    rcx,[rip+0x267043]        # 2f0a21e <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x10e>
    0x2ca31db: xor    edx,edx
    0x2ca31dd: xor    r8d,r8d
    0x2ca31e0: mov    rdi,rbx
    0x2ca31e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca31e8: lea    rdx,[rip+0x267030]        # 2f0a21f <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x10f>
    0x2ca31ef: mov    rdi,rbx
    0x2ca31f2: mov    esi,ebp
    0x2ca31f4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca31f9: mov    rsi,QWORD PTR [rip+0xe75620]        # 3b18820 <GameCore::Lua::ICityBuildQueue::lHasBuildingBeenPlaced(lua_State*)+0xe75170>
    0x2ca3200: lea    rcx,[rip+0x2d8104]        # 2f7b30b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xab>
    0x2ca3207: xor    edx,edx
    0x2ca3209: xor    r8d,r8d
    0x2ca320c: mov    rdi,rbx
    0x2ca320f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3214: lea    rdx,[rip+0x2d80f1]        # 2f7b30c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xac>
    0x2ca321b: mov    rdi,rbx
    0x2ca321e: mov    esi,ebp
    0x2ca3220: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3225: mov    rsi,QWORD PTR [rip+0xe741a4]        # 3b173d0 <GameCore::Lua::ICityBuildQueue::lHasDistrictBeenPlaced(lua_State*)+0xe73cd0>
    0x2ca322c: lea    rcx,[rip+0x2d80ef]        # 2f7b322 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xc2>
    0x2ca3233: xor    edx,edx
    0x2ca3235: xor    r8d,r8d
    0x2ca3238: mov    rdi,rbx
    0x2ca323b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3240: lea    rdx,[rip+0x2d80dc]        # 2f7b323 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xc3>
    0x2ca3247: mov    rdi,rbx
    0x2ca324a: mov    esi,ebp
    0x2ca324c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3251: mov    rsi,QWORD PTR [rip+0xe6d780]        # 3b109d8 <GameCore::Lua::ICityBuildQueue::lCreateBuilding(lua_State*)+0xe6d288>
    0x2ca3258: lea    rcx,[rip+0x2d80da]        # 2f7b339 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xd9>
    0x2ca325f: xor    edx,edx
    0x2ca3261: xor    r8d,r8d
    0x2ca3264: mov    rdi,rbx
    0x2ca3267: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca326c: lea    rdx,[rip+0x2d80c7]        # 2f7b33a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xda>
    0x2ca3273: mov    rdi,rbx
    0x2ca3276: mov    esi,ebp
    0x2ca3278: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca327d: mov    rsi,QWORD PTR [rip+0xe79aa4]        # 3b1cd28 <GameCore::Lua::ICityBuildQueue::lCreateIncompleteBuilding(lua_State*)+0xe79558>
    0x2ca3284: lea    rcx,[rip+0x2d80be]        # 2f7b349 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xe9>
    0x2ca328b: xor    edx,edx
    0x2ca328d: xor    r8d,r8d
    0x2ca3290: mov    rdi,rbx
    0x2ca3293: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3298: lea    rdx,[rip+0x2d80ab]        # 2f7b34a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xea>
    0x2ca329f: mov    rdi,rbx
    0x2ca32a2: mov    esi,ebp
    0x2ca32a4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca32a9: mov    rsi,QWORD PTR [rip+0xe6a340]        # 3b0d5f0 <GameCore::Lua::ICityBuildQueue::lCreateDistrict(lua_State*)+0xe69d70>
    0x2ca32b0: lea    rcx,[rip+0x2d80ac]        # 2f7b363 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x103>
    0x2ca32b7: xor    edx,edx
    0x2ca32b9: xor    r8d,r8d
    0x2ca32bc: mov    rdi,rbx
    0x2ca32bf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca32c4: lea    rdx,[rip+0x2d8099]        # 2f7b364 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x104>
    0x2ca32cb: mov    rdi,rbx
    0x2ca32ce: mov    esi,ebp
    0x2ca32d0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca32d5: mov    rsi,QWORD PTR [rip+0xe776ac]        # 3b1a988 <GameCore::Lua::ICityBuildQueue::lCreateIncompleteDistrict(lua_State*)+0xe77088>
    0x2ca32dc: lea    rcx,[rip+0x2d8090]        # 2f7b373 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x113>
    0x2ca32e3: xor    edx,edx
    0x2ca32e5: xor    r8d,r8d
    0x2ca32e8: mov    rdi,rbx
    0x2ca32eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca32f0: lea    rdx,[rip+0x2d807d]        # 2f7b374 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x114>
    0x2ca32f7: mov    rdi,rbx
    0x2ca32fa: mov    esi,ebp
    0x2ca32fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3301: mov    rsi,QWORD PTR [rip+0xe73118]        # 3b16420 <GameCore::Lua::ICityBuildQueue::lRemoveBuilding(lua_State*)+0xe72a70>
    0x2ca3308: lea    rcx,[rip+0x2d807e]        # 2f7b38d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x12d>
    0x2ca330f: xor    edx,edx
    0x2ca3311: xor    r8d,r8d
    0x2ca3314: mov    rdi,rbx
    0x2ca3317: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca331c: lea    rdx,[rip+0x2d806b]        # 2f7b38e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x12e>
    0x2ca3323: mov    rdi,rbx
    0x2ca3326: mov    esi,ebp
    0x2ca3328: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca332d: mov    rsi,QWORD PTR [rip+0xe7a9f4]        # 3b1dd28 <GameCore::Lua::ICityBuildQueue::lRemoveDistrict(lua_State*)+0xe7a338>
    0x2ca3334: lea    rcx,[rip+0x2d8062]        # 2f7b39d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x13d>
    0x2ca333b: xor    edx,edx
    0x2ca333d: xor    r8d,r8d
    0x2ca3340: mov    rdi,rbx
    0x2ca3343: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3348: lea    rdx,[rip+0x2d804f]        # 2f7b39e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x13e>
    0x2ca334f: mov    rdi,rbx
    0x2ca3352: mov    esi,ebp
    0x2ca3354: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3359: mov    rsi,QWORD PTR [rip+0xe662a8]        # 3b09608 <GameCore::Lua::ICityBuildQueue::lCurrentlyBuilding(lua_State*)+0xe65ba8>
    0x2ca3360: lea    rcx,[rip+0x2d8046]        # 2f7b3ad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x14d>
    0x2ca3367: xor    edx,edx
    0x2ca3369: xor    r8d,r8d
    0x2ca336c: mov    rdi,rbx
    0x2ca336f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3374: lea    rdx,[rip+0x2d8033]        # 2f7b3ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x14e>
    0x2ca337b: mov    rdi,rbx
    0x2ca337e: mov    esi,ebp
    0x2ca3380: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3385: mov    rsi,QWORD PTR [rip+0xe649a4]        # 3b07d30 <GameCore::Lua::ICityBuildQueue::lAddProgress(lua_State*)+0xe641e0>
    0x2ca338c: lea    rcx,[rip+0x2d802d]        # 2f7b3c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x160>
    0x2ca3393: xor    edx,edx
    0x2ca3395: xor    r8d,r8d
    0x2ca3398: mov    rdi,rbx
    0x2ca339b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca33a0: lea    rdx,[rip+0x2d801a]        # 2f7b3c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x161>
    0x2ca33a7: mov    rdi,rbx
    0x2ca33aa: mov    esi,ebp
    0x2ca33ac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca33b1: mov    rsi,QWORD PTR [rip+0xe76fc0]        # 3b1a378 <GameCore::Lua::ICityBuildQueue::lFinishProgress(lua_State*)+0xe767d8>
    0x2ca33b8: lea    rcx,[rip+0x2d800e]        # 2f7b3cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x16d>
    0x2ca33bf: xor    edx,edx
    0x2ca33c1: xor    r8d,r8d
    0x2ca33c4: mov    rdi,rbx
    0x2ca33c7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca33cc: lea    rdx,[rip+0x2d7ffb]        # 2f7b3ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x16e>
    0x2ca33d3: mov    rdi,rbx
    0x2ca33d6: mov    esi,ebp
    0x2ca33d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca33dd: mov    rsi,QWORD PTR [rip+0xe63aac]        # 3b06e90 <GameCore::Lua::ICityBuildQueue::lCheckActiveProduction(lua_State*)+0xe632c0>
    0x2ca33e4: lea    rcx,[rip+0x2d7ff2]        # 2f7b3dd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x17d>
    0x2ca33eb: xor    edx,edx
    0x2ca33ed: xor    r8d,r8d
    0x2ca33f0: mov    rdi,rbx
    0x2ca33f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca33f8: lea    rdx,[rip+0x2d7fdf]        # 2f7b3de <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x17e>
    0x2ca33ff: mov    rdi,rbx
    0x2ca3402: mov    esi,ebp
    0x2ca3404: add    rsp,0x8
    0x2ca3408: pop    rbx
    0x2ca3409: pop    rbp
    0x2ca340a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca30c0";
}
// XP2 pending 0x2ca3c00
void GameCore::Lua::ICityBuildQueue::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca3c00: jmp    1f5e830 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca3c00";
}
// XP2 pending 0x2ca30a0
const char * GameCore::Lua::ICityBuildQueue::GetTypeName() {
    /* XP2 assembly
    0x2ca30a0: lea    rax,[rip+0x266f0f]        # 2f09fb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2a6>
    0x2ca30a7: ret
    */
    throw "TODO: reconstruct 0x2ca30a0";
}
// XP2 pending 0x2ca3430
int32 GameCore::Lua::ICityBuildQueue::lCanProduce(lua_State * L) {
    /* XP2 assembly
    0x2ca3430: push   rax
    0x2ca3431: lea    rsi,[rip+0x2d7fbc]        # 2f7b3f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x194>
    0x2ca3438: xor    eax,eax
    0x2ca343a: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca343f: xor    eax,eax
    0x2ca3441: pop    rcx
    0x2ca3442: ret
    */
    throw "TODO: reconstruct 0x2ca3430";
}
// XP2 pending 0x2ca3450
int32 GameCore::Lua::ICityBuildQueue::lGetAvailableProductionTypes(lua_State * L) {
    /* XP2 assembly
    0x2ca3450: push   rax
    0x2ca3451: lea    rsi,[rip+0x2d7f9c]        # 2f7b3f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x194>
    0x2ca3458: xor    eax,eax
    0x2ca345a: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca345f: xor    eax,eax
    0x2ca3461: pop    rcx
    0x2ca3462: ret
    */
    throw "TODO: reconstruct 0x2ca3450";
}
// XP2 pending 0x2ca3410
int32 GameCore::Lua::ICityBuildQueue::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x2ca3410: push   rax
    0x2ca3411: lea    rsi,[rip+0x2d7fdc]        # 2f7b3f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x194>
    0x2ca3418: xor    eax,eax
    0x2ca341a: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca341f: xor    eax,eax
    0x2ca3421: pop    rcx
    0x2ca3422: ret
    */
    throw "TODO: reconstruct 0x2ca3410";
}
// XP2 pending 0x2ca3470
int32 GameCore::Lua::ICityBuildQueue::lHasProductionProgress(lua_State * L) {
    /* XP2 assembly
    0x2ca3470: push   rbp
    0x2ca3471: push   r14
    0x2ca3473: push   rbx
    0x2ca3474: mov    rbx,rdi
    0x2ca3477: mov    ebp,0x1
    0x2ca347c: mov    esi,0x1
    0x2ca3481: mov    edx,0x1
    0x2ca3486: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca348b: mov    r14,rax
    0x2ca348e: mov    esi,0x2
    0x2ca3493: mov    rdi,rbx
    0x2ca3496: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca349b: cmp    eax,0x15d11e18
    0x2ca34a0: je     2ca34c9
    0x2ca34a2: cmp    eax,0x80d3734
    0x2ca34a7: je     2ca34ed
    0x2ca34a9: cmp    eax,0xd8a30267
    0x2ca34ae: jne    2ca3516
    0x2ca34b0: mov    esi,0x3
    0x2ca34b5: mov    rdi,rbx
    0x2ca34b8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca34bd: mov    rdi,r14
    0x2ca34c0: mov    esi,eax
    0x2ca34c2: call   1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x2ca34c7: jmp    2ca3504
    0x2ca34c9: mov    esi,0x3
    0x2ca34ce: mov    rdi,rbx
    0x2ca34d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca34d6: mov    rdi,r14
    0x2ca34d9: mov    esi,eax
    0x2ca34db: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x2ca34e0: movzx  esi,al
    0x2ca34e3: mov    rdi,rbx
    0x2ca34e6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca34eb: jmp    2ca3529
    0x2ca34ed: mov    esi,0x3
    0x2ca34f2: mov    rdi,rbx
    0x2ca34f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca34fa: mov    rdi,r14
    0x2ca34fd: mov    esi,eax
    0x2ca34ff: call   1f27f30 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x2ca3504: movzx  esi,al
    0x2ca3507: mov    rdi,rbx
    0x2ca350a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca350f: mov    ebp,0x1
    0x2ca3514: jmp    2ca3529
    0x2ca3516: lea    rsi,[rip+0x2d7ee8]        # 2f7b405 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1a5>
    0x2ca351d: xor    ebp,ebp
    0x2ca351f: xor    eax,eax
    0x2ca3521: mov    rdi,rbx
    0x2ca3524: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca3529: mov    eax,ebp
    0x2ca352b: pop    rbx
    0x2ca352c: pop    r14
    0x2ca352e: pop    rbp
    0x2ca352f: ret
    */
    throw "TODO: reconstruct 0x2ca3470";
}
// XP2 pending 0x2ca3530
int32 GameCore::Lua::ICityBuildQueue::lHasBuildingProductionProgress(lua_State * L) {
    /* XP2 assembly
    0x2ca3530: push   r14
    0x2ca3532: push   rbx
    0x2ca3533: push   rax
    0x2ca3534: mov    rbx,rdi
    0x2ca3537: mov    esi,0x1
    0x2ca353c: mov    edx,0x1
    0x2ca3541: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3546: mov    r14,rax
    0x2ca3549: mov    esi,0x3
    0x2ca354e: mov    rdi,rbx
    0x2ca3551: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3556: mov    rdi,r14
    0x2ca3559: mov    esi,eax
    0x2ca355b: call   1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x2ca3560: movzx  esi,al
    0x2ca3563: mov    rdi,rbx
    0x2ca3566: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca356b: mov    eax,0x1
    0x2ca3570: add    rsp,0x8
    0x2ca3574: pop    rbx
    0x2ca3575: pop    r14
    0x2ca3577: ret
    */
    throw "TODO: reconstruct 0x2ca3530";
}
// XP2 pending 0x2ca3580
int32 GameCore::Lua::ICityBuildQueue::lHasDistrictProductionProgress(lua_State * L) {
    /* XP2 assembly
    0x2ca3580: push   r14
    0x2ca3582: push   rbx
    0x2ca3583: push   rax
    0x2ca3584: mov    rbx,rdi
    0x2ca3587: mov    esi,0x1
    0x2ca358c: mov    edx,0x1
    0x2ca3591: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3596: mov    r14,rax
    0x2ca3599: mov    esi,0x3
    0x2ca359e: mov    rdi,rbx
    0x2ca35a1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca35a6: mov    rdi,r14
    0x2ca35a9: mov    esi,eax
    0x2ca35ab: call   1f27f30 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x2ca35b0: movzx  esi,al
    0x2ca35b3: mov    rdi,rbx
    0x2ca35b6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca35bb: mov    eax,0x1
    0x2ca35c0: add    rsp,0x8
    0x2ca35c4: pop    rbx
    0x2ca35c5: pop    r14
    0x2ca35c7: ret
    */
    throw "TODO: reconstruct 0x2ca3580";
}
// XP2 pending 0x2ca35d0
int32 GameCore::Lua::ICityBuildQueue::lHasBeenPlaced(lua_State * L) {
    /* XP2 assembly
    0x2ca35d0: push   rbp
    0x2ca35d1: push   r14
    0x2ca35d3: push   rbx
    0x2ca35d4: sub    rsp,0x10
    0x2ca35d8: mov    rbx,rdi
    0x2ca35db: mov    ebp,0x1
    0x2ca35e0: mov    esi,0x1
    0x2ca35e5: mov    edx,0x1
    0x2ca35ea: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca35ef: mov    r14,rax
    0x2ca35f2: mov    esi,0x2
    0x2ca35f7: mov    rdi,rbx
    0x2ca35fa: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca35ff: cmp    eax,0x15d11e18
    0x2ca3604: je     2ca362d
    0x2ca3606: cmp    eax,0x80d3734
    0x2ca360b: je     2ca365f
    0x2ca360d: cmp    eax,0xd8a30267
    0x2ca3612: jne    2ca3688
    0x2ca3614: mov    esi,0x3
    0x2ca3619: mov    rdi,rbx
    0x2ca361c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3621: mov    rdi,r14
    0x2ca3624: mov    esi,eax
    0x2ca3626: call   1e45980 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::BuildingTypes) const@plt>
    0x2ca362b: jmp    2ca3676
    0x2ca362d: mov    esi,0x3
    0x2ca3632: mov    rdi,rbx
    0x2ca3635: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca363a: lea    rdi,[rsp+0x8]
    0x2ca363f: mov    esi,eax
    0x2ca3641: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2ca3646: mov    esi,DWORD PTR [rsp+0x8]
    0x2ca364a: mov    rdi,r14
    0x2ca364d: call   1efd630 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::HashID) const@plt>
    0x2ca3652: movzx  esi,al
    0x2ca3655: mov    rdi,rbx
    0x2ca3658: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca365d: jmp    2ca369b
    0x2ca365f: mov    esi,0x3
    0x2ca3664: mov    rdi,rbx
    0x2ca3667: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca366c: mov    rdi,r14
    0x2ca366f: mov    esi,eax
    0x2ca3671: call   1e5b6c0 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::DistrictTypes) const@plt>
    0x2ca3676: movzx  esi,al
    0x2ca3679: mov    rdi,rbx
    0x2ca367c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca3681: mov    ebp,0x1
    0x2ca3686: jmp    2ca369b
    0x2ca3688: lea    rsi,[rip+0x2d7d76]        # 2f7b405 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1a5>
    0x2ca368f: xor    ebp,ebp
    0x2ca3691: xor    eax,eax
    0x2ca3693: mov    rdi,rbx
    0x2ca3696: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2ca369b: mov    eax,ebp
    0x2ca369d: add    rsp,0x10
    0x2ca36a1: pop    rbx
    0x2ca36a2: pop    r14
    0x2ca36a4: pop    rbp
    0x2ca36a5: ret
    */
    throw "TODO: reconstruct 0x2ca35d0";
}
// XP2 pending 0x2ca36b0
int32 GameCore::Lua::ICityBuildQueue::lHasBuildingBeenPlaced(lua_State * L) {
    /* XP2 assembly
    0x2ca36b0: push   r14
    0x2ca36b2: push   rbx
    0x2ca36b3: push   rax
    0x2ca36b4: mov    rbx,rdi
    0x2ca36b7: mov    esi,0x1
    0x2ca36bc: mov    edx,0x1
    0x2ca36c1: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca36c6: mov    r14,rax
    0x2ca36c9: mov    esi,0x2
    0x2ca36ce: mov    rdi,rbx
    0x2ca36d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca36d6: mov    rdi,r14
    0x2ca36d9: mov    esi,eax
    0x2ca36db: call   1e45980 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::BuildingTypes) const@plt>
    0x2ca36e0: movzx  esi,al
    0x2ca36e3: mov    rdi,rbx
    0x2ca36e6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca36eb: mov    eax,0x1
    0x2ca36f0: add    rsp,0x8
    0x2ca36f4: pop    rbx
    0x2ca36f5: pop    r14
    0x2ca36f7: ret
    */
    throw "TODO: reconstruct 0x2ca36b0";
}
// XP2 pending 0x2ca3700
int32 GameCore::Lua::ICityBuildQueue::lHasDistrictBeenPlaced(lua_State * L) {
    /* XP2 assembly
    0x2ca3700: push   r14
    0x2ca3702: push   rbx
    0x2ca3703: push   rax
    0x2ca3704: mov    rbx,rdi
    0x2ca3707: mov    esi,0x1
    0x2ca370c: mov    edx,0x1
    0x2ca3711: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3716: mov    r14,rax
    0x2ca3719: mov    esi,0x2
    0x2ca371e: mov    rdi,rbx
    0x2ca3721: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3726: mov    rdi,r14
    0x2ca3729: mov    esi,eax
    0x2ca372b: call   1e5b6c0 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::DistrictTypes) const@plt>
    0x2ca3730: movzx  esi,al
    0x2ca3733: mov    rdi,rbx
    0x2ca3736: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca373b: mov    eax,0x1
    0x2ca3740: add    rsp,0x8
    0x2ca3744: pop    rbx
    0x2ca3745: pop    r14
    0x2ca3747: ret
    */
    throw "TODO: reconstruct 0x2ca3700";
}
// XP2 pending 0x2ca3750
int32 GameCore::Lua::ICityBuildQueue::lCreateBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca3750: push   rbp
    0x2ca3751: push   r15
    0x2ca3753: push   r14
    0x2ca3755: push   rbx
    0x2ca3756: push   rax
    0x2ca3757: mov    rbx,rdi
    0x2ca375a: mov    esi,0x1
    0x2ca375f: mov    edx,0x1
    0x2ca3764: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3769: mov    r14,rax
    0x2ca376c: mov    esi,0x2
    0x2ca3771: mov    rdi,rbx
    0x2ca3774: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3779: mov    r15d,eax
    0x2ca377c: mov    rbp,rsp
    0x2ca377f: mov    rdi,rbp
    0x2ca3782: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca3787: mov    edx,0x3
    0x2ca378c: xor    ecx,ecx
    0x2ca378e: xor    r8d,r8d
    0x2ca3791: mov    rdi,rbx
    0x2ca3794: mov    rsi,rbp
    0x2ca3797: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca379c: mov    ecx,0x64
    0x2ca37a1: xor    r8d,r8d
    0x2ca37a4: xor    r9d,r9d
    0x2ca37a7: mov    rdi,r14
    0x2ca37aa: mov    esi,r15d
    0x2ca37ad: mov    rdx,rbp
    0x2ca37b0: call   1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2ca37b5: movzx  esi,al
    0x2ca37b8: mov    rdi,rbx
    0x2ca37bb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca37c0: mov    eax,0x1
    0x2ca37c5: add    rsp,0x8
    0x2ca37c9: pop    rbx
    0x2ca37ca: pop    r14
    0x2ca37cc: pop    r15
    0x2ca37ce: pop    rbp
    0x2ca37cf: ret
    */
    throw "TODO: reconstruct 0x2ca3750";
}
// XP2 pending 0x2ca37d0
int32 GameCore::Lua::ICityBuildQueue::lCreateIncompleteBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca37d0: push   rbp
    0x2ca37d1: push   r15
    0x2ca37d3: push   r14
    0x2ca37d5: push   rbx
    0x2ca37d6: sub    rsp,0x18
    0x2ca37da: mov    rbx,rdi
    0x2ca37dd: mov    esi,0x1
    0x2ca37e2: mov    edx,0x1
    0x2ca37e7: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca37ec: mov    r14,rax
    0x2ca37ef: mov    esi,0x2
    0x2ca37f4: mov    rdi,rbx
    0x2ca37f7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca37fc: mov    r15d,eax
    0x2ca37ff: lea    rbp,[rsp+0x10]
    0x2ca3804: mov    rdi,rbp
    0x2ca3807: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca380c: lea    r8,[rsp+0xc]
    0x2ca3811: mov    edx,0x3
    0x2ca3816: mov    ecx,0x1
    0x2ca381b: mov    rdi,rbx
    0x2ca381e: mov    rsi,rbp
    0x2ca3821: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca3826: mov    ebp,DWORD PTR [rsp+0xc]
    0x2ca382a: mov    rdi,rbx
    0x2ca382d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca3832: mov    ecx,0x64
    0x2ca3837: cmp    ebp,eax
    0x2ca3839: jg     2ca3849
    0x2ca383b: mov    esi,DWORD PTR [rsp+0xc]
    0x2ca383f: mov    rdi,rbx
    0x2ca3842: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3847: mov    ecx,eax
    0x2ca3849: lea    rdx,[rsp+0x10]
    0x2ca384e: xor    r8d,r8d
    0x2ca3851: xor    r9d,r9d
    0x2ca3854: mov    rdi,r14
    0x2ca3857: mov    esi,r15d
    0x2ca385a: call   1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2ca385f: movzx  esi,al
    0x2ca3862: mov    rdi,rbx
    0x2ca3865: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca386a: mov    eax,0x1
    0x2ca386f: add    rsp,0x18
    0x2ca3873: pop    rbx
    0x2ca3874: pop    r14
    0x2ca3876: pop    r15
    0x2ca3878: pop    rbp
    0x2ca3879: ret
    */
    throw "TODO: reconstruct 0x2ca37d0";
}
// XP2 pending 0x2ca3880
int32 GameCore::Lua::ICityBuildQueue::lCreateDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca3880: push   rbp
    0x2ca3881: push   r15
    0x2ca3883: push   r14
    0x2ca3885: push   rbx
    0x2ca3886: push   rax
    0x2ca3887: mov    rbx,rdi
    0x2ca388a: mov    esi,0x1
    0x2ca388f: mov    edx,0x1
    0x2ca3894: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3899: mov    r14,rax
    0x2ca389c: mov    esi,0x2
    0x2ca38a1: mov    rdi,rbx
    0x2ca38a4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca38a9: mov    r15d,eax
    0x2ca38ac: mov    rbp,rsp
    0x2ca38af: mov    rdi,rbp
    0x2ca38b2: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca38b7: mov    edx,0x3
    0x2ca38bc: xor    ecx,ecx
    0x2ca38be: xor    r8d,r8d
    0x2ca38c1: mov    rdi,rbx
    0x2ca38c4: mov    rsi,rbp
    0x2ca38c7: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca38cc: mov    ecx,0x64
    0x2ca38d1: mov    rdi,r14
    0x2ca38d4: mov    esi,r15d
    0x2ca38d7: mov    rdx,rbp
    0x2ca38da: call   1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2ca38df: movzx  esi,al
    0x2ca38e2: mov    rdi,rbx
    0x2ca38e5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca38ea: mov    eax,0x1
    0x2ca38ef: add    rsp,0x8
    0x2ca38f3: pop    rbx
    0x2ca38f4: pop    r14
    0x2ca38f6: pop    r15
    0x2ca38f8: pop    rbp
    0x2ca38f9: ret
    */
    throw "TODO: reconstruct 0x2ca3880";
}
// XP2 pending 0x2ca3900
int32 GameCore::Lua::ICityBuildQueue::lCreateIncompleteDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca3900: push   rbp
    0x2ca3901: push   r15
    0x2ca3903: push   r14
    0x2ca3905: push   rbx
    0x2ca3906: sub    rsp,0x18
    0x2ca390a: mov    rbx,rdi
    0x2ca390d: mov    esi,0x1
    0x2ca3912: mov    edx,0x1
    0x2ca3917: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca391c: mov    r14,rax
    0x2ca391f: mov    esi,0x2
    0x2ca3924: mov    rdi,rbx
    0x2ca3927: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca392c: mov    r15d,eax
    0x2ca392f: lea    rbp,[rsp+0x10]
    0x2ca3934: mov    rdi,rbp
    0x2ca3937: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca393c: lea    r8,[rsp+0xc]
    0x2ca3941: mov    edx,0x3
    0x2ca3946: mov    ecx,0x1
    0x2ca394b: mov    rdi,rbx
    0x2ca394e: mov    rsi,rbp
    0x2ca3951: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca3956: mov    ebp,DWORD PTR [rsp+0xc]
    0x2ca395a: mov    rdi,rbx
    0x2ca395d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca3962: mov    ecx,0x64
    0x2ca3967: cmp    ebp,eax
    0x2ca3969: jg     2ca3979
    0x2ca396b: mov    esi,DWORD PTR [rsp+0xc]
    0x2ca396f: mov    rdi,rbx
    0x2ca3972: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3977: mov    ecx,eax
    0x2ca3979: lea    rdx,[rsp+0x10]
    0x2ca397e: mov    rdi,r14
    0x2ca3981: mov    esi,r15d
    0x2ca3984: call   1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2ca3989: movzx  esi,al
    0x2ca398c: mov    rdi,rbx
    0x2ca398f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca3994: mov    eax,0x1
    0x2ca3999: add    rsp,0x18
    0x2ca399d: pop    rbx
    0x2ca399e: pop    r14
    0x2ca39a0: pop    r15
    0x2ca39a2: pop    rbp
    0x2ca39a3: ret
    */
    throw "TODO: reconstruct 0x2ca3900";
}
// XP2 pending 0x2ca39f0
int32 GameCore::Lua::ICityBuildQueue::lRemoveDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca39f0: push   r14
    0x2ca39f2: push   rbx
    0x2ca39f3: push   rax
    0x2ca39f4: mov    rbx,rdi
    0x2ca39f7: mov    esi,0x1
    0x2ca39fc: mov    edx,0x1
    0x2ca3a01: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3a06: mov    r14,rax
    0x2ca3a09: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca3a0e: mov    esi,0x2
    0x2ca3a13: mov    rdi,rbx
    0x2ca3a16: mov    rdx,rax
    0x2ca3a19: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca3a1e: mov    esi,0x2
    0x2ca3a23: test   al,al
    0x2ca3a25: je     2ca3a3e
    0x2ca3a27: mov    edx,0x1
    0x2ca3a2c: mov    rdi,rbx
    0x2ca3a2f: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3a34: mov    rdi,rax
    0x2ca3a37: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2ca3a3c: jmp    2ca3a46
    0x2ca3a3e: mov    rdi,rbx
    0x2ca3a41: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca3a46: mov    rdi,r14
    0x2ca3a49: mov    esi,eax
    0x2ca3a4b: call   1f188b0 <GameCore::City::BuildQueue::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2ca3a50: xor    eax,eax
    0x2ca3a52: add    rsp,0x8
    0x2ca3a56: pop    rbx
    0x2ca3a57: pop    r14
    0x2ca3a59: ret
    */
    throw "TODO: reconstruct 0x2ca39f0";
}
// XP2 pending 0x2ca39b0
int32 GameCore::Lua::ICityBuildQueue::lRemoveBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca39b0: push   r14
    0x2ca39b2: push   rbx
    0x2ca39b3: push   rax
    0x2ca39b4: mov    rbx,rdi
    0x2ca39b7: mov    esi,0x1
    0x2ca39bc: mov    edx,0x1
    0x2ca39c1: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca39c6: mov    r14,rax
    0x2ca39c9: mov    esi,0x2
    0x2ca39ce: mov    rdi,rbx
    0x2ca39d1: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca39d6: mov    rdi,r14
    0x2ca39d9: mov    esi,eax
    0x2ca39db: call   1f108c0 <GameCore::City::BuildQueue::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2ca39e0: xor    eax,eax
    0x2ca39e2: add    rsp,0x8
    0x2ca39e6: pop    rbx
    0x2ca39e7: pop    r14
    0x2ca39e9: ret
    */
    throw "TODO: reconstruct 0x2ca39b0";
}
// XP2 pending 0x2ca3a60
int32 GameCore::Lua::ICityBuildQueue::lCurrentlyBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca3a60: push   rbp
    0x2ca3a61: push   rbx
    0x2ca3a62: push   rax
    0x2ca3a63: mov    rbx,rdi
    0x2ca3a66: mov    esi,0x1
    0x2ca3a6b: mov    edx,0x1
    0x2ca3a70: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3a75: mov    rdi,rax
    0x2ca3a78: call   1edc050 <GameCore::City::BuildQueue::Front()@plt>
    0x2ca3a7d: test   rax,rax
    0x2ca3a80: je     2ca3ac2
    0x2ca3a82: mov    ecx,DWORD PTR [rax+0x2c]
    0x2ca3a85: cmp    rcx,0x3
    0x2ca3a89: ja     2ca3b40
    0x2ca3a8f: lea    rdx,[rip+0x2d780a]        # 2f7b2a0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x40>
    0x2ca3a96: movsxd rcx,DWORD PTR [rdx+rcx*4]
    0x2ca3a9a: add    rcx,rdx
    0x2ca3a9d: jmp    rcx
    0x2ca3a9f: mov    rdi,rax
    0x2ca3aa2: call   1eaca10 <GameCore::City::Operations::Build::ClassParameters::GetUnitType() const@plt>
    0x2ca3aa7: mov    ebp,eax
    0x2ca3aa9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2ca3aae: mov    rdi,rax
    0x2ca3ab1: mov    esi,ebp
    0x2ca3ab3: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2ca3ab8: mov    rdi,rax
    0x2ca3abb: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2ca3ac0: jmp    2ca3b35
    0x2ca3ac2: lea    rsi,[rip+0x1fc1f9]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x2ca3ac9: mov    rdi,rbx
    0x2ca3acc: jmp    2ca3b3b
    0x2ca3ace: mov    rdi,rax
    0x2ca3ad1: call   1e4a420 <GameCore::City::Operations::Build::ClassParameters::GetBuildingType() const@plt>
    0x2ca3ad6: mov    ebp,eax
    0x2ca3ad8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2ca3add: mov    rdi,rax
    0x2ca3ae0: mov    esi,ebp
    0x2ca3ae2: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2ca3ae7: mov    rdi,rax
    0x2ca3aea: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x2ca3aef: jmp    2ca3b35
    0x2ca3af1: mov    rdi,rax
    0x2ca3af4: call   1e4b800 <GameCore::City::Operations::Build::ClassParameters::GetDistrictType() const@plt>
    0x2ca3af9: mov    ebp,eax
    0x2ca3afb: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2ca3b00: mov    rdi,rax
    0x2ca3b03: mov    esi,ebp
    0x2ca3b05: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2ca3b0a: mov    rdi,rax
    0x2ca3b0d: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x2ca3b12: jmp    2ca3b35
    0x2ca3b14: mov    rdi,rax
    0x2ca3b17: call   1e77460 <GameCore::City::Operations::Build::ClassParameters::GetProjectType() const@plt>
    0x2ca3b1c: mov    ebp,eax
    0x2ca3b1e: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2ca3b23: mov    rdi,rax
    0x2ca3b26: mov    esi,ebp
    0x2ca3b28: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2ca3b2d: mov    rdi,rax
    0x2ca3b30: call   1f2e640 <GameCore::Definition::Project::GetProjectType() const@plt>
    0x2ca3b35: mov    rdi,rbx
    0x2ca3b38: mov    rsi,rax
    0x2ca3b3b: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca3b40: mov    eax,0x1
    0x2ca3b45: add    rsp,0x8
    0x2ca3b49: pop    rbx
    0x2ca3b4a: pop    rbp
    0x2ca3b4b: ret
    */
    throw "TODO: reconstruct 0x2ca3a60";
}
// XP2 pending 0x2ca3b50
int32 GameCore::Lua::ICityBuildQueue::lAddProgress(lua_State * L) {
    /* XP2 assembly
    0x2ca3b50: push   r14
    0x2ca3b52: push   rbx
    0x2ca3b53: push   rax
    0x2ca3b54: mov    rbx,rdi
    0x2ca3b57: mov    esi,0x1
    0x2ca3b5c: mov    edx,0x1
    0x2ca3b61: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3b66: mov    r14,rax
    0x2ca3b69: mov    esi,0x2
    0x2ca3b6e: mov    rdi,rbx
    0x2ca3b71: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3b76: mov    rbx,rsp
    0x2ca3b79: mov    rdi,rbx
    0x2ca3b7c: mov    esi,eax
    0x2ca3b7e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ca3b83: mov    rdi,r14
    0x2ca3b86: mov    rsi,rbx
    0x2ca3b89: call   1f30f20 <GameCore::City::BuildQueue::AddProgress(FixedPointT<8u>)@plt>
    0x2ca3b8e: xor    eax,eax
    0x2ca3b90: add    rsp,0x8
    0x2ca3b94: pop    rbx
    0x2ca3b95: pop    r14
    0x2ca3b97: ret
    */
    throw "TODO: reconstruct 0x2ca3b50";
}
// XP2 pending 0x2ca3ba0
int32 GameCore::Lua::ICityBuildQueue::lFinishProgress(lua_State * L) {
    /* XP2 assembly
    0x2ca3ba0: push   rax
    0x2ca3ba1: mov    esi,0x1
    0x2ca3ba6: mov    edx,0x1
    0x2ca3bab: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3bb0: test   rax,rax
    0x2ca3bb3: je     2ca3bbd
    0x2ca3bb5: mov    rdi,rax
    0x2ca3bb8: call   1e1a7b0 <GameCore::City::BuildQueue::FinishProgress()@plt>
    0x2ca3bbd: xor    eax,eax
    0x2ca3bbf: pop    rcx
    0x2ca3bc0: ret
    */
    throw "TODO: reconstruct 0x2ca3ba0";
}
// XP2 pending 0x2ca3bd0
int32 GameCore::Lua::ICityBuildQueue::lCheckActiveProduction(lua_State * L) {
    /* XP2 assembly
    0x2ca3bd0: push   rax
    0x2ca3bd1: mov    esi,0x1
    0x2ca3bd6: mov    edx,0x1
    0x2ca3bdb: call   1ea2a80 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3be0: test   rax,rax
    0x2ca3be3: je     2ca3bed
    0x2ca3be5: mov    rdi,rax
    0x2ca3be8: call   1f96920 <GameCore::City::BuildQueue::CheckActiveProduction()@plt>
    0x2ca3bed: xor    eax,eax
    0x2ca3bef: pop    rcx
    0x2ca3bf0: ret
    */
    throw "TODO: reconstruct 0x2ca3bd0";
}
#endif // XP2 scaffold
