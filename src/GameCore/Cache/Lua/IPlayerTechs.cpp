#include "GameCore/Cache/Lua/IPlayerTechs.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a81e0
void IPlayerTechs::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTechs>();
}

// Linux XP2 RVA 0x27a8260
void IPlayerTechs::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "ResearchQueue", lResearchQueue);
    GameCore::Lua::detail::setMethod(L, t, "ResearchQueueAux", lResearchQueueAux);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceYield", lGetScienceYield);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceYieldToolTip", lGetScienceYieldToolTip);
    GameCore::Lua::detail::setMethod(L, t, "IsResearchingTech", lIsResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchingTech", lGetResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchCost", lGetResearchCost);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchProgress", lGetResearchProgress);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsLeft", lGetTurnsLeft);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsToResearch", lGetTurnsToResearch);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchPath", lGetResearchPath);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchQueue", lGetResearchQueue);
    GameCore::Lua::detail::setMethod(L, t, "CanResearch", lCanResearch);
    GameCore::Lua::detail::setMethod(L, t, "HasTech", lHasTech);
    GameCore::Lua::detail::setMethod(L, t, "HasBoostBeenTriggered", lHasBoostBeenTriggered);
    GameCore::Lua::detail::setMethod(L, t, "CanTriggerBoost", lCanTriggerBoost);
    GameCore::Lua::detail::setMethod(L, t, "IsTechRevealed", lIsTechRevealed);
}

// XP2 pending 0x27a8560
int32_t IPlayerTechs::lResearchQueue(lua_State * L) {
    /* XP2 assembly
    0x27a8560: push   rbx
    0x27a8561: mov    rbx,rdi
    0x27a8564: mov    esi,0x1
    0x27a8569: xor    edx,edx
    0x27a856b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a8570: mov    rsi,QWORD PTR [rip+0x1369ba9]        # 3b12120 <GameCore::Cache::Lua::IPlayerTechs::lResearchQueueAux(lua_State*)+0x1369b70>
    0x27a8577: lea    rcx,[rip+0x769efc]        # 2f1247a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>+0x18a>
    0x27a857e: mov    edx,0x1
    0x27a8583: xor    r8d,r8d
    0x27a8586: mov    rdi,rbx
    0x27a8589: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a858e: mov    esi,0x1
    0x27a8593: mov    rdi,rbx
    0x27a8596: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a859b: mov    eax,0x2
    0x27a85a0: pop    rbx
    0x27a85a1: ret
    */
    xp2::unimplemented(0x27a8560);
}

