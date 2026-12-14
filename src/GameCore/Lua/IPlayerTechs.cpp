#include "GameCore/Lua/IPlayerTechs.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdcc30
void IPlayerTechs::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "ResearchQueue", lResearchQueue);
    GameCore::Lua::detail::setMethod(L, t, "ResearchQueueAux", lResearchQueueAux);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceYield", lGetScienceYield);
    GameCore::Lua::detail::setMethod(L, t, "IsResearchingTech", lIsResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchingTech", lGetResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchCost", lGetResearchCost);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchProgress", lGetResearchProgress);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsLeft", lGetTurnsLeft);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsToResearch", lGetTurnsToResearch);
    GameCore::Lua::detail::setMethod(L, t, "CanResearch", lCanResearch);
    GameCore::Lua::detail::setMethod(L, t, "HasTech", lHasTech);
    GameCore::Lua::detail::setMethod(L, t, "SetTech", lSetTech);
    GameCore::Lua::detail::setMethod(L, t, "HasBoostBeenTriggered", lHasBoostBeenTriggered);
    GameCore::Lua::detail::setMethod(L, t, "TriggerBoost", lTriggerBoost);
    GameCore::Lua::detail::setMethod(L, t, "ReverseBoost", lReverseBoost);
    GameCore::Lua::detail::setMethod(L, t, "SetResearchProgress", lSetResearchProgress);
    GameCore::Lua::detail::setMethod(L, t, "SetResearchingTech", lSetResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "ChangeCurrentResearchProgress", lChangeCurrentResearchProgress);
}

// XP2 pending 0x2cdcf60
int32_t IPlayerTechs::lResearchQueue(lua_State * L) {
    /* XP2 assembly
    0x2cdcf60: push   rbx
    0x2cdcf61: mov    rbx,rdi
    0x2cdcf64: mov    esi,0x1
    0x2cdcf69: xor    edx,edx
    0x2cdcf6b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdcf70: mov    rsi,QWORD PTR [rip+0xe2d439]        # 3b0a3b0 <GameCore::Lua::IPlayerTechs::lResearchQueueAux(lua_State*)+0xe2d400>
    0x2cdcf77: lea    rcx,[rip+0x2354fc]        # 2f1247a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x18a>
    0x2cdcf7e: mov    edx,0x1
    0x2cdcf83: xor    r8d,r8d
    0x2cdcf86: mov    rdi,rbx
    0x2cdcf89: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdcf8e: mov    esi,0x1
    0x2cdcf93: mov    rdi,rbx
    0x2cdcf96: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdcf9b: mov    eax,0x2
    0x2cdcfa0: pop    rbx
    0x2cdcfa1: ret
    */
    xp2::unimplemented(0x2cdcf60);
}

// XP2 pending 0x2cdcfb0
int32_t IPlayerTechs::lResearchQueueAux(lua_State * L) {
    /* XP2 assembly
    0x2cdcfb0: push   rbp
    0x2cdcfb1: push   r15
    0x2cdcfb3: push   r14
    0x2cdcfb5: push   r12
    0x2cdcfb7: push   rbx
    0x2cdcfb8: mov    rbx,rdi
    0x2cdcfbb: mov    esi,0x1
    0x2cdcfc0: mov    edx,0x1
    0x2cdcfc5: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdcfca: mov    r15,rax
    0x2cdcfcd: mov    esi,0xffffd8ed
    0x2cdcfd2: mov    rdi,rbx
    0x2cdcfd5: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdcfda: mov    rdi,rbx
    0x2cdcfdd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdcfe2: mov    r12d,eax
    0x2cdcfe5: mov    edx,0x1
    0x2cdcfea: mov    rdi,rbx
    0x2cdcfed: mov    esi,r12d
    0x2cdcff0: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cdcff5: mov    esi,0xffffffff
    0x2cdcffa: mov    rdi,rbx
    0x2cdcffd: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cdd002: xor    r14d,r14d
    0x2cdd005: mov    ebp,0x0
    0x2cdd00a: test   eax,eax
    0x2cdd00c: jle    2cdd020
    0x2cdd00e: mov    esi,0xffffffff
    0x2cdd013: mov    rdi,rbx
    0x2cdd016: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd01b: mov    ebp,eax
    0x2cdd01d: add    ebp,0x1
    0x2cdd020: mov    rdi,r15
    0x2cdd023: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x2cdd028: mov    rdi,rax
    0x2cdd02b: mov    esi,ebp
    0x2cdd02d: call   1f33f50 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetAt(unsigned int) const@plt>
    0x2cdd032: mov    r15,rax
    0x2cdd035: mov    esi,0x1
    0x2cdd03a: mov    rdi,rbx
    0x2cdd03d: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cdd042: mov    rdi,rbx
    0x2cdd045: mov    esi,ebp
    0x2cdd047: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd04c: mov    edx,0x1
    0x2cdd051: mov    rdi,rbx
    0x2cdd054: mov    esi,r12d
    0x2cdd057: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cdd05c: test   r15,r15
    0x2cdd05f: je     2cdd072
    0x2cdd061: mov    esi,DWORD PTR [r15]
    0x2cdd064: mov    rdi,rbx
    0x2cdd067: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd06c: mov    r14d,0x1
    0x2cdd072: mov    eax,r14d
    0x2cdd075: pop    rbx
    0x2cdd076: pop    r12
    0x2cdd078: pop    r14
    0x2cdd07a: pop    r15
    0x2cdd07c: pop    rbp
    0x2cdd07d: ret
    */
    xp2::unimplemented(0x2cdcfb0);
}

