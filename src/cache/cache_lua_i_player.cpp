
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayer
// XP2 pending 0x279b580
GameCore::Cache::Lua::IPlayer::IPlayer() {
    /* XP2 assembly
    0x279b580: mov    rax,QWORD PTR [rip+0x136c679]        # 3b07c00 <vtable for GameCore::Cache::Lua::IPlayer+0x50d40>
    0x279b587: add    rax,0x10
    0x279b58b: mov    QWORD PTR [rdi],rax
    0x279b58e: ret
    */
    throw "TODO: reconstruct 0x279b580";
}
// XP2 pending 0x279a350
void GameCore::Cache::Lua::IPlayer::Register(lua_State * L) {
    /* XP2 assembly
    0x279a350: push   r15
    0x279a352: push   r14
    0x279a354: push   rbx
    0x279a355: mov    r14,rdi
    0x279a358: mov    r15,QWORD PTR [rip+0x1378c31]        # 3b12f90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xefc40>
    0x279a35f: cmp    QWORD PTR [r15],0x0
    0x279a363: jne    279a3ad
    0x279a365: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279a36a: lea    rdx,[rip+0x775cb0]        # 2f10021 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x61>
    0x279a371: mov    edi,0x8
    0x279a376: mov    ecx,0x47
    0x279a37b: mov    r8d,0x33
    0x279a381: xor    r9d,r9d
    0x279a384: mov    esi,eax
    0x279a386: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279a38b: mov    rbx,rax
    0x279a38e: mov    QWORD PTR [rbx],0x0
    0x279a395: mov    rdi,rbx
    0x279a398: call   1f05b90 <GameCore::Cache::Lua::IPlayer::IPlayer()@plt>
    0x279a39d: mov    rdi,QWORD PTR [r15]
    0x279a3a0: mov    QWORD PTR [r15],rbx
    0x279a3a3: test   rdi,rdi
    0x279a3a6: je     279a3ad
    0x279a3a8: call   1e79f60 <operator delete(void*)@plt>
    0x279a3ad: mov    rsi,QWORD PTR [rip+0x137904c]        # 3b13400 <GameCore::Cache::Lua::IPlayer::pRegister(lua_State*)+0x1379030>
    0x279a3b4: xor    edx,edx
    0x279a3b6: mov    rdi,r14
    0x279a3b9: pop    rbx
    0x279a3ba: pop    r14
    0x279a3bc: pop    r15
    0x279a3be: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x279a350";
}
// XP2 pending 0x279a5a0
void GameCore::Cache::Lua::IPlayer::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x279a5a0: push   rbp
    0x279a5a1: push   rbx
    0x279a5a2: push   rax
    0x279a5a3: mov    ebp,edx
    0x279a5a5: mov    rbx,rsi
    0x279a5a8: mov    rsi,QWORD PTR [rip+0x1378249]        # 3b127f8 <GameCore::Cache::Lua::IPlayer::lGetID(lua_State*)+0x1377be8>
    0x279a5af: lea    rcx,[rip+0x76f814]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x279a5b6: xor    edx,edx
    0x279a5b8: xor    r8d,r8d
    0x279a5bb: mov    rdi,rbx
    0x279a5be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a5c3: lea    rdx,[rip+0x76f801]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x279a5ca: mov    rdi,rbx
    0x279a5cd: mov    esi,ebp
    0x279a5cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a5d4: mov    rsi,QWORD PTR [rip+0x13736b5]        # 3b0dc90 <GameCore::Cache::Lua::IPlayer::lGetComponentID(lua_State*)+0x1373050>
    0x279a5db: lea    rcx,[rip+0x76f9ac]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x279a5e2: xor    edx,edx
    0x279a5e4: xor    r8d,r8d
    0x279a5e7: mov    rdi,rbx
    0x279a5ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a5ef: lea    rdx,[rip+0x76f999]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x279a5f6: mov    rdi,rbx
    0x279a5f9: mov    esi,ebp
    0x279a5fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a600: mov    rsi,QWORD PTR [rip+0x1380fe1]        # 3b1b5e8 <GameCore::Cache::Lua::IPlayer::lGetTeam(lua_State*)+0x1380968>
    0x279a607: lea    rcx,[rip+0x775a67]        # 2f10075 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xb5>
    0x279a60e: xor    edx,edx
    0x279a610: xor    r8d,r8d
    0x279a613: mov    rdi,rbx
    0x279a616: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a61b: lea    rdx,[rip+0x775a54]        # 2f10076 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xb6>
    0x279a622: mov    rdi,rbx
    0x279a625: mov    esi,ebp
    0x279a627: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a62c: mov    rsi,QWORD PTR [rip+0x136d2f5]        # 3b07928 <GameCore::Cache::Lua::IPlayer::lGetScore(lua_State*)+0x136cc78>
    0x279a633: lea    rcx,[rip+0x775a44]        # 2f1007e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xbe>
    0x279a63a: xor    edx,edx
    0x279a63c: xor    r8d,r8d
    0x279a63f: mov    rdi,rbx
    0x279a642: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a647: lea    rdx,[rip+0x775a31]        # 2f1007f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xbf>
    0x279a64e: mov    rdi,rbx
    0x279a651: mov    esi,ebp
    0x279a653: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a658: mov    rsi,QWORD PTR [rip+0x1380cb1]        # 3b1b310 <GameCore::Cache::Lua::IPlayer::lGetCategoryScore(lua_State*)+0x1380630>
    0x279a65f: lea    rcx,[rip+0x775a22]        # 2f10088 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xc8>
    0x279a666: xor    edx,edx
    0x279a668: xor    r8d,r8d
    0x279a66b: mov    rdi,rbx
    0x279a66e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a673: lea    rdx,[rip+0x775a0f]        # 2f10089 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xc9>
    0x279a67a: mov    rdi,rbx
    0x279a67d: mov    esi,ebp
    0x279a67f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a684: mov    rsi,QWORD PTR [rip+0x1382ccd]        # 3b1d358 <GameCore::Cache::Lua::IPlayer::lGetEra(lua_State*)+0x1382628>
    0x279a68b: lea    rcx,[rip+0x775a08]        # 2f1009a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xda>
    0x279a692: xor    edx,edx
    0x279a694: xor    r8d,r8d
    0x279a697: mov    rdi,rbx
    0x279a69a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a69f: lea    rdx,[rip+0x7759f5]        # 2f1009b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xdb>
    0x279a6a6: mov    rdi,rbx
    0x279a6a9: mov    esi,ebp
    0x279a6ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a6b0: mov    rsi,QWORD PTR [rip+0x1385501]        # 3b1fbb8 <GameCore::Cache::Lua::IPlayer::lIsHuman(lua_State*)+0x1384e58>
    0x279a6b7: lea    rcx,[rip+0x7759e4]        # 2f100a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe2>
    0x279a6be: xor    edx,edx
    0x279a6c0: xor    r8d,r8d
    0x279a6c3: mov    rdi,rbx
    0x279a6c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a6cb: lea    rdx,[rip+0x7759d1]        # 2f100a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe3>
    0x279a6d2: mov    rdi,rbx
    0x279a6d5: mov    esi,ebp
    0x279a6d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a6dc: mov    rsi,QWORD PTR [rip+0x13821ed]        # 3b1c8d0 <GameCore::Cache::Lua::IPlayer::lIsAI(lua_State*)+0x1381b40>
    0x279a6e3: lea    rcx,[rip+0x7759c1]        # 2f100ab <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xeb>
    0x279a6ea: xor    edx,edx
    0x279a6ec: xor    r8d,r8d
    0x279a6ef: mov    rdi,rbx
    0x279a6f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a6f7: lea    rdx,[rip+0x7759ae]        # 2f100ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xec>
    0x279a6fe: mov    rdi,rbx
    0x279a701: mov    esi,ebp
    0x279a703: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a708: mov    rsi,QWORD PTR [rip+0x137f451]        # 3b19b60 <GameCore::Cache::Lua::IPlayer::lIsAlive(lua_State*)+0x137eda0>
    0x279a70f: lea    rcx,[rip+0x77599b]        # 2f100b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xf1>
    0x279a716: xor    edx,edx
    0x279a718: xor    r8d,r8d
    0x279a71b: mov    rdi,rbx
    0x279a71e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a723: lea    rdx,[rip+0x7c80ab]        # 2f627d5 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x1f5>
    0x279a72a: mov    rdi,rbx
    0x279a72d: mov    esi,ebp
    0x279a72f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a734: mov    rsi,QWORD PTR [rip+0x137c64d]        # 3b16d88 <GameCore::Cache::Lua::IPlayer::lIsMajor(lua_State*)+0x137bf98>
    0x279a73b: lea    rcx,[rip+0x775978]        # 2f100ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xfa>
    0x279a742: xor    edx,edx
    0x279a744: xor    r8d,r8d
    0x279a747: mov    rdi,rbx
    0x279a74a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a74f: lea    rdx,[rip+0x775965]        # 2f100bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xfb>
    0x279a756: mov    rdi,rbx
    0x279a759: mov    esi,ebp
    0x279a75b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a760: mov    rsi,QWORD PTR [rip+0x1372ca9]        # 3b0d410 <GameCore::Cache::Lua::IPlayer::lIsMinor(lua_State*)+0x13725f0>
    0x279a767: lea    rcx,[rip+0x775955]        # 2f100c3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x103>
    0x279a76e: xor    edx,edx
    0x279a770: xor    r8d,r8d
    0x279a773: mov    rdi,rbx
    0x279a776: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a77b: lea    rdx,[rip+0x775942]        # 2f100c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x104>
    0x279a782: mov    rdi,rbx
    0x279a785: mov    esi,ebp
    0x279a787: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a78c: mov    rsi,QWORD PTR [rip+0x1375eb5]        # 3b10648 <GameCore::Cache::Lua::IPlayer::lIsBarbarian(lua_State*)+0x13757f8>
    0x279a793: lea    rcx,[rip+0x775932]        # 2f100cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x10c>
    0x279a79a: xor    edx,edx
    0x279a79c: xor    r8d,r8d
    0x279a79f: mov    rdi,rbx
    0x279a7a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a7a7: lea    rdx,[rip+0x77591f]        # 2f100cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x10d>
    0x279a7ae: mov    rdi,rbx
    0x279a7b1: mov    esi,ebp
    0x279a7b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a7b8: mov    rsi,QWORD PTR [rip+0x136b8a9]        # 3b06068 <GameCore::Cache::Lua::IPlayer::lWasEverAlive(lua_State*)+0x136b1e8>
    0x279a7bf: lea    rcx,[rip+0x775913]        # 2f100d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x119>
    0x279a7c6: xor    edx,edx
    0x279a7c8: xor    r8d,r8d
    0x279a7cb: mov    rdi,rbx
    0x279a7ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a7d3: lea    rdx,[rip+0x7c8006]        # 2f627e0 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x200>
    0x279a7da: mov    rdi,rbx
    0x279a7dd: mov    esi,ebp
    0x279a7df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a7e4: mov    rsi,QWORD PTR [rip+0x1380805]        # 3b1aff0 <GameCore::Cache::Lua::IPlayer::lIsTurnActive(lua_State*)+0x1380140>
    0x279a7eb: lea    rcx,[rip+0x7758f5]        # 2f100e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x127>
    0x279a7f2: xor    edx,edx
    0x279a7f4: xor    r8d,r8d
    0x279a7f7: mov    rdi,rbx
    0x279a7fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a7ff: lea    rdx,[rip+0x7c7fea]        # 2f627f0 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x210>
    0x279a806: mov    rdi,rbx
    0x279a809: mov    esi,ebp
    0x279a80b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a810: mov    rsi,QWORD PTR [rip+0x13860c9]        # 3b208e0 <GameCore::Cache::Lua::IPlayer::lIsTurnActiveComplete(lua_State*)+0x1385a00>
    0x279a817: lea    rcx,[rip+0x7758d7]        # 2f100f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x135>
    0x279a81e: xor    edx,edx
    0x279a820: xor    r8d,r8d
    0x279a823: mov    rdi,rbx
    0x279a826: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a82b: lea    rdx,[rip+0x7758c4]        # 2f100f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x136>
    0x279a832: mov    rdi,rbx
    0x279a835: mov    esi,ebp
    0x279a837: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a83c: mov    rsi,QWORD PTR [rip+0x138492d]        # 3b1f170 <GameCore::Cache::Lua::IPlayer::lCanUnreadyTurn(lua_State*)+0x1384260>
    0x279a843: lea    rcx,[rip+0x7758c1]        # 2f1010b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x14b>
    0x279a84a: xor    edx,edx
    0x279a84c: xor    r8d,r8d
    0x279a84f: mov    rdi,rbx
    0x279a852: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a857: lea    rdx,[rip+0x7758ae]        # 2f1010c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x14c>
    0x279a85e: mov    rdi,rbx
    0x279a861: mov    esi,ebp
    0x279a863: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a868: mov    rsi,QWORD PTR [rip+0x1376e51]        # 3b116c0 <GameCore::Cache::Lua::IPlayer::lGetTechs(lua_State*)+0x1376780>
    0x279a86f: lea    rcx,[rip+0x7758a5]        # 2f1011b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x15b>
    0x279a876: xor    edx,edx
    0x279a878: xor    r8d,r8d
    0x279a87b: mov    rdi,rbx
    0x279a87e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a883: lea    rdx,[rip+0x775892]        # 2f1011c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x15c>
    0x279a88a: mov    rdi,rbx
    0x279a88d: mov    esi,ebp
    0x279a88f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a894: mov    rsi,QWORD PTR [rip+0x1383acd]        # 3b1e368 <GameCore::Cache::Lua::IPlayer::lGetResources(lua_State*)+0x13833f8>
    0x279a89b: lea    rcx,[rip+0x775883]        # 2f10125 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x165>
    0x279a8a2: xor    edx,edx
    0x279a8a4: xor    r8d,r8d
    0x279a8a7: mov    rdi,rbx
    0x279a8aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a8af: lea    rdx,[rip+0x775870]        # 2f10126 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x166>
    0x279a8b6: mov    rdi,rbx
    0x279a8b9: mov    esi,ebp
    0x279a8bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a8c0: mov    rsi,QWORD PTR [rip+0x137a221]        # 3b14ae8 <GameCore::Cache::Lua::IPlayer::lGetCulture(lua_State*)+0x1379b48>
    0x279a8c7: lea    rcx,[rip+0x76f5c8]        # 2f09e96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x186>
    0x279a8ce: xor    edx,edx
    0x279a8d0: xor    r8d,r8d
    0x279a8d3: mov    rdi,rbx
    0x279a8d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a8db: lea    rdx,[rip+0x76f5b5]        # 2f09e97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x187>
    0x279a8e2: mov    rdi,rbx
    0x279a8e5: mov    esi,ebp
    0x279a8e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a8ec: mov    rsi,QWORD PTR [rip+0x1380195]        # 3b1aa88 <GameCore::Cache::Lua::IPlayer::lGetDiplomacy(lua_State*)+0x137fab8>
    0x279a8f3: lea    rcx,[rip+0x775839]        # 2f10133 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x173>
    0x279a8fa: xor    edx,edx
    0x279a8fc: xor    r8d,r8d
    0x279a8ff: mov    rdi,rbx
    0x279a902: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a907: lea    rdx,[rip+0x775826]        # 2f10134 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x174>
    0x279a90e: mov    rdi,rbx
    0x279a911: mov    esi,ebp
    0x279a913: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a918: mov    rsi,QWORD PTR [rip+0x1378721]        # 3b13040 <GameCore::Cache::Lua::IPlayer::lGetDiplomaticAI(lua_State*)+0x1378040>
    0x279a91f: lea    rcx,[rip+0x77581b]        # 2f10141 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x181>
    0x279a926: xor    edx,edx
    0x279a928: xor    r8d,r8d
    0x279a92b: mov    rdi,rbx
    0x279a92e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a933: lea    rdx,[rip+0x775808]        # 2f10142 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x182>
    0x279a93a: mov    rdi,rbx
    0x279a93d: mov    esi,ebp
    0x279a93f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a944: mov    rsi,QWORD PTR [rip+0x1379d95]        # 3b146e0 <GameCore::Cache::Lua::IPlayer::lGetGrandStrategicAI(lua_State*)+0x13796b0>
    0x279a94b: lea    rcx,[rip+0x775800]        # 2f10152 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x192>
    0x279a952: xor    edx,edx
    0x279a954: xor    r8d,r8d
    0x279a957: mov    rdi,rbx
    0x279a95a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a95f: lea    rdx,[rip+0x7757ed]        # 2f10153 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x193>
    0x279a966: mov    rdi,rbx
    0x279a969: mov    esi,ebp
    0x279a96b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a970: mov    rsi,QWORD PTR [rip+0x1380339]        # 3b1acb0 <GameCore::Cache::Lua::IPlayer::lGetReligion(lua_State*)+0x137fc50>
    0x279a977: lea    rcx,[rip+0x76f524]        # 2f09ea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x192>
    0x279a97e: xor    edx,edx
    0x279a980: xor    r8d,r8d
    0x279a983: mov    rdi,rbx
    0x279a986: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a98b: lea    rdx,[rip+0x76f511]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x279a992: mov    rdi,rbx
    0x279a995: mov    esi,ebp
    0x279a997: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a99c: mov    rsi,QWORD PTR [rip+0x13700d5]        # 3b0aa78 <GameCore::Cache::Lua::IPlayer::lGetTrade(lua_State*)+0x136f9e8>
    0x279a9a3: lea    rcx,[rip+0x76f505]        # 2f09eaf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x19f>
    0x279a9aa: xor    edx,edx
    0x279a9ac: xor    r8d,r8d
    0x279a9af: mov    rdi,rbx
    0x279a9b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a9b7: lea    rdx,[rip+0x76f4f2]        # 2f09eb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1a0>
    0x279a9be: mov    rdi,rbx
    0x279a9c1: mov    esi,ebp
    0x279a9c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a9c8: mov    rsi,QWORD PTR [rip+0x137f451]        # 3b19e20 <GameCore::Cache::Lua::IPlayer::lGetTreasury(lua_State*)+0x137ed60>
    0x279a9cf: lea    rcx,[rip+0x775791]        # 2f10167 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1a7>
    0x279a9d6: xor    edx,edx
    0x279a9d8: xor    r8d,r8d
    0x279a9db: mov    rdi,rbx
    0x279a9de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a9e3: lea    rdx,[rip+0x77577e]        # 2f10168 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1a8>
    0x279a9ea: mov    rdi,rbx
    0x279a9ed: mov    esi,ebp
    0x279a9ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a9f4: mov    rsi,QWORD PTR [rip+0x137b05d]        # 3b15a58 <GameCore::Cache::Lua::IPlayer::lGetCities(lua_State*)+0x137a968>
    0x279a9fb: lea    rcx,[rip+0x775772]        # 2f10174 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1b4>
    0x279aa02: xor    edx,edx
    0x279aa04: xor    r8d,r8d
    0x279aa07: mov    rdi,rbx
    0x279aa0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279aa0f: lea    rdx,[rip+0x77575f]        # 2f10175 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1b5>
    0x279aa16: mov    rdi,rbx
    0x279aa19: mov    esi,ebp
    0x279aa1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279aa20: mov    rsi,QWORD PTR [rip+0x13824d9]        # 3b1cf00 <GameCore::Cache::Lua::IPlayer::lGetDistricts(lua_State*)+0x1381de0>
    0x279aa27: lea    rcx,[rip+0x76f446]        # 2f09e74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x164>
    0x279aa2e: xor    edx,edx
    0x279aa30: xor    r8d,r8d
    0x279aa33: mov    rdi,rbx
    0x279aa36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279aa3b: lea    rdx,[rip+0x76f433]        # 2f09e75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x165>
    0x279aa42: mov    rdi,rbx
    0x279aa45: mov    esi,ebp
    0x279aa47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279aa4c: mov    rsi,QWORD PTR [rip+0x136fa7d]        # 3b0a4d0 <GameCore::Cache::Lua::IPlayer::lGetGreatPeoplePoints(lua_State*)+0x136f380>
    0x279aa53: lea    rcx,[rip+0x775725]        # 2f1017f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1bf>
    0x279aa5a: xor    edx,edx
    0x279aa5c: xor    r8d,r8d
    0x279aa5f: mov    rdi,rbx
    0x279aa62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279aa67: lea    rdx,[rip+0x775712]        # 2f10180 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1c0>
    0x279aa6e: mov    rdi,rbx
    0x279aa71: mov    esi,ebp
    0x279aa73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279aa78: mov    rsi,QWORD PTR [rip+0x1371009]        # 3b0ba88 <GameCore::Cache::Lua::IPlayer::lGetInfluence(lua_State*)+0x1370908>
    0x279aa7f: lea    rcx,[rip+0x77570f]        # 2f10195 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1d5>
    0x279aa86: xor    edx,edx
    0x279aa88: xor    r8d,r8d
    0x279aa8b: mov    rdi,rbx
    0x279aa8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279aa93: lea    rdx,[rip+0x7756fc]        # 2f10196 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1d6>
    0x279aa9a: mov    rdi,rbx
    0x279aa9d: mov    esi,ebp
    0x279aa9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279aaa4: mov    rsi,QWORD PTR [rip+0x1386355]        # 3b20e00 <GameCore::Cache::Lua::IPlayer::lGetInfluenceMap(lua_State*)+0x1385c50>
    0x279aaab: lea    rcx,[rip+0x7756f1]        # 2f101a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1e3>
    0x279aab2: xor    edx,edx
    0x279aab4: xor    r8d,r8d
    0x279aab7: mov    rdi,rbx
    0x279aaba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279aabf: lea    rdx,[rip+0x7756de]        # 2f101a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1e4>
    0x279aac6: mov    rdi,rbx
    0x279aac9: mov    esi,ebp
    0x279aacb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279aad0: mov    rsi,QWORD PTR [rip+0x13761b1]        # 3b10c88 <GameCore::Cache::Lua::IPlayer::lGetUnits(lua_State*)+0x1375aa8>
    0x279aad7: lea    rcx,[rip+0x7756d6]        # 2f101b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1f4>
    0x279aade: xor    edx,edx
    0x279aae0: xor    r8d,r8d
    0x279aae3: mov    rdi,rbx
    0x279aae6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279aaeb: lea    rdx,[rip+0x7756c3]        # 2f101b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1f5>
    0x279aaf2: mov    rdi,rbx
    0x279aaf5: mov    esi,ebp
    0x279aaf7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279aafc: mov    rsi,QWORD PTR [rip+0x1386a85]        # 3b21588 <GameCore::Cache::Lua::IPlayer::lGetWMDs(lua_State*)+0x1386378>
    0x279ab03: lea    rcx,[rip+0x7756b4]        # 2f101be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1fe>
    0x279ab0a: xor    edx,edx
    0x279ab0c: xor    r8d,r8d
    0x279ab0f: mov    rdi,rbx
    0x279ab12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ab17: lea    rdx,[rip+0x7756a1]        # 2f101bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1ff>
    0x279ab1e: mov    rdi,rbx
    0x279ab21: mov    esi,ebp
    0x279ab23: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ab28: mov    rsi,QWORD PTR [rip+0x1375879]        # 3b103a8 <GameCore::Cache::Lua::IPlayer::lGetImprovements(lua_State*)+0x1375168>
    0x279ab2f: lea    rcx,[rip+0x775691]        # 2f101c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x207>
    0x279ab36: xor    edx,edx
    0x279ab38: xor    r8d,r8d
    0x279ab3b: mov    rdi,rbx
    0x279ab3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ab43: lea    rdx,[rip+0x77567e]        # 2f101c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x208>
    0x279ab4a: mov    rdi,rbx
    0x279ab4d: mov    esi,ebp
    0x279ab4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ab54: mov    rsi,QWORD PTR [rip+0x13866c5]        # 3b21220 <GameCore::Cache::Lua::IPlayer::lGetStats(lua_State*)+0x1385fb0>
    0x279ab5b: lea    rcx,[rip+0x775676]        # 2f101d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x218>
    0x279ab62: xor    edx,edx
    0x279ab64: xor    r8d,r8d
    0x279ab67: mov    rdi,rbx
    0x279ab6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ab6f: lea    rdx,[rip+0x775663]        # 2f101d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x219>
    0x279ab76: mov    rdi,rbx
    0x279ab79: mov    esi,ebp
    0x279ab7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ab80: mov    rsi,QWORD PTR [rip+0x137a0f9]        # 3b14c80 <GameCore::Cache::Lua::IPlayer::lGetAgendaTypes(lua_State*)+0x13799e0>
    0x279ab87: lea    rcx,[rip+0x775654]        # 2f101e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x222>
    0x279ab8e: xor    edx,edx
    0x279ab90: xor    r8d,r8d
    0x279ab93: mov    rdi,rbx
    0x279ab96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ab9b: lea    rdx,[rip+0x775641]        # 2f101e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x223>
    0x279aba2: mov    rdi,rbx
    0x279aba5: mov    esi,ebp
    0x279aba7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279abac: mov    rsi,QWORD PTR [rip+0x1384b4d]        # 3b1f700 <GameCore::Cache::Lua::IPlayer::lGetProperty(lua_State*)+0x1384390>
    0x279abb3: lea    rcx,[rip+0x76f274]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x279abba: xor    edx,edx
    0x279abbc: xor    r8d,r8d
    0x279abbf: mov    rdi,rbx
    0x279abc2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279abc7: lea    rdx,[rip+0x76f261]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x279abce: mov    rdi,rbx
    0x279abd1: mov    esi,ebp
    0x279abd3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279abd8: mov    rsi,QWORD PTR [rip+0x1374b09]        # 3b0f6e8 <GameCore::Cache::Lua::IPlayer::lGetProperties(lua_State*)+0x1374348>
    0x279abdf: lea    rcx,[rip+0x76f255]        # 2f09e3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12b>
    0x279abe6: xor    edx,edx
    0x279abe8: xor    r8d,r8d
    0x279abeb: mov    rdi,rbx
    0x279abee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279abf3: lea    rdx,[rip+0x76f242]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x279abfa: mov    rdi,rbx
    0x279abfd: mov    esi,ebp
    0x279abff: add    rsp,0x8
    0x279ac03: pop    rbx
    0x279ac04: pop    rbp
    0x279ac05: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x279a5a0";
}
// XP2 pending 0x279b3f0
void GameCore::Cache::Lua::IPlayer::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x279b3f0: jmp    1e51bb0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279b3f0";
}
// XP2 pending 0x279b920
const char * GameCore::Cache::Lua::IPlayer::GetTypeName() {
    /* XP2 assembly
    0x279b920: lea    rax,[rip+0x7748d1]        # 2f101f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x238>
    0x279b927: ret
    */
    throw "TODO: reconstruct 0x279b920";
}
// XP2 pending 0x279b400
void GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x279b400: push   rbx
    0x279b401: mov    rbx,rdi
    0x279b404: mov    edi,esi
    0x279b406: call   1e88fc0 <GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x279b40b: mov    rdi,rbx
    0x279b40e: mov    rsi,rax
    0x279b411: pop    rbx
    0x279b412: jmp    1edc880 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    */
    throw "TODO: reconstruct 0x279b400";
}
// XP2 pending 0x279b420
GameCore::Lua::PlayerReference & GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x279b420: push   rbx
    0x279b421: mov    ebx,edi
    0x279b423: cmp    ebx,0x3e8
    0x279b429: jne    279b434
    0x279b42b: lea    rax,[rip+0x14648c2]        # 3bffcf4 <GameCore::Cache::Lua::ms_kObserverReference>
    0x279b432: pop    rbx
    0x279b433: ret
    0x279b434: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b439: mov    rdi,rax
    0x279b43c: call   1f461c0 <GameCore::Cache::Player::Manager::GetPlayerToID() const@plt>
    0x279b441: movsxd rcx,ebx
    0x279b444: lea    rax,[rax+rcx*4]
    0x279b448: pop    rbx
    0x279b449: ret
    */
    throw "TODO: reconstruct 0x279b420";
}
// XP2 pending 0x279b4a0
const GameCore::Cache::Player::Instance * GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State * L, int iIndex) {
    /* XP2 assembly
    0x279b4a0: push   rbp
    0x279b4a1: push   rbx
    0x279b4a2: push   rax
    0x279b4a3: mov    ebp,esi
    0x279b4a5: mov    rbx,rdi
    0x279b4a8: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b4ad: mov    rdi,rbx
    0x279b4b0: mov    esi,ebp
    0x279b4b2: mov    rdx,rax
    0x279b4b5: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279b4ba: test   al,al
    0x279b4bc: je     279b4d1
    0x279b4be: mov    edx,0x1
    0x279b4c3: mov    rdi,rbx
    0x279b4c6: mov    esi,ebp
    0x279b4c8: call   1f89140 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x279b4cd: mov    ebx,DWORD PTR [rax]
    0x279b4cf: jmp    279b4f2
    0x279b4d1: mov    rdi,rbx
    0x279b4d4: mov    esi,ebp
    0x279b4d6: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x279b4db: test   eax,eax
    0x279b4dd: je     279b4ed
    0x279b4df: mov    rdi,rbx
    0x279b4e2: mov    esi,ebp
    0x279b4e4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279b4e9: mov    ebx,eax
    0x279b4eb: jmp    279b4f2
    0x279b4ed: mov    ebx,0xffffffff
    0x279b4f2: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b4f7: mov    rdi,rax
    0x279b4fa: mov    esi,ebx
    0x279b4fc: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x279b501: test   al,al
    0x279b503: je     279b516
    0x279b505: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b50a: mov    rdi,rax
    0x279b50d: mov    esi,ebx
    0x279b50f: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x279b514: jmp    279b518
    0x279b516: xor    eax,eax
    0x279b518: add    rsp,0x8
    0x279b51c: pop    rbx
    0x279b51d: pop    rbp
    0x279b51e: ret
    */
    throw "TODO: reconstruct 0x279b4a0";
}
// XP2 pending 0x279b520
GameCore::PlayerTypes GameCore::Cache::Lua::IPlayer::GetPlayerID(lua_State * L, int iIndex) {
    /* XP2 assembly
    0x279b520: push   rbp
    0x279b521: push   rbx
    0x279b522: push   rax
    0x279b523: mov    ebp,esi
    0x279b525: mov    rbx,rdi
    0x279b528: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b52d: mov    rdi,rbx
    0x279b530: mov    esi,ebp
    0x279b532: mov    rdx,rax
    0x279b535: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279b53a: test   al,al
    0x279b53c: je     279b551
    0x279b53e: mov    edx,0x1
    0x279b543: mov    rdi,rbx
    0x279b546: mov    esi,ebp
    0x279b548: call   1f89140 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x279b54d: mov    eax,DWORD PTR [rax]
    0x279b54f: jmp    279b574
    0x279b551: mov    rdi,rbx
    0x279b554: mov    esi,ebp
    0x279b556: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x279b55b: test   eax,eax
    0x279b55d: je     279b56f
    0x279b55f: mov    rdi,rbx
    0x279b562: mov    esi,ebp
    0x279b564: add    rsp,0x8
    0x279b568: pop    rbx
    0x279b569: pop    rbp
    0x279b56a: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279b56f: mov    eax,0xffffffff
    0x279b574: add    rsp,0x8
    0x279b578: pop    rbx
    0x279b579: pop    rbp
    0x279b57a: ret
    */
    throw "TODO: reconstruct 0x279b520";
}
// XP2 pending 0x279a3d0
int GameCore::Cache::Lua::IPlayer::pRegister(lua_State * L) {
    /* XP2 assembly
    0x279a3d0: push   rbp
    0x279a3d1: push   r15
    0x279a3d3: push   r14
    0x279a3d5: push   rbx
    0x279a3d6: push   rax
    0x279a3d7: mov    r14,rdi
    0x279a3da: lea    rsi,[rip+0x756f1f]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x279a3e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279a3e6: mov    esi,0xffffffff
    0x279a3eb: mov    rdi,r14
    0x279a3ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a3f3: test   eax,eax
    0x279a3f5: je     279a42c
    0x279a3f7: mov    esi,0x1
    0x279a3fc: mov    rdi,r14
    0x279a3ff: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a404: xor    esi,esi
    0x279a406: xor    edx,edx
    0x279a408: mov    rdi,r14
    0x279a40b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a410: mov    esi,0xffffffff
    0x279a415: mov    rdi,r14
    0x279a418: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a41d: lea    rsi,[rip+0x756edc]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x279a424: mov    rdi,r14
    0x279a427: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279a42c: xor    ebx,ebx
    0x279a42e: xchg   ax,ax
    0x279a430: mov    rdi,r14
    0x279a433: mov    esi,ebx
    0x279a435: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x279a43a: mov    esi,0xfffffffe
    0x279a43f: mov    rdi,r14
    0x279a442: mov    edx,ebx
    0x279a444: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a449: add    ebx,0x1
    0x279a44c: cmp    ebx,0x40
    0x279a44f: jne    279a430
    0x279a451: lea    rsi,[rip+0x775d9a]        # 2f101f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x232>
    0x279a458: mov    rdi,r14
    0x279a45b: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279a460: mov    esi,0xffffffff
    0x279a465: mov    rdi,r14
    0x279a468: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a46d: mov    ebx,eax
    0x279a46f: mov    esi,0x1
    0x279a474: mov    rdi,r14
    0x279a477: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a47c: test   ebx,ebx
    0x279a47e: je     279a588
    0x279a484: xor    esi,esi
    0x279a486: xor    edx,edx
    0x279a488: mov    rdi,r14
    0x279a48b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a490: mov    esi,0xffffffff
    0x279a495: mov    rdi,r14
    0x279a498: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a49d: lea    rsi,[rip+0x775d4e]        # 2f101f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x232>
    0x279a4a4: mov    rdi,r14
    0x279a4a7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279a4ac: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279a4b1: mov    rdi,rax
    0x279a4b4: call   1ed4180 <GameCore::Cache::Player::Manager::GetWasEverAlive() const@plt>
    0x279a4b9: mov    rbp,rax
    0x279a4bc: mov    rdi,rbp
    0x279a4bf: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x279a4c4: mov    rbx,rax
    0x279a4c7: mov    rdi,rbp
    0x279a4ca: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x279a4cf: mov    r15,rax
    0x279a4d2: cmp    rbx,r15
    0x279a4d5: je     279a588
    0x279a4db: nop    DWORD PTR [rax+rax*1+0x0]
    0x279a4e0: mov    rdi,QWORD PTR [rbx]
    0x279a4e3: call   1f5f0c0 <GameCore::Cache::Player::Instance::GetTeam() const@plt>
    0x279a4e8: mov    ebp,eax
    0x279a4ea: mov    esi,0xffffffff
    0x279a4ef: mov    rdi,r14
    0x279a4f2: mov    edx,ebp
    0x279a4f4: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x279a4f9: mov    esi,0xffffffff
    0x279a4fe: mov    rdi,r14
    0x279a501: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a506: test   eax,eax
    0x279a508: je     279a53f
    0x279a50a: mov    esi,0x1
    0x279a50f: mov    rdi,r14
    0x279a512: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a517: xor    esi,esi
    0x279a519: xor    edx,edx
    0x279a51b: mov    rdi,r14
    0x279a51e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a523: mov    esi,0xffffffff
    0x279a528: mov    rdi,r14
    0x279a52b: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a530: mov    esi,0xfffffffd
    0x279a535: mov    rdi,r14
    0x279a538: mov    edx,ebp
    0x279a53a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a53f: mov    rdi,QWORD PTR [rbx]
    0x279a542: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x279a547: mov    rdi,r14
    0x279a54a: mov    esi,eax
    0x279a54c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279a551: mov    esi,0xfffffffe
    0x279a556: mov    rdi,r14
    0x279a559: call   1f72400 <lua_objlen(lua_State*, int)@plt>
    0x279a55e: lea    edx,[rax+0x1]
    0x279a561: mov    esi,0xfffffffe
    0x279a566: mov    rdi,r14
    0x279a569: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a56e: mov    esi,0x1
    0x279a573: mov    rdi,r14
    0x279a576: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a57b: add    rbx,0x8
    0x279a57f: cmp    r15,rbx
    0x279a582: jne    279a4e0
    0x279a588: xor    eax,eax
    0x279a58a: add    rsp,0x8
    0x279a58e: pop    rbx
    0x279a58f: pop    r14
    0x279a591: pop    r15
    0x279a593: pop    rbp
    0x279a594: ret
    */
    throw "TODO: reconstruct 0x279a3d0";
}
// XP2 pending 0x279ac10
int32 GameCore::Cache::Lua::IPlayer::lGetID(lua_State * L) {
    /* XP2 assembly
    0x279ac10: push   rbx
    0x279ac11: mov    rbx,rdi
    0x279ac14: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ac19: test   rax,rax
    0x279ac1c: je     279ac2a
    0x279ac1e: mov    rdi,rax
    0x279ac21: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x279ac26: mov    esi,eax
    0x279ac28: jmp    279ac2f
    0x279ac2a: mov    esi,0xffffffff
    0x279ac2f: mov    rdi,rbx
    0x279ac32: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ac37: mov    eax,0x1
    0x279ac3c: pop    rbx
    0x279ac3d: ret
    */
    throw "TODO: reconstruct 0x279ac10";
}
// XP2 pending 0x279ac40
int32 GameCore::Cache::Lua::IPlayer::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x279ac40: push   r14
    0x279ac42: push   rbx
    0x279ac43: push   rax
    0x279ac44: mov    rbx,rdi
    0x279ac47: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ac4c: mov    r14,rsp
    0x279ac4f: mov    rdi,r14
    0x279ac52: mov    rsi,rax
    0x279ac55: call   1e59330 <GameCore::Cache::Player::Instance::GetComponentID() const@plt>
    0x279ac5a: mov    rdi,rbx
    0x279ac5d: mov    rsi,r14
    0x279ac60: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x279ac65: mov    eax,0x1
    0x279ac6a: add    rsp,0x8
    0x279ac6e: pop    rbx
    0x279ac6f: pop    r14
    0x279ac71: ret
    */
    throw "TODO: reconstruct 0x279ac40";
}
// XP2 pending 0x279ac80
int32 GameCore::Cache::Lua::IPlayer::lGetTeam(lua_State * L) {
    /* XP2 assembly
    0x279ac80: push   rbx
    0x279ac81: mov    rbx,rdi
    0x279ac84: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ac89: test   rax,rax
    0x279ac8c: je     279ac9a
    0x279ac8e: mov    rdi,rax
    0x279ac91: call   1f5f0c0 <GameCore::Cache::Player::Instance::GetTeam() const@plt>
    0x279ac96: mov    esi,eax
    0x279ac98: jmp    279ac9f
    0x279ac9a: mov    esi,0xffffffff
    0x279ac9f: mov    rdi,rbx
    0x279aca2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279aca7: mov    eax,0x1
    0x279acac: pop    rbx
    0x279acad: ret
    */
    throw "TODO: reconstruct 0x279ac80";
}
// XP2 pending 0x279acb0
int32 GameCore::Cache::Lua::IPlayer::lGetScore(lua_State * L) {
    /* XP2 assembly
    0x279acb0: push   rbx
    0x279acb1: mov    rbx,rdi
    0x279acb4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279acb9: test   rax,rax
    0x279acbc: je     279acca
    0x279acbe: mov    rdi,rax
    0x279acc1: call   1e9faf0 <GameCore::Cache::Player::Instance::GetScore() const@plt>
    0x279acc6: mov    esi,eax
    0x279acc8: jmp    279accc
    0x279acca: xor    esi,esi
    0x279accc: mov    rdi,rbx
    0x279accf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279acd4: mov    eax,0x1
    0x279acd9: pop    rbx
    0x279acda: ret
    */
    throw "TODO: reconstruct 0x279acb0";
}
// XP2 pending 0x279ace0
int32 GameCore::Cache::Lua::IPlayer::lGetCategoryScore(lua_State * L) {
    /* XP2 assembly
    0x279ace0: push   r14
    0x279ace2: push   rbx
    0x279ace3: push   rax
    0x279ace4: mov    rbx,rdi
    0x279ace7: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279acec: mov    r14,rax
    0x279acef: mov    esi,0x2
    0x279acf4: mov    rdi,rbx
    0x279acf7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279acfc: test   r14,r14
    0x279acff: je     279ad0f
    0x279ad01: mov    rdi,r14
    0x279ad04: mov    esi,eax
    0x279ad06: call   1e7b230 <GameCore::Cache::Player::Instance::GetCategoryScore(int) const@plt>
    0x279ad0b: mov    esi,eax
    0x279ad0d: jmp    279ad11
    0x279ad0f: xor    esi,esi
    0x279ad11: mov    rdi,rbx
    0x279ad14: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ad19: mov    eax,0x1
    0x279ad1e: add    rsp,0x8
    0x279ad22: pop    rbx
    0x279ad23: pop    r14
    0x279ad25: ret
    */
    throw "TODO: reconstruct 0x279ace0";
}
// XP2 pending 0x279ad30
int32 GameCore::Cache::Lua::IPlayer::lGetEra(lua_State * L) {
    /* XP2 assembly
    0x279ad30: push   rbx
    0x279ad31: mov    rbx,rdi
    0x279ad34: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ad39: test   rax,rax
    0x279ad3c: je     279ad4a
    0x279ad3e: mov    rdi,rax
    0x279ad41: call   1f9be70 <GameCore::Cache::Player::Instance::GetEra() const@plt>
    0x279ad46: mov    esi,eax
    0x279ad48: jmp    279ad4f
    0x279ad4a: mov    esi,0xffffffff
    0x279ad4f: mov    rdi,rbx
    0x279ad52: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ad57: mov    eax,0x1
    0x279ad5c: pop    rbx
    0x279ad5d: ret
    */
    throw "TODO: reconstruct 0x279ad30";
}
// XP2 pending 0x279ad60
int32 GameCore::Cache::Lua::IPlayer::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x279ad60: push   rbx
    0x279ad61: mov    rbx,rdi
    0x279ad64: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ad69: test   rax,rax
    0x279ad6c: je     279ad7b
    0x279ad6e: mov    rdi,rax
    0x279ad71: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x279ad76: movzx  esi,al
    0x279ad79: jmp    279ad7d
    0x279ad7b: xor    esi,esi
    0x279ad7d: mov    rdi,rbx
    0x279ad80: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ad85: mov    eax,0x1
    0x279ad8a: pop    rbx
    0x279ad8b: ret
    */
    throw "TODO: reconstruct 0x279ad60";
}
// XP2 pending 0x279ad90
int32 GameCore::Cache::Lua::IPlayer::lIsAI(lua_State * L) {
    /* XP2 assembly
    0x279ad90: push   rbx
    0x279ad91: mov    rbx,rdi
    0x279ad94: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ad99: test   rax,rax
    0x279ad9c: je     279adab
    0x279ad9e: mov    rdi,rax
    0x279ada1: call   1f4f630 <GameCore::Cache::Player::Instance::IsAI() const@plt>
    0x279ada6: movzx  esi,al
    0x279ada9: jmp    279adad
    0x279adab: xor    esi,esi
    0x279adad: mov    rdi,rbx
    0x279adb0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279adb5: mov    eax,0x1
    0x279adba: pop    rbx
    0x279adbb: ret
    */
    throw "TODO: reconstruct 0x279ad90";
}
// XP2 pending 0x279aeb0
int32 GameCore::Cache::Lua::IPlayer::lIsTurnActive(lua_State * L) {
    /* XP2 assembly
    0x279aeb0: push   rbx
    0x279aeb1: mov    rbx,rdi
    0x279aeb4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279aeb9: test   rax,rax
    0x279aebc: je     279aecb
    0x279aebe: mov    rdi,rax
    0x279aec1: call   1ee11f0 <GameCore::Cache::Player::Instance::IsTurnActive() const@plt>
    0x279aec6: movzx  esi,al
    0x279aec9: jmp    279aecd
    0x279aecb: xor    esi,esi
    0x279aecd: mov    rdi,rbx
    0x279aed0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279aed5: mov    eax,0x1
    0x279aeda: pop    rbx
    0x279aedb: ret
    */
    throw "TODO: reconstruct 0x279aeb0";
}
// XP2 pending 0x279aee0
int32 GameCore::Cache::Lua::IPlayer::lIsTurnActiveComplete(lua_State * L) {
    /* XP2 assembly
    0x279aee0: push   rbx
    0x279aee1: mov    rbx,rdi
    0x279aee4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279aee9: test   rax,rax
    0x279aeec: je     279aefb
    0x279aeee: mov    rdi,rax
    0x279aef1: call   1f85ec0 <GameCore::Cache::Player::Instance::IsTurnActiveComplete() const@plt>
    0x279aef6: movzx  esi,al
    0x279aef9: jmp    279aefd
    0x279aefb: xor    esi,esi
    0x279aefd: mov    rdi,rbx
    0x279af00: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279af05: mov    eax,0x1
    0x279af0a: pop    rbx
    0x279af0b: ret
    */
    throw "TODO: reconstruct 0x279aee0";
}
// XP2 pending 0x279af10
int32 GameCore::Cache::Lua::IPlayer::lCanUnreadyTurn(lua_State * L) {
    /* XP2 assembly
    0x279af10: push   rbx
    0x279af11: mov    rbx,rdi
    0x279af14: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279af19: test   rax,rax
    0x279af1c: je     279af2b
    0x279af1e: mov    rdi,rax
    0x279af21: call   1ea09e0 <GameCore::Cache::Player::Instance::CanUnreadyTurn() const@plt>
    0x279af26: movzx  esi,al
    0x279af29: jmp    279af2d
    0x279af2b: xor    esi,esi
    0x279af2d: mov    rdi,rbx
    0x279af30: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279af35: mov    eax,0x1
    0x279af3a: pop    rbx
    0x279af3b: ret
    */
    throw "TODO: reconstruct 0x279af10";
}
// XP2 pending 0x279adc0
int32 GameCore::Cache::Lua::IPlayer::lIsAlive(lua_State * L) {
    /* XP2 assembly
    0x279adc0: push   rbx
    0x279adc1: mov    rbx,rdi
    0x279adc4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279adc9: test   rax,rax
    0x279adcc: je     279addb
    0x279adce: mov    rdi,rax
    0x279add1: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x279add6: movzx  esi,al
    0x279add9: jmp    279addd
    0x279addb: xor    esi,esi
    0x279addd: mov    rdi,rbx
    0x279ade0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ade5: mov    eax,0x1
    0x279adea: pop    rbx
    0x279adeb: ret
    */
    throw "TODO: reconstruct 0x279adc0";
}
// XP2 pending 0x279adf0
int32 GameCore::Cache::Lua::IPlayer::lIsMajor(lua_State * L) {
    /* XP2 assembly
    0x279adf0: push   rbx
    0x279adf1: mov    rbx,rdi
    0x279adf4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279adf9: test   rax,rax
    0x279adfc: je     279ae0b
    0x279adfe: mov    rdi,rax
    0x279ae01: call   1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    0x279ae06: movzx  esi,al
    0x279ae09: jmp    279ae0d
    0x279ae0b: xor    esi,esi
    0x279ae0d: mov    rdi,rbx
    0x279ae10: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ae15: mov    eax,0x1
    0x279ae1a: pop    rbx
    0x279ae1b: ret
    */
    throw "TODO: reconstruct 0x279adf0";
}
// XP2 pending 0x279ae20
int32 GameCore::Cache::Lua::IPlayer::lIsMinor(lua_State * L) {
    /* XP2 assembly
    0x279ae20: push   rbx
    0x279ae21: mov    rbx,rdi
    0x279ae24: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ae29: test   rax,rax
    0x279ae2c: je     279ae3b
    0x279ae2e: mov    rdi,rax
    0x279ae31: call   1f6a960 <GameCore::Cache::Player::Instance::IsMinor() const@plt>
    0x279ae36: movzx  esi,al
    0x279ae39: jmp    279ae3d
    0x279ae3b: xor    esi,esi
    0x279ae3d: mov    rdi,rbx
    0x279ae40: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ae45: mov    eax,0x1
    0x279ae4a: pop    rbx
    0x279ae4b: ret
    */
    throw "TODO: reconstruct 0x279ae20";
}
// XP2 pending 0x279ae50
int32 GameCore::Cache::Lua::IPlayer::lIsBarbarian(lua_State * L) {
    /* XP2 assembly
    0x279ae50: push   rbx
    0x279ae51: mov    rbx,rdi
    0x279ae54: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ae59: test   rax,rax
    0x279ae5c: je     279ae6b
    0x279ae5e: mov    rdi,rax
    0x279ae61: call   1ef3490 <GameCore::Cache::Player::Instance::IsBarbarian() const@plt>
    0x279ae66: movzx  esi,al
    0x279ae69: jmp    279ae6d
    0x279ae6b: xor    esi,esi
    0x279ae6d: mov    rdi,rbx
    0x279ae70: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ae75: mov    eax,0x1
    0x279ae7a: pop    rbx
    0x279ae7b: ret
    */
    throw "TODO: reconstruct 0x279ae50";
}
// XP2 pending 0x279ae80
int32 GameCore::Cache::Lua::IPlayer::lWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x279ae80: push   rbx
    0x279ae81: mov    rbx,rdi
    0x279ae84: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ae89: test   rax,rax
    0x279ae8c: je     279ae9b
    0x279ae8e: mov    rdi,rax
    0x279ae91: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x279ae96: movzx  esi,al
    0x279ae99: jmp    279ae9d
    0x279ae9b: xor    esi,esi
    0x279ae9d: mov    rdi,rbx
    0x279aea0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279aea5: mov    eax,0x1
    0x279aeaa: pop    rbx
    0x279aeab: ret
    */
    throw "TODO: reconstruct 0x279ae80";
}
// XP2 pending 0x279af40
int32 GameCore::Cache::Lua::IPlayer::lGetTechs(lua_State * L) {
    /* XP2 assembly
    0x279af40: push   rbx
    0x279af41: mov    rbx,rdi
    0x279af44: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279af49: test   rax,rax
    0x279af4c: je     279af68
    0x279af4e: mov    rdi,rax
    0x279af51: call   1f5c850 <GameCore::Cache::Player::Instance::GetTechs() const@plt>
    0x279af56: mov    rdi,rbx
    0x279af59: mov    rsi,rax
    0x279af5c: call   1f60410 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::Push(lua_State*, GameCore::Cache::Player::Techs*)@plt>
    0x279af61: mov    eax,0x1
    0x279af66: pop    rbx
    0x279af67: ret
    0x279af68: xor    eax,eax
    0x279af6a: pop    rbx
    0x279af6b: ret
    */
    throw "TODO: reconstruct 0x279af40";
}
// XP2 pending 0x279af70
int32 GameCore::Cache::Lua::IPlayer::lGetResources(lua_State * L) {
    /* XP2 assembly
    0x279af70: push   rbx
    0x279af71: mov    rbx,rdi
    0x279af74: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279af79: test   rax,rax
    0x279af7c: je     279af98
    0x279af7e: mov    rdi,rax
    0x279af81: call   1f74a70 <GameCore::Cache::Player::Instance::GetResources() const@plt>
    0x279af86: mov    rdi,rbx
    0x279af89: mov    rsi,rax
    0x279af8c: call   1e66bf0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::Push(lua_State*, GameCore::Cache::Player::Resources*)@plt>
    0x279af91: mov    eax,0x1
    0x279af96: pop    rbx
    0x279af97: ret
    0x279af98: xor    eax,eax
    0x279af9a: pop    rbx
    0x279af9b: ret
    */
    throw "TODO: reconstruct 0x279af70";
}
// XP2 pending 0x279afa0
int32 GameCore::Cache::Lua::IPlayer::lGetCulture(lua_State * L) {
    /* XP2 assembly
    0x279afa0: push   rbx
    0x279afa1: mov    rbx,rdi
    0x279afa4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279afa9: test   rax,rax
    0x279afac: je     279afc8
    0x279afae: mov    rdi,rax
    0x279afb1: call   1e16380 <GameCore::Cache::Player::Instance::GetCulture() const@plt>
    0x279afb6: mov    rdi,rbx
    0x279afb9: mov    rsi,rax
    0x279afbc: call   1eda620 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::Push(lua_State*, GameCore::Cache::Player::Culture*)@plt>
    0x279afc1: mov    eax,0x1
    0x279afc6: pop    rbx
    0x279afc7: ret
    0x279afc8: xor    eax,eax
    0x279afca: pop    rbx
    0x279afcb: ret
    */
    throw "TODO: reconstruct 0x279afa0";
}
// XP2 pending 0x279afd0
int32 GameCore::Cache::Lua::IPlayer::lGetDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x279afd0: push   rbx
    0x279afd1: mov    rbx,rdi
    0x279afd4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279afd9: test   rax,rax
    0x279afdc: je     279aff8
    0x279afde: mov    rdi,rax
    0x279afe1: call   1f99ca0 <GameCore::Cache::Player::Instance::GetDiplomacy() const@plt>
    0x279afe6: mov    rdi,rbx
    0x279afe9: mov    rsi,rax
    0x279afec: call   1f47780 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::Push(lua_State*, GameCore::Cache::Player::Diplomacy*)@plt>
    0x279aff1: mov    eax,0x1
    0x279aff6: pop    rbx
    0x279aff7: ret
    0x279aff8: xor    eax,eax
    0x279affa: pop    rbx
    0x279affb: ret
    */
    throw "TODO: reconstruct 0x279afd0";
}
// XP2 pending 0x279b000
int32 GameCore::Cache::Lua::IPlayer::lGetDiplomaticAI(lua_State * L) {
    /* XP2 assembly
    0x279b000: push   rbx
    0x279b001: mov    rbx,rdi
    0x279b004: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b009: test   rax,rax
    0x279b00c: je     279b028
    0x279b00e: mov    rdi,rax
    0x279b011: call   1fb0000 <GameCore::Cache::Player::Instance::GetDiplomaticAI() const@plt>
    0x279b016: mov    rdi,rbx
    0x279b019: mov    rsi,rax
    0x279b01c: call   1f39e90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::Push(lua_State*, GameCore::Cache::AI::Diplomatic*)@plt>
    0x279b021: mov    eax,0x1
    0x279b026: pop    rbx
    0x279b027: ret
    0x279b028: xor    eax,eax
    0x279b02a: pop    rbx
    0x279b02b: ret
    */
    throw "TODO: reconstruct 0x279b000";
}
// XP2 pending 0x279b030
int32 GameCore::Cache::Lua::IPlayer::lGetGrandStrategicAI(lua_State * L) {
    /* XP2 assembly
    0x279b030: push   rbx
    0x279b031: mov    rbx,rdi
    0x279b034: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b039: test   rax,rax
    0x279b03c: je     279b058
    0x279b03e: mov    rdi,rax
    0x279b041: call   1f6d5f0 <GameCore::Cache::Player::Instance::GetGrandStrategicAI() const@plt>
    0x279b046: mov    rdi,rbx
    0x279b049: mov    rsi,rax
    0x279b04c: call   1eb42a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::Push(lua_State*, GameCore::Cache::AI::GrandStrategic*)@plt>
    0x279b051: mov    eax,0x1
    0x279b056: pop    rbx
    0x279b057: ret
    0x279b058: xor    eax,eax
    0x279b05a: pop    rbx
    0x279b05b: ret
    */
    throw "TODO: reconstruct 0x279b030";
}
// XP2 pending 0x279b060
int32 GameCore::Cache::Lua::IPlayer::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x279b060: push   rbx
    0x279b061: mov    rbx,rdi
    0x279b064: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b069: test   rax,rax
    0x279b06c: je     279b088
    0x279b06e: mov    rdi,rax
    0x279b071: call   1e53480 <GameCore::Cache::Player::Instance::GetReligion() const@plt>
    0x279b076: mov    rdi,rbx
    0x279b079: mov    rsi,rax
    0x279b07c: call   1f605f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::Push(lua_State*, GameCore::Cache::Player::Religion*)@plt>
    0x279b081: mov    eax,0x1
    0x279b086: pop    rbx
    0x279b087: ret
    0x279b088: xor    eax,eax
    0x279b08a: pop    rbx
    0x279b08b: ret
    */
    throw "TODO: reconstruct 0x279b060";
}
// XP2 pending 0x279b090
int32 GameCore::Cache::Lua::IPlayer::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x279b090: push   rbx
    0x279b091: mov    rbx,rdi
    0x279b094: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b099: test   rax,rax
    0x279b09c: je     279b0b8
    0x279b09e: mov    rdi,rax
    0x279b0a1: call   1e5ce50 <GameCore::Cache::Player::Instance::GetTrade() const@plt>
    0x279b0a6: mov    rdi,rbx
    0x279b0a9: mov    rsi,rax
    0x279b0ac: call   1f998c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::Push(lua_State*, GameCore::Cache::Player::Trade*)@plt>
    0x279b0b1: mov    eax,0x1
    0x279b0b6: pop    rbx
    0x279b0b7: ret
    0x279b0b8: xor    eax,eax
    0x279b0ba: pop    rbx
    0x279b0bb: ret
    */
    throw "TODO: reconstruct 0x279b090";
}
// XP2 pending 0x279b0c0
int32 GameCore::Cache::Lua::IPlayer::lGetTreasury(lua_State * L) {
    /* XP2 assembly
    0x279b0c0: push   rbx
    0x279b0c1: mov    rbx,rdi
    0x279b0c4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b0c9: test   rax,rax
    0x279b0cc: je     279b0e8
    0x279b0ce: mov    rdi,rax
    0x279b0d1: call   1e76890 <GameCore::Cache::Player::Instance::GetTreasury() const@plt>
    0x279b0d6: mov    rdi,rbx
    0x279b0d9: mov    rsi,rax
    0x279b0dc: call   1e2d360 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::Push(lua_State*, GameCore::Cache::Player::Treasury*)@plt>
    0x279b0e1: mov    eax,0x1
    0x279b0e6: pop    rbx
    0x279b0e7: ret
    0x279b0e8: xor    eax,eax
    0x279b0ea: pop    rbx
    0x279b0eb: ret
    */
    throw "TODO: reconstruct 0x279b0c0";
}
// XP2 pending 0x279b0f0
int32 GameCore::Cache::Lua::IPlayer::lGetCities(lua_State * L) {
    /* XP2 assembly
    0x279b0f0: push   rbx
    0x279b0f1: mov    rbx,rdi
    0x279b0f4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b0f9: test   rax,rax
    0x279b0fc: je     279b118
    0x279b0fe: mov    rdi,rax
    0x279b101: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x279b106: mov    rdi,rbx
    0x279b109: mov    rsi,rax
    0x279b10c: call   1ef79f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::Push(lua_State*, GameCore::Cache::Player::Cities*)@plt>
    0x279b111: mov    eax,0x1
    0x279b116: pop    rbx
    0x279b117: ret
    0x279b118: xor    eax,eax
    0x279b11a: pop    rbx
    0x279b11b: ret
    */
    throw "TODO: reconstruct 0x279b0f0";
}
// XP2 pending 0x279b120
int32 GameCore::Cache::Lua::IPlayer::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x279b120: push   rbx
    0x279b121: mov    rbx,rdi
    0x279b124: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b129: test   rax,rax
    0x279b12c: je     279b148
    0x279b12e: mov    rdi,rax
    0x279b131: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x279b136: mov    rdi,rbx
    0x279b139: mov    rsi,rax
    0x279b13c: call   1fb5a00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::Push(lua_State*, GameCore::Cache::Player::Districts*)@plt>
    0x279b141: mov    eax,0x1
    0x279b146: pop    rbx
    0x279b147: ret
    0x279b148: xor    eax,eax
    0x279b14a: pop    rbx
    0x279b14b: ret
    */
    throw "TODO: reconstruct 0x279b120";
}
// XP2 pending 0x279b150
int32 GameCore::Cache::Lua::IPlayer::lGetGreatPeoplePoints(lua_State * L) {
    /* XP2 assembly
    0x279b150: push   rbx
    0x279b151: mov    rbx,rdi
    0x279b154: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b159: test   rax,rax
    0x279b15c: je     279b178
    0x279b15e: mov    rdi,rax
    0x279b161: call   1f08540 <GameCore::Cache::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x279b166: mov    rdi,rbx
    0x279b169: mov    rsi,rax
    0x279b16c: call   1eb1750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::Push(lua_State*, GameCore::Cache::Player::GreatPeoplePoints*)@plt>
    0x279b171: mov    eax,0x1
    0x279b176: pop    rbx
    0x279b177: ret
    0x279b178: xor    eax,eax
    0x279b17a: pop    rbx
    0x279b17b: ret
    */
    throw "TODO: reconstruct 0x279b150";
}
// XP2 pending 0x279b180
int32 GameCore::Cache::Lua::IPlayer::lGetInfluence(lua_State * L) {
    /* XP2 assembly
    0x279b180: push   rbx
    0x279b181: mov    rbx,rdi
    0x279b184: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b189: test   rax,rax
    0x279b18c: je     279b1a8
    0x279b18e: mov    rdi,rax
    0x279b191: call   1eed4f0 <GameCore::Cache::Player::Instance::GetInfluence() const@plt>
    0x279b196: mov    rdi,rbx
    0x279b199: mov    rsi,rax
    0x279b19c: call   1f08220 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::Push(lua_State*, GameCore::Cache::Player::Influence*)@plt>
    0x279b1a1: mov    eax,0x1
    0x279b1a6: pop    rbx
    0x279b1a7: ret
    0x279b1a8: xor    eax,eax
    0x279b1aa: pop    rbx
    0x279b1ab: ret
    */
    throw "TODO: reconstruct 0x279b180";
}
// XP2 pending 0x279b1b0
int32 GameCore::Cache::Lua::IPlayer::lGetInfluenceMap(lua_State * L) {
    /* XP2 assembly
    0x279b1b0: push   rbx
    0x279b1b1: mov    rbx,rdi
    0x279b1b4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b1b9: test   rax,rax
    0x279b1bc: je     279b1d8
    0x279b1be: mov    rdi,rax
    0x279b1c1: call   1f29100 <GameCore::Cache::Player::Instance::GetInfluenceMap() const@plt>
    0x279b1c6: mov    rdi,rbx
    0x279b1c9: mov    rsi,rax
    0x279b1cc: call   1e529a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::Push(lua_State*, GameCore::Cache::AI::InfluenceMap*)@plt>
    0x279b1d1: mov    eax,0x1
    0x279b1d6: pop    rbx
    0x279b1d7: ret
    0x279b1d8: xor    eax,eax
    0x279b1da: pop    rbx
    0x279b1db: ret
    */
    throw "TODO: reconstruct 0x279b1b0";
}
// XP2 pending 0x279b1e0
int32 GameCore::Cache::Lua::IPlayer::lGetUnits(lua_State * L) {
    /* XP2 assembly
    0x279b1e0: push   rbx
    0x279b1e1: mov    rbx,rdi
    0x279b1e4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b1e9: test   rax,rax
    0x279b1ec: je     279b208
    0x279b1ee: mov    rdi,rax
    0x279b1f1: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x279b1f6: mov    rdi,rbx
    0x279b1f9: mov    rsi,rax
    0x279b1fc: call   1ed7cf0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::Push(lua_State*, GameCore::Cache::Player::Units*)@plt>
    0x279b201: mov    eax,0x1
    0x279b206: pop    rbx
    0x279b207: ret
    0x279b208: xor    eax,eax
    0x279b20a: pop    rbx
    0x279b20b: ret
    */
    throw "TODO: reconstruct 0x279b1e0";
}
// XP2 pending 0x279b210
int32 GameCore::Cache::Lua::IPlayer::lGetWMDs(lua_State * L) {
    /* XP2 assembly
    0x279b210: push   rbx
    0x279b211: mov    rbx,rdi
    0x279b214: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b219: test   rax,rax
    0x279b21c: je     279b238
    0x279b21e: mov    rdi,rax
    0x279b221: call   1e0a1f0 <GameCore::Cache::Player::Instance::GetWMDs() const@plt>
    0x279b226: mov    rdi,rbx
    0x279b229: mov    rsi,rax
    0x279b22c: call   1e2ac20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::Push(lua_State*, GameCore::Cache::Player::WMDs*)@plt>
    0x279b231: mov    eax,0x1
    0x279b236: pop    rbx
    0x279b237: ret
    0x279b238: xor    eax,eax
    0x279b23a: pop    rbx
    0x279b23b: ret
    */
    throw "TODO: reconstruct 0x279b210";
}
// XP2 pending 0x279b240
int32 GameCore::Cache::Lua::IPlayer::lGetImprovements(lua_State * L) {
    /* XP2 assembly
    0x279b240: push   rbx
    0x279b241: mov    rbx,rdi
    0x279b244: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b249: test   rax,rax
    0x279b24c: je     279b268
    0x279b24e: mov    rdi,rax
    0x279b251: call   1f0e4c0 <GameCore::Cache::Player::Instance::GetImprovements() const@plt>
    0x279b256: mov    rdi,rbx
    0x279b259: mov    rsi,rax
    0x279b25c: call   1ec4170 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::Push(lua_State*, GameCore::Cache::Player::Improvements*)@plt>
    0x279b261: mov    eax,0x1
    0x279b266: pop    rbx
    0x279b267: ret
    0x279b268: xor    eax,eax
    0x279b26a: pop    rbx
    0x279b26b: ret
    */
    throw "TODO: reconstruct 0x279b240";
}
// XP2 pending 0x279b270
int32 GameCore::Cache::Lua::IPlayer::lGetStats(lua_State * L) {
    /* XP2 assembly
    0x279b270: push   rbx
    0x279b271: mov    rbx,rdi
    0x279b274: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b279: test   rax,rax
    0x279b27c: je     279b298
    0x279b27e: mov    rdi,rax
    0x279b281: call   1e2e100 <GameCore::Cache::Player::Instance::GetStats() const@plt>
    0x279b286: mov    rdi,rbx
    0x279b289: mov    rsi,rax
    0x279b28c: call   1f29a40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::Push(lua_State*, GameCore::Cache::Player::Stats*)@plt>
    0x279b291: mov    eax,0x1
    0x279b296: pop    rbx
    0x279b297: ret
    0x279b298: xor    eax,eax
    0x279b29a: pop    rbx
    0x279b29b: ret
    */
    throw "TODO: reconstruct 0x279b270";
}
// XP2 pending 0x279b2a0
int32 GameCore::Cache::Lua::IPlayer::lGetAgendaTypes(lua_State * L) {
    /* XP2 assembly
    0x279b2a0: push   rbp
    0x279b2a1: push   r15
    0x279b2a3: push   r14
    0x279b2a5: push   rbx
    0x279b2a6: sub    rsp,0x18
    0x279b2aa: mov    r14,rdi
    0x279b2ad: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b2b2: mov    rdi,rax
    0x279b2b5: call   1e87ba0 <GameCore::Cache::Player::Instance::GetAgendas() const@plt>
    0x279b2ba: mov    rbx,rsp
    0x279b2bd: mov    rdi,rbx
    0x279b2c0: mov    rsi,rax
    0x279b2c3: call   1e575a0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x279b2c8: mov    rdi,rbx
    0x279b2cb: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x279b2d0: xor    edx,edx
    0x279b2d2: mov    rdi,r14
    0x279b2d5: mov    esi,eax
    0x279b2d7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b2dc: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b2e1: mov    rbp,rsp
    0x279b2e4: mov    rdi,rbp
    0x279b2e7: call   1f84c00 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x279b2ec: mov    rbx,rax
    0x279b2ef: mov    rdi,rbp
    0x279b2f2: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x279b2f7: mov    r15,rax
    0x279b2fa: cmp    rbx,r15
    0x279b2fd: je     279b33a
    0x279b2ff: mov    ebp,0x1
    0x279b304: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x279b310: mov    esi,DWORD PTR [rbx]
    0x279b312: cmp    esi,0xffffffff
    0x279b315: je     279b331
    0x279b317: mov    rdi,r14
    0x279b31a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279b31f: mov    esi,0xfffffffe
    0x279b324: mov    rdi,r14
    0x279b327: mov    edx,ebp
    0x279b329: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279b32e: add    ebp,0x1
    0x279b331: add    rbx,0x4
    0x279b335: cmp    r15,rbx
    0x279b338: jne    279b310
    0x279b33a: mov    rdi,rsp
    0x279b33d: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x279b342: mov    eax,0x1
    0x279b347: add    rsp,0x18
    0x279b34b: pop    rbx
    0x279b34c: pop    r14
    0x279b34e: pop    r15
    0x279b350: pop    rbp
    0x279b351: ret
    0x279b352: jmp    279b356
    0x279b354: jmp    279b356
    0x279b356: mov    rbx,rax
    0x279b359: mov    rdi,rsp
    0x279b35c: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x279b361: mov    rdi,rbx
    0x279b364: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x279b2a0";
}
// XP2 pending 0x279b370
int32 GameCore::Cache::Lua::IPlayer::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x279b370: push   rbx
    0x279b371: mov    rbx,rdi
    0x279b374: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b379: mov    rdi,rax
    0x279b37c: call   1f74c00 <GameCore::Cache::Player::Instance::GetProperties() const@plt>
    0x279b381: mov    esi,0x2
    0x279b386: mov    rdi,rbx
    0x279b389: mov    rdx,rax
    0x279b38c: pop    rbx
    0x279b38d: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x279b370";
}
// XP2 pending 0x279b3a0
int32 GameCore::Cache::Lua::IPlayer::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x279b3a0: push   r14
    0x279b3a2: push   rbx
    0x279b3a3: push   rax
    0x279b3a4: mov    rbx,rdi
    0x279b3a7: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b3ac: mov    rdi,rax
    0x279b3af: call   1f74c00 <GameCore::Cache::Player::Instance::GetProperties() const@plt>
    0x279b3b4: mov    r14,rax
    0x279b3b7: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x279b3bc: mov    r8,QWORD PTR [rax]
    0x279b3bf: mov    ecx,0x1
    0x279b3c4: mov    rdi,rax
    0x279b3c7: mov    rsi,rbx
    0x279b3ca: mov    rdx,r14
    0x279b3cd: call   QWORD PTR [r8+0xa8]
    0x279b3d4: mov    eax,0x1
    0x279b3d9: add    rsp,0x8
    0x279b3dd: pop    rbx
    0x279b3de: pop    r14
    0x279b3e0: ret
    */
    throw "TODO: reconstruct 0x279b3a0";
}
// XP2 pending 0x279b450
const GameCore::Cache::Player::Instance * GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State * L) {
    /* XP2 assembly
    0x279b450: push   rbx
    0x279b451: mov    esi,0x1
    0x279b456: mov    edx,0x1
    0x279b45b: call   1f89140 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x279b460: test   rax,rax
    0x279b463: je     279b48b
    0x279b465: mov    ebx,DWORD PTR [rax]
    0x279b467: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b46c: mov    rdi,rax
    0x279b46f: mov    esi,ebx
    0x279b471: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x279b476: test   al,al
    0x279b478: je     279b48f
    0x279b47a: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b47f: mov    rdi,rax
    0x279b482: mov    esi,ebx
    0x279b484: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x279b489: pop    rbx
    0x279b48a: ret
    0x279b48b: xor    eax,eax
    0x279b48d: pop    rbx
    0x279b48e: ret
    0x279b48f: xor    eax,eax
    0x279b491: pop    rbx
    0x279b492: ret
    */
    throw "TODO: reconstruct 0x279b450";
}
#endif // XP2 scaffold
