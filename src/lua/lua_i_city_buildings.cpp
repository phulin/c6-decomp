
#if 0 // XP2 scaffold
// GameCore::Lua::ICityBuildings
// XP2 pending 0x2ca3df0
void GameCore::Lua::ICityBuildings::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca3df0: push   rbp
    0x2ca3df1: push   rbx
    0x2ca3df2: push   rax
    0x2ca3df3: mov    ebp,esi
    0x2ca3df5: mov    rbx,rdi
    0x2ca3df8: mov    rsi,QWORD PTR [rip+0xe79e91]        # 3b1dc90 <GameCore::Lua::ICityBuildings::lGetCity(lua_State*)+0xe79d00>
    0x2ca3dff: lea    rcx,[rip+0x26638d]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x2ca3e06: xor    edx,edx
    0x2ca3e08: xor    r8d,r8d
    0x2ca3e0b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3e10: lea    rdx,[rip+0x26637d]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2ca3e17: mov    rdi,rbx
    0x2ca3e1a: mov    esi,ebp
    0x2ca3e1c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3e21: mov    rsi,QWORD PTR [rip+0xe69918]        # 3b0d740 <GameCore::Lua::ICityBuildings::lHasBuilding(lua_State*)+0xe69650>
    0x2ca3e28: lea    rcx,[rip+0x2666fa]        # 2f0a529 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xc9>
    0x2ca3e2f: xor    edx,edx
    0x2ca3e31: xor    r8d,r8d
    0x2ca3e34: mov    rdi,rbx
    0x2ca3e37: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3e3c: lea    rdx,[rip+0x2666e7]        # 2f0a52a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xca>
    0x2ca3e43: mov    rdi,rbx
    0x2ca3e46: mov    esi,ebp
    0x2ca3e48: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3e4d: mov    rsi,QWORD PTR [rip+0xe723e4]        # 3b16238 <GameCore::Lua::ICityBuildings::lSetBuildingLocation(lua_State*)+0xe72278>
    0x2ca3e54: lea    rcx,[rip+0x2d75c3]        # 2f7b41e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1be>
    0x2ca3e5b: xor    edx,edx
    0x2ca3e5d: xor    r8d,r8d
    0x2ca3e60: mov    rdi,rbx
    0x2ca3e63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3e68: lea    rdx,[rip+0x2d75b0]        # 2f7b41f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1bf>
    0x2ca3e6f: mov    rdi,rbx
    0x2ca3e72: mov    esi,ebp
    0x2ca3e74: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3e79: mov    rsi,QWORD PTR [rip+0xe6c078]        # 3b0fef8 <GameCore::Lua::ICityBuildings::lGetBuildingLocation(lua_State*)+0xe6bdf8>
    0x2ca3e80: lea    rcx,[rip+0x2d75ac]        # 2f7b433 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1d3>
    0x2ca3e87: xor    edx,edx
    0x2ca3e89: xor    r8d,r8d
    0x2ca3e8c: mov    rdi,rbx
    0x2ca3e8f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3e94: lea    rdx,[rip+0x2d7599]        # 2f7b434 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1d4>
    0x2ca3e9b: mov    rdi,rbx
    0x2ca3e9e: mov    esi,ebp
    0x2ca3ea0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3ea5: mov    rsi,QWORD PTR [rip+0xe724d4]        # 3b16380 <GameCore::Lua::ICityBuildings::lRemoveBuilding(lua_State*)+0xe72270>
    0x2ca3eac: lea    rcx,[rip+0x2d74da]        # 2f7b38d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x12d>
    0x2ca3eb3: xor    edx,edx
    0x2ca3eb5: xor    r8d,r8d
    0x2ca3eb8: mov    rdi,rbx
    0x2ca3ebb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3ec0: lea    rdx,[rip+0x2d74c7]        # 2f7b38e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x12e>
    0x2ca3ec7: mov    rdi,rbx
    0x2ca3eca: mov    esi,ebp
    0x2ca3ecc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3ed1: mov    rsi,QWORD PTR [rip+0xe778b0]        # 3b1b788 <GameCore::Lua::ICityBuildings::lIsPillaged(lua_State*)+0xe77668>
    0x2ca3ed8: lea    rcx,[rip+0x266657]        # 2f0a536 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd6>
    0x2ca3edf: xor    edx,edx
    0x2ca3ee1: xor    r8d,r8d
    0x2ca3ee4: mov    rdi,rbx
    0x2ca3ee7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3eec: lea    rdx,[rip+0x266644]        # 2f0a537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd7>
    0x2ca3ef3: mov    rdi,rbx
    0x2ca3ef6: mov    esi,ebp
    0x2ca3ef8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3efd: mov    rsi,QWORD PTR [rip+0xe63d2c]        # 3b07c30 <GameCore::Lua::ICityBuildings::lSetPillaged(lua_State*)+0xe63b00>
    0x2ca3f04: lea    rcx,[rip+0x2d753d]        # 2f7b448 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1e8>
    0x2ca3f0b: xor    edx,edx
    0x2ca3f0d: xor    r8d,r8d
    0x2ca3f10: mov    rdi,rbx
    0x2ca3f13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3f18: lea    rdx,[rip+0x2d752a]        # 2f7b449 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1e9>
    0x2ca3f1f: mov    rdi,rbx
    0x2ca3f22: mov    esi,ebp
    0x2ca3f24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3f29: mov    rsi,QWORD PTR [rip+0xe6bcf8]        # 3b0fc28 <GameCore::Lua::ICityBuildings::lGetBuildingMaintenance(lua_State*)+0xe6bae8>
    0x2ca3f30: lea    rcx,[rip+0x266702]        # 2f0a639 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1d9>
    0x2ca3f37: xor    edx,edx
    0x2ca3f39: xor    r8d,r8d
    0x2ca3f3c: mov    rdi,rbx
    0x2ca3f3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3f44: lea    rdx,[rip+0x2666ef]        # 2f0a63a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1da>
    0x2ca3f4b: mov    rdi,rbx
    0x2ca3f4e: mov    esi,ebp
    0x2ca3f50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca3f55: mov    rsi,QWORD PTR [rip+0xe7c03c]        # 3b1ff98 <GameCore::Lua::ICityBuildings::lGetBuildingNameOverride(lua_State*)+0xe7bf68>
    0x2ca3f5c: lea    rcx,[rip+0x2666ee]        # 2f0a651 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1f1>
    0x2ca3f63: xor    edx,edx
    0x2ca3f65: xor    r8d,r8d
    0x2ca3f68: mov    rdi,rbx
    0x2ca3f6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca3f70: lea    rdx,[rip+0x2666db]        # 2f0a652 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1f2>
    0x2ca3f77: mov    rdi,rbx
    0x2ca3f7a: mov    esi,ebp
    0x2ca3f7c: add    rsp,0x8
    0x2ca3f80: pop    rbx
    0x2ca3f81: pop    rbp
    0x2ca3f82: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca3df0";
}
// XP2 pending 0x2ca40e0
void GameCore::Lua::ICityBuildings::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca40e0: jmp    1e63590 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca40e0";
}
// XP2 pending 0x2ca3080
const char * GameCore::Lua::ICityBuildings::GetTypeName() {
    /* XP2 assembly
    0x2ca3080: lea    rax,[rip+0x266f1c]        # 2f09fa3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x293>
    0x2ca3087: ret
    */
    throw "TODO: reconstruct 0x2ca3080";
}
// XP2 pending 0x2ca3f90
int32 GameCore::Lua::ICityBuildings::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2ca3f90: push   rbx
    0x2ca3f91: mov    rbx,rdi
    0x2ca3f94: mov    esi,0x1
    0x2ca3f99: mov    edx,0x1
    0x2ca3f9e: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3fa3: mov    rdi,rax
    0x2ca3fa6: call   1ef7560 <GameCore::City::Buildings::EditCity()@plt>
    0x2ca3fab: mov    rdi,rbx
    0x2ca3fae: mov    rsi,rax
    0x2ca3fb1: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca3fb6: mov    eax,0x1
    0x2ca3fbb: pop    rbx
    0x2ca3fbc: ret
    */
    throw "TODO: reconstruct 0x2ca3f90";
}
// XP2 pending 0x2ca40f0
int32 GameCore::Lua::ICityBuildings::lHasBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca40f0: mov    rsi,QWORD PTR [rip+0xe68ab1]        # 3b0cba8 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const+0x12a8d38>
    0x2ca40f7: xor    edx,edx
    0x2ca40f9: jmp    1e76650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca40f0";
}
// XP2 pending 0x2ca3fc0
int32 GameCore::Lua::ICityBuildings::lSetBuildingLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca3fc0: push   rbp
    0x2ca3fc1: push   r14
    0x2ca3fc3: push   rbx
    0x2ca3fc4: sub    rsp,0x10
    0x2ca3fc8: mov    rbx,rdi
    0x2ca3fcb: mov    esi,0x1
    0x2ca3fd0: mov    edx,0x1
    0x2ca3fd5: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3fda: mov    r14,rax
    0x2ca3fdd: test   r14,r14
    0x2ca3fe0: je     2ca401a
    0x2ca3fe2: mov    esi,0x2
    0x2ca3fe7: mov    rdi,rbx
    0x2ca3fea: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3fef: mov    ebp,eax
    0x2ca3ff1: lea    rsi,[rsp+0xc]
    0x2ca3ff6: mov    edx,0x3
    0x2ca3ffb: xor    ecx,ecx
    0x2ca3ffd: xor    r8d,r8d
    0x2ca4000: mov    rdi,rbx
    0x2ca4003: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ca4008: test   al,al
    0x2ca400a: je     2ca401a
    0x2ca400c: mov    edx,DWORD PTR [rsp+0xc]
    0x2ca4010: mov    rdi,r14
    0x2ca4013: mov    esi,ebp
    0x2ca4015: call   1ec0860 <GameCore::City::Buildings::SetBuildingLocation(GameCore::BuildingTypes, int)@plt>
    0x2ca401a: xor    eax,eax
    0x2ca401c: add    rsp,0x10
    0x2ca4020: pop    rbx
    0x2ca4021: pop    r14
    0x2ca4023: pop    rbp
    0x2ca4024: ret
    */
    throw "TODO: reconstruct 0x2ca3fc0";
}
// XP2 pending 0x2ca4100
int32 GameCore::Lua::ICityBuildings::lGetBuildingLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca4100: mov    rsi,QWORD PTR [rip+0xe76571]        # 3b1a678 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const+0x12b67e8>
    0x2ca4107: xor    edx,edx
    0x2ca4109: jmp    1e88d00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4100";
}
// XP2 pending 0x2ca4110
int32 GameCore::Lua::ICityBuildings::lRemoveBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca4110: mov    rsi,QWORD PTR [rip+0xe792c9]        # 3b1d3e0 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)+0x12b9120>
    0x2ca4117: xor    edx,edx
    0x2ca4119: jmp    1ed9a80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<GameCore::BuildingTypes>(lua_State*, void (GameCore::City::Buildings::*)(GameCore::BuildingTypes))@plt>
    */
    throw "TODO: reconstruct 0x2ca4110";
}
// XP2 pending 0x2ca4120
int32 GameCore::Lua::ICityBuildings::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2ca4120: mov    rsi,QWORD PTR [rip+0xe6f141]        # 3b13268 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const+0x12ae708>
    0x2ca4127: xor    edx,edx
    0x2ca4129: jmp    1e76650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4120";
}
// XP2 pending 0x2ca4130
int32 GameCore::Lua::ICityBuildings::lSetPillaged(lua_State * L) {
    /* XP2 assembly
    0x2ca4130: mov    rsi,QWORD PTR [rip+0xe679e9]        # 3b0bb20 <GameCore::City::Buildings::SetPillaged(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)+0x12a6f80>
    0x2ca4137: xor    edx,edx
    0x2ca4139: jmp    1e1b790 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes>(lua_State*, void (GameCore::City::Buildings::*)(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2ca4130";
}
// XP2 pending 0x2ca4140
int32 GameCore::Lua::ICityBuildings::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2ca4140: mov    rsi,QWORD PTR [rip+0xe63421]        # 3b07568 <GameCore::City::Buildings::GetBuildingMaintenance(GameCore::BuildingTypes) const+0x129f068>
    0x2ca4147: xor    edx,edx
    0x2ca4149: jmp    1e88d00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4140";
}
// XP2 pending 0x2ca4030
int32 GameCore::Lua::ICityBuildings::lGetBuildingNameOverride(lua_State * L) {
    /* XP2 assembly
    0x2ca4030: push   rbp
    0x2ca4031: push   r15
    0x2ca4033: push   r14
    0x2ca4035: push   r12
    0x2ca4037: push   rbx
    0x2ca4038: sub    rsp,0x80
    0x2ca403f: mov    rbx,rdi
    0x2ca4042: mov    esi,0x1
    0x2ca4047: mov    edx,0x1
    0x2ca404c: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4051: mov    rbp,rax
    0x2ca4054: xor    r14d,r14d
    0x2ca4057: test   rbp,rbp
    0x2ca405a: je     2ca40b4
    0x2ca405c: mov    esi,0x2
    0x2ca4061: mov    rdi,rbx
    0x2ca4064: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4069: mov    r15d,eax
    0x2ca406c: mov    r12,rsp
    0x2ca406f: mov    rdi,r12
    0x2ca4072: call   1eeb740 <Localization::String::String()@plt>
    0x2ca4077: mov    rdi,rbp
    0x2ca407a: mov    esi,r15d
    0x2ca407d: mov    rdx,r12
    0x2ca4080: call   1f35cd0 <GameCore::City::Buildings::GetBuildingNameOverride(GameCore::BuildingTypes, Localization::String&) const@plt>
    0x2ca4085: test   al,al
    0x2ca4087: je     2ca40ac
    0x2ca4089: mov    rdi,rsp
    0x2ca408c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ca4091: mov    rdi,rbx
    0x2ca4094: mov    rsi,rax
    0x2ca4097: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca409c: mov    rdi,rsp
    0x2ca409f: call   1e2f960 <Localization::String::~String()@plt>
    0x2ca40a4: mov    r14d,0x1
    0x2ca40aa: jmp    2ca40b4
    0x2ca40ac: mov    rdi,rsp
    0x2ca40af: call   1e2f960 <Localization::String::~String()@plt>
    0x2ca40b4: mov    eax,r14d
    0x2ca40b7: add    rsp,0x80
    0x2ca40be: pop    rbx
    0x2ca40bf: pop    r12
    0x2ca40c1: pop    r14
    0x2ca40c3: pop    r15
    0x2ca40c5: pop    rbp
    0x2ca40c6: ret
    0x2ca40c7: jmp    2ca40c9
    0x2ca40c9: mov    rbx,rax
    0x2ca40cc: mov    rdi,rsp
    0x2ca40cf: call   1e2f960 <Localization::String::~String()@plt>
    0x2ca40d4: mov    rdi,rbx
    0x2ca40d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca4030";
}
#endif // XP2 scaffold