// XP2 pending 0x2cdd080
int32_t IPlayerTechs::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x2cdd080: push   rbx
    0x2cdd081: mov    rbx,rdi
    0x2cdd084: mov    esi,0x1
    0x2cdd089: mov    edx,0x1
    0x2cdd08e: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd093: mov    rdi,rax
    0x2cdd096: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x2cdd09b: mov    rdi,rbx
    0x2cdd09e: mov    esi,eax
    0x2cdd0a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd0a5: mov    eax,0x1
    0x2cdd0aa: pop    rbx
    0x2cdd0ab: ret
    */
    xp2::unimplemented(0x2cdd080);
}

// XP2 pending 0x2cdd0b0
int32_t IPlayerTechs::lGetTurnsToResearch(lua_State * L) {
    /* XP2 assembly
    0x2cdd0b0: push   r14
    0x2cdd0b2: push   rbx
    0x2cdd0b3: push   rax
    0x2cdd0b4: mov    rbx,rdi
    0x2cdd0b7: mov    esi,0x1
    0x2cdd0bc: mov    edx,0x1
    0x2cdd0c1: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd0c6: mov    r14,rax
    0x2cdd0c9: mov    esi,0x2
    0x2cdd0ce: mov    rdi,rbx
    0x2cdd0d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd0d6: mov    rdi,r14
    0x2cdd0d9: mov    esi,eax
    0x2cdd0db: call   1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2cdd0e0: mov    rdi,rbx
    0x2cdd0e3: mov    esi,eax
    0x2cdd0e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdd0ea: mov    eax,0x1
    0x2cdd0ef: add    rsp,0x8
    0x2cdd0f3: pop    rbx
    0x2cdd0f4: pop    r14
    0x2cdd0f6: ret
    */
    xp2::unimplemented(0x2cdd0b0);
}

