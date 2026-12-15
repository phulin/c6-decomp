#include "GameCore/Cache/Lua/IPlayer.hpp"

namespace GameCore::Cache::Lua {

// XP2 pending 0x279a350
void IPlayer::Register(lua_State * L) {
    /* XP2 assembly
    0x279a350: push   r15
    0x279a352: push   r14
    0x279a354: push   rbx
    0x279a355: mov    r14,rdi
    0x279a358: mov    r15,QWORD PTR [rip+0x1378c31]        # 3b12f90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xefc40>
    0x279a35f: cmp    QWORD PTR [r15],0x0
    0x279a363: jne    279a3ad
    0x279a365: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279a36a: lea    rdx,[rip+0x775cb0]        # 2f10021 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x61>
    0x279a371: mov    edi,0x8
    0x279a376: mov    ecx,0x47
    0x279a37b: mov    r8d,0x33
    0x279a381: xor    r9d,r9d
    0x279a384: mov    esi,eax
    0x279a386: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279a38b: mov    rbx,rax
    0x279a38e: mov    QWORD PTR [rbx],0x0
    0x279a395: mov    rdi,rbx
    0x279a398: call   1f05b90 <GameCore::Cache::Lua::IPlayer::IPlayer()@plt>
    0x279a39d: mov    rdi,QWORD PTR [r15]
    0x279a3a0: mov    QWORD PTR [r15],rbx
    0x279a3a3: test   rdi,rdi
    0x279a3a6: je     279a3ad
    0x279a3a8: call   1e79f60 <operator delete(void*)@plt>
    0x279a3ad: mov    rsi,QWORD PTR [rip+0x137904c]        # 3b13400 <GameCore::Cache::Lua::IPlayer::pRegister(lua_State*)+0x1379030>
    0x279a3b4: xor    edx,edx
    0x279a3b6: mov    rdi,r14
    0x279a3b9: pop    rbx
    0x279a3ba: pop    r14
    0x279a3bc: pop    r15
    0x279a3be: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x279a350);
}

// XP2 pending 0x279a3d0
int IPlayer::pRegister(lua_State * L) {
    /* XP2 assembly
    0x279a3d0: push   rbp
    0x279a3d1: push   r15
    0x279a3d3: push   r14
    0x279a3d5: push   rbx
    0x279a3d6: push   rax
    0x279a3d7: mov    r14,rdi
    0x279a3da: lea    rsi,[rip+0x756f1f]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x279a3e1: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279a3e6: mov    esi,0xffffffff
    0x279a3eb: mov    rdi,r14
    0x279a3ee: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a3f3: test   eax,eax
    0x279a3f5: je     279a42c
    0x279a3f7: mov    esi,0x1
    0x279a3fc: mov    rdi,r14
    0x279a3ff: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a404: xor    esi,esi
    0x279a406: xor    edx,edx
    0x279a408: mov    rdi,r14
    0x279a40b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a410: mov    esi,0xffffffff
    0x279a415: mov    rdi,r14
    0x279a418: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a41d: lea    rsi,[rip+0x756edc]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x279a424: mov    rdi,r14
    0x279a427: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279a42c: xor    ebx,ebx
    0x279a42e: xchg   ax,ax
    0x279a430: mov    rdi,r14
    0x279a433: mov    esi,ebx
    0x279a435: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x279a43a: mov    esi,0xfffffffe
    0x279a43f: mov    rdi,r14
    0x279a442: mov    edx,ebx
    0x279a444: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a449: add    ebx,0x1
    0x279a44c: cmp    ebx,0x40
    0x279a44f: jne    279a430
    0x279a451: lea    rsi,[rip+0x775d9a]        # 2f101f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x232>
    0x279a458: mov    rdi,r14
    0x279a45b: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279a460: mov    esi,0xffffffff
    0x279a465: mov    rdi,r14
    0x279a468: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a46d: mov    ebx,eax
    0x279a46f: mov    esi,0x1
    0x279a474: mov    rdi,r14
    0x279a477: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a47c: test   ebx,ebx
    0x279a47e: je     279a588
    0x279a484: xor    esi,esi
    0x279a486: xor    edx,edx
    0x279a488: mov    rdi,r14
    0x279a48b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a490: mov    esi,0xffffffff
    0x279a495: mov    rdi,r14
    0x279a498: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a49d: lea    rsi,[rip+0x775d4e]        # 2f101f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x232>
    0x279a4a4: mov    rdi,r14
    0x279a4a7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279a4ac: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279a4b1: mov    rdi,rax
    0x279a4b4: call   1ed4180 <GameCore::Cache::Player::Manager::GetWasEverAlive() const@plt>
    0x279a4b9: mov    rbp,rax
    0x279a4bc: mov    rdi,rbp
    0x279a4bf: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x279a4c4: mov    rbx,rax
    0x279a4c7: mov    rdi,rbp
    0x279a4ca: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x279a4cf: mov    r15,rax
    0x279a4d2: cmp    rbx,r15
    0x279a4d5: je     279a588
    0x279a4db: nop    DWORD PTR [rax+rax*1+0x0]
    0x279a4e0: mov    rdi,QWORD PTR [rbx]
    0x279a4e3: call   1f5f0c0 <GameCore::Cache::Player::Instance::GetTeam() const@plt>
    0x279a4e8: mov    ebp,eax
    0x279a4ea: mov    esi,0xffffffff
    0x279a4ef: mov    rdi,r14
    0x279a4f2: mov    edx,ebp
    0x279a4f4: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x279a4f9: mov    esi,0xffffffff
    0x279a4fe: mov    rdi,r14
    0x279a501: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x279a506: test   eax,eax
    0x279a508: je     279a53f
    0x279a50a: mov    esi,0x1
    0x279a50f: mov    rdi,r14
    0x279a512: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a517: xor    esi,esi
    0x279a519: xor    edx,edx
    0x279a51b: mov    rdi,r14
    0x279a51e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279a523: mov    esi,0xffffffff
    0x279a528: mov    rdi,r14
    0x279a52b: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279a530: mov    esi,0xfffffffd
    0x279a535: mov    rdi,r14
    0x279a538: mov    edx,ebp
    0x279a53a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a53f: mov    rdi,QWORD PTR [rbx]
    0x279a542: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x279a547: mov    rdi,r14
    0x279a54a: mov    esi,eax
    0x279a54c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279a551: mov    esi,0xfffffffe
    0x279a556: mov    rdi,r14
    0x279a559: call   1f72400 <lua_objlen(lua_State*, int)@plt>
    0x279a55e: lea    edx,[rax+0x1]
    0x279a561: mov    esi,0xfffffffe
    0x279a566: mov    rdi,r14
    0x279a569: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279a56e: mov    esi,0x1
    0x279a573: mov    rdi,r14
    0x279a576: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x279a57b: add    rbx,0x8
    0x279a57f: cmp    r15,rbx
    0x279a582: jne    279a4e0
    0x279a588: xor    eax,eax
    0x279a58a: add    rsp,0x8
    0x279a58e: pop    rbx
    0x279a58f: pop    r14
    0x279a591: pop    r15
    0x279a593: pop    rbp
    0x279a594: ret
    */
    xp2::unimplemented(0x279a3d0);
}

// Linux XP2 RVA 0x279a5a0
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetTeam", lGetTeam);
    GameCore::Lua::detail::setMethod(L, t, "GetScore", lGetScore);
    GameCore::Lua::detail::setMethod(L, t, "GetCategoryScore", lGetCategoryScore);
    GameCore::Lua::detail::setMethod(L, t, "GetEra", lGetEra);
    GameCore::Lua::detail::setMethod(L, t, "IsHuman", lIsHuman);
    GameCore::Lua::detail::setMethod(L, t, "IsAI", lIsAI);
    GameCore::Lua::detail::setMethod(L, t, "IsAlive", lIsAlive);
    GameCore::Lua::detail::setMethod(L, t, "IsMajor", lIsMajor);
    GameCore::Lua::detail::setMethod(L, t, "IsMinor", lIsMinor);
    GameCore::Lua::detail::setMethod(L, t, "IsBarbarian", lIsBarbarian);
    GameCore::Lua::detail::setMethod(L, t, "WasEverAlive", lWasEverAlive);
    GameCore::Lua::detail::setMethod(L, t, "IsTurnActive", lIsTurnActive);
    GameCore::Lua::detail::setMethod(L, t, "IsTurnActiveComplete", lIsTurnActiveComplete);
    GameCore::Lua::detail::setMethod(L, t, "CanUnreadyTurn", lCanUnreadyTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetTechs", lGetTechs);
    GameCore::Lua::detail::setMethod(L, t, "GetResources", lGetResources);
    GameCore::Lua::detail::setMethod(L, t, "GetCulture", lGetCulture);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomacy", lGetDiplomacy);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticAI", lGetDiplomaticAI);
    GameCore::Lua::detail::setMethod(L, t, "GetGrandStrategicAI", lGetGrandStrategicAI);
    GameCore::Lua::detail::setMethod(L, t, "GetReligion", lGetReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetTrade", lGetTrade);
    GameCore::Lua::detail::setMethod(L, t, "GetTreasury", lGetTreasury);
    GameCore::Lua::detail::setMethod(L, t, "GetCities", lGetCities);
    GameCore::Lua::detail::setMethod(L, t, "GetDistricts", lGetDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatPeoplePoints", lGetGreatPeoplePoints);
    GameCore::Lua::detail::setMethod(L, t, "GetInfluence", lGetInfluence);
    GameCore::Lua::detail::setMethod(L, t, "GetInfluenceMap", lGetInfluenceMap);
    GameCore::Lua::detail::setMethod(L, t, "GetUnits", lGetUnits);
    GameCore::Lua::detail::setMethod(L, t, "GetWMDs", lGetWMDs);
    GameCore::Lua::detail::setMethod(L, t, "GetImprovements", lGetImprovements);
    GameCore::Lua::detail::setMethod(L, t, "GetStats", lGetStats);
    GameCore::Lua::detail::setMethod(L, t, "GetAgendaTypes", lGetAgendaTypes);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetProperties", lGetProperties);
}

// XP2 pending 0x279ac10
int32_t IPlayer::lGetID(lua_State * L) {
    /* XP2 assembly
    0x279ac10: push   rbx
    0x279ac11: mov    rbx,rdi
    0x279ac14: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ac19: test   rax,rax
    0x279ac1c: je     279ac2a
    0x279ac1e: mov    rdi,rax
    0x279ac21: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x279ac26: mov    esi,eax
    0x279ac28: jmp    279ac2f
    0x279ac2a: mov    esi,0xffffffff
    0x279ac2f: mov    rdi,rbx
    0x279ac32: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ac37: mov    eax,0x1
    0x279ac3c: pop    rbx
    0x279ac3d: ret
    */
    xp2::unimplemented(0x279ac10);
}

// XP2 pending 0x279ac40
int32_t IPlayer::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x279ac40: push   r14
    0x279ac42: push   rbx
    0x279ac43: push   rax
    0x279ac44: mov    rbx,rdi
    0x279ac47: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ac4c: mov    r14,rsp
    0x279ac4f: mov    rdi,r14
    0x279ac52: mov    rsi,rax
    0x279ac55: call   1e59330 <GameCore::Cache::Player::Instance::GetComponentID() const@plt>
    0x279ac5a: mov    rdi,rbx
    0x279ac5d: mov    rsi,r14
    0x279ac60: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x279ac65: mov    eax,0x1
    0x279ac6a: add    rsp,0x8
    0x279ac6e: pop    rbx
    0x279ac6f: pop    r14
    0x279ac71: ret
    */
    xp2::unimplemented(0x279ac40);
}

// XP2 pending 0x279ac80
int32_t IPlayer::lGetTeam(lua_State * L) {
    /* XP2 assembly
    0x279ac80: push   rbx
    0x279ac81: mov    rbx,rdi
    0x279ac84: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ac89: test   rax,rax
    0x279ac8c: je     279ac9a
    0x279ac8e: mov    rdi,rax
    0x279ac91: call   1f5f0c0 <GameCore::Cache::Player::Instance::GetTeam() const@plt>
    0x279ac96: mov    esi,eax
    0x279ac98: jmp    279ac9f
    0x279ac9a: mov    esi,0xffffffff
    0x279ac9f: mov    rdi,rbx
    0x279aca2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279aca7: mov    eax,0x1
    0x279acac: pop    rbx
    0x279acad: ret
    */
    xp2::unimplemented(0x279ac80);
}

// XP2 pending 0x279acb0
int32_t IPlayer::lGetScore(lua_State * L) {
    /* XP2 assembly
    0x279acb0: push   rbx
    0x279acb1: mov    rbx,rdi
    0x279acb4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279acb9: test   rax,rax
    0x279acbc: je     279acca
    0x279acbe: mov    rdi,rax
    0x279acc1: call   1e9faf0 <GameCore::Cache::Player::Instance::GetScore() const@plt>
    0x279acc6: mov    esi,eax
    0x279acc8: jmp    279accc
    0x279acca: xor    esi,esi
    0x279accc: mov    rdi,rbx
    0x279accf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279acd4: mov    eax,0x1
    0x279acd9: pop    rbx
    0x279acda: ret
    */
    xp2::unimplemented(0x279acb0);
}

// XP2 pending 0x279ace0
int32_t IPlayer::lGetCategoryScore(lua_State * L) {
    /* XP2 assembly
    0x279ace0: push   r14
    0x279ace2: push   rbx
    0x279ace3: push   rax
    0x279ace4: mov    rbx,rdi
    0x279ace7: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279acec: mov    r14,rax
    0x279acef: mov    esi,0x2
    0x279acf4: mov    rdi,rbx
    0x279acf7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279acfc: test   r14,r14
    0x279acff: je     279ad0f
    0x279ad01: mov    rdi,r14
    0x279ad04: mov    esi,eax
    0x279ad06: call   1e7b230 <GameCore::Cache::Player::Instance::GetCategoryScore(int) const@plt>
    0x279ad0b: mov    esi,eax
    0x279ad0d: jmp    279ad11
    0x279ad0f: xor    esi,esi
    0x279ad11: mov    rdi,rbx
    0x279ad14: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ad19: mov    eax,0x1
    0x279ad1e: add    rsp,0x8
    0x279ad22: pop    rbx
    0x279ad23: pop    r14
    0x279ad25: ret
    */
    xp2::unimplemented(0x279ace0);
}

// XP2 pending 0x279ad30
int32_t IPlayer::lGetEra(lua_State * L) {
    /* XP2 assembly
    0x279ad30: push   rbx
    0x279ad31: mov    rbx,rdi
    0x279ad34: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ad39: test   rax,rax
    0x279ad3c: je     279ad4a
    0x279ad3e: mov    rdi,rax
    0x279ad41: call   1f9be70 <GameCore::Cache::Player::Instance::GetEra() const@plt>
    0x279ad46: mov    esi,eax
    0x279ad48: jmp    279ad4f
    0x279ad4a: mov    esi,0xffffffff
    0x279ad4f: mov    rdi,rbx
    0x279ad52: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ad57: mov    eax,0x1
    0x279ad5c: pop    rbx
    0x279ad5d: ret
    */
    xp2::unimplemented(0x279ad30);
}

// XP2 pending 0x279ad60
int32_t IPlayer::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x279ad60: push   rbx
    0x279ad61: mov    rbx,rdi
    0x279ad64: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ad69: test   rax,rax
    0x279ad6c: je     279ad7b
    0x279ad6e: mov    rdi,rax
    0x279ad71: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x279ad76: movzx  esi,al
    0x279ad79: jmp    279ad7d
    0x279ad7b: xor    esi,esi
    0x279ad7d: mov    rdi,rbx
    0x279ad80: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ad85: mov    eax,0x1
    0x279ad8a: pop    rbx
    0x279ad8b: ret
    */
    xp2::unimplemented(0x279ad60);
}

