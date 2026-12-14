
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IMapPlotUnitList
// XP2 pending 0x279a230
GameCore::Cache::Lua::IMapPlotUnitList::IMapPlotUnitList() {
    /* XP2 assembly
    0x279a230: mov    rax,QWORD PTR [rip+0x137f611]        # 3b19848 <vtable for GameCore::Cache::Lua::IMapPlotUnitList+0x629f8>
    0x279a237: add    rax,0x10
    0x279a23b: mov    QWORD PTR [rdi],rax
    0x279a23e: ret
    */
    throw "TODO: reconstruct 0x279a230";
}
// XP2 pending 0x2799f50
void GameCore::Cache::Lua::IMapPlotUnitList::Register(lua_State * L) {
    /* XP2 assembly
    0x2799f50: push   r14
    0x2799f52: push   rbx
    0x2799f53: push   rax
    0x2799f54: mov    r14,QWORD PTR [rip+0x137ec75]        # 3b18bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::ms_pkInitializer-0xe9ff0>
    0x2799f5b: cmp    QWORD PTR [r14],0x0
    0x2799f5f: je     2799f69
    0x2799f61: add    rsp,0x8
    0x2799f65: pop    rbx
    0x2799f66: pop    r14
    0x2799f68: ret
    0x2799f69: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2799f6e: lea    rdx,[rip+0x775f3c]        # 2f0feb1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0x51>
    0x2799f75: mov    edi,0x8
    0x2799f7a: mov    ecx,0x1f
    0x2799f7f: mov    r8d,0x33
    0x2799f85: xor    r9d,r9d
    0x2799f88: mov    esi,eax
    0x2799f8a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2799f8f: mov    rbx,rax
    0x2799f92: mov    QWORD PTR [rbx],0x0
    0x2799f99: mov    rdi,rbx
    0x2799f9c: call   1eded30 <GameCore::Cache::Lua::IMapPlotUnitList::IMapPlotUnitList()@plt>
    0x2799fa1: mov    rdi,QWORD PTR [r14]
    0x2799fa4: mov    QWORD PTR [r14],rbx
    0x2799fa7: test   rdi,rdi
    0x2799faa: je     2799f61
    0x2799fac: add    rsp,0x8
    0x2799fb0: pop    rbx
    0x2799fb1: pop    r14
    0x2799fb3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2799f50";
}
// XP2 pending 0x2799fd0
void GameCore::Cache::Lua::IMapPlotUnitList::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2799fd0: push   rbp
    0x2799fd1: push   rbx
    0x2799fd2: push   rax
    0x2799fd3: mov    ebp,edx
    0x2799fd5: mov    rbx,rsi
    0x2799fd8: mov    rsi,QWORD PTR [rip+0x1387c69]        # 3b21c48 <GameCore::Cache::Lua::IMapPlotUnitList::lUnits(lua_State*)+0x1387c08>
    0x2799fdf: lea    rcx,[rip+0x775f28]        # 2f0ff0e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0xae>
    0x2799fe6: xor    edx,edx
    0x2799fe8: xor    r8d,r8d
    0x2799feb: mov    rdi,rbx
    0x2799fee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2799ff3: lea    rdx,[rip+0x76a7ac]        # 2f047a6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x266>
    0x2799ffa: mov    rdi,rbx
    0x2799ffd: mov    esi,ebp
    0x2799fff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279a004: mov    rsi,QWORD PTR [rip+0x137b89d]        # 3b158a8 <GameCore::Cache::Lua::IMapPlotUnitList::lGetCount(lua_State*)+0x137b818>
    0x279a00b: lea    rcx,[rip+0x771261]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x279a012: xor    edx,edx
    0x279a014: xor    r8d,r8d
    0x279a017: mov    rdi,rbx
    0x279a01a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a01f: lea    rdx,[rip+0x77124e]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x279a026: mov    rdi,rbx
    0x279a029: mov    esi,ebp
    0x279a02b: add    rsp,0x8
    0x279a02f: pop    rbx
    0x279a030: pop    rbp
    0x279a031: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2799fd0";
}
// XP2 pending 0x2799fc0
void GameCore::Cache::Lua::IMapPlotUnitList::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2799fc0: jmp    1f8de20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2799fc0";
}
// XP2 pending 0x27997c0
const char * GameCore::Cache::Lua::IMapPlotUnitList::GetTypeName() {
    /* XP2 assembly
    0x27997c0: lea    rax,[rip+0x776394]        # 2f0fb5b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x21b>
    0x27997c7: ret
    */
    throw "TODO: reconstruct 0x27997c0";
}
// XP2 pending 0x279a040
int32 GameCore::Cache::Lua::IMapPlotUnitList::lUnits(lua_State * L) {
    /* XP2 assembly
    0x279a040: push   rbx
    0x279a041: mov    rbx,rdi
    0x279a044: mov    esi,0x1
    0x279a049: xor    edx,edx
    0x279a04b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a050: mov    rsi,QWORD PTR [rip+0x137dad9]        # 3b17b30 <GameCore::Cache::Lua::IMapPlotUnitList::lUnitsAux(lua_State*)+0x137da70>
    0x279a057: lea    rcx,[rip+0x775eb7]        # 2f0ff15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0xb5>
    0x279a05e: mov    edx,0x1
    0x279a063: xor    r8d,r8d
    0x279a066: mov    rdi,rbx
    0x279a069: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279a06e: mov    esi,0x1
    0x279a073: mov    rdi,rbx
    0x279a076: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a07b: mov    eax,0x2
    0x279a080: pop    rbx
    0x279a081: ret
    */
    throw "TODO: reconstruct 0x279a040";
}
// XP2 pending 0x279a0c0
int32 GameCore::Cache::Lua::IMapPlotUnitList::lUnitsAux(lua_State * L) {
    /* XP2 assembly
    0x279a0c0: push   rbp
    0x279a0c1: push   r15
    0x279a0c3: push   r14
    0x279a0c5: push   r13
    0x279a0c7: push   r12
    0x279a0c9: push   rbx
    0x279a0ca: push   rax
    0x279a0cb: mov    r15,rdi
    0x279a0ce: mov    esi,0x1
    0x279a0d3: mov    edx,0x1
    0x279a0d8: call   1f596c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::GetInstance(lua_State*, int, bool)@plt>
    0x279a0dd: mov    r13,rax
    0x279a0e0: mov    esi,0xffffd8ed
    0x279a0e5: mov    rdi,r15
    0x279a0e8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a0ed: mov    rdi,r15
    0x279a0f0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x279a0f5: mov    ebx,eax
    0x279a0f7: mov    edx,0x1
    0x279a0fc: mov    rdi,r15
    0x279a0ff: mov    esi,ebx
    0x279a101: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x279a106: mov    esi,0xffffffff
    0x279a10b: mov    rdi,r15
    0x279a10e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a113: test   eax,eax
    0x279a115: mov    DWORD PTR [rsp+0x4],ebx
    0x279a119: je     279a12a
    0x279a11b: mov    esi,0x1
    0x279a120: mov    rdi,r15
    0x279a123: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a128: jmp    279a14b
    0x279a12a: mov    esi,0xffffffff
    0x279a12f: mov    rdi,r15
    0x279a132: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279a137: mov    ebx,eax
    0x279a139: mov    esi,0x1
    0x279a13e: mov    rdi,r15
    0x279a141: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a146: cmp    ebx,0xffffffff
    0x279a149: jne    279a158
    0x279a14b: mov    rdi,r13
    0x279a14e: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x279a153: cmp    eax,0x1
    0x279a156: sbb    ebx,ebx
    0x279a158: mov    rdi,r13
    0x279a15b: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x279a160: xor    r12d,r12d
    0x279a163: cmp    ebx,eax
    0x279a165: jae    279a1e0
    0x279a167: movsxd rbx,ebx
    0x279a16a: nop    WORD PTR [rax+rax*1+0x0]
    0x279a170: mov    rdi,r13
    0x279a173: mov    rsi,rbx
    0x279a176: call   1ed8ec0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::at(unsigned long) const@plt>
    0x279a17b: mov    rbp,rax
    0x279a17e: mov    rdi,rbp
    0x279a181: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x279a186: test   al,al
    0x279a188: je     279a1d0
    0x279a18a: mov    rdi,rbp
    0x279a18d: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x279a192: mov    edi,eax
    0x279a194: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x279a199: mov    rdi,rax
    0x279a19c: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x279a1a1: mov    r14,rax
    0x279a1a4: mov    rdi,rbp
    0x279a1a7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x279a1ac: mov    rdi,r14
    0x279a1af: mov    esi,eax
    0x279a1b1: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x279a1b6: mov    rbp,rax
    0x279a1b9: add    rbx,0x1
    0x279a1bd: test   rbp,rbp
    0x279a1c0: je     279a1d4
    0x279a1c2: jmp    279a1e2
    0x279a1c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x279a1d0: add    rbx,0x1
    0x279a1d4: mov    rdi,r13
    0x279a1d7: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x279a1dc: cmp    eax,ebx
    0x279a1de: ja     279a170
    0x279a1e0: xor    ebp,ebp
    0x279a1e2: mov    rdi,r15
    0x279a1e5: mov    esi,ebx
    0x279a1e7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279a1ec: mov    edx,0x1
    0x279a1f1: mov    rdi,r15
    0x279a1f4: mov    esi,DWORD PTR [rsp+0x4]
    0x279a1f8: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a1fd: test   rbp,rbp
    0x279a200: je     279a213
    0x279a202: mov    rdi,r15
    0x279a205: mov    rsi,rbp
    0x279a208: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x279a20d: mov    r12d,0x1
    0x279a213: mov    eax,r12d
    0x279a216: add    rsp,0x8
    0x279a21a: pop    rbx
    0x279a21b: pop    r12
    0x279a21d: pop    r13
    0x279a21f: pop    r14
    0x279a221: pop    r15
    0x279a223: pop    rbp
    0x279a224: ret
    */
    throw "TODO: reconstruct 0x279a0c0";
}
// XP2 pending 0x279a090
int32 GameCore::Cache::Lua::IMapPlotUnitList::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x279a090: push   rbx
    0x279a091: mov    rbx,rdi
    0x279a094: mov    esi,0x1
    0x279a099: mov    edx,0x1
    0x279a09e: call   1f596c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::GetInstance(lua_State*, int, bool)@plt>
    0x279a0a3: mov    rdi,rax
    0x279a0a6: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x279a0ab: mov    rdi,rbx
    0x279a0ae: mov    esi,eax
    0x279a0b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279a0b5: mov    eax,0x1
    0x279a0ba: pop    rbx
    0x279a0bb: ret
    */
    throw "TODO: reconstruct 0x279a090";
}
#endif // XP2 scaffold