// XP2 pending 0x27a85b0
int32_t IPlayerTechs::lResearchQueueAux(lua_State * L) {
    /* XP2 assembly
    0x27a85b0: push   rbp
    0x27a85b1: push   r15
    0x27a85b3: push   r14
    0x27a85b5: push   r12
    0x27a85b7: push   rbx
    0x27a85b8: mov    rbx,rdi
    0x27a85bb: mov    esi,0x1
    0x27a85c0: mov    edx,0x1
    0x27a85c5: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a85ca: mov    rdi,rax
    0x27a85cd: call   1f96680 <GameCore::Cache::Player::Techs::GetResearchQueue() const@plt>
    0x27a85d2: mov    r15,rax
    0x27a85d5: mov    esi,0xffffd8ed
    0x27a85da: mov    rdi,rbx
    0x27a85dd: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a85e2: mov    rdi,rbx
    0x27a85e5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a85ea: mov    r14d,eax
    0x27a85ed: mov    edx,0x1
    0x27a85f2: mov    rdi,rbx
    0x27a85f5: mov    esi,r14d
    0x27a85f8: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x27a85fd: mov    esi,0xffffffff
    0x27a8602: mov    rdi,rbx
    0x27a8605: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27a860a: test   eax,eax
    0x27a860c: jle    27a8638
    0x27a860e: mov    esi,0xffffffff
    0x27a8613: mov    rdi,rbx
    0x27a8616: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a861b: mov    ebp,eax
    0x27a861d: add    ebp,0x1
    0x27a8620: mov    rdi,r15
    0x27a8623: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8628: cmp    ebp,eax
    0x27a862a: jae    27a8656
    0x27a862c: mov    esi,ebp
    0x27a862e: mov    rdi,r15
    0x27a8631: call   1edd3b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x27a8636: jmp    27a864e
    0x27a8638: mov    rdi,r15
    0x27a863b: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8640: xor    ebp,ebp
    0x27a8642: test   eax,eax
    0x27a8644: je     27a865b
    0x27a8646: mov    rdi,r15
    0x27a8649: call   1e0f7f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x27a864e: mov    r15d,DWORD PTR [rax]
    0x27a8651: mov    r12b,0x1
    0x27a8654: jmp    27a865e
    0x27a8656: xor    r12d,r12d
    0x27a8659: jmp    27a865e
    0x27a865b: xor    r12d,r12d
    0x27a865e: mov    esi,0x1
    0x27a8663: mov    rdi,rbx
    0x27a8666: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27a866b: mov    rdi,rbx
    0x27a866e: mov    esi,ebp
    0x27a8670: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a8675: mov    edx,0x1
    0x27a867a: mov    rdi,rbx
    0x27a867d: mov    esi,r14d
    0x27a8680: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a8685: xor    eax,eax
    0x27a8687: test   r12b,r12b
    0x27a868a: je     27a869c
    0x27a868c: mov    rdi,rbx
    0x27a868f: mov    esi,r15d
    0x27a8692: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a8697: mov    eax,0x1
    0x27a869c: pop    rbx
    0x27a869d: pop    r12
    0x27a869f: pop    r14
    0x27a86a1: pop    r15
    0x27a86a3: pop    rbp
    0x27a86a4: ret
    */
    xp2::unimplemented(0x27a85b0);
}

// XP2 pending 0x27a86b0
int32_t IPlayerTechs::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x27a86b0: push   rbx
    0x27a86b1: mov    rbx,rdi
    0x27a86b4: mov    esi,0x1
    0x27a86b9: mov    edx,0x1
    0x27a86be: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a86c3: mov    rdi,rax
    0x27a86c6: call   1e23c70 <GameCore::Cache::Player::Techs::GetTurnsLeft() const@plt>
    0x27a86cb: mov    rdi,rbx
    0x27a86ce: mov    esi,eax
    0x27a86d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a86d5: mov    eax,0x1
    0x27a86da: pop    rbx
    0x27a86db: ret
    */
    xp2::unimplemented(0x27a86b0);
}

// XP2 pending 0x27a86e0
int32_t IPlayerTechs::lGetTurnsToResearch(lua_State * L) {
    /* XP2 assembly
    0x27a86e0: push   r14
    0x27a86e2: push   rbx
    0x27a86e3: push   rax
    0x27a86e4: mov    rbx,rdi
    0x27a86e7: mov    esi,0x1
    0x27a86ec: mov    edx,0x1
    0x27a86f1: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a86f6: mov    r14,rax
    0x27a86f9: mov    esi,0x2
    0x27a86fe: mov    rdi,rbx
    0x27a8701: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a8706: mov    rdi,r14
    0x27a8709: mov    esi,eax
    0x27a870b: call   1e91780 <GameCore::Cache::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x27a8710: mov    rdi,rbx
    0x27a8713: mov    esi,eax
    0x27a8715: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a871a: mov    eax,0x1
    0x27a871f: add    rsp,0x8
    0x27a8723: pop    rbx
    0x27a8724: pop    r14
    0x27a8726: ret
    */
    xp2::unimplemented(0x27a86e0);
}