// XP2 pending 0x279ad90
int32_t IPlayer::lIsAI(lua_State * L) {
    /* XP2 assembly
    0x279ad90: push   rbx
    0x279ad91: mov    rbx,rdi
    0x279ad94: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ad99: test   rax,rax
    0x279ad9c: je     279adab
    0x279ad9e: mov    rdi,rax
    0x279ada1: call   1f4f630 <GameCore::Cache::Player::Instance::IsAI() const@plt>
    0x279ada6: movzx  esi,al
    0x279ada9: jmp    279adad
    0x279adab: xor    esi,esi
    0x279adad: mov    rdi,rbx
    0x279adb0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279adb5: mov    eax,0x1
    0x279adba: pop    rbx
    0x279adbb: ret
    */
    xp2::unimplemented(0x279ad90);
}

// XP2 pending 0x279adc0
int32_t IPlayer::lIsAlive(lua_State * L) {
    /* XP2 assembly
    0x279adc0: push   rbx
    0x279adc1: mov    rbx,rdi
    0x279adc4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279adc9: test   rax,rax
    0x279adcc: je     279addb
    0x279adce: mov    rdi,rax
    0x279add1: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x279add6: movzx  esi,al
    0x279add9: jmp    279addd
    0x279addb: xor    esi,esi
    0x279addd: mov    rdi,rbx
    0x279ade0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ade5: mov    eax,0x1
    0x279adea: pop    rbx
    0x279adeb: ret
    */
    xp2::unimplemented(0x279adc0);
}

