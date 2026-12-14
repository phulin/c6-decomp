
#if 0 // XP2 scaffold
// GameCore::Lua::ICityDistricts
// XP2 pending 0x2ca4720
void GameCore::Lua::ICityDistricts::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca4720: push   rbp
    0x2ca4721: push   rbx
    0x2ca4722: push   rax
    0x2ca4723: mov    ebp,esi
    0x2ca4725: mov    rbx,rdi
    0x2ca4728: mov    rsi,QWORD PTR [rip+0xe6e251]        # 3b12980 <GameCore::Lua::ICityDistricts::lGetPrereqDistrictPlotID(lua_State*)+0xe6dce0>
    0x2ca472f: lea    rcx,[rip+0x2d6d67]        # 2f7b49d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x23d>
    0x2ca4736: xor    edx,edx
    0x2ca4738: xor    r8d,r8d
    0x2ca473b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca4740: lea    rdx,[rip+0x2d6d57]        # 2f7b49e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x23e>
    0x2ca4747: mov    rdi,rbx
    0x2ca474a: mov    esi,ebp
    0x2ca474c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4751: mov    rsi,QWORD PTR [rip+0xe6fcb8]        # 3b14410 <GameCore::Lua::ICityDistricts::lGetDistrictLocation(lua_State*)+0xe6fad0>
    0x2ca4758: lea    rcx,[rip+0x2d6d57]        # 2f7b4b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x256>
    0x2ca475f: xor    edx,edx
    0x2ca4761: xor    r8d,r8d
    0x2ca4764: mov    rdi,rbx
    0x2ca4767: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca476c: lea    rdx,[rip+0x2d6d44]        # 2f7b4b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x257>
    0x2ca4773: mov    rdi,rbx
    0x2ca4776: mov    esi,ebp
    0x2ca4778: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca477d: mov    rsi,QWORD PTR [rip+0xe6d66c]        # 3b11df0 <GameCore::Lua::ICityDistricts::lGetNumDistricts(lua_State*)+0xe6d140>
    0x2ca4784: lea    rcx,[rip+0x266b84]        # 2f0b30f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x14f>
    0x2ca478b: xor    edx,edx
    0x2ca478d: xor    r8d,r8d
    0x2ca4790: mov    rdi,rbx
    0x2ca4793: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca4798: lea    rdx,[rip+0x266b71]        # 2f0b310 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x150>
    0x2ca479f: mov    rdi,rbx
    0x2ca47a2: mov    esi,ebp
    0x2ca47a4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca47a9: mov    rsi,QWORD PTR [rip+0xe61980]        # 3b06130 <GameCore::Lua::ICityDistricts::lGetNumDistrictsOfType(lua_State*)+0xe61470>
    0x2ca47b0: lea    rcx,[rip+0x2d6d14]        # 2f7b4cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x26b>
    0x2ca47b7: xor    edx,edx
    0x2ca47b9: xor    r8d,r8d
    0x2ca47bc: mov    rdi,rbx
    0x2ca47bf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca47c4: lea    rdx,[rip+0x2d6d01]        # 2f7b4cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x26c>
    0x2ca47cb: mov    rdi,rbx
    0x2ca47ce: mov    esi,ebp
    0x2ca47d0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca47d5: mov    rsi,QWORD PTR [rip+0xe711c4]        # 3b159a0 <GameCore::Lua::ICityDistricts::lHasDistrict(lua_State*)+0xe70cd0>
    0x2ca47dc: lea    rcx,[rip+0x266aa2]        # 2f0b285 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xc5>
    0x2ca47e3: xor    edx,edx
    0x2ca47e5: xor    r8d,r8d
    0x2ca47e8: mov    rdi,rbx
    0x2ca47eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca47f0: lea    rdx,[rip+0x266a8f]        # 2f0b286 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xc6>
    0x2ca47f7: mov    rdi,rbx
    0x2ca47fa: mov    esi,ebp
    0x2ca47fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4801: mov    rsi,QWORD PTR [rip+0xe6f478]        # 3b13c80 <GameCore::Lua::ICityDistricts::lGetDistrict(lua_State*)+0xe6f2a0>
    0x2ca4808: lea    rcx,[rip+0x266a83]        # 2f0b292 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xd2>
    0x2ca480f: xor    edx,edx
    0x2ca4811: xor    r8d,r8d
    0x2ca4814: mov    rdi,rbx
    0x2ca4817: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca481c: lea    rdx,[rip+0x266a70]        # 2f0b293 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xd3>
    0x2ca4823: mov    rdi,rbx
    0x2ca4826: mov    esi,ebp
    0x2ca4828: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca482d: mov    rsi,QWORD PTR [rip+0xe6c534]        # 3b10d68 <GameCore::Lua::ICityDistricts::lGetDistrictByType(lua_State*)+0xe6c378>
    0x2ca4834: lea    rcx,[rip+0x2d6ca7]        # 2f7b4e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x282>
    0x2ca483b: xor    edx,edx
    0x2ca483d: xor    r8d,r8d
    0x2ca4840: mov    rdi,rbx
    0x2ca4843: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca4848: lea    rdx,[rip+0x2d6c94]        # 2f7b4e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x283>
    0x2ca484f: mov    rdi,rbx
    0x2ca4852: mov    esi,ebp
    0x2ca4854: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4859: mov    rsi,QWORD PTR [rip+0xe6f290]        # 3b13af0 <GameCore::Lua::ICityDistricts::lGetDistrictByIndex(lua_State*)+0xe6f070>
    0x2ca4860: lea    rcx,[rip+0x2d6c8e]        # 2f7b4f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x295>
    0x2ca4867: xor    edx,edx
    0x2ca4869: xor    r8d,r8d
    0x2ca486c: mov    rdi,rbx
    0x2ca486f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca4874: lea    rdx,[rip+0x2d6c7b]        # 2f7b4f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x296>
    0x2ca487b: mov    rdi,rbx
    0x2ca487e: mov    esi,ebp
    0x2ca4880: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4885: mov    rsi,QWORD PTR [rip+0xe70154]        # 3b149e0 <GameCore::Lua::ICityDistricts::lGetDistrictByID(lua_State*)+0xe6ff10>
    0x2ca488c: lea    rcx,[rip+0x2d6c76]        # 2f7b509 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2a9>
    0x2ca4893: xor    edx,edx
    0x2ca4895: xor    r8d,r8d
    0x2ca4898: mov    rdi,rbx
    0x2ca489b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca48a0: lea    rdx,[rip+0x2d6c63]        # 2f7b50a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2aa>
    0x2ca48a7: mov    rdi,rbx
    0x2ca48aa: mov    esi,ebp
    0x2ca48ac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca48b1: mov    rsi,QWORD PTR [rip+0xe73a58]        # 3b18310 <GameCore::Lua::ICityDistricts::lGetDistrictAtLocation(lua_State*)+0xe737f0>
    0x2ca48b8: lea    rcx,[rip+0x2d6c5b]        # 2f7b51a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2ba>
    0x2ca48bf: xor    edx,edx
    0x2ca48c1: xor    r8d,r8d
    0x2ca48c4: mov    rdi,rbx
    0x2ca48c7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca48cc: lea    rdx,[rip+0x2d6c48]        # 2f7b51b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2bb>
    0x2ca48d3: mov    rdi,rbx
    0x2ca48d6: mov    esi,ebp
    0x2ca48d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca48dd: mov    rsi,QWORD PTR [rip+0xe62a94]        # 3b07378 <GameCore::Lua::ICityDistricts::lRemoveDistrict(lua_State*)+0xe627e8>
    0x2ca48e4: lea    rcx,[rip+0x2d6ab2]        # 2f7b39d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x13d>
    0x2ca48eb: xor    edx,edx
    0x2ca48ed: xor    r8d,r8d
    0x2ca48f0: mov    rdi,rbx
    0x2ca48f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca48f8: lea    rdx,[rip+0x2d6a9f]        # 2f7b39e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x13e>
    0x2ca48ff: mov    rdi,rbx
    0x2ca4902: mov    esi,ebp
    0x2ca4904: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4909: mov    rsi,QWORD PTR [rip+0xe61448]        # 3b05d58 <GameCore::Lua::ICityDistricts::lSetDistrictPillaged(lua_State*)+0xe61148>
    0x2ca4910: lea    rcx,[rip+0x2d6c1a]        # 2f7b531 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2d1>
    0x2ca4917: xor    edx,edx
    0x2ca4919: xor    r8d,r8d
    0x2ca491c: mov    rdi,rbx
    0x2ca491f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca4924: lea    rdx,[rip+0x2d6c07]        # 2f7b532 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x2d2>
    0x2ca492b: mov    rdi,rbx
    0x2ca492e: mov    esi,ebp
    0x2ca4930: add    rsp,0x8
    0x2ca4934: pop    rbx
    0x2ca4935: pop    rbp
    0x2ca4936: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca4720";
}
// XP2 pending 0x2ca4c90
void GameCore::Lua::ICityDistricts::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca4c90: jmp    1f97840 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca4c90";
}
// XP2 pending 0x2ca30b0
const char * GameCore::Lua::ICityDistricts::GetTypeName() {
    /* XP2 assembly
    0x2ca30b0: lea    rax,[rip+0x266f25]        # 2f09fdc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2cc>
    0x2ca30b7: ret
    */
    throw "TODO: reconstruct 0x2ca30b0";
}
// XP2 pending 0x2ca4ca0
int32 GameCore::Lua::ICityDistricts::lGetPrereqDistrictPlotID(lua_State * L) {
    /* XP2 assembly
    0x2ca4ca0: mov    rsi,QWORD PTR [rip+0xe67ae1]        # 3b0c788 <GameCore::City::Districts::GetPrereqDistrictPlotID(GameCore::DistrictTypes) const+0x12873c8>
    0x2ca4ca7: xor    edx,edx
    0x2ca4ca9: jmp    1eea7f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::BasicLuaMethod<int, GameCore::DistrictTypes>(lua_State*, int (GameCore::City::Districts::*)(GameCore::DistrictTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4ca0";
}
// XP2 pending 0x2ca4940
int32 GameCore::Lua::ICityDistricts::lGetDistrictLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca4940: push   rbp
    0x2ca4941: push   r15
    0x2ca4943: push   r14
    0x2ca4945: push   r12
    0x2ca4947: push   rbx
    0x2ca4948: mov    r12,rdi
    0x2ca494b: mov    esi,0x1
    0x2ca4950: mov    edx,0x1
    0x2ca4955: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca495a: mov    r14,rax
    0x2ca495d: mov    rdi,r12
    0x2ca4960: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4965: mov    ebx,eax
    0x2ca4967: xor    ebp,ebp
    0x2ca4969: cmp    ebx,0x2
    0x2ca496c: jl     2ca49d5
    0x2ca496e: mov    esi,0x2
    0x2ca4973: mov    rdi,r12
    0x2ca4976: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca497b: mov    r15d,eax
    0x2ca497e: xor    ebp,ebp
    0x2ca4980: mov    edx,0x0
    0x2ca4985: cmp    ebx,0x2
    0x2ca4988: je     2ca4999
    0x2ca498a: mov    esi,0x3
    0x2ca498f: mov    rdi,r12
    0x2ca4992: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4997: mov    edx,eax
    0x2ca4999: mov    rdi,r14
    0x2ca499c: mov    esi,r15d
    0x2ca499f: call   1e76640 <GameCore::City::Districts::GetNext(GameCore::DistrictTypes, unsigned int) const@plt>
    0x2ca49a4: mov    rbx,rax
    0x2ca49a7: test   rbx,rbx
    0x2ca49aa: je     2ca49d5
    0x2ca49ac: mov    rdi,rbx
    0x2ca49af: call   1fb8b90 <GameCore::District::Instance::GetX() const@plt>
    0x2ca49b4: mov    rdi,r12
    0x2ca49b7: mov    esi,eax
    0x2ca49b9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca49be: mov    rdi,rbx
    0x2ca49c1: call   1fb8e38 <GameCore::District::Instance::GetY() const@plt>
    0x2ca49c6: mov    rdi,r12
    0x2ca49c9: mov    esi,eax
    0x2ca49cb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca49d0: mov    ebp,0x2
    0x2ca49d5: mov    eax,ebp
    0x2ca49d7: pop    rbx
    0x2ca49d8: pop    r12
    0x2ca49da: pop    r14
    0x2ca49dc: pop    r15
    0x2ca49de: pop    rbp
    0x2ca49df: ret
    */
    throw "TODO: reconstruct 0x2ca4940";
}
// XP2 pending 0x2ca4cb0
int32 GameCore::Lua::ICityDistricts::lGetNumDistricts(lua_State * L) {
    /* XP2 assembly
    0x2ca4cb0: mov    rsi,QWORD PTR [rip+0xe64cd9]        # 3b09990 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const+0x12844b0>
    0x2ca4cb7: xor    edx,edx
    0x2ca4cb9: jmp    1e89070 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::BasicLuaMethod<int, bool, bool, bool, bool, bool>(lua_State*, int (GameCore::City::Districts::*)(bool, bool, bool, bool, bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4cb0";
}
// XP2 pending 0x2ca4cc0
int32 GameCore::Lua::ICityDistricts::lGetNumDistrictsOfType(lua_State * L) {
    /* XP2 assembly
    0x2ca4cc0: mov    rsi,QWORD PTR [rip+0xe71b89]        # 3b16850 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const+0x12911e0>
    0x2ca4cc7: xor    edx,edx
    0x2ca4cc9: jmp    1f0d260 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::BasicLuaMethod<int, GameCore::DistrictTypes, bool, bool>(lua_State*, int (GameCore::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4cc0";
}
// XP2 pending 0x2ca4cd0
int32 GameCore::Lua::ICityDistricts::lHasDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca4cd0: mov    rsi,QWORD PTR [rip+0xe7a681]        # 3b1f358 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const+0x1299bc8>
    0x2ca4cd7: xor    edx,edx
    0x2ca4cd9: jmp    1f59f00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State*, bool (GameCore::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4cd0";
}
// XP2 pending 0x2ca4c10
int32 GameCore::Lua::ICityDistricts::lSetDistrictPillaged(lua_State * L) {
    /* XP2 assembly
    0x2ca4c10: push   r15
    0x2ca4c12: push   r14
    0x2ca4c14: push   rbx
    0x2ca4c15: mov    rbx,rdi
    0x2ca4c18: mov    esi,0x1
    0x2ca4c1d: mov    edx,0x1
    0x2ca4c22: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4c27: mov    r14,rax
    0x2ca4c2a: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca4c2f: mov    esi,0x2
    0x2ca4c34: mov    rdi,rbx
    0x2ca4c37: mov    rdx,rax
    0x2ca4c3a: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca4c3f: test   al,al
    0x2ca4c41: je     2ca4c7e
    0x2ca4c43: mov    esi,0x2
    0x2ca4c48: mov    edx,0x1
    0x2ca4c4d: mov    rdi,rbx
    0x2ca4c50: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4c55: mov    r15,rax
    0x2ca4c58: mov    esi,0x3
    0x2ca4c5d: mov    rdi,rbx
    0x2ca4c60: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca4c65: movzx  edx,al
    0x2ca4c68: mov    ecx,0xffffffff
    0x2ca4c6d: mov    r8d,0xffffffff
    0x2ca4c73: mov    rdi,r14
    0x2ca4c76: mov    rsi,r15
    0x2ca4c79: call   1f19b20 <GameCore::City::Districts::SetPillaged(GameCore::District::Instance*, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2ca4c7e: xor    eax,eax
    0x2ca4c80: pop    rbx
    0x2ca4c81: pop    r14
    0x2ca4c83: pop    r15
    0x2ca4c85: ret
    */
    throw "TODO: reconstruct 0x2ca4c10";
}
// XP2 pending 0x2ca49e0
int32 GameCore::Lua::ICityDistricts::lGetDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca49e0: jmp    1fb8dc0 <GameCore::Lua::ICityDistricts::lGetDistrictByType(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca49e0";
}
// XP2 pending 0x2ca49f0
int32 GameCore::Lua::ICityDistricts::lGetDistrictByType(lua_State * L) {
    /* XP2 assembly
    0x2ca49f0: push   rbp
    0x2ca49f1: push   r15
    0x2ca49f3: push   r14
    0x2ca49f5: push   r12
    0x2ca49f7: push   rbx
    0x2ca49f8: mov    rbx,rdi
    0x2ca49fb: mov    esi,0x1
    0x2ca4a00: mov    edx,0x1
    0x2ca4a05: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4a0a: mov    r14,rax
    0x2ca4a0d: mov    rdi,rbx
    0x2ca4a10: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca4a15: mov    ebp,eax
    0x2ca4a17: xor    r12d,r12d
    0x2ca4a1a: cmp    ebp,0x2
    0x2ca4a1d: jl     2ca4a6c
    0x2ca4a1f: mov    esi,0x2
    0x2ca4a24: mov    rdi,rbx
    0x2ca4a27: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca4a2c: mov    r15d,eax
    0x2ca4a2f: xor    r12d,r12d
    0x2ca4a32: mov    edx,0x0
    0x2ca4a37: cmp    ebp,0x2
    0x2ca4a3a: je     2ca4a4b
    0x2ca4a3c: mov    esi,0x3
    0x2ca4a41: mov    rdi,rbx
    0x2ca4a44: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4a49: mov    edx,eax
    0x2ca4a4b: mov    rdi,r14
    0x2ca4a4e: mov    esi,r15d
    0x2ca4a51: call   1f22c70 <GameCore::City::Districts::EditNext(GameCore::DistrictTypes, unsigned int)@plt>
    0x2ca4a56: test   rax,rax
    0x2ca4a59: je     2ca4a6c
    0x2ca4a5b: mov    rdi,rbx
    0x2ca4a5e: mov    rsi,rax
    0x2ca4a61: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ca4a66: mov    r12d,0x1
    0x2ca4a6c: mov    eax,r12d
    0x2ca4a6f: pop    rbx
    0x2ca4a70: pop    r12
    0x2ca4a72: pop    r14
    0x2ca4a74: pop    r15
    0x2ca4a76: pop    rbp
    0x2ca4a77: ret
    */
    throw "TODO: reconstruct 0x2ca49f0";
}
// XP2 pending 0x2ca4a80
int32 GameCore::Lua::ICityDistricts::lGetDistrictByIndex(lua_State * L) {
    /* XP2 assembly
    0x2ca4a80: push   r14
    0x2ca4a82: push   rbx
    0x2ca4a83: push   rax
    0x2ca4a84: mov    rbx,rdi
    0x2ca4a87: mov    esi,0x1
    0x2ca4a8c: mov    edx,0x1
    0x2ca4a91: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4a96: mov    r14,rax
    0x2ca4a99: mov    esi,0x2
    0x2ca4a9e: mov    rdi,rbx
    0x2ca4aa1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4aa6: mov    rdi,r14
    0x2ca4aa9: mov    esi,eax
    0x2ca4aab: call   1eff8f0 <GameCore::City::Districts::EditDistrictByIndex(unsigned int)@plt>
    0x2ca4ab0: mov    rdi,rbx
    0x2ca4ab3: mov    rsi,rax
    0x2ca4ab6: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ca4abb: mov    eax,0x1
    0x2ca4ac0: add    rsp,0x8
    0x2ca4ac4: pop    rbx
    0x2ca4ac5: pop    r14
    0x2ca4ac7: ret
    */
    throw "TODO: reconstruct 0x2ca4a80";
}
// XP2 pending 0x2ca4ad0
int32 GameCore::Lua::ICityDistricts::lGetDistrictByID(lua_State * L) {
    /* XP2 assembly
    0x2ca4ad0: push   r14
    0x2ca4ad2: push   rbx
    0x2ca4ad3: push   rax
    0x2ca4ad4: mov    rbx,rdi
    0x2ca4ad7: mov    esi,0x1
    0x2ca4adc: mov    edx,0x1
    0x2ca4ae1: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4ae6: mov    r14,rax
    0x2ca4ae9: mov    esi,0x2
    0x2ca4aee: mov    rdi,rbx
    0x2ca4af1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4af6: mov    rdi,r14
    0x2ca4af9: mov    esi,eax
    0x2ca4afb: call   1eeb780 <GameCore::City::Districts::EditDistrictByID(unsigned int)@plt>
    0x2ca4b00: mov    rdi,rbx
    0x2ca4b03: mov    rsi,rax
    0x2ca4b06: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ca4b0b: mov    eax,0x1
    0x2ca4b10: add    rsp,0x8
    0x2ca4b14: pop    rbx
    0x2ca4b15: pop    r14
    0x2ca4b17: ret
    */
    throw "TODO: reconstruct 0x2ca4ad0";
}
// XP2 pending 0x2ca4b20
int32 GameCore::Lua::ICityDistricts::lGetDistrictAtLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca4b20: push   r15
    0x2ca4b22: push   r14
    0x2ca4b24: push   rbx
    0x2ca4b25: sub    rsp,0x10
    0x2ca4b29: mov    rbx,rdi
    0x2ca4b2c: mov    esi,0x1
    0x2ca4b31: mov    edx,0x1
    0x2ca4b36: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4b3b: mov    r14,rax
    0x2ca4b3e: lea    r15,[rsp+0x8]
    0x2ca4b43: mov    rdi,r15
    0x2ca4b46: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca4b4b: mov    edx,0x2
    0x2ca4b50: xor    ecx,ecx
    0x2ca4b52: xor    r8d,r8d
    0x2ca4b55: mov    rdi,rbx
    0x2ca4b58: mov    rsi,r15
    0x2ca4b5b: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca4b60: test   al,al
    0x2ca4b62: je     2ca4b7c
    0x2ca4b64: lea    rsi,[rsp+0x8]
    0x2ca4b69: mov    rdi,r14
    0x2ca4b6c: call   1e84470 <GameCore::City::Districts::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2ca4b71: mov    rdi,rbx
    0x2ca4b74: mov    rsi,rax
    0x2ca4b77: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ca4b7c: mov    eax,0x1
    0x2ca4b81: add    rsp,0x10
    0x2ca4b85: pop    rbx
    0x2ca4b86: pop    r14
    0x2ca4b88: pop    r15
    0x2ca4b8a: ret
    */
    throw "TODO: reconstruct 0x2ca4b20";
}
// XP2 pending 0x2ca4b90
int32 GameCore::Lua::ICityDistricts::lRemoveDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca4b90: push   r14
    0x2ca4b92: push   rbx
    0x2ca4b93: push   rax
    0x2ca4b94: mov    rbx,rdi
    0x2ca4b97: mov    esi,0x1
    0x2ca4b9c: mov    edx,0x1
    0x2ca4ba1: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4ba6: mov    r14,rax
    0x2ca4ba9: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ca4bae: mov    esi,0x2
    0x2ca4bb3: mov    rdi,rbx
    0x2ca4bb6: mov    rdx,rax
    0x2ca4bb9: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca4bbe: mov    esi,0x2
    0x2ca4bc3: test   al,al
    0x2ca4bc5: je     2ca4bde
    0x2ca4bc7: mov    edx,0x1
    0x2ca4bcc: mov    rdi,rbx
    0x2ca4bcf: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4bd4: mov    rdi,rax
    0x2ca4bd7: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2ca4bdc: jmp    2ca4bf7
    0x2ca4bde: mov    rdi,rbx
    0x2ca4be1: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ca4be6: test   eax,eax
    0x2ca4be8: je     2ca4c01
    0x2ca4bea: mov    esi,0x2
    0x2ca4bef: mov    rdi,rbx
    0x2ca4bf2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4bf7: mov    rdi,r14
    0x2ca4bfa: mov    esi,eax
    0x2ca4bfc: call   1e83050 <GameCore::City::Districts::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2ca4c01: xor    eax,eax
    0x2ca4c03: add    rsp,0x8
    0x2ca4c07: pop    rbx
    0x2ca4c08: pop    r14
    0x2ca4c0a: ret
    */
    throw "TODO: reconstruct 0x2ca4b90";
}
#endif // XP2 scaffold