// XP2 pending 0x27a8730
int32_t IPlayerTechs::lGetResearchPath(lua_State * L) {
    /* XP2 assembly
    0x27a8730: push   rbp
    0x27a8731: push   r15
    0x27a8733: push   r14
    0x27a8735: push   r12
    0x27a8737: push   rbx
    0x27a8738: sub    rsp,0x20
    0x27a873c: mov    r15,rdi
    0x27a873f: mov    esi,0x1
    0x27a8744: mov    edx,0x1
    0x27a8749: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a874e: mov    r12,rax
    0x27a8751: mov    rdi,r15
    0x27a8754: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a8759: xor    r14d,r14d
    0x27a875c: cmp    eax,0x2
    0x27a875f: jl     27a887a
    0x27a8765: mov    esi,0x2
    0x27a876a: mov    rdi,r15
    0x27a876d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a8772: mov    ebx,eax
    0x27a8774: mov    rbp,rsp
    0x27a8777: mov    rdi,rbp
    0x27a877a: call   1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    0x27a877f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27a8784: mov    rdi,rax
    0x27a8787: call   1ebcf00 <GameCore::Game::Instance::GetAnalysisManager() const@plt>
    0x27a878c: mov    rdi,rax
    0x27a878f: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x27a8794: mov    rdi,rax
    0x27a8797: mov    esi,ebx
    0x27a8799: mov    rdx,rbp
    0x27a879c: call   1f99940 <GameCore::Analysis::Technology::FindFullResearchPath(GameCore::TechTypes, eastl::vector<GameCore::TechTypes, eastl::allocator>&) const@plt>
    0x27a87a1: mov    rbp,rsp
    0x27a87a4: mov    rdi,rbp
    0x27a87a7: call   1ecb150 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin()@plt>
    0x27a87ac: mov    rbx,rax
    0x27a87af: mov    rdi,rbp
    0x27a87b2: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x27a87b7: cmp    rbx,rax
    0x27a87ba: je     27a87f1
    0x27a87bc: mov    rbp,rsp
    0x27a87bf: nop
    0x27a87c0: mov    esi,DWORD PTR [rbx]
    0x27a87c2: mov    rdi,r12
    0x27a87c5: call   1fb9590 <GameCore::Cache::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x27a87ca: test   al,al
    0x27a87cc: je     27a87e0
    0x27a87ce: mov    rdi,rbp
    0x27a87d1: mov    rsi,rbx
    0x27a87d4: call   1e621d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::erase(GameCore::TechTypes*)@plt>
    0x27a87d9: mov    rbx,rax
    0x27a87dc: jmp    27a87e4
    0x27a87de: xchg   ax,ax
    0x27a87e0: add    rbx,0x4
    0x27a87e4: mov    rdi,rbp
    0x27a87e7: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x27a87ec: cmp    rbx,rax
    0x27a87ef: jne    27a87c0
    0x27a87f1: mov    rdi,rsp
    0x27a87f4: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x27a87f9: mov    rdi,rsp
    0x27a87fc: test   eax,eax
    0x27a87fe: je     27a8875
    0x27a8800: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x27a8805: xor    edx,edx
    0x27a8807: mov    rdi,r15
    0x27a880a: mov    esi,eax
    0x27a880c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a8811: mov    rbp,rsp
    0x27a8814: mov    rdi,rbp
    0x27a8817: call   1ecb150 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin()@plt>
    0x27a881c: mov    rbx,rax
    0x27a881f: mov    rdi,rbp
    0x27a8822: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x27a8827: mov    r14,rax
    0x27a882a: cmp    rbx,r14
    0x27a882d: je     27a8865
    0x27a882f: mov    ebp,0x1
    0x27a8834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a8840: mov    esi,DWORD PTR [rbx]
    0x27a8842: mov    rdi,r15
    0x27a8845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a884a: mov    esi,0xfffffffe
    0x27a884f: mov    rdi,r15
    0x27a8852: mov    edx,ebp
    0x27a8854: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a8859: add    ebp,0x1
    0x27a885c: add    rbx,0x4
    0x27a8860: cmp    r14,rbx
    0x27a8863: jne    27a8840
    0x27a8865: mov    rdi,rsp
    0x27a8868: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x27a886d: mov    r14d,0x1
    0x27a8873: jmp    27a887a
    0x27a8875: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x27a887a: mov    eax,r14d
    0x27a887d: add    rsp,0x20
    0x27a8881: pop    rbx
    0x27a8882: pop    r12
    0x27a8884: pop    r14
    0x27a8886: pop    r15
    0x27a8888: pop    rbp
    0x27a8889: ret
    0x27a888a: jmp    27a888e
    0x27a888c: jmp    27a888e
    0x27a888e: mov    rbx,rax
    0x27a8891: mov    rdi,rsp
    0x27a8894: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x27a8899: mov    rdi,rbx
    0x27a889c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a8730);
}

// XP2 pending 0x27a88b0
int32_t IPlayerTechs::lGetResearchQueue(lua_State * L) {
    /* XP2 assembly
    0x27a88b0: push   rbp
    0x27a88b1: push   r15
    0x27a88b3: push   r14
    0x27a88b5: push   r12
    0x27a88b7: push   rbx
    0x27a88b8: mov    r14,rdi
    0x27a88bb: mov    r15d,0x1
    0x27a88c1: mov    esi,0x1
    0x27a88c6: mov    edx,0x1
    0x27a88cb: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a88d0: mov    rdi,rax
    0x27a88d3: call   1f96680 <GameCore::Cache::Player::Techs::GetResearchQueue() const@plt>
    0x27a88d8: mov    r12,rax
    0x27a88db: mov    rdi,r12
    0x27a88de: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a88e3: xor    edx,edx
    0x27a88e5: mov    rdi,r14
    0x27a88e8: mov    esi,eax
    0x27a88ea: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a88ef: mov    rdi,r12
    0x27a88f2: call   1f64a30 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x27a88f7: mov    rbx,rax
    0x27a88fa: mov    rdi,r12
    0x27a88fd: call   1eb3d60 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x27a8902: mov    r12,rax
    0x27a8905: cmp    rbx,r12
    0x27a8908: je     27a893a
    0x27a890a: nop    WORD PTR [rax+rax*1+0x0]
    0x27a8910: mov    esi,DWORD PTR [rbx]
    0x27a8912: mov    rdi,r14
    0x27a8915: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a891a: lea    ebp,[r15+0x1]
    0x27a891e: mov    esi,0xfffffffe
    0x27a8923: mov    rdi,r14
    0x27a8926: mov    edx,r15d
    0x27a8929: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a892e: add    rbx,0x4
    0x27a8932: mov    r15d,ebp
    0x27a8935: cmp    r12,rbx
    0x27a8938: jne    27a8910
    0x27a893a: mov    eax,0x1
    0x27a893f: pop    rbx
    0x27a8940: pop    r12
    0x27a8942: pop    r14
    0x27a8944: pop    r15
    0x27a8946: pop    rbp
    0x27a8947: ret
    */
    xp2::unimplemented(0x27a88b0);
}