// XP2 pending 0x279adf0
int32_t IPlayer::lIsMajor(lua_State * L) {
    /* XP2 assembly
    0x279adf0: push   rbx
    0x279adf1: mov    rbx,rdi
    0x279adf4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279adf9: test   rax,rax
    0x279adfc: je     279ae0b
    0x279adfe: mov    rdi,rax
    0x279ae01: call   1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    0x279ae06: movzx  esi,al
    0x279ae09: jmp    279ae0d
    0x279ae0b: xor    esi,esi
    0x279ae0d: mov    rdi,rbx
    0x279ae10: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ae15: mov    eax,0x1
    0x279ae1a: pop    rbx
    0x279ae1b: ret
    */
    xp2::unimplemented(0x279adf0);
}

// XP2 pending 0x279ae20
int32_t IPlayer::lIsMinor(lua_State * L) {
    /* XP2 assembly
    0x279ae20: push   rbx
    0x279ae21: mov    rbx,rdi
    0x279ae24: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ae29: test   rax,rax
    0x279ae2c: je     279ae3b
    0x279ae2e: mov    rdi,rax
    0x279ae31: call   1f6a960 <GameCore::Cache::Player::Instance::IsMinor() const@plt>
    0x279ae36: movzx  esi,al
    0x279ae39: jmp    279ae3d
    0x279ae3b: xor    esi,esi
    0x279ae3d: mov    rdi,rbx
    0x279ae40: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ae45: mov    eax,0x1
    0x279ae4a: pop    rbx
    0x279ae4b: ret
    */
    xp2::unimplemented(0x279ae20);
}

