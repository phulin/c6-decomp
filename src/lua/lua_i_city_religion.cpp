
#if 0 // XP2 scaffold
// GameCore::Lua::ICityReligion
// XP2 pending 0x2ca5f60
void GameCore::Lua::ICityReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca5f60: push   rbp
    0x2ca5f61: push   rbx
    0x2ca5f62: push   rax
    0x2ca5f63: mov    ebp,esi
    0x2ca5f65: mov    rbx,rdi
    0x2ca5f68: mov    rsi,QWORD PTR [rip+0xe67af9]        # 3b0da68 <GameCore::Lua::ICityReligion::lGetMajorityReligion(lua_State*)+0xe67728>
    0x2ca5f6f: lea    rcx,[rip+0x2660b8]        # 2f0c02e <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xae>
    0x2ca5f76: xor    edx,edx
    0x2ca5f78: xor    r8d,r8d
    0x2ca5f7b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5f80: lea    rdx,[rip+0x2660a8]        # 2f0c02f <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xaf>
    0x2ca5f87: mov    rdi,rbx
    0x2ca5f8a: mov    esi,ebp
    0x2ca5f8c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5f91: mov    rsi,QWORD PTR [rip+0xe79680]        # 3b1f618 <GameCore::Lua::ICityReligion::lGetActivePantheon(lua_State*)+0xe792c8>
    0x2ca5f98: lea    rcx,[rip+0x2660a4]        # 2f0c043 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xc3>
    0x2ca5f9f: xor    edx,edx
    0x2ca5fa1: xor    r8d,r8d
    0x2ca5fa4: mov    rdi,rbx
    0x2ca5fa7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5fac: lea    rdx,[rip+0x266091]        # 2f0c044 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xc4>
    0x2ca5fb3: mov    rdi,rbx
    0x2ca5fb6: mov    esi,ebp
    0x2ca5fb8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5fbd: mov    rsi,QWORD PTR [rip+0xe61064]        # 3b07028 <GameCore::Lua::ICityReligion::lGetNumFollowers(lua_State*)+0xe60f58>
    0x2ca5fc4: lea    rcx,[rip+0x2d56da]        # 2f7b6a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x45>
    0x2ca5fcb: xor    edx,edx
    0x2ca5fcd: xor    r8d,r8d
    0x2ca5fd0: mov    rdi,rbx
    0x2ca5fd3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5fd8: lea    rdx,[rip+0x2d56c7]        # 2f7b6a6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x46>
    0x2ca5fdf: mov    rdi,rbx
    0x2ca5fe2: mov    esi,ebp
    0x2ca5fe4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5fe9: mov    rsi,QWORD PTR [rip+0xe68448]        # 3b0e438 <GameCore::Lua::ICityReligion::lAddOneFollower(lua_State*)+0xe68318>
    0x2ca5ff0: lea    rcx,[rip+0x2d56bf]        # 2f7b6b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x56>
    0x2ca5ff7: xor    edx,edx
    0x2ca5ff9: xor    r8d,r8d
    0x2ca5ffc: mov    rdi,rbx
    0x2ca5fff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca6004: lea    rdx,[rip+0x2d56ac]        # 2f7b6b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x57>
    0x2ca600b: mov    rdi,rbx
    0x2ca600e: mov    esi,ebp
    0x2ca6010: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca6015: mov    rsi,QWORD PTR [rip+0xe69eb4]        # 3b0fed0 <GameCore::Lua::ICityReligion::lSetAllCityToReligion(lua_State*)+0xe69d70>
    0x2ca601c: lea    rcx,[rip+0x2d56a3]        # 2f7b6c6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x66>
    0x2ca6023: xor    edx,edx
    0x2ca6025: xor    r8d,r8d
    0x2ca6028: mov    rdi,rbx
    0x2ca602b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca6030: lea    rdx,[rip+0x2d5690]        # 2f7b6c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x67>
    0x2ca6037: mov    rdi,rbx
    0x2ca603a: mov    esi,ebp
    0x2ca603c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca6041: mov    rsi,QWORD PTR [rip+0xe76348]        # 3b1c390 <GameCore::Lua::ICityReligion::lAddReligiousPressure(lua_State*)+0xe761f0>
    0x2ca6048: lea    rcx,[rip+0x2d568d]        # 2f7b6dc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x7c>
    0x2ca604f: xor    edx,edx
    0x2ca6051: xor    r8d,r8d
    0x2ca6054: mov    rdi,rbx
    0x2ca6057: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca605c: lea    rdx,[rip+0x2d567a]        # 2f7b6dd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x7d>
    0x2ca6063: mov    rdi,rbx
    0x2ca6066: mov    esi,ebp
    0x2ca6068: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca606d: mov    rsi,QWORD PTR [rip+0xe7251c]        # 3b18590 <GameCore::Lua::ICityReligion::lRemoveOtherReligions(lua_State*)+0xe72360>
    0x2ca6074: lea    rcx,[rip+0x2d5677]        # 2f7b6f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x92>
    0x2ca607b: xor    edx,edx
    0x2ca607d: xor    r8d,r8d
    0x2ca6080: mov    rdi,rbx
    0x2ca6083: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca6088: lea    rdx,[rip+0x2d5664]        # 2f7b6f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x93>
    0x2ca608f: mov    rdi,rbx
    0x2ca6092: mov    esi,ebp
    0x2ca6094: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca6099: mov    rsi,QWORD PTR [rip+0xe75288]        # 3b1b328 <GameCore::Lua::ICityReligion::lRemovePressureOneReligion(lua_State*)+0xe75088>
    0x2ca60a0: lea    rcx,[rip+0x2d5661]        # 2f7b708 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0xa8>
    0x2ca60a7: xor    edx,edx
    0x2ca60a9: xor    r8d,r8d
    0x2ca60ac: mov    rdi,rbx
    0x2ca60af: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca60b4: lea    rdx,[rip+0x2d564e]        # 2f7b709 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0xa9>
    0x2ca60bb: mov    rdi,rbx
    0x2ca60be: mov    esi,ebp
    0x2ca60c0: add    rsp,0x8
    0x2ca60c4: pop    rbx
    0x2ca60c5: pop    rbp
    0x2ca60c6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca5f60";
}
// XP2 pending 0x2ca6320
void GameCore::Lua::ICityReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca6320: jmp    1e83a00 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca6320";
}
// XP2 pending 0x2ca6330
const char * GameCore::Lua::ICityReligion::GetTypeName() {
    /* XP2 assembly
    0x2ca6330: lea    rax,[rip+0x263ce7]        # 2f0a01e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x30e>
    0x2ca6337: ret
    */
    throw "TODO: reconstruct 0x2ca6330";
}
// XP2 pending 0x2ca6340
int32 GameCore::Lua::ICityReligion::lGetMajorityReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca6340: mov    rsi,QWORD PTR [rip+0xe6cae9]        # 3b12e30 <GameCore::City::Religion::GetMajorityReligion() const+0x1b103b0>
    0x2ca6347: xor    edx,edx
    0x2ca6349: jmp    1f4d780 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca6340";
}
// XP2 pending 0x2ca6350
int32 GameCore::Lua::ICityReligion::lGetActivePantheon(lua_State * L) {
    /* XP2 assembly
    0x2ca6350: mov    rsi,QWORD PTR [rip+0xe66599]        # 3b0c8f0 <GameCore::City::Religion::GetActivePantheon() const+0x12494d0>
    0x2ca6357: xor    edx,edx
    0x2ca6359: jmp    1e63b80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca6350";
}
// XP2 pending 0x2ca60d0
int32 GameCore::Lua::ICityReligion::lGetNumFollowers(lua_State * L) {
    /* XP2 assembly
    0x2ca60d0: push   r14
    0x2ca60d2: push   rbx
    0x2ca60d3: push   rax
    0x2ca60d4: mov    rbx,rdi
    0x2ca60d7: mov    esi,0x1
    0x2ca60dc: mov    edx,0x1
    0x2ca60e1: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca60e6: mov    r14,rax
    0x2ca60e9: mov    esi,0x2
    0x2ca60ee: mov    rdi,rbx
    0x2ca60f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca60f6: mov    rdi,r14
    0x2ca60f9: mov    esi,eax
    0x2ca60fb: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x2ca6100: mov    rdi,rbx
    0x2ca6103: mov    esi,eax
    0x2ca6105: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca610a: mov    eax,0x1
    0x2ca610f: add    rsp,0x8
    0x2ca6113: pop    rbx
    0x2ca6114: pop    r14
    0x2ca6116: ret
    */
    throw "TODO: reconstruct 0x2ca60d0";
}
// XP2 pending 0x2ca6120
int32 GameCore::Lua::ICityReligion::lAddOneFollower(lua_State * L) {
    /* XP2 assembly
    0x2ca6120: push   r14
    0x2ca6122: push   rbx
    0x2ca6123: push   rax
    0x2ca6124: mov    rbx,rdi
    0x2ca6127: mov    esi,0x1
    0x2ca612c: mov    edx,0x1
    0x2ca6131: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca6136: mov    r14,rax
    0x2ca6139: mov    esi,0x2
    0x2ca613e: mov    rdi,rbx
    0x2ca6141: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6146: mov    rdi,r14
    0x2ca6149: mov    esi,eax
    0x2ca614b: call   1f889a0 <GameCore::City::Religion::AddOneFollower(GameCore::ReligionTypes)@plt>
    0x2ca6150: xor    eax,eax
    0x2ca6152: add    rsp,0x8
    0x2ca6156: pop    rbx
    0x2ca6157: pop    r14
    0x2ca6159: ret
    */
    throw "TODO: reconstruct 0x2ca6120";
}
// XP2 pending 0x2ca6160
int32 GameCore::Lua::ICityReligion::lSetAllCityToReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca6160: push   r14
    0x2ca6162: push   rbx
    0x2ca6163: push   rax
    0x2ca6164: mov    rbx,rdi
    0x2ca6167: mov    esi,0x1
    0x2ca616c: mov    edx,0x1
    0x2ca6171: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca6176: mov    r14,rax
    0x2ca6179: mov    esi,0x2
    0x2ca617e: mov    rdi,rbx
    0x2ca6181: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6186: mov    rdi,r14
    0x2ca6189: mov    esi,eax
    0x2ca618b: call   1e22cf0 <GameCore::City::Religion::SetAllCityToReligion(GameCore::ReligionTypes)@plt>
    0x2ca6190: xor    eax,eax
    0x2ca6192: add    rsp,0x8
    0x2ca6196: pop    rbx
    0x2ca6197: pop    r14
    0x2ca6199: ret
    */
    throw "TODO: reconstruct 0x2ca6160";
}
// XP2 pending 0x2ca61a0
int32 GameCore::Lua::ICityReligion::lAddReligiousPressure(lua_State * L) {
    /* XP2 assembly
    0x2ca61a0: push   rbp
    0x2ca61a1: push   r15
    0x2ca61a3: push   r14
    0x2ca61a5: push   r13
    0x2ca61a7: push   r12
    0x2ca61a9: push   rbx
    0x2ca61aa: push   rax
    0x2ca61ab: mov    rbx,rdi
    0x2ca61ae: mov    esi,0x1
    0x2ca61b3: mov    edx,0x1
    0x2ca61b8: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca61bd: mov    r14,rax
    0x2ca61c0: mov    esi,0x2
    0x2ca61c5: mov    rdi,rbx
    0x2ca61c8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61cd: mov    r15d,eax
    0x2ca61d0: mov    esi,0x3
    0x2ca61d5: mov    rdi,rbx
    0x2ca61d8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61dd: mov    r12d,eax
    0x2ca61e0: mov    esi,0x4
    0x2ca61e5: mov    rdi,rbx
    0x2ca61e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61ed: mov    ebp,eax
    0x2ca61ef: mov    esi,0x5
    0x2ca61f4: mov    rdi,rbx
    0x2ca61f7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca61fc: mov    ebx,eax
    0x2ca61fe: mov    r13,rsp
    0x2ca6201: mov    rdi,r13
    0x2ca6204: mov    esi,ebp
    0x2ca6206: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ca620b: mov    rdi,r14
    0x2ca620e: mov    esi,r15d
    0x2ca6211: mov    edx,r12d
    0x2ca6214: mov    rcx,r13
    0x2ca6217: mov    r8d,ebx
    0x2ca621a: call   1ecf4f0 <GameCore::City::Religion::AddReligiousPressure(GameCore::City::ReligiousFollowerChangeReason, GameCore::ReligionTypes, FixedPointT<8u>, GameCore::PlayerTypes)@plt>
    0x2ca621f: xor    eax,eax
    0x2ca6221: add    rsp,0x8
    0x2ca6225: pop    rbx
    0x2ca6226: pop    r12
    0x2ca6228: pop    r13
    0x2ca622a: pop    r14
    0x2ca622c: pop    r15
    0x2ca622e: pop    rbp
    0x2ca622f: ret
    */
    throw "TODO: reconstruct 0x2ca61a0";
}
// XP2 pending 0x2ca6230
int32 GameCore::Lua::ICityReligion::lRemoveOtherReligions(lua_State * L) {
    /* XP2 assembly
    0x2ca6230: push   rbp
    0x2ca6231: push   r15
    0x2ca6233: push   r14
    0x2ca6235: push   rbx
    0x2ca6236: push   rax
    0x2ca6237: mov    rbx,rdi
    0x2ca623a: mov    esi,0x1
    0x2ca623f: mov    edx,0x1
    0x2ca6244: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca6249: mov    r14,rax
    0x2ca624c: mov    esi,0x2
    0x2ca6251: mov    rdi,rbx
    0x2ca6254: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6259: mov    r15d,eax
    0x2ca625c: mov    esi,0x3
    0x2ca6261: mov    rdi,rbx
    0x2ca6264: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6269: mov    ebp,eax
    0x2ca626b: mov    esi,0x4
    0x2ca6270: mov    rdi,rbx
    0x2ca6273: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca6278: mov    rdi,r14
    0x2ca627b: mov    esi,r15d
    0x2ca627e: mov    edx,ebp
    0x2ca6280: mov    ecx,eax
    0x2ca6282: call   1f5bcb0 <GameCore::City::Religion::RemoveOtherReligions(GameCore::ReligionTypes, int, GameCore::PlayerTypes)@plt>
    0x2ca6287: xor    eax,eax
    0x2ca6289: add    rsp,0x8
    0x2ca628d: pop    rbx
    0x2ca628e: pop    r14
    0x2ca6290: pop    r15
    0x2ca6292: pop    rbp
    0x2ca6293: ret
    */
    throw "TODO: reconstruct 0x2ca6230";
}
// XP2 pending 0x2ca62a0
int32 GameCore::Lua::ICityReligion::lRemovePressureOneReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca62a0: push   rbp
    0x2ca62a1: push   r15
    0x2ca62a3: push   r14
    0x2ca62a5: push   r12
    0x2ca62a7: push   rbx
    0x2ca62a8: sub    rsp,0x10
    0x2ca62ac: mov    rbx,rdi
    0x2ca62af: mov    esi,0x1
    0x2ca62b4: mov    edx,0x1
    0x2ca62b9: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca62be: mov    r14,rax
    0x2ca62c1: mov    esi,0x2
    0x2ca62c6: mov    rdi,rbx
    0x2ca62c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca62ce: mov    r15d,eax
    0x2ca62d1: mov    esi,0x3
    0x2ca62d6: mov    rdi,rbx
    0x2ca62d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca62de: mov    ebp,eax
    0x2ca62e0: mov    esi,0x4
    0x2ca62e5: mov    rdi,rbx
    0x2ca62e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca62ed: mov    ebx,eax
    0x2ca62ef: lea    r12,[rsp+0x8]
    0x2ca62f4: mov    rdi,r12
    0x2ca62f7: mov    esi,ebp
    0x2ca62f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2ca62fe: mov    rdi,r14
    0x2ca6301: mov    esi,r15d
    0x2ca6304: mov    rdx,r12
    0x2ca6307: mov    ecx,ebx
    0x2ca6309: call   1e063a0 <GameCore::City::Religion::RemovePressureOneReligion(GameCore::ReligionTypes, FixedPointT<8u>, GameCore::PlayerTypes)@plt>
    0x2ca630e: xor    eax,eax
    0x2ca6310: add    rsp,0x10
    0x2ca6314: pop    rbx
    0x2ca6315: pop    r12
    0x2ca6317: pop    r14
    0x2ca6319: pop    r15
    0x2ca631b: pop    rbp
    0x2ca631c: ret
    */
    throw "TODO: reconstruct 0x2ca62a0";
}
#endif // XP2 scaffold