// XP2 pending 0x2cdd100
int32_t IPlayerTechs::lSetResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd100: push   rbp
    0x2cdd101: push   r15
    0x2cdd103: push   r14
    0x2cdd105: push   rbx
    0x2cdd106: sub    rsp,0x58
    0x2cdd10a: mov    rbx,rdi
    0x2cdd10d: mov    esi,0x1
    0x2cdd112: mov    edx,0x1
    0x2cdd117: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd11c: mov    r14,rax
    0x2cdd11f: mov    esi,0x2
    0x2cdd124: mov    rdi,rbx
    0x2cdd127: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cdd12c: test   eax,eax
    0x2cdd12e: je     2cdd1c1
    0x2cdd134: mov    rbp,rsp
    0x2cdd137: mov    rdi,rbp
    0x2cdd13a: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cdd13f: mov    esi,0x2
    0x2cdd144: mov    rdi,rbx
    0x2cdd147: mov    rdx,rbp
    0x2cdd14a: call   1f78030 <GameCore::Lua::Utility::GetNumberOrHashArray(lua_State*, int, eastl::vector<int, eastl::allocator>&)@plt>
    0x2cdd14f: mov    rdi,rsp
    0x2cdd152: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cdd157: test   eax,eax
    0x2cdd159: je     2cdd1b7
    0x2cdd15b: mov    r15,rsp
    0x2cdd15e: mov    rdi,r15
    0x2cdd161: call   1ea0300 <eastl::vector<int, eastl::allocator>::data()@plt>
    0x2cdd166: mov    rbp,rax
    0x2cdd169: mov    rdi,r15
    0x2cdd16c: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cdd171: lea    rdi,[rsp+0x20]
    0x2cdd176: mov    rsi,rbp
    0x2cdd179: mov    edx,eax
    0x2cdd17b: call   1e8c610 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Queue(GameCore::TechTypes const*, unsigned int)@plt>
    0x2cdd180: mov    rdi,rbx
    0x2cdd183: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdd188: xor    ecx,ecx
    0x2cdd18a: cmp    eax,0x3
    0x2cdd18d: jl     2cdd19e
    0x2cdd18f: mov    esi,0x3
    0x2cdd194: mov    rdi,rbx
    0x2cdd197: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd19c: mov    ecx,eax
    0x2cdd19e: lea    rsi,[rsp+0x20]
    0x2cdd1a3: mov    rdi,r14
    0x2cdd1a6: mov    edx,ecx
    0x2cdd1a8: call   1f98340 <GameCore::Player::Techs::SetResearchingTech(GameCore::Utilities::Queue<GameCore::TechTypes, 4> const&, GameCore::Player::Techs::InsertMode)@plt>
    0x2cdd1ad: lea    rdi,[rsp+0x20]
    0x2cdd1b2: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x2cdd1b7: mov    rdi,rsp
    0x2cdd1ba: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cdd1bf: jmp    2cdd1f8
    0x2cdd1c1: mov    esi,0x2
    0x2cdd1c6: mov    rdi,rbx
    0x2cdd1c9: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdd1ce: mov    ebp,eax
    0x2cdd1d0: mov    rdi,rbx
    0x2cdd1d3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cdd1d8: xor    edx,edx
    0x2cdd1da: cmp    eax,0x3
    0x2cdd1dd: jl     2cdd1ee
    0x2cdd1df: mov    esi,0x3
    0x2cdd1e4: mov    rdi,rbx
    0x2cdd1e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd1ec: mov    edx,eax
    0x2cdd1ee: mov    rdi,r14
    0x2cdd1f1: mov    esi,ebp
    0x2cdd1f3: call   1fb7080 <GameCore::Player::Techs::SetResearchingTech(GameCore::TechTypes, GameCore::Player::Techs::InsertMode)@plt>
    0x2cdd1f8: mov    esi,0x2
    0x2cdd1fd: mov    rdi,rbx
    0x2cdd200: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdd205: mov    eax,0x1
    0x2cdd20a: add    rsp,0x58
    0x2cdd20e: pop    rbx
    0x2cdd20f: pop    r14
    0x2cdd211: pop    r15
    0x2cdd213: pop    rbp
    0x2cdd214: ret
    0x2cdd215: jmp    2cdd217
    0x2cdd217: mov    rbx,rax
    0x2cdd21a: jmp    2cdd229
    0x2cdd21c: mov    rbx,rax
    0x2cdd21f: lea    rdi,[rsp+0x20]
    0x2cdd224: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x2cdd229: mov    rdi,rsp
    0x2cdd22c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cdd231: mov    rdi,rbx
    0x2cdd234: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cdd100);
}

// XP2 pending 0x2cdd250
int32_t IPlayerTechs::lGetScienceYield(lua_State * L) {
    /* XP2 assembly
    0x2cdd250: mov    rsi,QWORD PTR [rip+0xe37c91]        # 3b14ee8 <GameCore::Player::Techs::GetScienceYield() const+0xf8a4e8>
    0x2cdd257: xor    edx,edx
    0x2cdd259: jmp    1ef0030 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Techs::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdd250);
}

// XP2 pending 0x2cdd260
int32_t IPlayerTechs::lIsResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd260: mov    rsi,QWORD PTR [rip+0xe35aa9]        # 3b12d10 <GameCore::Player::Techs::IsResearchingTech(GameCore::TechTypes)+0xf87480>
    0x2cdd267: xor    edx,edx
    0x2cdd269: jmp    1e9e260 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes))@plt>
    */
    xp2::unimplemented(0x2cdd260);
}

// XP2 pending 0x2cdd270
int32_t IPlayerTechs::lGetResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd270: mov    rsi,QWORD PTR [rip+0xe3cc09]        # 3b19e80 <GameCore::Player::Techs::GetResearchingTech() const+0xf8f430>
    0x2cdd277: xor    edx,edx
    0x2cdd279: jmp    1efb240 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State*, GameCore::TechTypes (GameCore::Player::Techs::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdd270);
}