// XP2 pending 0x279ae50
int32_t IPlayer::lIsBarbarian(lua_State * L) {
    /* XP2 assembly
    0x279ae50: push   rbx
    0x279ae51: mov    rbx,rdi
    0x279ae54: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ae59: test   rax,rax
    0x279ae5c: je     279ae6b
    0x279ae5e: mov    rdi,rax
    0x279ae61: call   1ef3490 <GameCore::Cache::Player::Instance::IsBarbarian() const@plt>
    0x279ae66: movzx  esi,al
    0x279ae69: jmp    279ae6d
    0x279ae6b: xor    esi,esi
    0x279ae6d: mov    rdi,rbx
    0x279ae70: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279ae75: mov    eax,0x1
    0x279ae7a: pop    rbx
    0x279ae7b: ret
    */
    xp2::unimplemented(0x279ae50);
}

// XP2 pending 0x279ae80
int32_t IPlayer::lWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x279ae80: push   rbx
    0x279ae81: mov    rbx,rdi
    0x279ae84: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279ae89: test   rax,rax
    0x279ae8c: je     279ae9b
    0x279ae8e: mov    rdi,rax
    0x279ae91: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x279ae96: movzx  esi,al
    0x279ae99: jmp    279ae9d
    0x279ae9b: xor    esi,esi
    0x279ae9d: mov    rdi,rbx
    0x279aea0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279aea5: mov    eax,0x1
    0x279aeaa: pop    rbx
    0x279aeab: ret
    */
    xp2::unimplemented(0x279ae80);
}

// XP2 pending 0x279aeb0
int32_t IPlayer::lIsTurnActive(lua_State * L) {
    /* XP2 assembly
    0x279aeb0: push   rbx
    0x279aeb1: mov    rbx,rdi
    0x279aeb4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279aeb9: test   rax,rax
    0x279aebc: je     279aecb
    0x279aebe: mov    rdi,rax
    0x279aec1: call   1ee11f0 <GameCore::Cache::Player::Instance::IsTurnActive() const@plt>
    0x279aec6: movzx  esi,al
    0x279aec9: jmp    279aecd
    0x279aecb: xor    esi,esi
    0x279aecd: mov    rdi,rbx
    0x279aed0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279aed5: mov    eax,0x1
    0x279aeda: pop    rbx
    0x279aedb: ret
    */
    xp2::unimplemented(0x279aeb0);
}

// XP2 pending 0x279aee0
int32_t IPlayer::lIsTurnActiveComplete(lua_State * L) {
    /* XP2 assembly
    0x279aee0: push   rbx
    0x279aee1: mov    rbx,rdi
    0x279aee4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279aee9: test   rax,rax
    0x279aeec: je     279aefb
    0x279aeee: mov    rdi,rax
    0x279aef1: call   1f85ec0 <GameCore::Cache::Player::Instance::IsTurnActiveComplete() const@plt>
    0x279aef6: movzx  esi,al
    0x279aef9: jmp    279aefd
    0x279aefb: xor    esi,esi
    0x279aefd: mov    rdi,rbx
    0x279af00: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279af05: mov    eax,0x1
    0x279af0a: pop    rbx
    0x279af0b: ret
    */
    xp2::unimplemented(0x279aee0);
}

// XP2 pending 0x279af10
int32_t IPlayer::lCanUnreadyTurn(lua_State * L) {
    /* XP2 assembly
    0x279af10: push   rbx
    0x279af11: mov    rbx,rdi
    0x279af14: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279af19: test   rax,rax
    0x279af1c: je     279af2b
    0x279af1e: mov    rdi,rax
    0x279af21: call   1ea09e0 <GameCore::Cache::Player::Instance::CanUnreadyTurn() const@plt>
    0x279af26: movzx  esi,al
    0x279af29: jmp    279af2d
    0x279af2b: xor    esi,esi
    0x279af2d: mov    rdi,rbx
    0x279af30: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279af35: mov    eax,0x1
    0x279af3a: pop    rbx
    0x279af3b: ret
    */
    xp2::unimplemented(0x279af10);
}

// XP2 pending 0x279af40
int32_t IPlayer::lGetTechs(lua_State * L) {
    /* XP2 assembly
    0x279af40: push   rbx
    0x279af41: mov    rbx,rdi
    0x279af44: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279af49: test   rax,rax
    0x279af4c: je     279af68
    0x279af4e: mov    rdi,rax
    0x279af51: call   1f5c850 <GameCore::Cache::Player::Instance::GetTechs() const@plt>
    0x279af56: mov    rdi,rbx
    0x279af59: mov    rsi,rax
    0x279af5c: call   1f60410 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::Push(lua_State*, GameCore::Cache::Player::Techs*)@plt>
    0x279af61: mov    eax,0x1
    0x279af66: pop    rbx
    0x279af67: ret
    0x279af68: xor    eax,eax
    0x279af6a: pop    rbx
    0x279af6b: ret
    */
    xp2::unimplemented(0x279af40);
}

// XP2 pending 0x279af70
int32_t IPlayer::lGetResources(lua_State * L) {
    /* XP2 assembly
    0x279af70: push   rbx
    0x279af71: mov    rbx,rdi
    0x279af74: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279af79: test   rax,rax
    0x279af7c: je     279af98
    0x279af7e: mov    rdi,rax
    0x279af81: call   1f74a70 <GameCore::Cache::Player::Instance::GetResources() const@plt>
    0x279af86: mov    rdi,rbx
    0x279af89: mov    rsi,rax
    0x279af8c: call   1e66bf0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::Push(lua_State*, GameCore::Cache::Player::Resources*)@plt>
    0x279af91: mov    eax,0x1
    0x279af96: pop    rbx
    0x279af97: ret
    0x279af98: xor    eax,eax
    0x279af9a: pop    rbx
    0x279af9b: ret
    */
    xp2::unimplemented(0x279af70);
}

