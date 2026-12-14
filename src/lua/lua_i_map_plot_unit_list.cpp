
#if 0 // XP2 scaffold
// GameCore::Lua::IMapPlotUnitList
// XP2 pending 0x2cca200
void GameCore::Lua::IMapPlotUnitList::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cca200: push   rbp
    0x2cca201: push   rbx
    0x2cca202: push   rax
    0x2cca203: mov    ebp,esi
    0x2cca205: mov    rbx,rdi
    0x2cca208: mov    rsi,QWORD PTR [rip+0xe4cd31]        # 3b16f40 <GameCore::Lua::IMapPlotUnitList::lUnits(lua_State*)+0xe4ccb0>
    0x2cca20f: lea    rcx,[rip+0x245cf8]        # 2f0ff0e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0xae>
    0x2cca216: xor    edx,edx
    0x2cca218: xor    r8d,r8d
    0x2cca21b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca220: lea    rdx,[rip+0x23a57f]        # 2f047a6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x266>
    0x2cca227: mov    rdi,rbx
    0x2cca22a: mov    esi,ebp
    0x2cca22c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca231: mov    rsi,QWORD PTR [rip+0xe50c48]        # 3b1ae80 <GameCore::Lua::IMapPlotUnitList::lUnitsAux(lua_State*)+0xe50ba0>
    0x2cca238: lea    rcx,[rip+0x245cd6]        # 2f0ff15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0xb5>
    0x2cca23f: xor    edx,edx
    0x2cca241: xor    r8d,r8d
    0x2cca244: mov    rdi,rbx
    0x2cca247: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca24c: lea    rdx,[rip+0x245cc3]        # 2f0ff16 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0xb6>
    0x2cca253: mov    rdi,rbx
    0x2cca256: mov    esi,ebp
    0x2cca258: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca25d: mov    rsi,QWORD PTR [rip+0xe4d6bc]        # 3b17920 <GameCore::Lua::IMapPlotUnitList::lGetCount(lua_State*)+0xe4d4d0>
    0x2cca264: lea    rcx,[rip+0x241008]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x2cca26b: xor    edx,edx
    0x2cca26d: xor    r8d,r8d
    0x2cca270: mov    rdi,rbx
    0x2cca273: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca278: lea    rdx,[rip+0x240ff5]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2cca27f: mov    rdi,rbx
    0x2cca282: mov    esi,ebp
    0x2cca284: add    rsp,0x8
    0x2cca288: pop    rbx
    0x2cca289: pop    rbp
    0x2cca28a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cca200";
}
// XP2 pending 0x2cca480
void GameCore::Lua::IMapPlotUnitList::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cca480: jmp    1ec2790 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cca480";
}
// XP2 pending 0x2cc4d50
const char * GameCore::Lua::IMapPlotUnitList::GetTypeName() {
    /* XP2 assembly
    0x2cc4d50: lea    rax,[rip+0x24ae09]        # 2f0fb60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x220>
    0x2cc4d57: ret
    */
    throw "TODO: reconstruct 0x2cc4d50";
}
// XP2 pending 0x2cca290
int32 GameCore::Lua::IMapPlotUnitList::lUnits(lua_State * L) {
    /* XP2 assembly
    0x2cca290: push   rbx
    0x2cca291: mov    rbx,rdi
    0x2cca294: mov    esi,0x1
    0x2cca299: xor    edx,edx
    0x2cca29b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cca2a0: mov    rsi,QWORD PTR [rip+0xe50bd9]        # 3b1ae80 <GameCore::Lua::IMapPlotUnitList::lUnitsAux(lua_State*)+0xe50ba0>
    0x2cca2a7: lea    rcx,[rip+0x245c67]        # 2f0ff15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>+0xb5>
    0x2cca2ae: mov    edx,0x1
    0x2cca2b3: xor    r8d,r8d
    0x2cca2b6: mov    rdi,rbx
    0x2cca2b9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca2be: mov    esi,0x1
    0x2cca2c3: mov    rdi,rbx
    0x2cca2c6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cca2cb: mov    eax,0x2
    0x2cca2d0: pop    rbx
    0x2cca2d1: ret
    */
    throw "TODO: reconstruct 0x2cca290";
}
// XP2 pending 0x2cca2e0
int32 GameCore::Lua::IMapPlotUnitList::lUnitsAux(lua_State * L) {
    /* XP2 assembly
    0x2cca2e0: push   rbp
    0x2cca2e1: push   r15
    0x2cca2e3: push   r14
    0x2cca2e5: push   r13
    0x2cca2e7: push   r12
    0x2cca2e9: push   rbx
    0x2cca2ea: push   rax
    0x2cca2eb: mov    r15,rdi
    0x2cca2ee: mov    esi,0x1
    0x2cca2f3: mov    edx,0x1
    0x2cca2f8: call   1ea7570 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca2fd: mov    r13,rax
    0x2cca300: mov    esi,0xffffd8ed
    0x2cca305: mov    rdi,r15
    0x2cca308: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cca30d: mov    rdi,r15
    0x2cca310: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cca315: mov    ebx,eax
    0x2cca317: mov    edx,0x1
    0x2cca31c: mov    rdi,r15
    0x2cca31f: mov    esi,ebx
    0x2cca321: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cca326: mov    esi,0xffffffff
    0x2cca32b: mov    rdi,r15
    0x2cca32e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cca333: test   eax,eax
    0x2cca335: mov    DWORD PTR [rsp+0x4],ebx
    0x2cca339: je     2cca34a
    0x2cca33b: mov    esi,0x1
    0x2cca340: mov    rdi,r15
    0x2cca343: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cca348: jmp    2cca36b
    0x2cca34a: mov    esi,0xffffffff
    0x2cca34f: mov    rdi,r15
    0x2cca352: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cca357: mov    ebx,eax
    0x2cca359: mov    esi,0x1
    0x2cca35e: mov    rdi,r15
    0x2cca361: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cca366: cmp    ebx,0xffffffff
    0x2cca369: jne    2cca378
    0x2cca36b: mov    rdi,r13
    0x2cca36e: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2cca373: cmp    eax,0x1
    0x2cca376: sbb    ebx,ebx
    0x2cca378: mov    rdi,r13
    0x2cca37b: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2cca380: xor    r12d,r12d
    0x2cca383: cmp    ebx,eax
    0x2cca385: jae    2cca400
    0x2cca387: movsxd rbx,ebx
    0x2cca38a: nop    WORD PTR [rax+rax*1+0x0]
    0x2cca390: mov    rdi,r13
    0x2cca393: mov    rsi,rbx
    0x2cca396: call   1ed8ec0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::at(unsigned long) const@plt>
    0x2cca39b: mov    rbp,rax
    0x2cca39e: mov    rdi,rbp
    0x2cca3a1: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2cca3a6: test   al,al
    0x2cca3a8: je     2cca3f0
    0x2cca3aa: mov    rdi,rbp
    0x2cca3ad: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2cca3b2: mov    edi,eax
    0x2cca3b4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2cca3b9: mov    rdi,rax
    0x2cca3bc: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2cca3c1: mov    r14,rax
    0x2cca3c4: mov    rdi,rbp
    0x2cca3c7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cca3cc: mov    rdi,r14
    0x2cca3cf: mov    esi,eax
    0x2cca3d1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2cca3d6: mov    rbp,rax
    0x2cca3d9: add    rbx,0x1
    0x2cca3dd: test   rbp,rbp
    0x2cca3e0: je     2cca3f4
    0x2cca3e2: jmp    2cca402
    0x2cca3e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cca3f0: add    rbx,0x1
    0x2cca3f4: mov    rdi,r13
    0x2cca3f7: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2cca3fc: cmp    eax,ebx
    0x2cca3fe: ja     2cca390
    0x2cca400: xor    ebp,ebp
    0x2cca402: mov    rdi,r15
    0x2cca405: mov    esi,ebx
    0x2cca407: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cca40c: mov    edx,0x1
    0x2cca411: mov    rdi,r15
    0x2cca414: mov    esi,DWORD PTR [rsp+0x4]
    0x2cca418: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cca41d: test   rbp,rbp
    0x2cca420: je     2cca433
    0x2cca422: mov    rdi,r15
    0x2cca425: mov    rsi,rbp
    0x2cca428: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cca42d: mov    r12d,0x1
    0x2cca433: mov    eax,r12d
    0x2cca436: add    rsp,0x8
    0x2cca43a: pop    rbx
    0x2cca43b: pop    r12
    0x2cca43d: pop    r13
    0x2cca43f: pop    r14
    0x2cca441: pop    r15
    0x2cca443: pop    rbp
    0x2cca444: ret
    */
    throw "TODO: reconstruct 0x2cca2e0";
}
// XP2 pending 0x2cca450
int32 GameCore::Lua::IMapPlotUnitList::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cca450: push   rbx
    0x2cca451: mov    rbx,rdi
    0x2cca454: mov    esi,0x1
    0x2cca459: mov    edx,0x1
    0x2cca45e: call   1ea7570 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca463: mov    rdi,rax
    0x2cca466: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2cca46b: mov    rdi,rbx
    0x2cca46e: mov    esi,eax
    0x2cca470: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cca475: mov    eax,0x1
    0x2cca47a: pop    rbx
    0x2cca47b: ret
    */
    throw "TODO: reconstruct 0x2cca450";
}
#endif // XP2 scaffold