// Linux XP2 RVA 0x27a8950
IPlayerTechs::IPlayerTechs() = default;

// XP2 pending 0x27a8970
int32_t IPlayerTechs::lGetScienceYield(lua_State * L) {
    /* XP2 assembly
    0x27a8970: mov    rsi,QWORD PTR [rip+0x1368be1]        # 3b11558 <GameCore::Cache::Player::Techs::GetScienceYield() const+0x1368978>
    0x27a8977: xor    edx,edx
    0x27a8979: jmp    1f34300 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Techs::*)() const)@plt>
    */
    xp2::unimplemented(0x27a8970);
}

// XP2 pending 0x27a8980
int32_t IPlayerTechs::lGetScienceYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a8980: mov    rsi,QWORD PTR [rip+0x135f029]        # 3b079b0 <GameCore::Cache::Player::Techs::GetScienceYieldToolTip() const+0x131af20>
    0x27a8987: xor    edx,edx
    0x27a8989: jmp    1e66510 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::*)() const)@plt>
    */
    xp2::unimplemented(0x27a8980);
}

// XP2 pending 0x27a8990
int32_t IPlayerTechs::lIsResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x27a8990: mov    rsi,QWORD PTR [rip+0x1371751]        # 3b1a0e8 <GameCore::Cache::Player::Techs::IsResearchingTech(GameCore::TechTypes) const+0x132d608>
    0x27a8997: xor    edx,edx
    0x27a8999: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a8990);
}