// XP2 pending 0x279afa0
int32_t IPlayer::lGetCulture(lua_State * L) {
    /* XP2 assembly
    0x279afa0: push   rbx
    0x279afa1: mov    rbx,rdi
    0x279afa4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279afa9: test   rax,rax
    0x279afac: je     279afc8
    0x279afae: mov    rdi,rax
    0x279afb1: call   1e16380 <GameCore::Cache::Player::Instance::GetCulture() const@plt>
    0x279afb6: mov    rdi,rbx
    0x279afb9: mov    rsi,rax
    0x279afbc: call   1eda620 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::Push(lua_State*, GameCore::Cache::Player::Culture*)@plt>
    0x279afc1: mov    eax,0x1
    0x279afc6: pop    rbx
    0x279afc7: ret
    0x279afc8: xor    eax,eax
    0x279afca: pop    rbx
    0x279afcb: ret
    */
    xp2::unimplemented(0x279afa0);
}

// XP2 pending 0x279afd0
int32_t IPlayer::lGetDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x279afd0: push   rbx
    0x279afd1: mov    rbx,rdi
    0x279afd4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279afd9: test   rax,rax
    0x279afdc: je     279aff8
    0x279afde: mov    rdi,rax
    0x279afe1: call   1f99ca0 <GameCore::Cache::Player::Instance::GetDiplomacy() const@plt>
    0x279afe6: mov    rdi,rbx
    0x279afe9: mov    rsi,rax
    0x279afec: call   1f47780 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::Push(lua_State*, GameCore::Cache::Player::Diplomacy*)@plt>
    0x279aff1: mov    eax,0x1
    0x279aff6: pop    rbx
    0x279aff7: ret
    0x279aff8: xor    eax,eax
    0x279affa: pop    rbx
    0x279affb: ret
    */
    xp2::unimplemented(0x279afd0);
}

// XP2 pending 0x279b000
int32_t IPlayer::lGetDiplomaticAI(lua_State * L) {
    /* XP2 assembly
    0x279b000: push   rbx
    0x279b001: mov    rbx,rdi
    0x279b004: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b009: test   rax,rax
    0x279b00c: je     279b028
    0x279b00e: mov    rdi,rax
    0x279b011: call   1fb0000 <GameCore::Cache::Player::Instance::GetDiplomaticAI() const@plt>
    0x279b016: mov    rdi,rbx
    0x279b019: mov    rsi,rax
    0x279b01c: call   1f39e90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::Push(lua_State*, GameCore::Cache::AI::Diplomatic*)@plt>
    0x279b021: mov    eax,0x1
    0x279b026: pop    rbx
    0x279b027: ret
    0x279b028: xor    eax,eax
    0x279b02a: pop    rbx
    0x279b02b: ret
    */
    xp2::unimplemented(0x279b000);
}

// XP2 pending 0x279b030
int32_t IPlayer::lGetGrandStrategicAI(lua_State * L) {
    /* XP2 assembly
    0x279b030: push   rbx
    0x279b031: mov    rbx,rdi
    0x279b034: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b039: test   rax,rax
    0x279b03c: je     279b058
    0x279b03e: mov    rdi,rax
    0x279b041: call   1f6d5f0 <GameCore::Cache::Player::Instance::GetGrandStrategicAI() const@plt>
    0x279b046: mov    rdi,rbx
    0x279b049: mov    rsi,rax
    0x279b04c: call   1eb42a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>::Push(lua_State*, GameCore::Cache::AI::GrandStrategic*)@plt>
    0x279b051: mov    eax,0x1
    0x279b056: pop    rbx
    0x279b057: ret
    0x279b058: xor    eax,eax
    0x279b05a: pop    rbx
    0x279b05b: ret
    */
    xp2::unimplemented(0x279b030);
}

// XP2 pending 0x279b060
int32_t IPlayer::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x279b060: push   rbx
    0x279b061: mov    rbx,rdi
    0x279b064: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b069: test   rax,rax
    0x279b06c: je     279b088
    0x279b06e: mov    rdi,rax
    0x279b071: call   1e53480 <GameCore::Cache::Player::Instance::GetReligion() const@plt>
    0x279b076: mov    rdi,rbx
    0x279b079: mov    rsi,rax
    0x279b07c: call   1f605f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::Push(lua_State*, GameCore::Cache::Player::Religion*)@plt>
    0x279b081: mov    eax,0x1
    0x279b086: pop    rbx
    0x279b087: ret
    0x279b088: xor    eax,eax
    0x279b08a: pop    rbx
    0x279b08b: ret
    */
    xp2::unimplemented(0x279b060);
}

// XP2 pending 0x279b090
int32_t IPlayer::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x279b090: push   rbx
    0x279b091: mov    rbx,rdi
    0x279b094: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b099: test   rax,rax
    0x279b09c: je     279b0b8
    0x279b09e: mov    rdi,rax
    0x279b0a1: call   1e5ce50 <GameCore::Cache::Player::Instance::GetTrade() const@plt>
    0x279b0a6: mov    rdi,rbx
    0x279b0a9: mov    rsi,rax
    0x279b0ac: call   1f998c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::Push(lua_State*, GameCore::Cache::Player::Trade*)@plt>
    0x279b0b1: mov    eax,0x1
    0x279b0b6: pop    rbx
    0x279b0b7: ret
    0x279b0b8: xor    eax,eax
    0x279b0ba: pop    rbx
    0x279b0bb: ret
    */
    xp2::unimplemented(0x279b090);
}

// XP2 pending 0x279b0c0
int32_t IPlayer::lGetTreasury(lua_State * L) {
    /* XP2 assembly
    0x279b0c0: push   rbx
    0x279b0c1: mov    rbx,rdi
    0x279b0c4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b0c9: test   rax,rax
    0x279b0cc: je     279b0e8
    0x279b0ce: mov    rdi,rax
    0x279b0d1: call   1e76890 <GameCore::Cache::Player::Instance::GetTreasury() const@plt>
    0x279b0d6: mov    rdi,rbx
    0x279b0d9: mov    rsi,rax
    0x279b0dc: call   1e2d360 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::Push(lua_State*, GameCore::Cache::Player::Treasury*)@plt>
    0x279b0e1: mov    eax,0x1
    0x279b0e6: pop    rbx
    0x279b0e7: ret
    0x279b0e8: xor    eax,eax
    0x279b0ea: pop    rbx
    0x279b0eb: ret
    */
    xp2::unimplemented(0x279b0c0);
}

