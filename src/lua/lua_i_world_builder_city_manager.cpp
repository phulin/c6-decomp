
#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderCityManager
// XP2 pending 0x2d3ecd0
void GameCore::Lua::IWorldBuilderCityManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2d3ecd0: push   rbp
    0x2d3ecd1: push   rbx
    0x2d3ecd2: push   rax
    0x2d3ecd3: mov    ebp,esi
    0x2d3ecd5: mov    rbx,rdi
    0x2d3ecd8: mov    rsi,QWORD PTR [rip+0xdcb591]        # 3b0a270 <GameCore::Lua::IWorldBuilderCityManager::lGetCity(lua_State*)+0xdcb300>
    0x2d3ecdf: lea    rcx,[rip+0x1cb4ad]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x2d3ece6: xor    edx,edx
    0x2d3ece8: xor    r8d,r8d
    0x2d3eceb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ecf0: lea    rdx,[rip+0x1cb49d]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2d3ecf7: mov    rdi,rbx
    0x2d3ecfa: mov    esi,ebp
    0x2d3ecfc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ed01: mov    rsi,QWORD PTR [rip+0xdd1d68]        # 3b10a70 <GameCore::Lua::IWorldBuilderCityManager::lCreate(lua_State*)+0xdd1a70>
    0x2d3ed08: lea    rcx,[rip+0x24006d]        # 2f7ed7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5c>
    0x2d3ed0f: xor    edx,edx
    0x2d3ed11: xor    r8d,r8d
    0x2d3ed14: mov    rdi,rbx
    0x2d3ed17: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ed1c: lea    rdx,[rip+0x24005a]        # 2f7ed7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5d>
    0x2d3ed23: mov    rdi,rbx
    0x2d3ed26: mov    esi,ebp
    0x2d3ed28: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ed2d: mov    rsi,QWORD PTR [rip+0xdddb44]        # 3b1c878 <GameCore::Lua::IWorldBuilderCityManager::lRemove(lua_State*)+0xddd7a8>
    0x2d3ed34: lea    rcx,[rip+0x248979]        # 2f876b4 <GameSummaryRepository_CurrentVersion+0x44>
    0x2d3ed3b: xor    edx,edx
    0x2d3ed3d: xor    r8d,r8d
    0x2d3ed40: mov    rdi,rbx
    0x2d3ed43: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ed48: lea    rdx,[rip+0x248966]        # 2f876b5 <GameSummaryRepository_CurrentVersion+0x45>
    0x2d3ed4f: mov    rdi,rbx
    0x2d3ed52: mov    esi,ebp
    0x2d3ed54: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ed59: mov    rsi,QWORD PTR [rip+0xdcbf18]        # 3b0ac78 <GameCore::Lua::IWorldBuilderCityManager::lRemoveAt(lua_State*)+0xdcbb38>
    0x2d3ed60: lea    rcx,[rip+0x248955]        # 2f876bc <GameSummaryRepository_CurrentVersion+0x4c>
    0x2d3ed67: xor    edx,edx
    0x2d3ed69: xor    r8d,r8d
    0x2d3ed6c: mov    rdi,rbx
    0x2d3ed6f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ed74: lea    rdx,[rip+0x248942]        # 2f876bd <GameSummaryRepository_CurrentVersion+0x4d>
    0x2d3ed7b: mov    rdi,rbx
    0x2d3ed7e: mov    esi,ebp
    0x2d3ed80: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ed85: mov    rsi,QWORD PTR [rip+0xdd2d6c]        # 3b11af8 <GameCore::Lua::IWorldBuilderCityManager::lRemoveAll(lua_State*)+0xdd2938>
    0x2d3ed8c: lea    rcx,[rip+0x248933]        # 2f876c6 <GameSummaryRepository_CurrentVersion+0x56>
    0x2d3ed93: xor    edx,edx
    0x2d3ed95: xor    r8d,r8d
    0x2d3ed98: mov    rdi,rbx
    0x2d3ed9b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3eda0: lea    rdx,[rip+0x248920]        # 2f876c7 <GameSummaryRepository_CurrentVersion+0x57>
    0x2d3eda7: mov    rdi,rbx
    0x2d3edaa: mov    esi,ebp
    0x2d3edac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3edb1: mov    rsi,QWORD PTR [rip+0xddfa10]        # 3b1e7c8 <GameCore::Lua::IWorldBuilderCityManager::lSetPlotOwner(lua_State*)+0xddf5b8>
    0x2d3edb8: lea    rcx,[rip+0x248912]        # 2f876d1 <GameSummaryRepository_CurrentVersion+0x61>
    0x2d3edbf: xor    edx,edx
    0x2d3edc1: xor    r8d,r8d
    0x2d3edc4: mov    rdi,rbx
    0x2d3edc7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3edcc: lea    rdx,[rip+0x2488ff]        # 2f876d2 <GameSummaryRepository_CurrentVersion+0x62>
    0x2d3edd3: mov    rdi,rbx
    0x2d3edd6: mov    esi,ebp
    0x2d3edd8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3eddd: mov    rsi,QWORD PTR [rip+0xde291c]        # 3b21700 <GameCore::Lua::IWorldBuilderCityManager::lGetPlotOwner(lua_State*)+0xde2430>
    0x2d3ede4: lea    rcx,[rip+0x2488f4]        # 2f876df <GameSummaryRepository_CurrentVersion+0x6f>
    0x2d3edeb: xor    edx,edx
    0x2d3eded: xor    r8d,r8d
    0x2d3edf0: mov    rdi,rbx
    0x2d3edf3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3edf8: lea    rdx,[rip+0x2488e1]        # 2f876e0 <GameSummaryRepository_CurrentVersion+0x70>
    0x2d3edff: mov    rdi,rbx
    0x2d3ee02: mov    esi,ebp
    0x2d3ee04: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ee09: mov    rsi,QWORD PTR [rip+0xdd0540]        # 3b0f350 <GameCore::Lua::IWorldBuilderCityManager::lCreateBuilding(lua_State*)+0xdcff60>
    0x2d3ee10: lea    rcx,[rip+0x23c522]        # 2f7b339 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xd9>
    0x2d3ee17: xor    edx,edx
    0x2d3ee19: xor    r8d,r8d
    0x2d3ee1c: mov    rdi,rbx
    0x2d3ee1f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ee24: lea    rdx,[rip+0x23c50f]        # 2f7b33a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0xda>
    0x2d3ee2b: mov    rdi,rbx
    0x2d3ee2e: mov    esi,ebp
    0x2d3ee30: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ee35: mov    rsi,QWORD PTR [rip+0xddba1c]        # 3b1a858 <GameCore::Lua::IWorldBuilderCityManager::lRemoveBuilding(lua_State*)+0xddb378>
    0x2d3ee3c: lea    rcx,[rip+0x23c54a]        # 2f7b38d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x12d>
    0x2d3ee43: xor    edx,edx
    0x2d3ee45: xor    r8d,r8d
    0x2d3ee48: mov    rdi,rbx
    0x2d3ee4b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ee50: lea    rdx,[rip+0x23c537]        # 2f7b38e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x12e>
    0x2d3ee57: mov    rdi,rbx
    0x2d3ee5a: mov    esi,ebp
    0x2d3ee5c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ee61: mov    rsi,QWORD PTR [rip+0xdc8af0]        # 3b07958 <GameCore::Lua::IWorldBuilderCityManager::lCreateDistrict(lua_State*)+0xdc83e8>
    0x2d3ee68: lea    rcx,[rip+0x23c4f4]        # 2f7b363 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x103>
    0x2d3ee6f: xor    edx,edx
    0x2d3ee71: xor    r8d,r8d
    0x2d3ee74: mov    rdi,rbx
    0x2d3ee77: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ee7c: lea    rdx,[rip+0x23c4e1]        # 2f7b364 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x104>
    0x2d3ee83: mov    rdi,rbx
    0x2d3ee86: mov    esi,ebp
    0x2d3ee88: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ee8d: mov    rsi,QWORD PTR [rip+0xde11bc]        # 3b20050 <GameCore::Lua::IWorldBuilderCityManager::lRemoveDistrict(lua_State*)+0xde09f0>
    0x2d3ee94: lea    rcx,[rip+0x23c502]        # 2f7b39d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x13d>
    0x2d3ee9b: xor    edx,edx
    0x2d3ee9d: xor    r8d,r8d
    0x2d3eea0: mov    rdi,rbx
    0x2d3eea3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3eea8: lea    rdx,[rip+0x23c4ef]        # 2f7b39e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x13e>
    0x2d3eeaf: mov    rdi,rbx
    0x2d3eeb2: mov    esi,ebp
    0x2d3eeb4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3eeb9: mov    rsi,QWORD PTR [rip+0xdd6148]        # 3b15008 <GameCore::Lua::IWorldBuilderCityManager::lGetCityValue(lua_State*)+0xdd58e8>
    0x2d3eec0: lea    rcx,[rip+0x248826]        # 2f876ed <GameSummaryRepository_CurrentVersion+0x7d>
    0x2d3eec7: xor    edx,edx
    0x2d3eec9: xor    r8d,r8d
    0x2d3eecc: mov    rdi,rbx
    0x2d3eecf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3eed4: lea    rdx,[rip+0x248813]        # 2f876ee <GameSummaryRepository_CurrentVersion+0x7e>
    0x2d3eedb: mov    rdi,rbx
    0x2d3eede: mov    esi,ebp
    0x2d3eee0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3eee5: mov    rsi,QWORD PTR [rip+0xdd6b2c]        # 3b15a18 <GameCore::Lua::IWorldBuilderCityManager::lSetCityValue(lua_State*)+0xdd61f8>
    0x2d3eeec: lea    rcx,[rip+0x248808]        # 2f876fb <GameSummaryRepository_CurrentVersion+0x8b>
    0x2d3eef3: xor    edx,edx
    0x2d3eef5: xor    r8d,r8d
    0x2d3eef8: mov    rdi,rbx
    0x2d3eefb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ef00: lea    rdx,[rip+0x2487f5]        # 2f876fc <GameSummaryRepository_CurrentVersion+0x8c>
    0x2d3ef07: mov    rdi,rbx
    0x2d3ef0a: mov    esi,ebp
    0x2d3ef0c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ef11: mov    rsi,QWORD PTR [rip+0xddfb28]        # 3b1ea40 <GameCore::Lua::IWorldBuilderCityManager::lGetDistrictValue(lua_State*)+0xddf110>
    0x2d3ef18: lea    rcx,[rip+0x2487ea]        # 2f87709 <GameSummaryRepository_CurrentVersion+0x99>
    0x2d3ef1f: xor    edx,edx
    0x2d3ef21: xor    r8d,r8d
    0x2d3ef24: mov    rdi,rbx
    0x2d3ef27: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ef2c: lea    rdx,[rip+0x2487d7]        # 2f8770a <GameSummaryRepository_CurrentVersion+0x9a>
    0x2d3ef33: mov    rdi,rbx
    0x2d3ef36: mov    esi,ebp
    0x2d3ef38: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ef3d: mov    rsi,QWORD PTR [rip+0xdce45c]        # 3b0d3a0 <GameCore::Lua::IWorldBuilderCityManager::lSetDistrictValue(lua_State*)+0xdcd980>
    0x2d3ef44: lea    rcx,[rip+0x2487d0]        # 2f8771b <GameSummaryRepository_CurrentVersion+0xab>
    0x2d3ef4b: xor    edx,edx
    0x2d3ef4d: xor    r8d,r8d
    0x2d3ef50: mov    rdi,rbx
    0x2d3ef53: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ef58: lea    rdx,[rip+0x2487bd]        # 2f8771c <GameSummaryRepository_CurrentVersion+0xac>
    0x2d3ef5f: mov    rdi,rbx
    0x2d3ef62: mov    esi,ebp
    0x2d3ef64: add    rsp,0x8
    0x2d3ef68: pop    rbx
    0x2d3ef69: pop    rbp
    0x2d3ef6a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d3ecd0";
}
// XP2 pending 0x2d3fb70
void GameCore::Lua::IWorldBuilderCityManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d3fb70: jmp    1f78ed0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d3fb70";
}
// XP2 pending 0x2d40390
const char * GameCore::Lua::IWorldBuilderCityManager::GetTypeName() {
    /* XP2 assembly
    0x2d40390: lea    rax,[rip+0x247713]        # 2f87aaa <GameSummaryRepository_CurrentVersion+0x43a>
    0x2d40397: ret
    */
    throw "TODO: reconstruct 0x2d40390";
}
// XP2 pending 0x2d3ef70
int32 GameCore::Lua::IWorldBuilderCityManager::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2d3ef70: push   rbp
    0x2d3ef71: push   r14
    0x2d3ef73: push   rbx
    0x2d3ef74: sub    rsp,0x10
    0x2d3ef78: mov    rbx,rdi
    0x2d3ef7b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3ef80: xor    ebp,ebp
    0x2d3ef82: cmp    eax,0x3
    0x2d3ef85: jne    2d3efed
    0x2d3ef87: lea    r14,[rsp+0x8]
    0x2d3ef8c: mov    rdi,r14
    0x2d3ef8f: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2d3ef94: mov    esi,0x2
    0x2d3ef99: mov    rdi,rbx
    0x2d3ef9c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3efa1: mov    rdi,r14
    0x2d3efa4: mov    esi,eax
    0x2d3efa6: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2d3efab: mov    esi,0x3
    0x2d3efb0: mov    rdi,rbx
    0x2d3efb3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3efb8: mov    rdi,r14
    0x2d3efbb: mov    esi,eax
    0x2d3efbd: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2d3efc2: mov    rdi,r14
    0x2d3efc5: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3efca: test   al,al
    0x2d3efcc: je     2d3efed
    0x2d3efce: lea    rdi,[rsp+0x8]
    0x2d3efd3: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d3efd8: test   rax,rax
    0x2d3efdb: je     2d3efed
    0x2d3efdd: mov    rdi,rbx
    0x2d3efe0: mov    rsi,rax
    0x2d3efe3: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2d3efe8: mov    ebp,0x1
    0x2d3efed: mov    eax,ebp
    0x2d3efef: add    rsp,0x10
    0x2d3eff3: pop    rbx
    0x2d3eff4: pop    r14
    0x2d3eff6: pop    rbp
    0x2d3eff7: ret
    */
    throw "TODO: reconstruct 0x2d3ef70";
}
// XP2 pending 0x2d3f000
int32 GameCore::Lua::IWorldBuilderCityManager::lCreate(lua_State * L) {
    /* XP2 assembly
    0x2d3f000: push   rbp
    0x2d3f001: push   r15
    0x2d3f003: push   r14
    0x2d3f005: push   rbx
    0x2d3f006: sub    rsp,0x18
    0x2d3f00a: mov    rbx,rdi
    0x2d3f00d: mov    esi,0x1
    0x2d3f012: mov    edx,0x1
    0x2d3f017: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f01c: mov    rdi,rbx
    0x2d3f01f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f024: xor    r14d,r14d
    0x2d3f027: cmp    eax,0x3
    0x2d3f02a: jl     2d3f0c1
    0x2d3f030: mov    esi,0x2
    0x2d3f035: mov    rdi,rbx
    0x2d3f038: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3f03d: mov    r15d,eax
    0x2d3f040: lea    rbp,[rsp+0x10]
    0x2d3f045: mov    rdi,rbp
    0x2d3f048: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d3f04d: xor    r14d,r14d
    0x2d3f050: mov    edx,0x3
    0x2d3f055: xor    ecx,ecx
    0x2d3f057: xor    r8d,r8d
    0x2d3f05a: mov    rdi,rbx
    0x2d3f05d: mov    rsi,rbp
    0x2d3f060: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d3f065: test   al,al
    0x2d3f067: je     2d3f0c1
    0x2d3f069: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f06e: lea    rbp,[rsp+0x8]
    0x2d3f073: lea    rcx,[rsp+0x10]
    0x2d3f078: mov    rdi,rbp
    0x2d3f07b: mov    rsi,rax
    0x2d3f07e: mov    edx,r15d
    0x2d3f081: call   1f5a6d0 <GameCore::WorldBuilder::City::Manager::Create(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d3f086: mov    rdi,rbp
    0x2d3f089: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f08e: test   al,al
    0x2d3f090: je     2d3f0c1
    0x2d3f092: lea    rbp,[rsp+0x8]
    0x2d3f097: mov    rdi,rbp
    0x2d3f09a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d3f09f: mov    rdi,rbx
    0x2d3f0a2: mov    esi,eax
    0x2d3f0a4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3f0a9: mov    rdi,rbp
    0x2d3f0ac: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d3f0b1: mov    rdi,rbx
    0x2d3f0b4: mov    esi,eax
    0x2d3f0b6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3f0bb: mov    r14d,0x2
    0x2d3f0c1: mov    eax,r14d
    0x2d3f0c4: add    rsp,0x18
    0x2d3f0c8: pop    rbx
    0x2d3f0c9: pop    r14
    0x2d3f0cb: pop    r15
    0x2d3f0cd: pop    rbp
    0x2d3f0ce: ret
    */
    throw "TODO: reconstruct 0x2d3f000";
}
// XP2 pending 0x2d3f0d0
int32 GameCore::Lua::IWorldBuilderCityManager::lRemove(lua_State * L) {
    /* XP2 assembly
    0x2d3f0d0: push   r14
    0x2d3f0d2: push   rbx
    0x2d3f0d3: push   rax
    0x2d3f0d4: mov    rbx,rdi
    0x2d3f0d7: mov    esi,0x1
    0x2d3f0dc: mov    edx,0x1
    0x2d3f0e1: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f0e6: mov    rdi,rbx
    0x2d3f0e9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f0ee: cmp    eax,0x2
    0x2d3f0f1: jl     2d3f127
    0x2d3f0f3: mov    r14,rsp
    0x2d3f0f6: mov    edx,0x2
    0x2d3f0fb: xor    ecx,ecx
    0x2d3f0fd: xor    r8d,r8d
    0x2d3f100: mov    rdi,r14
    0x2d3f103: mov    rsi,rbx
    0x2d3f106: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f10b: mov    rdi,r14
    0x2d3f10e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f113: test   al,al
    0x2d3f115: je     2d3f127
    0x2d3f117: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f11c: mov    rsi,rsp
    0x2d3f11f: mov    rdi,rax
    0x2d3f122: call   1e62da0 <GameCore::WorldBuilder::City::Manager::Remove(GameCore::Player::CityID const&)@plt>
    0x2d3f127: xor    eax,eax
    0x2d3f129: add    rsp,0x8
    0x2d3f12d: pop    rbx
    0x2d3f12e: pop    r14
    0x2d3f130: ret
    */
    throw "TODO: reconstruct 0x2d3f0d0";
}
// XP2 pending 0x2d3f140
int32 GameCore::Lua::IWorldBuilderCityManager::lRemoveAt(lua_State * L) {
    /* XP2 assembly
    0x2d3f140: push   r15
    0x2d3f142: push   r14
    0x2d3f144: push   rbx
    0x2d3f145: sub    rsp,0x10
    0x2d3f149: mov    rbx,rdi
    0x2d3f14c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f151: cmp    eax,0x2
    0x2d3f154: jl     2d3f1ad
    0x2d3f156: mov    r14,rsp
    0x2d3f159: mov    rdi,r14
    0x2d3f15c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d3f161: mov    edx,0x2
    0x2d3f166: xor    ecx,ecx
    0x2d3f168: xor    r8d,r8d
    0x2d3f16b: mov    rdi,rbx
    0x2d3f16e: mov    rsi,r14
    0x2d3f171: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d3f176: test   al,al
    0x2d3f178: je     2d3f1ad
    0x2d3f17a: mov    rdi,rsp
    0x2d3f17d: call   1f66370 <GameCore::City::CManager::GetCityAt(GameCore::PlotCoord const&)@plt>
    0x2d3f182: mov    rbx,rax
    0x2d3f185: test   rbx,rbx
    0x2d3f188: je     2d3f1ad
    0x2d3f18a: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f18f: mov    r14,rax
    0x2d3f192: lea    r15,[rsp+0x8]
    0x2d3f197: mov    rdi,r15
    0x2d3f19a: mov    rsi,rbx
    0x2d3f19d: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d3f1a2: mov    rdi,r14
    0x2d3f1a5: mov    rsi,r15
    0x2d3f1a8: call   1e62da0 <GameCore::WorldBuilder::City::Manager::Remove(GameCore::Player::CityID const&)@plt>
    0x2d3f1ad: xor    eax,eax
    0x2d3f1af: add    rsp,0x10
    0x2d3f1b3: pop    rbx
    0x2d3f1b4: pop    r14
    0x2d3f1b6: pop    r15
    0x2d3f1b8: ret
    */
    throw "TODO: reconstruct 0x2d3f140";
}
// XP2 pending 0x2d3f1c0
int32 GameCore::Lua::IWorldBuilderCityManager::lRemoveAll(lua_State * L) {
    /* XP2 assembly
    0x2d3f1c0: push   rbx
    0x2d3f1c1: mov    rbx,rdi
    0x2d3f1c4: mov    esi,0x1
    0x2d3f1c9: mov    edx,0x1
    0x2d3f1ce: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f1d3: mov    rdi,rbx
    0x2d3f1d6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f1db: cmp    eax,0x2
    0x2d3f1de: jl     2d3f1fe
    0x2d3f1e0: mov    esi,0x2
    0x2d3f1e5: mov    rdi,rbx
    0x2d3f1e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3f1ed: mov    ebx,eax
    0x2d3f1ef: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f1f4: mov    rdi,rax
    0x2d3f1f7: mov    esi,ebx
    0x2d3f1f9: call   1fac1d0 <GameCore::WorldBuilder::City::Manager::RemoveAll(GameCore::PlayerTypes)@plt>
    0x2d3f1fe: xor    eax,eax
    0x2d3f200: pop    rbx
    0x2d3f201: ret
    */
    throw "TODO: reconstruct 0x2d3f1c0";
}
// XP2 pending 0x2d3f210
int32 GameCore::Lua::IWorldBuilderCityManager::lSetPlotOwner(lua_State * L) {
    /* XP2 assembly
    0x2d3f210: push   r14
    0x2d3f212: push   rbx
    0x2d3f213: sub    rsp,0x28
    0x2d3f217: mov    rbx,rdi
    0x2d3f21a: mov    esi,0x1
    0x2d3f21f: mov    edx,0x1
    0x2d3f224: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f229: lea    rsi,[rsp+0x20]
    0x2d3f22e: lea    rcx,[rsp+0xc]
    0x2d3f233: mov    edx,0x2
    0x2d3f238: mov    rdi,rbx
    0x2d3f23b: call   1e344d0 <GameCore::Lua::IMapPlot::EditPlotInstance(lua_State*, GameCore::Map::Plot::Instance**, int, int*)@plt>
    0x2d3f240: test   al,al
    0x2d3f242: je     2d3f2ba
    0x2d3f244: lea    rdi,[rsp+0x10]
    0x2d3f249: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d3f24e: mov    rdi,rbx
    0x2d3f251: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f256: mov    esi,DWORD PTR [rsp+0xc]
    0x2d3f25a: cmp    eax,esi
    0x2d3f25c: jl     2d3f290
    0x2d3f25e: mov    rdi,rbx
    0x2d3f261: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2d3f266: test   eax,eax
    0x2d3f268: jne    2d3f290
    0x2d3f26a: mov    edx,DWORD PTR [rsp+0xc]
    0x2d3f26e: lea    r14,[rsp+0x18]
    0x2d3f273: xor    ecx,ecx
    0x2d3f275: xor    r8d,r8d
    0x2d3f278: mov    rdi,r14
    0x2d3f27b: mov    rsi,rbx
    0x2d3f27e: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f283: lea    rdi,[rsp+0x10]
    0x2d3f288: mov    rsi,r14
    0x2d3f28b: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2d3f290: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f295: mov    rbx,rax
    0x2d3f298: mov    rsi,QWORD PTR [rsp+0x20]
    0x2d3f29d: lea    r14,[rsp+0x18]
    0x2d3f2a2: mov    rdi,r14
    0x2d3f2a5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d3f2aa: lea    rdx,[rsp+0x10]
    0x2d3f2af: mov    rdi,rbx
    0x2d3f2b2: mov    rsi,r14
    0x2d3f2b5: call   1f8c3e0 <GameCore::WorldBuilder::City::Manager::SetPlotOwner(GameCore::PlotCoord const&, GameCore::Player::CityID const&)@plt>
    0x2d3f2ba: xor    eax,eax
    0x2d3f2bc: add    rsp,0x28
    0x2d3f2c0: pop    rbx
    0x2d3f2c1: pop    r14
    0x2d3f2c3: ret
    */
    throw "TODO: reconstruct 0x2d3f210";
}
// XP2 pending 0x2d3f2d0
int32 GameCore::Lua::IWorldBuilderCityManager::lGetPlotOwner(lua_State * L) {
    /* XP2 assembly
    0x2d3f2d0: push   r14
    0x2d3f2d2: push   rbx
    0x2d3f2d3: sub    rsp,0x18
    0x2d3f2d7: mov    rbx,rdi
    0x2d3f2da: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d3f2df: mov    r14,rax
    0x2d3f2e2: lea    rdi,[rsp+0x8]
    0x2d3f2e7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d3f2ec: mov    rdi,rbx
    0x2d3f2ef: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f2f4: cmp    eax,0x2
    0x2d3f2f7: jl     2d3f3cf
    0x2d3f2fd: lea    rsi,[rsp+0x8]
    0x2d3f302: lea    r8,[rsp+0x10]
    0x2d3f307: mov    edx,0x2
    0x2d3f30c: xor    ecx,ecx
    0x2d3f30e: mov    rdi,rbx
    0x2d3f311: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d3f316: test   al,al
    0x2d3f318: je     2d3f3cf
    0x2d3f31e: lea    rsi,[rsp+0x8]
    0x2d3f323: mov    rdi,r14
    0x2d3f326: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d3f32b: test   al,al
    0x2d3f32d: je     2d3f3cf
    0x2d3f333: mov    rax,QWORD PTR [r14]
    0x2d3f336: lea    rsi,[rsp+0x8]
    0x2d3f33b: mov    rdi,r14
    0x2d3f33e: call   QWORD PTR [rax+0x78]
    0x2d3f341: mov    r14,rax
    0x2d3f344: test   r14,r14
    0x2d3f347: je     2d3f3cf
    0x2d3f34d: mov    rdi,r14
    0x2d3f350: call   1fb97b0 <GameCore::Map::Plot::Instance::IsOwned() const@plt>
    0x2d3f355: test   al,al
    0x2d3f357: je     2d3f3cf
    0x2d3f359: xor    esi,esi
    0x2d3f35b: mov    edx,0x2
    0x2d3f360: mov    rdi,rbx
    0x2d3f363: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d3f368: mov    rdi,r14
    0x2d3f36b: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d3f370: mov    rdi,rbx
    0x2d3f373: mov    esi,eax
    0x2d3f375: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3f37a: lea    rdx,[rip+0x1cdf0c]        # 2f0d28d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x43d>
    0x2d3f381: mov    esi,0xfffffffe
    0x2d3f386: mov    rdi,rbx
    0x2d3f389: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3f38e: mov    rax,QWORD PTR [r14]
    0x2d3f391: mov    rdi,r14
    0x2d3f394: call   QWORD PTR [rax+0x38]
    0x2d3f397: lea    r14,[rsp+0x10]
    0x2d3f39c: mov    rdi,r14
    0x2d3f39f: mov    rsi,rax
    0x2d3f3a2: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d3f3a7: mov    rdi,r14
    0x2d3f3aa: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d3f3af: mov    rdi,rbx
    0x2d3f3b2: mov    esi,eax
    0x2d3f3b4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3f3b9: lea    rdx,[rip+0x24a462]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x2d3f3c0: mov    esi,0xfffffffe
    0x2d3f3c5: mov    rdi,rbx
    0x2d3f3c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3f3cd: jmp    2d3f3d7
    0x2d3f3cf: mov    rdi,rbx
    0x2d3f3d2: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2d3f3d7: mov    eax,0x1
    0x2d3f3dc: add    rsp,0x18
    0x2d3f3e0: pop    rbx
    0x2d3f3e1: pop    r14
    0x2d3f3e3: ret
    */
    throw "TODO: reconstruct 0x2d3f2d0";
}
// XP2 pending 0x2d3f3f0
int32 GameCore::Lua::IWorldBuilderCityManager::lCreateBuilding(lua_State * L) {
    /* XP2 assembly
    0x2d3f3f0: push   rbp
    0x2d3f3f1: push   r14
    0x2d3f3f3: push   rbx
    0x2d3f3f4: sub    rsp,0x80
    0x2d3f3fb: mov    rbx,rdi
    0x2d3f3fe: mov    esi,0x1
    0x2d3f403: mov    edx,0x1
    0x2d3f408: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f40d: lea    rdi,[rsp+0x18]
    0x2d3f412: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d3f417: xor    ebp,ebp
    0x2d3f419: lea    r14,[rsp+0x10]
    0x2d3f41e: mov    edx,0x2
    0x2d3f423: mov    ecx,0x2
    0x2d3f428: xor    r8d,r8d
    0x2d3f42b: mov    rdi,r14
    0x2d3f42e: mov    rsi,rbx
    0x2d3f431: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f436: mov    rdi,r14
    0x2d3f439: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f43e: test   al,al
    0x2d3f440: je     2d3f4b3
    0x2d3f442: mov    esi,0x3
    0x2d3f447: mov    rdi,rbx
    0x2d3f44a: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f44f: mov    r14d,eax
    0x2d3f452: mov    esi,0x4
    0x2d3f457: mov    rdi,rbx
    0x2d3f45a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3f45f: mov    ebp,eax
    0x2d3f461: lea    rdi,[rsp+0x8]
    0x2d3f466: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d3f46b: mov    rdi,rbx
    0x2d3f46e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f473: cmp    eax,0x5
    0x2d3f476: jl     2d3f48f
    0x2d3f478: lea    rsi,[rsp+0x8]
    0x2d3f47d: mov    edx,0x5
    0x2d3f482: xor    ecx,ecx
    0x2d3f484: xor    r8d,r8d
    0x2d3f487: mov    rdi,rbx
    0x2d3f48a: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d3f48f: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f494: lea    rsi,[rsp+0x10]
    0x2d3f499: lea    r8,[rsp+0x8]
    0x2d3f49e: lea    r9,[rsp+0x18]
    0x2d3f4a3: mov    rdi,rax
    0x2d3f4a6: mov    edx,r14d
    0x2d3f4a9: mov    ecx,ebp
    0x2d3f4ab: call   1f40250 <GameCore::WorldBuilder::City::Manager::CreateBuilding(GameCore::Player::CityID const&, GameCore::BuildingTypes, unsigned int, GameCore::PlotCoord const&, GameCore::Requirements::Results*)@plt>
    0x2d3f4b0: movzx  ebp,al
    0x2d3f4b3: mov    rdi,rbx
    0x2d3f4b6: mov    esi,ebp
    0x2d3f4b8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3f4bd: lea    rsi,[rsp+0x18]
    0x2d3f4c2: mov    rdi,rbx
    0x2d3f4c5: call   1f7ccf0 <GameCore::Lua::IWorldBuilderCityManager::PushRequirementsResults(lua_State*, GameCore::Requirements::Results*)@plt>
    0x2d3f4ca: mov    eax,0x2
    0x2d3f4cf: add    rsp,0x80
    0x2d3f4d6: pop    rbx
    0x2d3f4d7: pop    r14
    0x2d3f4d9: pop    rbp
    0x2d3f4da: ret
    */
    throw "TODO: reconstruct 0x2d3f3f0";
}
// XP2 pending 0x2d3f4e0
int32 GameCore::Lua::IWorldBuilderCityManager::lRemoveBuilding(lua_State * L) {
    /* XP2 assembly
    0x2d3f4e0: push   rbp
    0x2d3f4e1: push   r15
    0x2d3f4e3: push   r14
    0x2d3f4e5: push   rbx
    0x2d3f4e6: push   rax
    0x2d3f4e7: mov    rbx,rdi
    0x2d3f4ea: mov    esi,0x1
    0x2d3f4ef: mov    edx,0x1
    0x2d3f4f4: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f4f9: xor    r14d,r14d
    0x2d3f4fc: mov    r15,rsp
    0x2d3f4ff: mov    edx,0x2
    0x2d3f504: mov    ecx,0x1
    0x2d3f509: xor    r8d,r8d
    0x2d3f50c: mov    rdi,r15
    0x2d3f50f: mov    rsi,rbx
    0x2d3f512: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f517: mov    rdi,r15
    0x2d3f51a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f51f: test   al,al
    0x2d3f521: je     2d3f548
    0x2d3f523: mov    esi,0x3
    0x2d3f528: mov    rdi,rbx
    0x2d3f52b: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f530: mov    ebp,eax
    0x2d3f532: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f537: mov    rsi,rsp
    0x2d3f53a: mov    rdi,rax
    0x2d3f53d: mov    edx,ebp
    0x2d3f53f: call   1f9f560 <GameCore::WorldBuilder::City::Manager::RemoveBuilding(GameCore::Player::CityID const&, GameCore::BuildingTypes)@plt>
    0x2d3f544: movzx  r14d,al
    0x2d3f548: mov    rdi,rbx
    0x2d3f54b: mov    esi,r14d
    0x2d3f54e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3f553: mov    eax,0x1
    0x2d3f558: add    rsp,0x8
    0x2d3f55c: pop    rbx
    0x2d3f55d: pop    r14
    0x2d3f55f: pop    r15
    0x2d3f561: pop    rbp
    0x2d3f562: ret
    */
    throw "TODO: reconstruct 0x2d3f4e0";
}
// XP2 pending 0x2d3f570
int32 GameCore::Lua::IWorldBuilderCityManager::lCreateDistrict(lua_State * L) {
    /* XP2 assembly
    0x2d3f570: push   rbp
    0x2d3f571: push   r14
    0x2d3f573: push   rbx
    0x2d3f574: sub    rsp,0x80
    0x2d3f57b: mov    rbx,rdi
    0x2d3f57e: mov    esi,0x1
    0x2d3f583: mov    edx,0x1
    0x2d3f588: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f58d: lea    rdi,[rsp+0x18]
    0x2d3f592: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d3f597: xor    ebp,ebp
    0x2d3f599: lea    r14,[rsp+0x10]
    0x2d3f59e: mov    edx,0x2
    0x2d3f5a3: mov    ecx,0x2
    0x2d3f5a8: xor    r8d,r8d
    0x2d3f5ab: mov    rdi,r14
    0x2d3f5ae: mov    rsi,rbx
    0x2d3f5b1: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f5b6: mov    rdi,r14
    0x2d3f5b9: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f5be: test   al,al
    0x2d3f5c0: je     2d3f633
    0x2d3f5c2: mov    esi,0x3
    0x2d3f5c7: mov    rdi,rbx
    0x2d3f5ca: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f5cf: mov    r14d,eax
    0x2d3f5d2: mov    esi,0x4
    0x2d3f5d7: mov    rdi,rbx
    0x2d3f5da: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3f5df: mov    ebp,eax
    0x2d3f5e1: lea    rdi,[rsp+0x8]
    0x2d3f5e6: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d3f5eb: mov    rdi,rbx
    0x2d3f5ee: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f5f3: cmp    eax,0x5
    0x2d3f5f6: jl     2d3f60f
    0x2d3f5f8: lea    rsi,[rsp+0x8]
    0x2d3f5fd: mov    edx,0x5
    0x2d3f602: xor    ecx,ecx
    0x2d3f604: xor    r8d,r8d
    0x2d3f607: mov    rdi,rbx
    0x2d3f60a: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d3f60f: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f614: lea    rsi,[rsp+0x10]
    0x2d3f619: lea    r8,[rsp+0x8]
    0x2d3f61e: lea    r9,[rsp+0x18]
    0x2d3f623: mov    rdi,rax
    0x2d3f626: mov    edx,r14d
    0x2d3f629: mov    ecx,ebp
    0x2d3f62b: call   1e43ef0 <GameCore::WorldBuilder::City::Manager::CreateDistrict(GameCore::Player::CityID const&, GameCore::DistrictTypes, unsigned int, GameCore::PlotCoord const&, GameCore::Requirements::Results*)@plt>
    0x2d3f630: movzx  ebp,al
    0x2d3f633: mov    rdi,rbx
    0x2d3f636: mov    esi,ebp
    0x2d3f638: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3f63d: lea    rsi,[rsp+0x18]
    0x2d3f642: mov    rdi,rbx
    0x2d3f645: call   1f7ccf0 <GameCore::Lua::IWorldBuilderCityManager::PushRequirementsResults(lua_State*, GameCore::Requirements::Results*)@plt>
    0x2d3f64a: mov    eax,0x2
    0x2d3f64f: add    rsp,0x80
    0x2d3f656: pop    rbx
    0x2d3f657: pop    r14
    0x2d3f659: pop    rbp
    0x2d3f65a: ret
    */
    throw "TODO: reconstruct 0x2d3f570";
}
// XP2 pending 0x2d3f660
int32 GameCore::Lua::IWorldBuilderCityManager::lRemoveDistrict(lua_State * L) {
    /* XP2 assembly
    0x2d3f660: push   rbp
    0x2d3f661: push   r14
    0x2d3f663: push   rbx
    0x2d3f664: sub    rsp,0x10
    0x2d3f668: mov    rbx,rdi
    0x2d3f66b: mov    esi,0x1
    0x2d3f670: mov    edx,0x1
    0x2d3f675: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f67a: mov    rdi,rbx
    0x2d3f67d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f682: cmp    eax,0x3
    0x2d3f685: jl     2d3f6cc
    0x2d3f687: mov    r14,rsp
    0x2d3f68a: mov    edx,0x2
    0x2d3f68f: mov    ecx,0x1
    0x2d3f694: xor    r8d,r8d
    0x2d3f697: mov    rdi,r14
    0x2d3f69a: mov    rsi,rbx
    0x2d3f69d: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f6a2: mov    rdi,r14
    0x2d3f6a5: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f6aa: test   al,al
    0x2d3f6ac: je     2d3f6ff
    0x2d3f6ae: mov    esi,0x3
    0x2d3f6b3: mov    rdi,rbx
    0x2d3f6b6: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f6bb: mov    ebp,eax
    0x2d3f6bd: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f6c2: mov    rsi,rsp
    0x2d3f6c5: mov    rdi,rax
    0x2d3f6c8: mov    edx,ebp
    0x2d3f6ca: jmp    2d3f6fa
    0x2d3f6cc: mov    rbp,rsp
    0x2d3f6cf: lea    rdx,[rsp+0xc]
    0x2d3f6d4: mov    rdi,rbp
    0x2d3f6d7: mov    rsi,rbx
    0x2d3f6da: call   2d40190 <GameCore::Lua::GetCityIDFromDistrict(lua_State*, int, GameCore::DistrictTypes*)>
    0x2d3f6df: mov    rdi,rbp
    0x2d3f6e2: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f6e7: test   al,al
    0x2d3f6e9: je     2d3f6ff
    0x2d3f6eb: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f6f0: mov    edx,DWORD PTR [rsp+0xc]
    0x2d3f6f4: mov    rsi,rsp
    0x2d3f6f7: mov    rdi,rax
    0x2d3f6fa: call   1f88580 <GameCore::WorldBuilder::City::Manager::RemoveDistrict(GameCore::Player::CityID const&, GameCore::DistrictTypes)@plt>
    0x2d3f6ff: xor    esi,esi
    0x2d3f701: mov    rdi,rbx
    0x2d3f704: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3f709: mov    eax,0x1
    0x2d3f70e: add    rsp,0x10
    0x2d3f712: pop    rbx
    0x2d3f713: pop    r14
    0x2d3f715: pop    rbp
    0x2d3f716: ret
    */
    throw "TODO: reconstruct 0x2d3f660";
}
// XP2 pending 0x2d3f720
int32 GameCore::Lua::IWorldBuilderCityManager::lGetCityValue(lua_State * L) {
    /* XP2 assembly
    0x2d3f720: push   rbp
    0x2d3f721: push   r15
    0x2d3f723: push   r14
    0x2d3f725: push   r12
    0x2d3f727: push   rbx
    0x2d3f728: sub    rsp,0x10
    0x2d3f72c: mov    rbx,rdi
    0x2d3f72f: xor    r14d,r14d
    0x2d3f732: lea    rbp,[rsp+0x8]
    0x2d3f737: mov    edx,0x2
    0x2d3f73c: mov    ecx,0x1
    0x2d3f741: xor    r8d,r8d
    0x2d3f744: mov    rdi,rbp
    0x2d3f747: mov    rsi,rbx
    0x2d3f74a: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f74f: mov    rdi,rbp
    0x2d3f752: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f757: test   al,al
    0x2d3f759: je     2d3f80b
    0x2d3f75f: mov    r14d,0x1
    0x2d3f765: mov    esi,0x1
    0x2d3f76a: mov    edx,0x1
    0x2d3f76f: mov    rdi,rbx
    0x2d3f772: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f777: mov    esi,0x3
    0x2d3f77c: mov    rdi,rbx
    0x2d3f77f: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f784: mov    ebp,eax
    0x2d3f786: mov    rdi,rbx
    0x2d3f789: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f78e: cmp    eax,0x4
    0x2d3f791: jl     2d3f7cd
    0x2d3f793: mov    esi,0x4
    0x2d3f798: mov    rdi,rbx
    0x2d3f79b: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d3f7a0: test   eax,eax
    0x2d3f7a2: je     2d3f7cd
    0x2d3f7a4: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f7a9: mov    r15,rax
    0x2d3f7ac: mov    esi,0x4
    0x2d3f7b1: mov    rdi,rbx
    0x2d3f7b4: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3f7b9: lea    rsi,[rsp+0x8]
    0x2d3f7be: mov    rdi,r15
    0x2d3f7c1: mov    edx,ebp
    0x2d3f7c3: mov    rcx,rax
    0x2d3f7c6: call   1f268c0 <GameCore::WorldBuilder::City::Manager::GetCityValue(GameCore::Player::CityID const&, unsigned int, char const*)@plt>
    0x2d3f7cb: jmp    2d3f7e1
    0x2d3f7cd: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f7d2: lea    rsi,[rsp+0x8]
    0x2d3f7d7: mov    rdi,rax
    0x2d3f7da: mov    edx,ebp
    0x2d3f7dc: call   1ec5770 <GameCore::WorldBuilder::City::Manager::GetCityValue(GameCore::Player::CityID const&, unsigned int)@plt>
    0x2d3f7e1: mov    r15,rax
    0x2d3f7e4: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d3f7e9: mov    rbp,rax
    0x2d3f7ec: mov    rax,QWORD PTR [rbp+0x0]
    0x2d3f7f0: mov    r12,QWORD PTR [rax+0xa0]
    0x2d3f7f7: mov    rdi,r15
    0x2d3f7fa: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d3f7ff: mov    rdi,rbp
    0x2d3f802: mov    rsi,rbx
    0x2d3f805: mov    rdx,rax
    0x2d3f808: call   r12
    0x2d3f80b: mov    eax,r14d
    0x2d3f80e: add    rsp,0x10
    0x2d3f812: pop    rbx
    0x2d3f813: pop    r12
    0x2d3f815: pop    r14
    0x2d3f817: pop    r15
    0x2d3f819: pop    rbp
    0x2d3f81a: ret
    */
    throw "TODO: reconstruct 0x2d3f720";
}
// XP2 pending 0x2d3f820
int32 GameCore::Lua::IWorldBuilderCityManager::lSetCityValue(lua_State * L) {
    /* XP2 assembly
    0x2d3f820: push   rbp
    0x2d3f821: push   rbx
    0x2d3f822: sub    rsp,0x48
    0x2d3f826: mov    rbx,rdi
    0x2d3f829: mov    esi,0x1
    0x2d3f82e: mov    edx,0x1
    0x2d3f833: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f838: mov    rbp,rsp
    0x2d3f83b: mov    edx,0x2
    0x2d3f840: mov    ecx,0x1
    0x2d3f845: xor    r8d,r8d
    0x2d3f848: mov    rdi,rbp
    0x2d3f84b: mov    rsi,rbx
    0x2d3f84e: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2d3f853: mov    rdi,rbp
    0x2d3f856: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f85b: test   al,al
    0x2d3f85d: je     2d3f8fc
    0x2d3f863: mov    esi,0x3
    0x2d3f868: mov    rdi,rbx
    0x2d3f86b: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f870: mov    ebp,eax
    0x2d3f872: lea    rdi,[rsp+0x20]
    0x2d3f877: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d3f87c: mov    esi,0x4
    0x2d3f881: mov    rdi,rbx
    0x2d3f884: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d3f889: test   eax,eax
    0x2d3f88b: je     2d3f8c1
    0x2d3f88d: mov    esi,0x4
    0x2d3f892: mov    rdi,rbx
    0x2d3f895: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3f89a: lea    rdi,[rsp+0x8]
    0x2d3f89f: mov    esi,eax
    0x2d3f8a1: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2d3f8a6: lea    rdi,[rsp+0x20]
    0x2d3f8ab: lea    rsi,[rsp+0x8]
    0x2d3f8b0: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d3f8b5: lea    rdi,[rsp+0x8]
    0x2d3f8ba: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d3f8bf: jmp    2d3f8db
    0x2d3f8c1: mov    esi,0x4
    0x2d3f8c6: mov    rdi,rbx
    0x2d3f8c9: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3f8ce: lea    rdi,[rsp+0x20]
    0x2d3f8d3: mov    rsi,rax
    0x2d3f8d6: call   1fa4a80 <GameCore::WorldBuilder::ValueEntry::SetValue(char const*)@plt>
    0x2d3f8db: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f8e0: mov    rsi,rsp
    0x2d3f8e3: lea    rcx,[rsp+0x20]
    0x2d3f8e8: mov    rdi,rax
    0x2d3f8eb: mov    edx,ebp
    0x2d3f8ed: call   1f37c50 <GameCore::WorldBuilder::City::Manager::SetCityValue(GameCore::Player::CityID const&, unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d3f8f2: lea    rdi,[rsp+0x20]
    0x2d3f8f7: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d3f8fc: xor    eax,eax
    0x2d3f8fe: add    rsp,0x48
    0x2d3f902: pop    rbx
    0x2d3f903: pop    rbp
    0x2d3f904: ret
    0x2d3f905: mov    rbx,rax
    0x2d3f908: lea    rdi,[rsp+0x8]
    0x2d3f90d: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d3f912: jmp    2d3f919
    0x2d3f914: jmp    2d3f916
    0x2d3f916: mov    rbx,rax
    0x2d3f919: lea    rdi,[rsp+0x20]
    0x2d3f91e: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d3f923: mov    rdi,rbx
    0x2d3f926: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3f820";
}
// XP2 pending 0x2d3f930
int32 GameCore::Lua::IWorldBuilderCityManager::lGetDistrictValue(lua_State * L) {
    /* XP2 assembly
    0x2d3f930: push   rbp
    0x2d3f931: push   r15
    0x2d3f933: push   r14
    0x2d3f935: push   rbx
    0x2d3f936: push   rax
    0x2d3f937: mov    r14,rdi
    0x2d3f93a: mov    esi,0x1
    0x2d3f93f: mov    edx,0x1
    0x2d3f944: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3f949: xor    ebp,ebp
    0x2d3f94b: mov    rbx,rsp
    0x2d3f94e: mov    edx,0x2
    0x2d3f953: mov    ecx,0x1
    0x2d3f958: xor    r8d,r8d
    0x2d3f95b: mov    rdi,rbx
    0x2d3f95e: mov    rsi,r14
    0x2d3f961: call   1f471d0 <GameCore::Lua::Utility::GetDistrictID(lua_State*, int, int, int*)@plt>
    0x2d3f966: mov    rdi,rbx
    0x2d3f969: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3f96e: test   al,al
    0x2d3f970: je     2d3fa0b
    0x2d3f976: mov    esi,0x3
    0x2d3f97b: mov    rdi,r14
    0x2d3f97e: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3f983: mov    ebp,eax
    0x2d3f985: mov    rdi,r14
    0x2d3f988: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3f98d: cmp    eax,0x4
    0x2d3f990: jl     2d3f9ca
    0x2d3f992: mov    esi,0x4
    0x2d3f997: mov    rdi,r14
    0x2d3f99a: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d3f99f: test   eax,eax
    0x2d3f9a1: je     2d3f9ca
    0x2d3f9a3: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f9a8: mov    rbx,rax
    0x2d3f9ab: mov    esi,0x4
    0x2d3f9b0: mov    rdi,r14
    0x2d3f9b3: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3f9b8: mov    rsi,rsp
    0x2d3f9bb: mov    rdi,rbx
    0x2d3f9be: mov    edx,ebp
    0x2d3f9c0: mov    rcx,rax
    0x2d3f9c3: call   1e43c90 <GameCore::WorldBuilder::City::Manager::GetDistrictValue(GameCore::Player::DistrictID const&, unsigned int, char const*)@plt>
    0x2d3f9c8: jmp    2d3f9dc
    0x2d3f9ca: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3f9cf: mov    rsi,rsp
    0x2d3f9d2: mov    rdi,rax
    0x2d3f9d5: mov    edx,ebp
    0x2d3f9d7: call   1e02f50 <GameCore::WorldBuilder::City::Manager::GetDistrictValue(GameCore::Player::DistrictID const&, unsigned int)@plt>
    0x2d3f9dc: mov    rbx,rax
    0x2d3f9df: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d3f9e4: mov    rbp,rax
    0x2d3f9e7: mov    rax,QWORD PTR [rbp+0x0]
    0x2d3f9eb: mov    r15,QWORD PTR [rax+0xa0]
    0x2d3f9f2: mov    rdi,rbx
    0x2d3f9f5: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d3f9fa: mov    rdi,rbp
    0x2d3f9fd: mov    rsi,r14
    0x2d3fa00: mov    rdx,rax
    0x2d3fa03: call   r15
    0x2d3fa06: mov    ebp,0x1
    0x2d3fa0b: mov    eax,ebp
    0x2d3fa0d: add    rsp,0x8
    0x2d3fa11: pop    rbx
    0x2d3fa12: pop    r14
    0x2d3fa14: pop    r15
    0x2d3fa16: pop    rbp
    0x2d3fa17: ret
    */
    throw "TODO: reconstruct 0x2d3f930";
}
// XP2 pending 0x2d3fa20
int32 GameCore::Lua::IWorldBuilderCityManager::lSetDistrictValue(lua_State * L) {
    /* XP2 assembly
    0x2d3fa20: push   rbp
    0x2d3fa21: push   rbx
    0x2d3fa22: sub    rsp,0x48
    0x2d3fa26: mov    rbx,rdi
    0x2d3fa29: mov    esi,0x1
    0x2d3fa2e: mov    edx,0x1
    0x2d3fa33: call   1fa9260 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d3fa38: lea    rbp,[rsp+0x18]
    0x2d3fa3d: mov    edx,0x2
    0x2d3fa42: mov    ecx,0x1
    0x2d3fa47: xor    r8d,r8d
    0x2d3fa4a: mov    rdi,rbp
    0x2d3fa4d: mov    rsi,rbx
    0x2d3fa50: call   1f471d0 <GameCore::Lua::Utility::GetDistrictID(lua_State*, int, int, int*)@plt>
    0x2d3fa55: mov    rdi,rbp
    0x2d3fa58: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d3fa5d: test   al,al
    0x2d3fa5f: je     2d3fb16
    0x2d3fa65: mov    esi,0x3
    0x2d3fa6a: mov    rdi,rbx
    0x2d3fa6d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3fa72: mov    ebp,eax
    0x2d3fa74: lea    rdi,[rsp+0x20]
    0x2d3fa79: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d3fa7e: mov    esi,0x4
    0x2d3fa83: mov    rdi,rbx
    0x2d3fa86: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2d3fa8b: test   eax,eax
    0x2d3fa8d: je     2d3fab6
    0x2d3fa8f: mov    esi,0x4
    0x2d3fa94: mov    rdi,rbx
    0x2d3fa97: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d3fa9c: movzx  esi,al
    0x2d3fa9f: mov    rdi,rsp
    0x2d3faa2: call   1e20140 <Data::TypedVariant::TypedVariant(bool)@plt>
    0x2d3faa7: lea    rdi,[rsp+0x20]
    0x2d3faac: mov    rsi,rsp
    0x2d3faaf: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d3fab4: jmp    2d3faeb
    0x2d3fab6: mov    esi,0x4
    0x2d3fabb: mov    rdi,rbx
    0x2d3fabe: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d3fac3: test   eax,eax
    0x2d3fac5: je     2d3fb1f
    0x2d3fac7: mov    esi,0x4
    0x2d3facc: mov    rdi,rbx
    0x2d3facf: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3fad4: mov    rdi,rsp
    0x2d3fad7: mov    esi,eax
    0x2d3fad9: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2d3fade: lea    rdi,[rsp+0x20]
    0x2d3fae3: mov    rsi,rsp
    0x2d3fae6: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d3faeb: mov    rdi,rsp
    0x2d3faee: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d3faf3: call   1e7e7c0 <GameCore::WorldBuilder::City::Manager::GetInstance()@plt>
    0x2d3faf8: lea    rsi,[rsp+0x18]
    0x2d3fafd: lea    rcx,[rsp+0x20]
    0x2d3fb02: mov    rdi,rax
    0x2d3fb05: mov    edx,ebp
    0x2d3fb07: call   1e30600 <GameCore::WorldBuilder::City::Manager::SetDistrictValue(GameCore::Player::DistrictID const&, unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d3fb0c: lea    rdi,[rsp+0x20]
    0x2d3fb11: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d3fb16: xor    eax,eax
    0x2d3fb18: add    rsp,0x48
    0x2d3fb1c: pop    rbx
    0x2d3fb1d: pop    rbp
    0x2d3fb1e: ret
    0x2d3fb1f: mov    esi,0x4
    0x2d3fb24: mov    rdi,rbx
    0x2d3fb27: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3fb2c: lea    rdi,[rsp+0x20]
    0x2d3fb31: mov    rsi,rax
    0x2d3fb34: call   1fa4a80 <GameCore::WorldBuilder::ValueEntry::SetValue(char const*)@plt>
    0x2d3fb39: jmp    2d3faf3
    0x2d3fb3b: jmp    2d3fb3f
    0x2d3fb3d: jmp    2d3fb4e
    0x2d3fb3f: mov    rbx,rax
    0x2d3fb42: mov    rdi,rsp
    0x2d3fb45: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d3fb4a: jmp    2d3fb51
    0x2d3fb4c: jmp    2d3fb4e
    0x2d3fb4e: mov    rbx,rax
    0x2d3fb51: lea    rdi,[rsp+0x20]
    0x2d3fb56: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d3fb5b: mov    rdi,rbx
    0x2d3fb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d3fa20";
}
// XP2 pending 0x2d3fb80
void GameCore::Lua::IWorldBuilderCityManager::PushRequirementsResults(lua_State * L, GameCore::Requirements::Results * pResults) {
    /* XP2 assembly
    0x2d3fb80: push   r14
    0x2d3fb82: push   rbx
    0x2d3fb83: push   rax
    0x2d3fb84: mov    r14,rsi
    0x2d3fb87: mov    rbx,rdi
    0x2d3fb8a: xor    esi,esi
    0x2d3fb8c: xor    edx,edx
    0x2d3fb8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d3fb93: movzx  esi,BYTE PTR [r14]
    0x2d3fb97: mov    rdi,rbx
    0x2d3fb9a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fb9f: lea    rdx,[rip+0x247b87]        # 2f8772d <GameSummaryRepository_CurrentVersion+0xbd>
    0x2d3fba6: mov    esi,0xfffffffe
    0x2d3fbab: mov    rdi,rbx
    0x2d3fbae: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fbb3: movzx  esi,BYTE PTR [r14+0x1]
    0x2d3fbb8: mov    rdi,rbx
    0x2d3fbbb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fbc0: lea    rdx,[rip+0x247b78]        # 2f8773f <GameSummaryRepository_CurrentVersion+0xcf>
    0x2d3fbc7: mov    esi,0xfffffffe
    0x2d3fbcc: mov    rdi,rbx
    0x2d3fbcf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fbd4: movzx  esi,BYTE PTR [r14+0x2]
    0x2d3fbd9: mov    rdi,rbx
    0x2d3fbdc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fbe1: lea    rdx,[rip+0x247b63]        # 2f8774b <GameSummaryRepository_CurrentVersion+0xdb>
    0x2d3fbe8: mov    esi,0xfffffffe
    0x2d3fbed: mov    rdi,rbx
    0x2d3fbf0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fbf5: mov    esi,DWORD PTR [r14+0x4]
    0x2d3fbf9: mov    rdi,rbx
    0x2d3fbfc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fc01: lea    rdx,[rip+0x247b4f]        # 2f87757 <GameSummaryRepository_CurrentVersion+0xe7>
    0x2d3fc08: mov    esi,0xfffffffe
    0x2d3fc0d: mov    rdi,rbx
    0x2d3fc10: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fc15: mov    esi,DWORD PTR [r14+0x10]
    0x2d3fc19: mov    rdi,rbx
    0x2d3fc1c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fc21: lea    rdx,[rip+0x247b3e]        # 2f87766 <GameSummaryRepository_CurrentVersion+0xf6>
    0x2d3fc28: mov    esi,0xfffffffe
    0x2d3fc2d: mov    rdi,rbx
    0x2d3fc30: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fc35: mov    esi,DWORD PTR [r14+0x14]
    0x2d3fc39: mov    rdi,rbx
    0x2d3fc3c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fc41: lea    rdx,[rip+0x247b34]        # 2f8777c <GameSummaryRepository_CurrentVersion+0x10c>
    0x2d3fc48: mov    esi,0xfffffffe
    0x2d3fc4d: mov    rdi,rbx
    0x2d3fc50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fc55: mov    esi,DWORD PTR [r14+0x18]
    0x2d3fc59: mov    rdi,rbx
    0x2d3fc5c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fc61: lea    rdx,[rip+0x247b20]        # 2f87788 <GameSummaryRepository_CurrentVersion+0x118>
    0x2d3fc68: mov    esi,0xfffffffe
    0x2d3fc6d: mov    rdi,rbx
    0x2d3fc70: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fc75: mov    esi,DWORD PTR [r14+0x1c]
    0x2d3fc79: mov    rdi,rbx
    0x2d3fc7c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fc81: lea    rdx,[rip+0x247b0f]        # 2f87797 <GameSummaryRepository_CurrentVersion+0x127>
    0x2d3fc88: mov    esi,0xfffffffe
    0x2d3fc8d: mov    rdi,rbx
    0x2d3fc90: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fc95: mov    esi,DWORD PTR [r14+0x20]
    0x2d3fc99: mov    rdi,rbx
    0x2d3fc9c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fca1: lea    rdx,[rip+0x247b06]        # 2f877ae <GameSummaryRepository_CurrentVersion+0x13e>
    0x2d3fca8: mov    esi,0xfffffffe
    0x2d3fcad: mov    rdi,rbx
    0x2d3fcb0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fcb5: mov    esi,DWORD PTR [r14+0x24]
    0x2d3fcb9: mov    rdi,rbx
    0x2d3fcbc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3fcc1: lea    rdx,[rip+0x247af7]        # 2f877bf <GameSummaryRepository_CurrentVersion+0x14f>
    0x2d3fcc8: mov    esi,0xfffffffe
    0x2d3fccd: mov    rdi,rbx
    0x2d3fcd0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fcd5: movzx  esi,BYTE PTR [r14+0x28]
    0x2d3fcda: mov    rdi,rbx
    0x2d3fcdd: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fce2: lea    rdx,[rip+0x247ae1]        # 2f877ca <GameSummaryRepository_CurrentVersion+0x15a>
    0x2d3fce9: mov    esi,0xfffffffe
    0x2d3fcee: mov    rdi,rbx
    0x2d3fcf1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fcf6: movzx  esi,BYTE PTR [r14+0x29]
    0x2d3fcfb: mov    rdi,rbx
    0x2d3fcfe: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fd03: lea    rdx,[rip+0x1ca1d9]        # 2f09ee3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1d3>
    0x2d3fd0a: mov    esi,0xfffffffe
    0x2d3fd0f: mov    rdi,rbx
    0x2d3fd12: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fd17: movzx  esi,BYTE PTR [r14+0x2a]
    0x2d3fd1c: mov    rdi,rbx
    0x2d3fd1f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fd24: lea    rdx,[rip+0x247aad]        # 2f877d8 <GameSummaryRepository_CurrentVersion+0x168>
    0x2d3fd2b: mov    esi,0xfffffffe
    0x2d3fd30: mov    rdi,rbx
    0x2d3fd33: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fd38: movzx  esi,BYTE PTR [r14+0x2b]
    0x2d3fd3d: mov    rdi,rbx
    0x2d3fd40: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fd45: lea    rdx,[rip+0x247a9f]        # 2f877eb <GameSummaryRepository_CurrentVersion+0x17b>
    0x2d3fd4c: mov    esi,0xfffffffe
    0x2d3fd51: mov    rdi,rbx
    0x2d3fd54: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fd59: movzx  esi,BYTE PTR [r14+0x2c]
    0x2d3fd5e: mov    rdi,rbx
    0x2d3fd61: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fd66: lea    rdx,[rip+0x247a95]        # 2f87802 <GameSummaryRepository_CurrentVersion+0x192>
    0x2d3fd6d: mov    esi,0xfffffffe
    0x2d3fd72: mov    rdi,rbx
    0x2d3fd75: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fd7a: movzx  esi,BYTE PTR [r14+0x2d]
    0x2d3fd7f: mov    rdi,rbx
    0x2d3fd82: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fd87: lea    rdx,[rip+0x247a87]        # 2f87815 <GameSummaryRepository_CurrentVersion+0x1a5>
    0x2d3fd8e: mov    esi,0xfffffffe
    0x2d3fd93: mov    rdi,rbx
    0x2d3fd96: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fd9b: movzx  esi,BYTE PTR [r14+0x2e]
    0x2d3fda0: mov    rdi,rbx
    0x2d3fda3: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fda8: lea    rdx,[rip+0x247a7e]        # 2f8782d <GameSummaryRepository_CurrentVersion+0x1bd>
    0x2d3fdaf: mov    esi,0xfffffffe
    0x2d3fdb4: mov    rdi,rbx
    0x2d3fdb7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fdbc: movzx  esi,BYTE PTR [r14+0x2f]
    0x2d3fdc1: mov    rdi,rbx
    0x2d3fdc4: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fdc9: lea    rdx,[rip+0x247a72]        # 2f87842 <GameSummaryRepository_CurrentVersion+0x1d2>
    0x2d3fdd0: mov    esi,0xfffffffe
    0x2d3fdd5: mov    rdi,rbx
    0x2d3fdd8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fddd: lea    rdi,[r14+0x30]
    0x2d3fde1: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2d3fde6: cvtss2sd xmm0,xmm0
    0x2d3fdea: mov    rdi,rbx
    0x2d3fded: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2d3fdf2: lea    rdx,[rip+0x247a58]        # 2f87851 <GameSummaryRepository_CurrentVersion+0x1e1>
    0x2d3fdf9: mov    esi,0xfffffffe
    0x2d3fdfe: mov    rdi,rbx
    0x2d3fe01: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fe06: movzx  esi,BYTE PTR [r14+0x34]
    0x2d3fe0b: mov    rdi,rbx
    0x2d3fe0e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fe13: lea    rdx,[rip+0x247a42]        # 2f8785c <GameSummaryRepository_CurrentVersion+0x1ec>
    0x2d3fe1a: mov    esi,0xfffffffe
    0x2d3fe1f: mov    rdi,rbx
    0x2d3fe22: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fe27: movzx  esi,BYTE PTR [r14+0x36]
    0x2d3fe2c: mov    rdi,rbx
    0x2d3fe2f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fe34: lea    rdx,[rip+0x247a2e]        # 2f87869 <GameSummaryRepository_CurrentVersion+0x1f9>
    0x2d3fe3b: mov    esi,0xfffffffe
    0x2d3fe40: mov    rdi,rbx
    0x2d3fe43: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fe48: movzx  esi,BYTE PTR [r14+0x61]
    0x2d3fe4d: mov    rdi,rbx
    0x2d3fe50: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fe55: lea    rdx,[rip+0x247a1e]        # 2f8787a <GameSummaryRepository_CurrentVersion+0x20a>
    0x2d3fe5c: mov    esi,0xfffffffe
    0x2d3fe61: mov    rdi,rbx
    0x2d3fe64: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fe69: movzx  esi,BYTE PTR [r14+0x63]
    0x2d3fe6e: mov    rdi,rbx
    0x2d3fe71: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fe76: lea    rdx,[rip+0x247a11]        # 2f8788e <GameSummaryRepository_CurrentVersion+0x21e>
    0x2d3fe7d: mov    esi,0xfffffffe
    0x2d3fe82: mov    rdi,rbx
    0x2d3fe85: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fe8a: movzx  esi,BYTE PTR [r14+0x62]
    0x2d3fe8f: mov    rdi,rbx
    0x2d3fe92: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fe97: lea    rdx,[rip+0x247a09]        # 2f878a7 <GameSummaryRepository_CurrentVersion+0x237>
    0x2d3fe9e: mov    esi,0xfffffffe
    0x2d3fea3: mov    rdi,rbx
    0x2d3fea6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3feab: movzx  esi,BYTE PTR [r14+0x64]
    0x2d3feb0: mov    rdi,rbx
    0x2d3feb3: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3feb8: lea    rdx,[rip+0x247a00]        # 2f878bf <GameSummaryRepository_CurrentVersion+0x24f>
    0x2d3febf: mov    esi,0xfffffffe
    0x2d3fec4: mov    rdi,rbx
    0x2d3fec7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fecc: movzx  esi,BYTE PTR [r14+0x37]
    0x2d3fed1: mov    rdi,rbx
    0x2d3fed4: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fed9: lea    rdx,[rip+0x2479f6]        # 2f878d6 <GameSummaryRepository_CurrentVersion+0x266>
    0x2d3fee0: mov    esi,0xfffffffe
    0x2d3fee5: mov    rdi,rbx
    0x2d3fee8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3feed: movzx  esi,BYTE PTR [r14+0x38]
    0x2d3fef2: mov    rdi,rbx
    0x2d3fef5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3fefa: lea    rdx,[rip+0x2479ec]        # 2f878ed <GameSummaryRepository_CurrentVersion+0x27d>
    0x2d3ff01: mov    esi,0xfffffffe
    0x2d3ff06: mov    rdi,rbx
    0x2d3ff09: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ff0e: movzx  esi,BYTE PTR [r14+0x39]
    0x2d3ff13: mov    rdi,rbx
    0x2d3ff16: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3ff1b: lea    rdx,[rip+0x2479de]        # 2f87900 <GameSummaryRepository_CurrentVersion+0x290>
    0x2d3ff22: mov    esi,0xfffffffe
    0x2d3ff27: mov    rdi,rbx
    0x2d3ff2a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ff2f: movzx  esi,BYTE PTR [r14+0x3a]
    0x2d3ff34: mov    rdi,rbx
    0x2d3ff37: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3ff3c: lea    rdx,[rip+0x2479d1]        # 2f87914 <GameSummaryRepository_CurrentVersion+0x2a4>
    0x2d3ff43: mov    esi,0xfffffffe
    0x2d3ff48: mov    rdi,rbx
    0x2d3ff4b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ff50: mov    esi,DWORD PTR [r14+0x3c]
    0x2d3ff54: mov    rdi,rbx
    0x2d3ff57: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3ff5c: lea    rdx,[rip+0x2479c3]        # 2f87926 <GameSummaryRepository_CurrentVersion+0x2b6>
    0x2d3ff63: mov    esi,0xfffffffe
    0x2d3ff68: mov    rdi,rbx
    0x2d3ff6b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ff70: movzx  esi,BYTE PTR [r14+0x40]
    0x2d3ff75: mov    rdi,rbx
    0x2d3ff78: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3ff7d: lea    rdx,[rip+0x2479b3]        # 2f87937 <GameSummaryRepository_CurrentVersion+0x2c7>
    0x2d3ff84: mov    esi,0xfffffffe
    0x2d3ff89: mov    rdi,rbx
    0x2d3ff8c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ff91: mov    esi,DWORD PTR [r14+0x44]
    0x2d3ff95: mov    rdi,rbx
    0x2d3ff98: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d3ff9d: lea    rdx,[rip+0x2479aa]        # 2f8794e <GameSummaryRepository_CurrentVersion+0x2de>
    0x2d3ffa4: mov    esi,0xfffffffe
    0x2d3ffa9: mov    rdi,rbx
    0x2d3ffac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ffb1: movzx  esi,BYTE PTR [r14+0x48]
    0x2d3ffb6: mov    rdi,rbx
    0x2d3ffb9: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3ffbe: lea    rdx,[rip+0x2479a4]        # 2f87969 <GameSummaryRepository_CurrentVersion+0x2f9>
    0x2d3ffc5: mov    esi,0xfffffffe
    0x2d3ffca: mov    rdi,rbx
    0x2d3ffcd: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3ffd2: movzx  esi,BYTE PTR [r14+0x49]
    0x2d3ffd7: mov    rdi,rbx
    0x2d3ffda: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3ffdf: lea    rdx,[rip+0x2479a3]        # 2f87989 <GameSummaryRepository_CurrentVersion+0x319>
    0x2d3ffe6: mov    esi,0xfffffffe
    0x2d3ffeb: mov    rdi,rbx
    0x2d3ffee: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3fff3: movzx  esi,BYTE PTR [r14+0x4a]
    0x2d3fff8: mov    rdi,rbx
    0x2d3fffb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40000: lea    rdx,[rip+0x247998]        # 2f8799f <GameSummaryRepository_CurrentVersion+0x32f>
    0x2d40007: mov    esi,0xfffffffe
    0x2d4000c: mov    rdi,rbx
    0x2d4000f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40014: mov    esi,DWORD PTR [r14+0x4c]
    0x2d40018: mov    rdi,rbx
    0x2d4001b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d40020: lea    rdx,[rip+0x247997]        # 2f879be <GameSummaryRepository_CurrentVersion+0x34e>
    0x2d40027: mov    esi,0xfffffffe
    0x2d4002c: mov    rdi,rbx
    0x2d4002f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40034: mov    esi,DWORD PTR [r14+0x50]
    0x2d40038: mov    rdi,rbx
    0x2d4003b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d40040: lea    rdx,[rip+0x247994]        # 2f879db <GameSummaryRepository_CurrentVersion+0x36b>
    0x2d40047: mov    esi,0xfffffffe
    0x2d4004c: mov    rdi,rbx
    0x2d4004f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40054: movzx  esi,BYTE PTR [r14+0x54]
    0x2d40059: mov    rdi,rbx
    0x2d4005c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40061: lea    rdx,[rip+0x247990]        # 2f879f8 <GameSummaryRepository_CurrentVersion+0x388>
    0x2d40068: mov    esi,0xfffffffe
    0x2d4006d: mov    rdi,rbx
    0x2d40070: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40075: movzx  esi,BYTE PTR [r14+0x65]
    0x2d4007a: mov    rdi,rbx
    0x2d4007d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40082: lea    rdx,[rip+0x247985]        # 2f87a0e <GameSummaryRepository_CurrentVersion+0x39e>
    0x2d40089: mov    esi,0xfffffffe
    0x2d4008e: mov    rdi,rbx
    0x2d40091: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40096: mov    esi,DWORD PTR [r14+0x8]
    0x2d4009a: mov    rdi,rbx
    0x2d4009d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d400a2: lea    rdx,[rip+0x247980]        # 2f87a29 <GameSummaryRepository_CurrentVersion+0x3b9>
    0x2d400a9: mov    esi,0xfffffffe
    0x2d400ae: mov    rdi,rbx
    0x2d400b1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d400b6: mov    esi,DWORD PTR [r14+0xc]
    0x2d400ba: mov    rdi,rbx
    0x2d400bd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d400c2: lea    rdx,[rip+0x247978]        # 2f87a41 <GameSummaryRepository_CurrentVersion+0x3d1>
    0x2d400c9: mov    esi,0xfffffffe
    0x2d400ce: mov    rdi,rbx
    0x2d400d1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d400d6: movzx  esi,BYTE PTR [r14+0x35]
    0x2d400db: mov    rdi,rbx
    0x2d400de: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d400e3: lea    rdx,[rip+0x24796e]        # 2f87a58 <GameSummaryRepository_CurrentVersion+0x3e8>
    0x2d400ea: mov    esi,0xfffffffe
    0x2d400ef: mov    rdi,rbx
    0x2d400f2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d400f7: movzx  esi,BYTE PTR [r14+0x55]
    0x2d400fc: mov    rdi,rbx
    0x2d400ff: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40104: lea    rdx,[rip+0x247965]        # 2f87a70 <GameSummaryRepository_CurrentVersion+0x400>
    0x2d4010b: mov    esi,0xfffffffe
    0x2d40110: mov    rdi,rbx
    0x2d40113: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40118: movzx  esi,BYTE PTR [r14+0x56]
    0x2d4011d: mov    rdi,rbx
    0x2d40120: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40125: lea    rdx,[rip+0x247953]        # 2f87a7f <GameSummaryRepository_CurrentVersion+0x40f>
    0x2d4012c: mov    esi,0xfffffffe
    0x2d40131: mov    rdi,rbx
    0x2d40134: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d40139: movzx  esi,BYTE PTR [r14+0x57]
    0x2d4013e: mov    rdi,rbx
    0x2d40141: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40146: lea    rdx,[rip+0x247940]        # 2f87a8d <GameSummaryRepository_CurrentVersion+0x41d>
    0x2d4014d: mov    esi,0xfffffffe
    0x2d40152: mov    rdi,rbx
    0x2d40155: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4015a: movzx  esi,BYTE PTR [r14+0x58]
    0x2d4015f: mov    rdi,rbx
    0x2d40162: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40167: lea    rdx,[rip+0x24792e]        # 2f87a9c <GameSummaryRepository_CurrentVersion+0x42c>
    0x2d4016e: mov    esi,0xfffffffe
    0x2d40173: mov    rdi,rbx
    0x2d40176: add    rsp,0x8
    0x2d4017a: pop    rbx
    0x2d4017b: pop    r14
    0x2d4017d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d3fb80";
}
#endif // XP2 scaffold