// XP2 pending 0x27a89a0
int32_t IPlayerTechs::lGetResearchingTech(lua_State * L) {
    /* XP2 assembly
    0x27a89a0: mov    rsi,QWORD PTR [rip+0x1369091]        # 3b11a38 <GameCore::Cache::Player::Techs::GetResearchingTech() const+0x1368ce8>
    0x27a89a7: xor    edx,edx
    0x27a89a9: jmp    1f82280 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State*, GameCore::TechTypes (GameCore::Cache::Player::Techs::*)() const)@plt>
    */
    xp2::unimplemented(0x27a89a0);
}

// XP2 pending 0x27a89b0
int32_t IPlayerTechs::lGetResearchCost(lua_State * L) {
    /* XP2 assembly
    0x27a89b0: mov    rsi,QWORD PTR [rip+0x135f299]        # 3b07c50 <GameCore::Cache::Player::Techs::GetResearchCost(GameCore::TechTypes) const+0x131b140>
    0x27a89b7: xor    edx,edx
    0x27a89b9: jmp    1e96530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<int, GameCore::TechTypes>(lua_State*, int (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a89b0);
}

// XP2 pending 0x27a89c0
int32_t IPlayerTechs::lGetResearchProgress(lua_State * L) {
    /* XP2 assembly
    0x27a89c0: mov    rsi,QWORD PTR [rip+0x1365d21]        # 3b0e6e8 <GameCore::Cache::Player::Techs::GetResearchProgress(GameCore::TechTypes) const+0x1365898>
    0x27a89c7: xor    edx,edx
    0x27a89c9: jmp    1f350e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<FixedPointT<8u>, GameCore::TechTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a89c0);
}

// XP2 pending 0x27a89d0
int32_t IPlayerTechs::lCanResearch(lua_State * L) {
    /* XP2 assembly
    0x27a89d0: mov    rsi,QWORD PTR [rip+0x1362d01]        # 3b0b6d8 <GameCore::Cache::Player::Techs::CanResearch(GameCore::TechTypes) const+0x131eb68>
    0x27a89d7: xor    edx,edx
    0x27a89d9: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a89d0);
}

// XP2 pending 0x27a89e0
int32_t IPlayerTechs::lHasTech(lua_State * L) {
    /* XP2 assembly
    0x27a89e0: mov    rsi,QWORD PTR [rip+0x1374f29]        # 3b1d910 <GameCore::Cache::Player::Techs::HasTech(GameCore::TechTypes) const+0x1374dd0>
    0x27a89e7: xor    edx,edx
    0x27a89e9: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a89e0);
}

// XP2 pending 0x27a89f0
int32_t IPlayerTechs::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x27a89f0: mov    rsi,QWORD PTR [rip+0x1371669]        # 3b1a060 <GameCore::Cache::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const+0x13711c0>
    0x27a89f7: xor    edx,edx
    0x27a89f9: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a89f0);
}

// XP2 pending 0x27a8a00
int32_t IPlayerTechs::lCanTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x27a8a00: mov    rsi,QWORD PTR [rip+0x135dd19]        # 3b06720 <GameCore::Cache::Player::Techs::CanTriggerBoost(GameCore::TechTypes) const+0x135d840>
    0x27a8a07: xor    edx,edx
    0x27a8a09: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a8a00);
}

// XP2 pending 0x27a8a10
int32_t IPlayerTechs::lIsTechRevealed(lua_State * L) {
    /* XP2 assembly
    0x27a8a10: mov    rsi,QWORD PTR [rip+0x13659b9]        # 3b0e3d0 <GameCore::Cache::Player::Techs::IsTechRevealed(GameCore::TechTypes) const+0x13654b0>
    0x27a8a17: xor    edx,edx
    0x27a8a19: jmp    1f330c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a8a10);
}

// Linux XP2 RVA 0x279e910
const char* IPlayerTechs::GetTypeName() { return "CachePlayerTechs"; }

// Linux XP2 RVA 0x27a8250
void IPlayerTechs::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