// XP2 pending 0x279b0f0
int32_t IPlayer::lGetCities(lua_State * L) {
    /* XP2 assembly
    0x279b0f0: push   rbx
    0x279b0f1: mov    rbx,rdi
    0x279b0f4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b0f9: test   rax,rax
    0x279b0fc: je     279b118
    0x279b0fe: mov    rdi,rax
    0x279b101: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x279b106: mov    rdi,rbx
    0x279b109: mov    rsi,rax
    0x279b10c: call   1ef79f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::Push(lua_State*, GameCore::Cache::Player::Cities*)@plt>
    0x279b111: mov    eax,0x1
    0x279b116: pop    rbx
    0x279b117: ret
    0x279b118: xor    eax,eax
    0x279b11a: pop    rbx
    0x279b11b: ret
    */
    xp2::unimplemented(0x279b0f0);
}

// XP2 pending 0x279b120
int32_t IPlayer::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x279b120: push   rbx
    0x279b121: mov    rbx,rdi
    0x279b124: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b129: test   rax,rax
    0x279b12c: je     279b148
    0x279b12e: mov    rdi,rax
    0x279b131: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x279b136: mov    rdi,rbx
    0x279b139: mov    rsi,rax
    0x279b13c: call   1fb5a00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::Push(lua_State*, GameCore::Cache::Player::Districts*)@plt>
    0x279b141: mov    eax,0x1
    0x279b146: pop    rbx
    0x279b147: ret
    0x279b148: xor    eax,eax
    0x279b14a: pop    rbx
    0x279b14b: ret
    */
    xp2::unimplemented(0x279b120);
}

// XP2 pending 0x279b150
int32_t IPlayer::lGetGreatPeoplePoints(lua_State * L) {
    /* XP2 assembly
    0x279b150: push   rbx
    0x279b151: mov    rbx,rdi
    0x279b154: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b159: test   rax,rax
    0x279b15c: je     279b178
    0x279b15e: mov    rdi,rax
    0x279b161: call   1f08540 <GameCore::Cache::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x279b166: mov    rdi,rbx
    0x279b169: mov    rsi,rax
    0x279b16c: call   1eb1750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::Push(lua_State*, GameCore::Cache::Player::GreatPeoplePoints*)@plt>
    0x279b171: mov    eax,0x1
    0x279b176: pop    rbx
    0x279b177: ret
    0x279b178: xor    eax,eax
    0x279b17a: pop    rbx
    0x279b17b: ret
    */
    xp2::unimplemented(0x279b150);
}

// XP2 pending 0x279b180
int32_t IPlayer::lGetInfluence(lua_State * L) {
    /* XP2 assembly
    0x279b180: push   rbx
    0x279b181: mov    rbx,rdi
    0x279b184: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b189: test   rax,rax
    0x279b18c: je     279b1a8
    0x279b18e: mov    rdi,rax
    0x279b191: call   1eed4f0 <GameCore::Cache::Player::Instance::GetInfluence() const@plt>
    0x279b196: mov    rdi,rbx
    0x279b199: mov    rsi,rax
    0x279b19c: call   1f08220 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::Push(lua_State*, GameCore::Cache::Player::Influence*)@plt>
    0x279b1a1: mov    eax,0x1
    0x279b1a6: pop    rbx
    0x279b1a7: ret
    0x279b1a8: xor    eax,eax
    0x279b1aa: pop    rbx
    0x279b1ab: ret
    */
    xp2::unimplemented(0x279b180);
}

// XP2 pending 0x279b1b0
int32_t IPlayer::lGetInfluenceMap(lua_State * L) {
    /* XP2 assembly
    0x279b1b0: push   rbx
    0x279b1b1: mov    rbx,rdi
    0x279b1b4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b1b9: test   rax,rax
    0x279b1bc: je     279b1d8
    0x279b1be: mov    rdi,rax
    0x279b1c1: call   1f29100 <GameCore::Cache::Player::Instance::GetInfluenceMap() const@plt>
    0x279b1c6: mov    rdi,rbx
    0x279b1c9: mov    rsi,rax
    0x279b1cc: call   1e529a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::Push(lua_State*, GameCore::Cache::AI::InfluenceMap*)@plt>
    0x279b1d1: mov    eax,0x1
    0x279b1d6: pop    rbx
    0x279b1d7: ret
    0x279b1d8: xor    eax,eax
    0x279b1da: pop    rbx
    0x279b1db: ret
    */
    xp2::unimplemented(0x279b1b0);
}

// XP2 pending 0x279b1e0
int32_t IPlayer::lGetUnits(lua_State * L) {
    /* XP2 assembly
    0x279b1e0: push   rbx
    0x279b1e1: mov    rbx,rdi
    0x279b1e4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b1e9: test   rax,rax
    0x279b1ec: je     279b208
    0x279b1ee: mov    rdi,rax
    0x279b1f1: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x279b1f6: mov    rdi,rbx
    0x279b1f9: mov    rsi,rax
    0x279b1fc: call   1ed7cf0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::Push(lua_State*, GameCore::Cache::Player::Units*)@plt>
    0x279b201: mov    eax,0x1
    0x279b206: pop    rbx
    0x279b207: ret
    0x279b208: xor    eax,eax
    0x279b20a: pop    rbx
    0x279b20b: ret
    */
    xp2::unimplemented(0x279b1e0);
}

// XP2 pending 0x279b210
int32_t IPlayer::lGetWMDs(lua_State * L) {
    /* XP2 assembly
    0x279b210: push   rbx
    0x279b211: mov    rbx,rdi
    0x279b214: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b219: test   rax,rax
    0x279b21c: je     279b238
    0x279b21e: mov    rdi,rax
    0x279b221: call   1e0a1f0 <GameCore::Cache::Player::Instance::GetWMDs() const@plt>
    0x279b226: mov    rdi,rbx
    0x279b229: mov    rsi,rax
    0x279b22c: call   1e2ac20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::Push(lua_State*, GameCore::Cache::Player::WMDs*)@plt>
    0x279b231: mov    eax,0x1
    0x279b236: pop    rbx
    0x279b237: ret
    0x279b238: xor    eax,eax
    0x279b23a: pop    rbx
    0x279b23b: ret
    */
    xp2::unimplemented(0x279b210);
}

