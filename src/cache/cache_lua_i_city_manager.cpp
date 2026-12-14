
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityManager
// XP2 pending 0x277c790
GameCore::Cache::Lua::ICityManager::ICityManager() {
    /* XP2 assembly
    0x277c790: mov    rax,QWORD PTR [rip+0x13a3319]        # 3b1fab0 <vtable for GameCore::Cache::Lua::ICityManager+0x69630>
    0x277c797: add    rax,0x10
    0x277c79b: mov    QWORD PTR [rdi],rax
    0x277c79e: ret
    */
    throw "TODO: reconstruct 0x277c790";
}
// XP2 pending 0x277bc10
void GameCore::Cache::Lua::ICityManager::Register(lua_State * L) {
    /* XP2 assembly
    0x277bc10: push   r15
    0x277bc12: push   r14
    0x277bc14: push   rbx
    0x277bc15: mov    r14,rdi
    0x277bc18: mov    r15,QWORD PTR [rip+0x138ecc9]        # 3b0a8e8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::ms_pkInitializer-0xf8138>
    0x277bc1f: cmp    QWORD PTR [r15],0x0
    0x277bc23: jne    277bc6d
    0x277bc25: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277bc2a: lea    rdx,[rip+0x78fe3c]        # 2f0ba6d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0x4d>
    0x277bc31: mov    edi,0x8
    0x277bc36: mov    ecx,0x26
    0x277bc3b: mov    r8d,0x33
    0x277bc41: xor    r9d,r9d
    0x277bc44: mov    esi,eax
    0x277bc46: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277bc4b: mov    rbx,rax
    0x277bc4e: mov    QWORD PTR [rbx],0x0
    0x277bc55: mov    rdi,rbx
    0x277bc58: call   1e68540 <GameCore::Cache::Lua::ICityManager::ICityManager()@plt>
    0x277bc5d: mov    rdi,QWORD PTR [r15]
    0x277bc60: mov    QWORD PTR [r15],rbx
    0x277bc63: test   rdi,rdi
    0x277bc66: je     277bc6d
    0x277bc68: call   1e79f60 <operator delete(void*)@plt>
    0x277bc6d: mov    rdi,r14
    0x277bc70: pop    rbx
    0x277bc71: pop    r14
    0x277bc73: pop    r15
    0x277bc75: jmp    1efac20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277bc10";
}
// XP2 pending 0x277c990
const char * GameCore::Cache::Lua::ICityManager::GetInstanceName() {
    /* XP2 assembly
    0x277c990: lea    rax,[rip+0x80b11f]        # 2f87ab6 <GameSummaryRepository_CurrentVersion+0x446>
    0x277c997: ret
    */
    throw "TODO: reconstruct 0x277c990";
}
// XP2 pending 0x277bc80
GameCore::Cache::City::Manager * GameCore::Cache::Lua::ICityManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x277bc80: xor    eax,eax
    0x277bc82: ret
    */
    throw "TODO: reconstruct 0x277bc80";
}
// XP2 pending 0x277bc90
void GameCore::Cache::Lua::ICityManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x277bc90: push   rbx
    0x277bc91: mov    rbx,rsi
    0x277bc94: mov    rsi,QWORD PTR [rip+0x13978bd]        # 3b13558 <GameCore::Cache::Lua::ICityManager::lCanStartOperation(lua_State*)+0x13977c8>
    0x277bc9b: lea    rdx,[rip+0x78fe24]        # 2f0bac6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xa6>
    0x277bca2: mov    rdi,rbx
    0x277bca5: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bcaa: mov    rsi,QWORD PTR [rip+0x138d3ef]        # 3b090a0 <GameCore::Cache::Lua::ICityManager::lRequestOperation(lua_State*)+0x138d160>
    0x277bcb1: lea    rdx,[rip+0x78fe20]        # 2f0bad8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xb8>
    0x277bcb8: mov    rdi,rbx
    0x277bcbb: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bcc0: mov    rsi,QWORD PTR [rip+0x13a6201]        # 3b21ec8 <GameCore::Cache::Lua::ICityManager::lGetOperationTargets(lua_State*)+0x13a5ee8>
    0x277bcc7: lea    rdx,[rip+0x78fe1b]        # 2f0bae9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xc9>
    0x277bcce: mov    rdi,rbx
    0x277bcd1: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bcd6: mov    rsi,QWORD PTR [rip+0x1391bb3]        # 3b0d890 <GameCore::Cache::Lua::ICityManager::lCanStartCommand(lua_State*)+0x13917b0>
    0x277bcdd: lea    rdx,[rip+0x78fe19]        # 2f0bafd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xdd>
    0x277bce4: mov    rdi,rbx
    0x277bce7: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bcec: mov    rsi,QWORD PTR [rip+0x13a1d2d]        # 3b1da20 <GameCore::Cache::Lua::ICityManager::lRequestCommand(lua_State*)+0x13a1790>
    0x277bcf3: lea    rdx,[rip+0x78fe13]        # 2f0bb0d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xed>
    0x277bcfa: mov    rdi,rbx
    0x277bcfd: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bd02: mov    rsi,QWORD PTR [rip+0x139c9bf]        # 3b186c8 <GameCore::Cache::Lua::ICityManager::lGetCommandTargets(lua_State*)+0x139c398>
    0x277bd09: lea    rdx,[rip+0x78fe0c]        # 2f0bb1c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xfc>
    0x277bd10: mov    rdi,rbx
    0x277bd13: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bd18: mov    rsi,QWORD PTR [rip+0x1394609]        # 3b10328 <GameCore::Cache::Lua::ICityManager::lGetCity(lua_State*)+0x1393ef8>
    0x277bd1f: lea    rdx,[rip+0x78e46e]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x277bd26: mov    rdi,rbx
    0x277bd29: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bd2e: mov    rsi,QWORD PTR [rip+0x138e753]        # 3b0a488 <GameCore::Cache::Lua::ICityManager::lGetCityAt(lua_State*)+0x138dfa8>
    0x277bd35: lea    rdx,[rip+0x78fdf2]        # 2f0bb2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0x10e>
    0x277bd3c: mov    rdi,rbx
    0x277bd3f: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bd44: mov    rsi,QWORD PTR [rip+0x138a43d]        # 3b06188 <GameCore::Cache::Lua::ICityManager::lGetDistrictAt(lua_State*)+0x1389c48>
    0x277bd4b: lea    rdx,[rip+0x78fde6]        # 2f0bb38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0x118>
    0x277bd52: mov    rdi,rbx
    0x277bd55: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bd5a: mov    rsi,QWORD PTR [rip+0x138a8a7]        # 3b06608 <GameCore::Cache::Lua::ICityManager::lIsCity(lua_State*)+0x138a068>
    0x277bd61: lea    rdx,[rip+0x804e37]        # 2f80b9f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3df>
    0x277bd68: mov    rdi,rbx
    0x277bd6b: call   1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x277bd70: mov    rsi,QWORD PTR [rip+0x13951e1]        # 3b10f58 <GameCore::Cache::Lua::ICityManager::lIsDistrict(lua_State*)+0x1394978>
    0x277bd77: lea    rdx,[rip+0x78fdc8]        # 2f0bb46 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0x126>
    0x277bd7e: mov    rdi,rbx
    0x277bd81: pop    rbx
    0x277bd82: jmp    1fb5d20 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x277bc90";
}
// XP2 pending 0x277bd90
int32 GameCore::Cache::Lua::ICityManager::lCanStartOperation(lua_State * L) {
    /* XP2 assembly
    0x277bd90: push   rbp
    0x277bd91: push   r15
    0x277bd93: push   r14
    0x277bd95: push   rbx
    0x277bd96: sub    rsp,0xb8
    0x277bd9d: mov    rbx,rdi
    0x277bda0: mov    rbp,rsp
    0x277bda3: mov    rdi,rbp
    0x277bda6: mov    rsi,rbx
    0x277bda9: call   277c620 <GameCore::Cache::Lua::GetComponentID(lua_State*, int)>
    0x277bdae: mov    rdi,rbp
    0x277bdb1: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277bdb6: test   al,al
    0x277bdb8: je     277be09
    0x277bdba: mov    rdi,rbx
    0x277bdbd: call   277c6f0 <GameCore::Cache::Lua::GetOperationType(lua_State*, int)>
    0x277bdc2: mov    r14d,eax
    0x277bdc5: lea    rdi,[rsp+0x8]
    0x277bdca: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277bdcf: mov    rdi,rbx
    0x277bdd2: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277bdd7: mov    ebp,eax
    0x277bdd9: cmp    ebp,0x3
    0x277bddc: jl     277be1a
    0x277bdde: mov    esi,0x3
    0x277bde3: mov    rdi,rbx
    0x277bde6: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x277bdeb: test   eax,eax
    0x277bded: je     277be5e
    0x277bdef: mov    esi,0x3
    0x277bdf4: mov    rdi,rbx
    0x277bdf7: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x277bdfc: mov    r15d,eax
    0x277bdff: cmp    ebp,0x4
    0x277be02: jl     277be1d
    0x277be04: jmp    277be89
    0x277be09: xor    esi,esi
    0x277be0b: mov    rdi,rbx
    0x277be0e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277be13: mov    ebp,0x1
    0x277be18: jmp    277be4e
    0x277be1a: xor    r15d,r15d
    0x277be1d: movzx  ecx,r15b
    0x277be21: mov    rdi,rsp
    0x277be24: lea    rdx,[rsp+0x8]
    0x277be29: xor    r8d,r8d
    0x277be2c: mov    esi,r14d
    0x277be2f: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x277be34: movzx  esi,al
    0x277be37: mov    ebp,0x1
    0x277be3c: mov    rdi,rbx
    0x277be3f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277be44: lea    rdi,[rsp+0x8]
    0x277be49: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277be4e: mov    eax,ebp
    0x277be50: add    rsp,0xb8
    0x277be57: pop    rbx
    0x277be58: pop    r14
    0x277be5a: pop    r15
    0x277be5c: pop    rbp
    0x277be5d: ret
    0x277be5e: mov    esi,0x3
    0x277be63: mov    rdi,rbx
    0x277be66: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x277be6b: test   eax,eax
    0x277be6d: je     277be81
    0x277be6f: lea    rdx,[rsp+0x8]
    0x277be74: mov    esi,0x3
    0x277be79: mov    rdi,rbx
    0x277be7c: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x277be81: xor    r15d,r15d
    0x277be84: cmp    ebp,0x4
    0x277be87: jl     277be1d
    0x277be89: mov    esi,0x4
    0x277be8e: mov    rdi,rbx
    0x277be91: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x277be96: test   eax,eax
    0x277be98: je     277be1d
    0x277be9a: mov    esi,0x4
    0x277be9f: mov    rdi,rbx
    0x277bea2: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x277bea7: test   al,al
    0x277bea9: je     277be1d
    0x277beaf: lea    rdi,[rsp+0x60]
    0x277beb4: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277beb9: movzx  ecx,r15b
    0x277bebd: mov    rdi,rsp
    0x277bec0: lea    rdx,[rsp+0x8]
    0x277bec5: lea    r8,[rsp+0x60]
    0x277beca: mov    esi,r14d
    0x277becd: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x277bed2: movzx  esi,al
    0x277bed5: mov    rdi,rbx
    0x277bed8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277bedd: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x277bee2: mov    rbp,QWORD PTR [rax]
    0x277bee5: lea    rdx,[rsp+0x60]
    0x277beea: xor    ecx,ecx
    0x277beec: mov    rdi,rax
    0x277beef: mov    rsi,rbx
    0x277bef2: call   QWORD PTR [rbp+0xb0]
    0x277bef8: lea    rdi,[rsp+0x60]
    0x277befd: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277bf02: mov    ebp,0x2
    0x277bf07: jmp    277be44
    0x277bf0c: jmp    277bf1d
    0x277bf0e: mov    rbx,rax
    0x277bf11: lea    rdi,[rsp+0x60]
    0x277bf16: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277bf1b: jmp    277bf20
    0x277bf1d: mov    rbx,rax
    0x277bf20: lea    rdi,[rsp+0x8]
    0x277bf25: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277bf2a: mov    rdi,rbx
    0x277bf2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277bd90";
}
// XP2 pending 0x277bf40
int32 GameCore::Cache::Lua::ICityManager::lRequestOperation(lua_State * L) {
    /* XP2 assembly
    0x277bf40: push   rbp
    0x277bf41: push   rbx
    0x277bf42: sub    rsp,0x68
    0x277bf46: mov    rbx,rdi
    0x277bf49: lea    rbp,[rsp+0x8]
    0x277bf4e: mov    rdi,rbp
    0x277bf51: mov    rsi,rbx
    0x277bf54: call   277c620 <GameCore::Cache::Lua::GetComponentID(lua_State*, int)>
    0x277bf59: mov    rdi,rbp
    0x277bf5c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277bf61: test   al,al
    0x277bf63: je     277bfb3
    0x277bf65: mov    rdi,rbx
    0x277bf68: call   277c6f0 <GameCore::Cache::Lua::GetOperationType(lua_State*, int)>
    0x277bf6d: mov    ebp,eax
    0x277bf6f: lea    rdi,[rsp+0x10]
    0x277bf74: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277bf79: mov    rdi,rbx
    0x277bf7c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277bf81: cmp    eax,0x3
    0x277bf84: jl     277bf98
    0x277bf86: lea    rdx,[rsp+0x10]
    0x277bf8b: mov    esi,0x3
    0x277bf90: mov    rdi,rbx
    0x277bf93: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x277bf98: lea    rdi,[rsp+0x8]
    0x277bf9d: lea    rdx,[rsp+0x10]
    0x277bfa2: mov    esi,ebp
    0x277bfa4: call   1ed7fc0 <GameCore::Cache::City::Manager::RequestOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&)@plt>
    0x277bfa9: lea    rdi,[rsp+0x10]
    0x277bfae: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277bfb3: xor    eax,eax
    0x277bfb5: add    rsp,0x68
    0x277bfb9: pop    rbx
    0x277bfba: pop    rbp
    0x277bfbb: ret
    0x277bfbc: mov    rbx,rax
    0x277bfbf: lea    rdi,[rsp+0x10]
    0x277bfc4: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277bfc9: mov    rdi,rbx
    0x277bfcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277bf40";
}
// XP2 pending 0x277bfe0
int32 GameCore::Cache::Lua::ICityManager::lGetOperationTargets(lua_State * L) {
    /* XP2 assembly
    0x277bfe0: push   rbp
    0x277bfe1: push   rbx
    0x277bfe2: sub    rsp,0xb8
    0x277bfe9: mov    rbx,rdi
    0x277bfec: mov    rbp,rsp
    0x277bfef: mov    rdi,rbp
    0x277bff2: mov    rsi,rbx
    0x277bff5: call   277c620 <GameCore::Cache::Lua::GetComponentID(lua_State*, int)>
    0x277bffa: mov    rdi,rbp
    0x277bffd: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277c002: mov    ecx,eax
    0x277c004: xor    eax,eax
    0x277c006: test   cl,cl
    0x277c008: je     277c0a6
    0x277c00e: mov    rdi,rbx
    0x277c011: call   277c6f0 <GameCore::Cache::Lua::GetOperationType(lua_State*, int)>
    0x277c016: mov    ebp,eax
    0x277c018: lea    rdi,[rsp+0x60]
    0x277c01d: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c022: mov    rdi,rbx
    0x277c025: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c02a: cmp    eax,0x3
    0x277c02d: jl     277c052
    0x277c02f: mov    esi,0x3
    0x277c034: mov    rdi,rbx
    0x277c037: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x277c03c: test   eax,eax
    0x277c03e: je     277c052
    0x277c040: lea    rdx,[rsp+0x60]
    0x277c045: mov    esi,0x3
    0x277c04a: mov    rdi,rbx
    0x277c04d: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x277c052: lea    rdi,[rsp+0x8]
    0x277c057: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c05c: mov    rdi,rsp
    0x277c05f: lea    rdx,[rsp+0x60]
    0x277c064: lea    r8,[rsp+0x8]
    0x277c069: xor    ecx,ecx
    0x277c06b: mov    esi,ebp
    0x277c06d: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x277c072: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x277c077: mov    rbp,QWORD PTR [rax]
    0x277c07a: lea    rdx,[rsp+0x8]
    0x277c07f: xor    ecx,ecx
    0x277c081: mov    rdi,rax
    0x277c084: mov    rsi,rbx
    0x277c087: call   QWORD PTR [rbp+0xa8]
    0x277c08d: lea    rdi,[rsp+0x8]
    0x277c092: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c097: lea    rdi,[rsp+0x60]
    0x277c09c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c0a1: mov    eax,0x1
    0x277c0a6: add    rsp,0xb8
    0x277c0ad: pop    rbx
    0x277c0ae: pop    rbp
    0x277c0af: ret
    0x277c0b0: mov    rbx,rax
    0x277c0b3: jmp    277c0c7
    0x277c0b5: mov    rbx,rax
    0x277c0b8: jmp    277c0c7
    0x277c0ba: mov    rbx,rax
    0x277c0bd: lea    rdi,[rsp+0x8]
    0x277c0c2: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c0c7: lea    rdi,[rsp+0x60]
    0x277c0cc: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c0d1: mov    rdi,rbx
    0x277c0d4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277bfe0";
}
// XP2 pending 0x277c0e0
int32 GameCore::Cache::Lua::ICityManager::lCanStartCommand(lua_State * L) {
    /* XP2 assembly
    0x277c0e0: push   rbp
    0x277c0e1: push   r15
    0x277c0e3: push   r14
    0x277c0e5: push   r12
    0x277c0e7: push   rbx
    0x277c0e8: sub    rsp,0xc0
    0x277c0ef: mov    rbx,rdi
    0x277c0f2: lea    rbp,[rsp+0x8]
    0x277c0f7: mov    rdi,rbp
    0x277c0fa: mov    rsi,rbx
    0x277c0fd: call   277c620 <GameCore::Cache::Lua::GetComponentID(lua_State*, int)>
    0x277c102: mov    rdi,rbp
    0x277c105: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277c10a: test   al,al
    0x277c10c: je     277c161
    0x277c10e: mov    rdi,rbx
    0x277c111: call   277c740 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x277c116: mov    r14d,eax
    0x277c119: lea    rdi,[rsp+0x10]
    0x277c11e: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c123: mov    rdi,rbx
    0x277c126: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c12b: mov    r12d,eax
    0x277c12e: cmp    r12d,0x3
    0x277c132: jl     277c175
    0x277c134: mov    ebp,0x3
    0x277c139: mov    esi,0x3
    0x277c13e: mov    rdi,rbx
    0x277c141: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x277c146: test   eax,eax
    0x277c148: je     277c17d
    0x277c14a: mov    esi,0x3
    0x277c14f: mov    rdi,rbx
    0x277c152: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x277c157: mov    r15d,eax
    0x277c15a: mov    ebp,0x4
    0x277c15f: jmp    277c180
    0x277c161: xor    esi,esi
    0x277c163: mov    rdi,rbx
    0x277c166: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277c16b: mov    ebp,0x1
    0x277c170: jmp    277c250
    0x277c175: xor    r15d,r15d
    0x277c178: jmp    277c21d
    0x277c17d: xor    r15d,r15d
    0x277c180: mov    rdi,rbx
    0x277c183: mov    esi,ebp
    0x277c185: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x277c18a: test   eax,eax
    0x277c18c: je     277c1a0
    0x277c18e: lea    rdx,[rsp+0x10]
    0x277c193: mov    rdi,rbx
    0x277c196: mov    esi,ebp
    0x277c198: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x277c19d: add    ebp,0x1
    0x277c1a0: cmp    r12d,ebp
    0x277c1a3: jl     277c21d
    0x277c1a5: mov    rdi,rbx
    0x277c1a8: mov    esi,ebp
    0x277c1aa: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x277c1af: test   eax,eax
    0x277c1b1: je     277c21d
    0x277c1b3: mov    rdi,rbx
    0x277c1b6: mov    esi,ebp
    0x277c1b8: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x277c1bd: test   al,al
    0x277c1bf: je     277c21d
    0x277c1c1: lea    rdi,[rsp+0x68]
    0x277c1c6: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c1cb: movzx  ecx,r15b
    0x277c1cf: lea    rdi,[rsp+0x8]
    0x277c1d4: lea    rdx,[rsp+0x10]
    0x277c1d9: lea    r8,[rsp+0x68]
    0x277c1de: mov    esi,r14d
    0x277c1e1: call   1f62ca0 <GameCore::Cache::City::Manager::CanStartCommand(GameCore::Player::ComponentID const&, GameCore::City::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x277c1e6: movzx  esi,al
    0x277c1e9: mov    rdi,rbx
    0x277c1ec: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277c1f1: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x277c1f6: mov    rbp,QWORD PTR [rax]
    0x277c1f9: lea    rdx,[rsp+0x68]
    0x277c1fe: xor    ecx,ecx
    0x277c200: mov    rdi,rax
    0x277c203: mov    rsi,rbx
    0x277c206: call   QWORD PTR [rbp+0xb0]
    0x277c20c: lea    rdi,[rsp+0x68]
    0x277c211: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c216: mov    ebp,0x2
    0x277c21b: jmp    277c246
    0x277c21d: movzx  ecx,r15b
    0x277c221: lea    rdi,[rsp+0x8]
    0x277c226: lea    rdx,[rsp+0x10]
    0x277c22b: xor    r8d,r8d
    0x277c22e: mov    esi,r14d
    0x277c231: call   1f62ca0 <GameCore::Cache::City::Manager::CanStartCommand(GameCore::Player::ComponentID const&, GameCore::City::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x277c236: movzx  esi,al
    0x277c239: mov    ebp,0x1
    0x277c23e: mov    rdi,rbx
    0x277c241: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277c246: lea    rdi,[rsp+0x10]
    0x277c24b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c250: mov    eax,ebp
    0x277c252: add    rsp,0xc0
    0x277c259: pop    rbx
    0x277c25a: pop    r12
    0x277c25c: pop    r14
    0x277c25e: pop    r15
    0x277c260: pop    rbp
    0x277c261: ret
    0x277c262: jmp    277c275
    0x277c264: mov    rbx,rax
    0x277c267: lea    rdi,[rsp+0x68]
    0x277c26c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c271: jmp    277c278
    0x277c273: jmp    277c275
    0x277c275: mov    rbx,rax
    0x277c278: lea    rdi,[rsp+0x10]
    0x277c27d: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c282: mov    rdi,rbx
    0x277c285: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277c0e0";
}
// XP2 pending 0x277c290
int32 GameCore::Cache::Lua::ICityManager::lRequestCommand(lua_State * L) {
    /* XP2 assembly
    0x277c290: push   rbp
    0x277c291: push   rbx
    0x277c292: sub    rsp,0x68
    0x277c296: mov    rbx,rdi
    0x277c299: lea    rbp,[rsp+0x8]
    0x277c29e: mov    rdi,rbp
    0x277c2a1: mov    rsi,rbx
    0x277c2a4: call   277c620 <GameCore::Cache::Lua::GetComponentID(lua_State*, int)>
    0x277c2a9: mov    rdi,rbp
    0x277c2ac: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277c2b1: test   al,al
    0x277c2b3: je     277c303
    0x277c2b5: mov    rdi,rbx
    0x277c2b8: call   277c740 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x277c2bd: mov    ebp,eax
    0x277c2bf: lea    rdi,[rsp+0x10]
    0x277c2c4: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c2c9: mov    rdi,rbx
    0x277c2cc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c2d1: cmp    eax,0x3
    0x277c2d4: jl     277c2e8
    0x277c2d6: lea    rdx,[rsp+0x10]
    0x277c2db: mov    esi,0x3
    0x277c2e0: mov    rdi,rbx
    0x277c2e3: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x277c2e8: lea    rdi,[rsp+0x8]
    0x277c2ed: lea    rdx,[rsp+0x10]
    0x277c2f2: mov    esi,ebp
    0x277c2f4: call   1e7b460 <GameCore::Cache::City::Manager::RequestCommand(GameCore::Player::ComponentID const&, GameCore::City::Commands::Types::TypeHash, Data::TypedVariantMap const&)@plt>
    0x277c2f9: lea    rdi,[rsp+0x10]
    0x277c2fe: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c303: xor    eax,eax
    0x277c305: add    rsp,0x68
    0x277c309: pop    rbx
    0x277c30a: pop    rbp
    0x277c30b: ret
    0x277c30c: mov    rbx,rax
    0x277c30f: lea    rdi,[rsp+0x10]
    0x277c314: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c319: mov    rdi,rbx
    0x277c31c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277c290";
}
// XP2 pending 0x277c330
int32 GameCore::Cache::Lua::ICityManager::lGetCommandTargets(lua_State * L) {
    /* XP2 assembly
    0x277c330: push   rbp
    0x277c331: push   rbx
    0x277c332: sub    rsp,0xb8
    0x277c339: mov    rbx,rdi
    0x277c33c: mov    rbp,rsp
    0x277c33f: mov    rdi,rbp
    0x277c342: mov    rsi,rbx
    0x277c345: call   277c620 <GameCore::Cache::Lua::GetComponentID(lua_State*, int)>
    0x277c34a: mov    rdi,rbp
    0x277c34d: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277c352: mov    ecx,eax
    0x277c354: xor    eax,eax
    0x277c356: test   cl,cl
    0x277c358: je     277c3f6
    0x277c35e: mov    rdi,rbx
    0x277c361: call   277c740 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x277c366: mov    ebp,eax
    0x277c368: lea    rdi,[rsp+0x60]
    0x277c36d: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c372: mov    rdi,rbx
    0x277c375: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c37a: cmp    eax,0x3
    0x277c37d: jl     277c3a2
    0x277c37f: mov    esi,0x3
    0x277c384: mov    rdi,rbx
    0x277c387: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x277c38c: test   eax,eax
    0x277c38e: je     277c3a2
    0x277c390: lea    rdx,[rsp+0x60]
    0x277c395: mov    esi,0x3
    0x277c39a: mov    rdi,rbx
    0x277c39d: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x277c3a2: lea    rdi,[rsp+0x8]
    0x277c3a7: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x277c3ac: mov    rdi,rsp
    0x277c3af: lea    rdx,[rsp+0x60]
    0x277c3b4: lea    r8,[rsp+0x8]
    0x277c3b9: xor    ecx,ecx
    0x277c3bb: mov    esi,ebp
    0x277c3bd: call   1f62ca0 <GameCore::Cache::City::Manager::CanStartCommand(GameCore::Player::ComponentID const&, GameCore::City::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x277c3c2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x277c3c7: mov    rbp,QWORD PTR [rax]
    0x277c3ca: lea    rdx,[rsp+0x8]
    0x277c3cf: xor    ecx,ecx
    0x277c3d1: mov    rdi,rax
    0x277c3d4: mov    rsi,rbx
    0x277c3d7: call   QWORD PTR [rbp+0xa8]
    0x277c3dd: lea    rdi,[rsp+0x8]
    0x277c3e2: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c3e7: lea    rdi,[rsp+0x60]
    0x277c3ec: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c3f1: mov    eax,0x1
    0x277c3f6: add    rsp,0xb8
    0x277c3fd: pop    rbx
    0x277c3fe: pop    rbp
    0x277c3ff: ret
    0x277c400: mov    rbx,rax
    0x277c403: jmp    277c417
    0x277c405: mov    rbx,rax
    0x277c408: jmp    277c417
    0x277c40a: mov    rbx,rax
    0x277c40d: lea    rdi,[rsp+0x8]
    0x277c412: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c417: lea    rdi,[rsp+0x60]
    0x277c41c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277c421: mov    rdi,rbx
    0x277c424: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277c330";
}
// XP2 pending 0x277c430
int32 GameCore::Cache::Lua::ICityManager::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x277c430: push   rbp
    0x277c431: push   r15
    0x277c433: push   r14
    0x277c435: push   rbx
    0x277c436: push   rax
    0x277c437: mov    rbx,rdi
    0x277c43a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c43f: mov    ebp,eax
    0x277c441: xor    r14d,r14d
    0x277c444: test   ebp,ebp
    0x277c446: jle    277c4c7
    0x277c448: mov    r15,rsp
    0x277c44b: mov    rdi,r15
    0x277c44e: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x277c453: mov    edx,0x1
    0x277c458: mov    rdi,rbx
    0x277c45b: mov    rsi,r15
    0x277c45e: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x277c463: cmp    ebp,0x2
    0x277c466: jne    277c49d
    0x277c468: test   al,al
    0x277c46a: jne    277c49d
    0x277c46c: mov    esi,0x1
    0x277c471: mov    rdi,rbx
    0x277c474: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277c479: mov    rbp,rsp
    0x277c47c: mov    rdi,rbp
    0x277c47f: mov    esi,eax
    0x277c481: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x277c486: mov    esi,0x2
    0x277c48b: mov    rdi,rbx
    0x277c48e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277c493: mov    rdi,rbp
    0x277c496: mov    esi,eax
    0x277c498: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x277c49d: mov    rdi,rsp
    0x277c4a0: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x277c4a5: test   al,al
    0x277c4a7: je     277c4c7
    0x277c4a9: mov    rdi,rsp
    0x277c4ac: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x277c4b1: test   rax,rax
    0x277c4b4: je     277c4c7
    0x277c4b6: mov    rdi,rbx
    0x277c4b9: mov    rsi,rax
    0x277c4bc: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x277c4c1: mov    r14d,0x1
    0x277c4c7: mov    eax,r14d
    0x277c4ca: add    rsp,0x8
    0x277c4ce: pop    rbx
    0x277c4cf: pop    r14
    0x277c4d1: pop    r15
    0x277c4d3: pop    rbp
    0x277c4d4: ret
    */
    throw "TODO: reconstruct 0x277c430";
}
// XP2 pending 0x277c4e0
int32 GameCore::Cache::Lua::ICityManager::lGetCityAt(lua_State * L) {
    /* XP2 assembly
    0x277c4e0: push   r15
    0x277c4e2: push   r14
    0x277c4e4: push   rbx
    0x277c4e5: sub    rsp,0x10
    0x277c4e9: mov    r14,rdi
    0x277c4ec: lea    r15,[rsp+0x8]
    0x277c4f1: mov    rdi,r15
    0x277c4f4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x277c4f9: xor    ebx,ebx
    0x277c4fb: mov    edx,0x1
    0x277c500: xor    ecx,ecx
    0x277c502: xor    r8d,r8d
    0x277c505: mov    rdi,r14
    0x277c508: mov    rsi,r15
    0x277c50b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x277c510: test   al,al
    0x277c512: je     277c533
    0x277c514: lea    rdi,[rsp+0x8]
    0x277c519: call   1f76c00 <GameCore::Cache::City::Manager::GetCityAt(GameCore::PlotCoord const&)@plt>
    0x277c51e: test   rax,rax
    0x277c521: je     277c533
    0x277c523: mov    rdi,r14
    0x277c526: mov    rsi,rax
    0x277c529: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x277c52e: mov    ebx,0x1
    0x277c533: mov    eax,ebx
    0x277c535: add    rsp,0x10
    0x277c539: pop    rbx
    0x277c53a: pop    r14
    0x277c53c: pop    r15
    0x277c53e: ret
    */
    throw "TODO: reconstruct 0x277c4e0";
}
// XP2 pending 0x277c540
int32 GameCore::Cache::Lua::ICityManager::lGetDistrictAt(lua_State * L) {
    /* XP2 assembly
    0x277c540: push   r15
    0x277c542: push   r14
    0x277c544: push   rbx
    0x277c545: sub    rsp,0x10
    0x277c549: mov    r14,rdi
    0x277c54c: lea    r15,[rsp+0x8]
    0x277c551: mov    rdi,r15
    0x277c554: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x277c559: xor    ebx,ebx
    0x277c55b: mov    edx,0x1
    0x277c560: xor    ecx,ecx
    0x277c562: xor    r8d,r8d
    0x277c565: mov    rdi,r14
    0x277c568: mov    rsi,r15
    0x277c56b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x277c570: test   al,al
    0x277c572: je     277c593
    0x277c574: lea    rdi,[rsp+0x8]
    0x277c579: call   1f4a4e0 <GameCore::Cache::City::Manager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x277c57e: test   rax,rax
    0x277c581: je     277c593
    0x277c583: mov    rdi,r14
    0x277c586: mov    rsi,rax
    0x277c589: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277c58e: mov    ebx,0x1
    0x277c593: mov    eax,ebx
    0x277c595: add    rsp,0x10
    0x277c599: pop    rbx
    0x277c59a: pop    r14
    0x277c59c: pop    r15
    0x277c59e: ret
    */
    throw "TODO: reconstruct 0x277c540";
}
// XP2 pending 0x277c5a0
int32 GameCore::Cache::Lua::ICityManager::lIsCity(lua_State * L) {
    /* XP2 assembly
    0x277c5a0: push   rbx
    0x277c5a1: mov    rbx,rdi
    0x277c5a4: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c5a9: test   eax,eax
    0x277c5ab: jle    277c5c7
    0x277c5ad: call   1e0e670 <GameCore::Cache::Lua::ICity::GetTypeName()@plt>
    0x277c5b2: mov    esi,0x1
    0x277c5b7: mov    rdi,rbx
    0x277c5ba: mov    rdx,rax
    0x277c5bd: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277c5c2: movzx  esi,al
    0x277c5c5: jmp    277c5c9
    0x277c5c7: xor    esi,esi
    0x277c5c9: mov    rdi,rbx
    0x277c5cc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277c5d1: mov    eax,0x1
    0x277c5d6: pop    rbx
    0x277c5d7: ret
    */
    throw "TODO: reconstruct 0x277c5a0";
}
// XP2 pending 0x277c5e0
int32 GameCore::Cache::Lua::ICityManager::lIsDistrict(lua_State * L) {
    /* XP2 assembly
    0x277c5e0: push   rbx
    0x277c5e1: mov    rbx,rdi
    0x277c5e4: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x277c5e9: test   eax,eax
    0x277c5eb: jle    277c607
    0x277c5ed: call   1f89a00 <GameCore::Cache::Lua::IDistrict::GetTypeName()@plt>
    0x277c5f2: mov    esi,0x1
    0x277c5f7: mov    rdi,rbx
    0x277c5fa: mov    rdx,rax
    0x277c5fd: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x277c602: movzx  esi,al
    0x277c605: jmp    277c609
    0x277c607: xor    esi,esi
    0x277c609: mov    rdi,rbx
    0x277c60c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277c611: mov    eax,0x1
    0x277c616: pop    rbx
    0x277c617: ret
    */
    throw "TODO: reconstruct 0x277c5e0";
}
#endif // XP2 scaffold