// XP2 pending 0x2cdd280
int32_t IPlayerTechs::lGetResearchCost(lua_State * L) {
    /* XP2 assembly
    0x2cdd280: mov    rsi,QWORD PTR [rip+0xe39b59]        # 3b16de0 <GameCore::Player::Techs::GetResearchCost(GameCore::TechTypes) const+0xf8c130>
    0x2cdd287: xor    edx,edx
    0x2cdd289: jmp    1ede9e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<int, GameCore::TechTypes>(lua_State*, int (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdd280);
}

// XP2 pending 0x2cdd290
int32_t IPlayerTechs::lGetResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x2cdd290: mov    rsi,QWORD PTR [rip+0xe33051]        # 3b102e8 <GameCore::Player::Techs::GetResearchProgress(GameCore::TechTypes) const+0xf85268>
    0x2cdd297: xor    edx,edx
    0x2cdd299: jmp    1e15b90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<FixedPointT<8u>, GameCore::TechTypes>(lua_State*, FixedPointT<8u> (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdd290);
}

// XP2 pending 0x2cdd2a0
int32_t IPlayerTechs::lCanResearch(lua_State * L) {
    /* XP2 assembly
    0x2cdd2a0: mov    rsi,QWORD PTR [rip+0xe358b1]        # 3b12b58 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const+0xf86ba8>
    0x2cdd2a7: xor    edx,edx
    0x2cdd2a9: jmp    1f5ca50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdd2a0);
}

// XP2 pending 0x2cdd2b0
int32_t IPlayerTechs::lHasTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd2b0: mov    rsi,QWORD PTR [rip+0xe2ae71]        # 3b08128 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const+0xf7d4c8>
    0x2cdd2b7: xor    edx,edx
    0x2cdd2b9: jmp    1f5ca50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdd2b0);
}

// XP2 pending 0x2cdd2c0
int32_t IPlayerTechs::lSetTech(lua_State * L) {
    /* XP2 assembly
    0x2cdd2c0: mov    rsi,QWORD PTR [rip+0xe2ab01]        # 3b07dc8 <GameCore::Player::Techs::SetTech(GameCore::TechTypes, bool)+0xf7ccd8>
    0x2cdd2c7: xor    edx,edx
    0x2cdd2c9: jmp    1f4dd50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes, bool>(lua_State*, void (GameCore::Player::Techs::*)(GameCore::TechTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cdd2c0);
}

// XP2 pending 0x2cdd2d0
int32_t IPlayerTechs::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x2cdd2d0: mov    rsi,QWORD PTR [rip+0xe2b741]        # 3b08a18 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const+0xf7c8a8>
    0x2cdd2d7: xor    edx,edx
    0x2cdd2d9: jmp    1f5ca50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdd2d0);
}

// XP2 pending 0x2cdd2e0
int32_t IPlayerTechs::lTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x2cdd2e0: mov    rsi,QWORD PTR [rip+0xe29e91]        # 3b07178 <GameCore::Player::Techs::TriggerBoost(GameCore::TechTypes, GameCore::BoostSource)+0xf7afb8>
    0x2cdd2e7: xor    edx,edx
    0x2cdd2e9: jmp    1fb2750 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes, GameCore::BoostSource>(lua_State*, void (GameCore::Player::Techs::*)(GameCore::TechTypes, GameCore::BoostSource))@plt>
    */
    xp2::unimplemented(0x2cdd2e0);
}

// XP2 pending 0x2cdd2f0
int32_t IPlayerTechs::lReverseBoost(lua_State * L) {
    /* XP2 assembly
    0x2cdd2f0: mov    rsi,QWORD PTR [rip+0xe32be1]        # 3b0fed8 <GameCore::Player::Techs::ReverseBoost(GameCore::TechTypes)+0xf831c8>
    0x2cdd2f7: xor    edx,edx
    0x2cdd2f9: jmp    1f64430 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State*, void (GameCore::Player::Techs::*)(GameCore::TechTypes))@plt>
    */
    xp2::unimplemented(0x2cdd2f0);
}

// XP2 pending 0x2cdd300
int32_t IPlayerTechs::lSetResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x2cdd300: mov    rsi,QWORD PTR [rip+0xe2f461]        # 3b0c768 <GameCore::Player::Techs::SetResearchProgress(GameCore::TechTypes, FixedPointT<8u>)+0xf81a98>
    0x2cdd307: xor    edx,edx
    0x2cdd309: jmp    1f2e0b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Techs::*)(GameCore::TechTypes, FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cdd300);
}

// XP2 pending 0x2cdd310
int32_t IPlayerTechs::lChangeCurrentResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x2cdd310: mov    rsi,QWORD PTR [rip+0xe3d921]        # 3b1ac38 <GameCore::Player::Techs::ChangeCurrentResearchProgress(FixedPointT<8u>)+0xf90018>
    0x2cdd317: xor    edx,edx
    0x2cdd319: jmp    1ed4490 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Techs::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cdd310);
}

} // namespace GameCore::Lua