// XP2 pending 0x279b240
int32_t IPlayer::lGetImprovements(lua_State * L) {
    /* XP2 assembly
    0x279b240: push   rbx
    0x279b241: mov    rbx,rdi
    0x279b244: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b249: test   rax,rax
    0x279b24c: je     279b268
    0x279b24e: mov    rdi,rax
    0x279b251: call   1f0e4c0 <GameCore::Cache::Player::Instance::GetImprovements() const@plt>
    0x279b256: mov    rdi,rbx
    0x279b259: mov    rsi,rax
    0x279b25c: call   1ec4170 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::Push(lua_State*, GameCore::Cache::Player::Improvements*)@plt>
    0x279b261: mov    eax,0x1
    0x279b266: pop    rbx
    0x279b267: ret
    0x279b268: xor    eax,eax
    0x279b26a: pop    rbx
    0x279b26b: ret
    */
    xp2::unimplemented(0x279b240);
}

// XP2 pending 0x279b270
int32_t IPlayer::lGetStats(lua_State * L) {
    /* XP2 assembly
    0x279b270: push   rbx
    0x279b271: mov    rbx,rdi
    0x279b274: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b279: test   rax,rax
    0x279b27c: je     279b298
    0x279b27e: mov    rdi,rax
    0x279b281: call   1e2e100 <GameCore::Cache::Player::Instance::GetStats() const@plt>
    0x279b286: mov    rdi,rbx
    0x279b289: mov    rsi,rax
    0x279b28c: call   1f29a40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::Push(lua_State*, GameCore::Cache::Player::Stats*)@plt>
    0x279b291: mov    eax,0x1
    0x279b296: pop    rbx
    0x279b297: ret
    0x279b298: xor    eax,eax
    0x279b29a: pop    rbx
    0x279b29b: ret
    */
    xp2::unimplemented(0x279b270);
}

// XP2 pending 0x279b2a0
int32_t IPlayer::lGetAgendaTypes(lua_State * L) {
    /* XP2 assembly
    0x279b2a0: push   rbp
    0x279b2a1: push   r15
    0x279b2a3: push   r14
    0x279b2a5: push   rbx
    0x279b2a6: sub    rsp,0x18
    0x279b2aa: mov    r14,rdi
    0x279b2ad: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b2b2: mov    rdi,rax
    0x279b2b5: call   1e87ba0 <GameCore::Cache::Player::Instance::GetAgendas() const@plt>
    0x279b2ba: mov    rbx,rsp
    0x279b2bd: mov    rdi,rbx
    0x279b2c0: mov    rsi,rax
    0x279b2c3: call   1e575a0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x279b2c8: mov    rdi,rbx
    0x279b2cb: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x279b2d0: xor    edx,edx
    0x279b2d2: mov    rdi,r14
    0x279b2d5: mov    esi,eax
    0x279b2d7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279b2dc: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b2e1: mov    rbp,rsp
    0x279b2e4: mov    rdi,rbp
    0x279b2e7: call   1f84c00 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x279b2ec: mov    rbx,rax
    0x279b2ef: mov    rdi,rbp
    0x279b2f2: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x279b2f7: mov    r15,rax
    0x279b2fa: cmp    rbx,r15
    0x279b2fd: je     279b33a
    0x279b2ff: mov    ebp,0x1
    0x279b304: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x279b310: mov    esi,DWORD PTR [rbx]
    0x279b312: cmp    esi,0xffffffff
    0x279b315: je     279b331
    0x279b317: mov    rdi,r14
    0x279b31a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279b31f: mov    esi,0xfffffffe
    0x279b324: mov    rdi,r14
    0x279b327: mov    edx,ebp
    0x279b329: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279b32e: add    ebp,0x1
    0x279b331: add    rbx,0x4
    0x279b335: cmp    r15,rbx
    0x279b338: jne    279b310
    0x279b33a: mov    rdi,rsp
    0x279b33d: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x279b342: mov    eax,0x1
    0x279b347: add    rsp,0x18
    0x279b34b: pop    rbx
    0x279b34c: pop    r14
    0x279b34e: pop    r15
    0x279b350: pop    rbp
    0x279b351: ret
    0x279b352: jmp    279b356
    0x279b354: jmp    279b356
    0x279b356: mov    rbx,rax
    0x279b359: mov    rdi,rsp
    0x279b35c: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x279b361: mov    rdi,rbx
    0x279b364: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x279b2a0);
}

// XP2 pending 0x279b370
int32_t IPlayer::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x279b370: push   rbx
    0x279b371: mov    rbx,rdi
    0x279b374: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b379: mov    rdi,rax
    0x279b37c: call   1f74c00 <GameCore::Cache::Player::Instance::GetProperties() const@plt>
    0x279b381: mov    esi,0x2
    0x279b386: mov    rdi,rbx
    0x279b389: mov    rdx,rax
    0x279b38c: pop    rbx
    0x279b38d: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    xp2::unimplemented(0x279b370);
}

// XP2 pending 0x279b3a0
int32_t IPlayer::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x279b3a0: push   r14
    0x279b3a2: push   rbx
    0x279b3a3: push   rax
    0x279b3a4: mov    rbx,rdi
    0x279b3a7: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x279b3ac: mov    rdi,rax
    0x279b3af: call   1f74c00 <GameCore::Cache::Player::Instance::GetProperties() const@plt>
    0x279b3b4: mov    r14,rax
    0x279b3b7: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x279b3bc: mov    r8,QWORD PTR [rax]
    0x279b3bf: mov    ecx,0x1
    0x279b3c4: mov    rdi,rax
    0x279b3c7: mov    rsi,rbx
    0x279b3ca: mov    rdx,r14
    0x279b3cd: call   QWORD PTR [r8+0xa8]
    0x279b3d4: mov    eax,0x1
    0x279b3d9: add    rsp,0x8
    0x279b3dd: pop    rbx
    0x279b3de: pop    r14
    0x279b3e0: ret
    */
    xp2::unimplemented(0x279b3a0);
}

