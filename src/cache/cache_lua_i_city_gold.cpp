
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityGold
// XP2 pending 0x277af60
GameCore::Cache::Lua::ICityGold::ICityGold() {
    /* XP2 assembly
    0x277af60: mov    rax,QWORD PTR [rip+0x13a47e9]        # 3b1f750 <vtable for GameCore::Cache::Lua::ICityGold+0x693b0>
    0x277af67: add    rax,0x10
    0x277af6b: mov    QWORD PTR [rdi],rax
    0x277af6e: ret
    */
    throw "TODO: reconstruct 0x277af60";
}
// XP2 pending 0x277abe0
void GameCore::Cache::Lua::ICityGold::Register(lua_State * L) {
    /* XP2 assembly
    0x277abe0: push   r14
    0x277abe2: push   rbx
    0x277abe3: push   rax
    0x277abe4: mov    r14,QWORD PTR [rip+0x13981a5]        # 3b12d90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::ms_pkInitializer-0xefc20>
    0x277abeb: cmp    QWORD PTR [r14],0x0
    0x277abef: je     277abf9
    0x277abf1: add    rsp,0x8
    0x277abf5: pop    rbx
    0x277abf6: pop    r14
    0x277abf8: ret
    0x277abf9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277abfe: lea    rdx,[rip+0x79080e]        # 2f0b413 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0x53>
    0x277ac05: mov    edi,0x8
    0x277ac0a: mov    ecx,0x1b
    0x277ac0f: mov    r8d,0x33
    0x277ac15: xor    r9d,r9d
    0x277ac18: mov    esi,eax
    0x277ac1a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277ac1f: mov    rbx,rax
    0x277ac22: mov    QWORD PTR [rbx],0x0
    0x277ac29: mov    rdi,rbx
    0x277ac2c: call   1e3c2c0 <GameCore::Cache::Lua::ICityGold::ICityGold()@plt>
    0x277ac31: mov    rdi,QWORD PTR [r14]
    0x277ac34: mov    QWORD PTR [r14],rbx
    0x277ac37: test   rdi,rdi
    0x277ac3a: je     277abf1
    0x277ac3c: add    rsp,0x8
    0x277ac40: pop    rbx
    0x277ac41: pop    r14
    0x277ac43: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x277abe0";
}
// XP2 pending 0x277ac60
void GameCore::Cache::Lua::ICityGold::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x277ac60: push   rbp
    0x277ac61: push   rbx
    0x277ac62: push   rax
    0x277ac63: mov    ebp,edx
    0x277ac65: mov    rbx,rsi
    0x277ac68: mov    rsi,QWORD PTR [rip+0x1398011]        # 3b12c80 <GameCore::Cache::Lua::ICityGold::lGetPurchaseCost(lua_State*)+0x1397f30>
    0x277ac6f: lea    rcx,[rip+0x7907f3]        # 2f0b469 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xa9>
    0x277ac76: xor    edx,edx
    0x277ac78: xor    r8d,r8d
    0x277ac7b: mov    rdi,rbx
    0x277ac7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ac83: lea    rdx,[rip+0x7907e0]        # 2f0b46a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xaa>
    0x277ac8a: mov    rdi,rbx
    0x277ac8d: mov    esi,ebp
    0x277ac8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277ac94: mov    rsi,QWORD PTR [rip+0x13945f5]        # 3b0f290 <GameCore::Cache::Lua::ICityGold::lGetPlotPurchaseCost(lua_State*)+0x13944b0>
    0x277ac9b: lea    rcx,[rip+0x7907d8]        # 2f0b47a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xba>
    0x277aca2: xor    edx,edx
    0x277aca4: xor    r8d,r8d
    0x277aca7: mov    rdi,rbx
    0x277acaa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277acaf: lea    rdx,[rip+0x7907c5]        # 2f0b47b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xbb>
    0x277acb6: mov    rdi,rbx
    0x277acb9: mov    esi,ebp
    0x277acbb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277acc0: mov    rsi,QWORD PTR [rip+0x13a5221]        # 3b1fee8 <GameCore::Cache::Lua::ICityGold::lCanPlaceUnit(lua_State*)+0x13a5078>
    0x277acc7: lea    rcx,[rip+0x7907c1]        # 2f0b48f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xcf>
    0x277acce: xor    edx,edx
    0x277acd0: xor    r8d,r8d
    0x277acd3: mov    rdi,rbx
    0x277acd6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277acdb: lea    rdx,[rip+0x7907ae]        # 2f0b490 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xd0>
    0x277ace2: mov    rdi,rbx
    0x277ace5: mov    esi,ebp
    0x277ace7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277acec: mov    rsi,QWORD PTR [rip+0x139edb5]        # 3b19aa8 <GameCore::Cache::Lua::ICityGold::lIsBuildingFaithPurchaseEnabled(lua_State*)+0x139ebe8>
    0x277acf3: lea    rcx,[rip+0x7907a3]        # 2f0b49d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xdd>
    0x277acfa: xor    edx,edx
    0x277acfc: xor    r8d,r8d
    0x277acff: mov    rdi,rbx
    0x277ad02: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ad07: lea    rdx,[rip+0x790790]        # 2f0b49e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xde>
    0x277ad0e: mov    rdi,rbx
    0x277ad11: mov    esi,ebp
    0x277ad13: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277ad18: mov    rsi,QWORD PTR [rip+0x138be81]        # 3b06ba0 <GameCore::Cache::Lua::ICityGold::lIsUnitFaithPurchaseEnabled(lua_State*)+0x138bc90>
    0x277ad1f: lea    rcx,[rip+0x790797]        # 2f0b4bd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xfd>
    0x277ad26: xor    edx,edx
    0x277ad28: xor    r8d,r8d
    0x277ad2b: mov    rdi,rbx
    0x277ad2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277ad33: lea    rdx,[rip+0x790784]        # 2f0b4be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>+0xfe>
    0x277ad3a: mov    rdi,rbx
    0x277ad3d: mov    esi,ebp
    0x277ad3f: add    rsp,0x8
    0x277ad43: pop    rbx
    0x277ad44: pop    rbp
    0x277ad45: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x277ac60";
}
// XP2 pending 0x277ac50
void GameCore::Cache::Lua::ICityGold::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277ac50: jmp    1efd7b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277ac50";
}
// XP2 pending 0x2773e60
const char * GameCore::Cache::Lua::ICityGold::GetTypeName() {
    /* XP2 assembly
    0x2773e60: lea    rax,[rip+0x796183]        # 2f09fea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2da>
    0x2773e67: ret
    */
    throw "TODO: reconstruct 0x2773e60";
}
// XP2 pending 0x277ad50
int32 GameCore::Cache::Lua::ICityGold::lGetPurchaseCost(lua_State * L) {
    /* XP2 assembly
    0x277ad50: push   rbp
    0x277ad51: push   r15
    0x277ad53: push   r14
    0x277ad55: push   rbx
    0x277ad56: push   rax
    0x277ad57: mov    rbx,rdi
    0x277ad5a: mov    esi,0x1
    0x277ad5f: mov    edx,0x1
    0x277ad64: call   1f40ce0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::GetInstance(lua_State*, int, bool)@plt>
    0x277ad69: mov    r14,rax
    0x277ad6c: mov    esi,0x2
    0x277ad71: mov    rdi,rbx
    0x277ad74: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277ad79: mov    r15d,eax
    0x277ad7c: mov    esi,0x3
    0x277ad81: mov    rdi,rbx
    0x277ad84: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x277ad89: mov    ebp,eax
    0x277ad8b: mov    esi,0x4
    0x277ad90: mov    rdi,rbx
    0x277ad93: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277ad98: test   eax,eax
    0x277ad9a: je     277adad
    0x277ad9c: mov    esi,0x4
    0x277ada1: mov    rdi,rbx
    0x277ada4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277ada9: mov    ecx,eax
    0x277adab: jmp    277adaf
    0x277adad: xor    ecx,ecx
    0x277adaf: mov    rdi,r14
    0x277adb2: mov    esi,r15d
    0x277adb5: mov    edx,ebp
    0x277adb7: call   1edd220 <GameCore::Cache::City::Gold::GetPurchaseCost(GameCore::YieldTypes, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x277adbc: mov    rdi,rbx
    0x277adbf: mov    esi,eax
    0x277adc1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277adc6: mov    eax,0x1
    0x277adcb: add    rsp,0x8
    0x277adcf: pop    rbx
    0x277add0: pop    r14
    0x277add2: pop    r15
    0x277add4: pop    rbp
    0x277add5: ret
    */
    throw "TODO: reconstruct 0x277ad50";
}
// XP2 pending 0x277ade0
int32 GameCore::Cache::Lua::ICityGold::lGetPlotPurchaseCost(lua_State * L) {
    /* XP2 assembly
    0x277ade0: push   r15
    0x277ade2: push   r14
    0x277ade4: push   r12
    0x277ade6: push   rbx
    0x277ade7: sub    rsp,0x18
    0x277adeb: mov    r15,rdi
    0x277adee: mov    esi,0x1
    0x277adf3: mov    edx,0x1
    0x277adf8: call   1f40ce0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::GetInstance(lua_State*, int, bool)@plt>
    0x277adfd: mov    r14,rax
    0x277ae00: lea    r12,[rsp+0x8]
    0x277ae05: mov    rdi,r12
    0x277ae08: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x277ae0d: xor    ebx,ebx
    0x277ae0f: mov    edx,0x2
    0x277ae14: xor    ecx,ecx
    0x277ae16: xor    r8d,r8d
    0x277ae19: mov    rdi,r15
    0x277ae1c: mov    rsi,r12
    0x277ae1f: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x277ae24: test   al,al
    0x277ae26: je     277ae54
    0x277ae28: lea    rbx,[rsp+0x10]
    0x277ae2d: lea    rsi,[rsp+0x8]
    0x277ae32: mov    rdi,rbx
    0x277ae35: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x277ae3a: mov    rdi,r14
    0x277ae3d: mov    rsi,rbx
    0x277ae40: call   1f67bf0 <GameCore::Cache::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord) const@plt>
    0x277ae45: mov    rdi,r15
    0x277ae48: mov    esi,eax
    0x277ae4a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277ae4f: mov    ebx,0x1
    0x277ae54: mov    eax,ebx
    0x277ae56: add    rsp,0x18
    0x277ae5a: pop    rbx
    0x277ae5b: pop    r12
    0x277ae5d: pop    r14
    0x277ae5f: pop    r15
    0x277ae61: ret
    */
    throw "TODO: reconstruct 0x277ade0";
}
// XP2 pending 0x277ae70
int32 GameCore::Cache::Lua::ICityGold::lCanPlaceUnit(lua_State * L) {
    /* XP2 assembly
    0x277ae70: push   r14
    0x277ae72: push   rbx
    0x277ae73: push   rax
    0x277ae74: mov    rbx,rdi
    0x277ae77: mov    esi,0x1
    0x277ae7c: mov    edx,0x1
    0x277ae81: call   1f40ce0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::GetInstance(lua_State*, int, bool)@plt>
    0x277ae86: mov    r14,rax
    0x277ae89: mov    esi,0x2
    0x277ae8e: mov    rdi,rbx
    0x277ae91: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x277ae96: mov    rdi,r14
    0x277ae99: mov    esi,eax
    0x277ae9b: call   1e650a0 <GameCore::Cache::City::Gold::CanPlaceUnit(unsigned int) const@plt>
    0x277aea0: movzx  esi,al
    0x277aea3: mov    rdi,rbx
    0x277aea6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277aeab: mov    eax,0x1
    0x277aeb0: add    rsp,0x8
    0x277aeb4: pop    rbx
    0x277aeb5: pop    r14
    0x277aeb7: ret
    */
    throw "TODO: reconstruct 0x277ae70";
}
// XP2 pending 0x277aec0
int32 GameCore::Cache::Lua::ICityGold::lIsBuildingFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x277aec0: push   r14
    0x277aec2: push   rbx
    0x277aec3: push   rax
    0x277aec4: mov    rbx,rdi
    0x277aec7: mov    esi,0x1
    0x277aecc: mov    edx,0x1
    0x277aed1: call   1f40ce0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::GetInstance(lua_State*, int, bool)@plt>
    0x277aed6: mov    r14,rax
    0x277aed9: mov    esi,0x2
    0x277aede: mov    rdi,rbx
    0x277aee1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x277aee6: mov    rdi,r14
    0x277aee9: mov    esi,eax
    0x277aeeb: call   1e3ccc0 <GameCore::Cache::City::Gold::IsBuildingFaithPurchaseEnabled(unsigned int) const@plt>
    0x277aef0: movzx  esi,al
    0x277aef3: mov    rdi,rbx
    0x277aef6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277aefb: mov    eax,0x1
    0x277af00: add    rsp,0x8
    0x277af04: pop    rbx
    0x277af05: pop    r14
    0x277af07: ret
    */
    throw "TODO: reconstruct 0x277aec0";
}
// XP2 pending 0x277af10
int32 GameCore::Cache::Lua::ICityGold::lIsUnitFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x277af10: push   r14
    0x277af12: push   rbx
    0x277af13: push   rax
    0x277af14: mov    rbx,rdi
    0x277af17: mov    esi,0x1
    0x277af1c: mov    edx,0x1
    0x277af21: call   1f40ce0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::GetInstance(lua_State*, int, bool)@plt>
    0x277af26: mov    r14,rax
    0x277af29: mov    esi,0x2
    0x277af2e: mov    rdi,rbx
    0x277af31: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x277af36: mov    rdi,r14
    0x277af39: mov    esi,eax
    0x277af3b: call   1eb3950 <GameCore::Cache::City::Gold::IsUnitFaithPurchaseEnabled(unsigned int) const@plt>
    0x277af40: movzx  esi,al
    0x277af43: mov    rdi,rbx
    0x277af46: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277af4b: mov    eax,0x1
    0x277af50: add    rsp,0x8
    0x277af54: pop    rbx
    0x277af55: pop    r14
    0x277af57: ret
    */
    throw "TODO: reconstruct 0x277af10";
}
#endif // XP2 scaffold
