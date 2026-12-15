#include "GameCore/Cache/Lua/IGameHeroesManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278fae0
void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameHeroesManager>();
}

// Linux XP2 RVA 0x278fb60
void IGameHeroesManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetUnitHeroClass", lGetUnitHeroClass);
    GameCore::Lua::detail::setMethod(L, t, "IsHeroDiscovered", lIsHeroDiscovered);
    GameCore::Lua::detail::setMethod(L, t, "GetHeroClaimPlayer", lGetHeroClaimPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetHeroOriginCityID", lGetHeroOriginCityID);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerHeroOriginBuildingType", lGetPlayerHeroOriginBuildingType);
    GameCore::Lua::detail::setMethod(L, t, "GetHeroClassBaseCharges", lGetHeroClassBaseCharges);
}

// XP2 pending 0x278fc80
int32_t IGameHeroesManager::lGetHeroOriginCityID(lua_State * L) {
    /* XP2 assembly
    0x278fc80: push   rbp
    0x278fc81: push   r15
    0x278fc83: push   r14
    0x278fc85: push   rbx
    0x278fc86: sub    rsp,0x18
    0x278fc8a: mov    rbx,rdi
    0x278fc8d: mov    esi,0x1
    0x278fc92: mov    edx,0x1
    0x278fc97: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278fc9c: mov    r14,rax
    0x278fc9f: mov    esi,0x2
    0x278fca4: mov    rdi,rbx
    0x278fca7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278fcac: mov    ebp,eax
    0x278fcae: lea    rdi,[rsp+0x8]
    0x278fcb3: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x278fcb8: test   r14,r14
    0x278fcbb: je     278fce1
    0x278fcbd: cmp    ebp,0xffffffff
    0x278fcc0: je     278fce1
    0x278fcc2: lea    r15,[rsp+0x10]
    0x278fcc7: mov    rdi,r15
    0x278fcca: mov    rsi,r14
    0x278fccd: mov    edx,ebp
    0x278fccf: call   1f367e0 <GameCore::Cache::Game::HeroesManager::GetHeroOriginCityID(GameCore::HeroClassTypes) const@plt>
    0x278fcd4: lea    rdi,[rsp+0x8]
    0x278fcd9: mov    rsi,r15
    0x278fcdc: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x278fce1: lea    rsi,[rsp+0x8]
    0x278fce6: mov    rdi,rbx
    0x278fce9: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x278fcee: mov    eax,0x1
    0x278fcf3: add    rsp,0x18
    0x278fcf7: pop    rbx
    0x278fcf8: pop    r14
    0x278fcfa: pop    r15
    0x278fcfc: pop    rbp
    0x278fcfd: ret
    */
    xp2::unimplemented(0x278fc80);
}

// XP2 pending 0x278fd00
int32_t IGameHeroesManager::lGetPlayerHeroOriginBuildingType(lua_State * L) {
    /* XP2 assembly
    0x278fd00: push   r14
    0x278fd02: push   rbx
    0x278fd03: push   rax
    0x278fd04: mov    rbx,rdi
    0x278fd07: mov    esi,0x1
    0x278fd0c: mov    edx,0x1
    0x278fd11: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278fd16: mov    r14,rax
    0x278fd19: mov    esi,0x2
    0x278fd1e: mov    rdi,rbx
    0x278fd21: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278fd26: mov    rdi,r14
    0x278fd29: mov    esi,eax
    0x278fd2b: call   1f6b300 <GameCore::Cache::Game::HeroesManager::GetPlayerHeroOriginBuildingType(GameCore::PlayerTypes) const@plt>
    0x278fd30: mov    rdi,rbx
    0x278fd33: mov    esi,eax
    0x278fd35: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278fd3a: mov    eax,0x1
    0x278fd3f: add    rsp,0x8
    0x278fd43: pop    rbx
    0x278fd44: pop    r14
    0x278fd46: ret
    */
    xp2::unimplemented(0x278fd00);
}

// XP2 pending 0x278fd50
int32_t IGameHeroesManager::lGetHeroClassBaseCharges(lua_State * L) {
    /* XP2 assembly
    0x278fd50: push   rbx
    0x278fd51: mov    rbx,rdi
    0x278fd54: mov    esi,0x1
    0x278fd59: mov    edx,0x1
    0x278fd5e: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278fd63: mov    esi,0x2
    0x278fd68: mov    rdi,rbx
    0x278fd6b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278fd70: mov    edi,eax
    0x278fd72: call   1f07ee0 <GameCore::Game::HeroesManager::GetHeroClassBaseCharges(GameCore::HeroClassTypes)@plt>
    0x278fd77: mov    rdi,rbx
    0x278fd7a: mov    esi,eax
    0x278fd7c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278fd81: mov    eax,0x1
    0x278fd86: pop    rbx
    0x278fd87: ret
    */
    xp2::unimplemented(0x278fd50);
}

// Linux XP2 RVA 0x278fd90
IGameHeroesManager::IGameHeroesManager() = default;

// XP2 pending 0x278fdb0
int32_t IGameHeroesManager::lGetUnitHeroClass(lua_State * L) {
    /* XP2 assembly
    0x278fdb0: mov    rsi,QWORD PTR [rip+0x138bec1]        # 3b1bc78 <GameCore::Cache::Game::HeroesManager::GetUnitHeroClass(GameCore::UnitTypes) const+0x13c0eb8>
    0x278fdb7: xor    edx,edx
    0x278fdb9: jmp    1f238f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::BasicLuaMethod<GameCore::HeroClassTypes, GameCore::UnitTypes>(lua_State*, GameCore::HeroClassTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::UnitTypes) const)@plt>
    */
    xp2::unimplemented(0x278fdb0);
}

// XP2 pending 0x278fdc0
int32_t IGameHeroesManager::lIsHeroDiscovered(lua_State * L) {
    /* XP2 assembly
    0x278fdc0: mov    rsi,QWORD PTR [rip+0x137d0f9]        # 3b0cec0 <GameCore::Cache::Game::HeroesManager::IsHeroDiscovered(GameCore::PlayerTypes, GameCore::HeroClassTypes)+0x13b2090>
    0x278fdc7: xor    edx,edx
    0x278fdc9: jmp    1f38df0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State*, bool (GameCore::Cache::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::HeroClassTypes))@plt>
    */
    xp2::unimplemented(0x278fdc0);
}

// XP2 pending 0x278fdd0
int32_t IGameHeroesManager::lGetHeroClaimPlayer(lua_State * L) {
    /* XP2 assembly
    0x278fdd0: mov    rsi,QWORD PTR [rip+0x1377d69]        # 3b07b40 <GameCore::Cache::Game::HeroesManager::GetHeroClaimPlayer(GameCore::HeroClassTypes)+0x13accb0>
    0x278fdd7: xor    edx,edx
    0x278fdd9: jmp    1ead110 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::HeroClassTypes))@plt>
    */
    xp2::unimplemented(0x278fdd0);
}

// Linux XP2 RVA 0x278b220
const char* IGameHeroesManager::GetTypeName() { return "CacheGameHeroesManager"; }

// Linux XP2 RVA 0x278fb50
void IGameHeroesManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