// XP2 pending 0x279b400
void IPlayer::PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x279b400: push   rbx
    0x279b401: mov    rbx,rdi
    0x279b404: mov    edi,esi
    0x279b406: call   1e88fc0 <GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x279b40b: mov    rdi,rbx
    0x279b40e: mov    rsi,rax
    0x279b411: pop    rbx
    0x279b412: jmp    1edc880 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    */
    xp2::unimplemented(0x279b400);
}

// XP2 pending 0x279b420
GameCore::Lua::PlayerReference & IPlayer::GetPlayerReference(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x279b420: push   rbx
    0x279b421: mov    ebx,edi
    0x279b423: cmp    ebx,0x3e8
    0x279b429: jne    279b434
    0x279b42b: lea    rax,[rip+0x14648c2]        # 3bffcf4 <GameCore::Cache::Lua::ms_kObserverReference>
    0x279b432: pop    rbx
    0x279b433: ret
    0x279b434: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b439: mov    rdi,rax
    0x279b43c: call   1f461c0 <GameCore::Cache::Player::Manager::GetPlayerToID() const@plt>
    0x279b441: movsxd rcx,ebx
    0x279b444: lea    rax,[rax+rcx*4]
    0x279b448: pop    rbx
    0x279b449: ret
    */
    xp2::unimplemented(0x279b420);
}

// XP2 pending 0x279b450
const GameCore::Cache::Player::Instance * IPlayer::GetPlayerInstance(lua_State * L) {
    /* XP2 assembly
    0x279b450: push   rbx
    0x279b451: mov    esi,0x1
    0x279b456: mov    edx,0x1
    0x279b45b: call   1f89140 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x279b460: test   rax,rax
    0x279b463: je     279b48b
    0x279b465: mov    ebx,DWORD PTR [rax]
    0x279b467: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b46c: mov    rdi,rax
    0x279b46f: mov    esi,ebx
    0x279b471: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x279b476: test   al,al
    0x279b478: je     279b48f
    0x279b47a: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b47f: mov    rdi,rax
    0x279b482: mov    esi,ebx
    0x279b484: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x279b489: pop    rbx
    0x279b48a: ret
    0x279b48b: xor    eax,eax
    0x279b48d: pop    rbx
    0x279b48e: ret
    0x279b48f: xor    eax,eax
    0x279b491: pop    rbx
    0x279b492: ret
    */
    xp2::unimplemented(0x279b450);
}

// XP2 pending 0x279b4a0
const GameCore::Cache::Player::Instance * IPlayer::GetPlayerInstance(lua_State * L, int iIndex) {
    /* XP2 assembly
    0x279b4a0: push   rbp
    0x279b4a1: push   rbx
    0x279b4a2: push   rax
    0x279b4a3: mov    ebp,esi
    0x279b4a5: mov    rbx,rdi
    0x279b4a8: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b4ad: mov    rdi,rbx
    0x279b4b0: mov    esi,ebp
    0x279b4b2: mov    rdx,rax
    0x279b4b5: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279b4ba: test   al,al
    0x279b4bc: je     279b4d1
    0x279b4be: mov    edx,0x1
    0x279b4c3: mov    rdi,rbx
    0x279b4c6: mov    esi,ebp
    0x279b4c8: call   1f89140 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x279b4cd: mov    ebx,DWORD PTR [rax]
    0x279b4cf: jmp    279b4f2
    0x279b4d1: mov    rdi,rbx
    0x279b4d4: mov    esi,ebp
    0x279b4d6: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x279b4db: test   eax,eax
    0x279b4dd: je     279b4ed
    0x279b4df: mov    rdi,rbx
    0x279b4e2: mov    esi,ebp
    0x279b4e4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279b4e9: mov    ebx,eax
    0x279b4eb: jmp    279b4f2
    0x279b4ed: mov    ebx,0xffffffff
    0x279b4f2: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b4f7: mov    rdi,rax
    0x279b4fa: mov    esi,ebx
    0x279b4fc: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x279b501: test   al,al
    0x279b503: je     279b516
    0x279b505: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x279b50a: mov    rdi,rax
    0x279b50d: mov    esi,ebx
    0x279b50f: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x279b514: jmp    279b518
    0x279b516: xor    eax,eax
    0x279b518: add    rsp,0x8
    0x279b51c: pop    rbx
    0x279b51d: pop    rbp
    0x279b51e: ret
    */
    xp2::unimplemented(0x279b4a0);
}

// XP2 pending 0x279b520
GameCore::PlayerTypes IPlayer::GetPlayerID(lua_State * L, int iIndex) {
    /* XP2 assembly
    0x279b520: push   rbp
    0x279b521: push   rbx
    0x279b522: push   rax
    0x279b523: mov    ebp,esi
    0x279b525: mov    rbx,rdi
    0x279b528: call   1f55210 <GameCore::Cache::Lua::IPlayer::GetTypeName()@plt>
    0x279b52d: mov    rdi,rbx
    0x279b530: mov    esi,ebp
    0x279b532: mov    rdx,rax
    0x279b535: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x279b53a: test   al,al
    0x279b53c: je     279b551
    0x279b53e: mov    edx,0x1
    0x279b543: mov    rdi,rbx
    0x279b546: mov    esi,ebp
    0x279b548: call   1f89140 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x279b54d: mov    eax,DWORD PTR [rax]
    0x279b54f: jmp    279b574
    0x279b551: mov    rdi,rbx
    0x279b554: mov    esi,ebp
    0x279b556: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x279b55b: test   eax,eax
    0x279b55d: je     279b56f
    0x279b55f: mov    rdi,rbx
    0x279b562: mov    esi,ebp
    0x279b564: add    rsp,0x8
    0x279b568: pop    rbx
    0x279b569: pop    rbp
    0x279b56a: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279b56f: mov    eax,0xffffffff
    0x279b574: add    rsp,0x8
    0x279b578: pop    rbx
    0x279b579: pop    rbp
    0x279b57a: ret
    */
    xp2::unimplemented(0x279b520);
}

// Linux XP2 RVA 0x279b580
IPlayer::IPlayer() = default;

// Linux XP2 RVA 0x279b3f0
void IPlayer::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x279b920
const char* IPlayer::GetTypeName() { return "CachePlayer"; }

} // namespace GameCore::Cache::Lua
