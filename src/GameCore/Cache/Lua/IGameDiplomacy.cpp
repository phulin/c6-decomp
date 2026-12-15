#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b9f0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameDiplomacy>();
}

// Linux XP2 RVA 0x278ba70
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetMinPeaceDuration", lGetMinPeaceDuration);
    GameCore::Lua::detail::setMethod(L, t, "GetDenounceTimeLimit", lGetDenounceTimeLimit);
}

// XP2 pending 0x278bae0
int32_t IGameDiplomacy::lGetMinPeaceDuration(lua_State * L) {
    /* XP2 assembly
    0x278bae0: push   rbx
    0x278bae1: mov    rbx,rdi
    0x278bae4: mov    esi,0x1
    0x278bae9: mov    edx,0x1
    0x278baee: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x278baf3: mov    rdi,rax
    0x278baf6: call   1e157d0 <GameCore::Cache::Game::DiplomaticRelations::GetMinPeaceDuration()@plt>
    0x278bafb: mov    rdi,rbx
    0x278bafe: mov    esi,eax
    0x278bb00: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278bb05: mov    eax,0x1
    0x278bb0a: pop    rbx
    0x278bb0b: ret
    */
    xp2::unimplemented(0x278bae0);
}

// XP2 pending 0x278bb10
int32_t IGameDiplomacy::lGetDenounceTimeLimit(lua_State * L) {
    /* XP2 assembly
    0x278bb10: push   rbx
    0x278bb11: mov    rbx,rdi
    0x278bb14: mov    esi,0x1
    0x278bb19: mov    edx,0x1
    0x278bb1e: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x278bb23: mov    rdi,rax
    0x278bb26: call   1ee2db0 <GameCore::Cache::Game::DiplomaticRelations::GetDenounceTimeLimit()@plt>
    0x278bb2b: mov    rdi,rbx
    0x278bb2e: mov    esi,eax
    0x278bb30: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278bb35: mov    eax,0x1
    0x278bb3a: pop    rbx
    0x278bb3b: ret
    */
    xp2::unimplemented(0x278bb10);
}

// Linux XP2 RVA 0x278bb40
IGameDiplomacy::IGameDiplomacy() = default;

// Linux XP2 RVA 0x278b260
const char* IGameDiplomacy::GetTypeName() { return "CacheGameDiplomacy"; }

// Linux XP2 RVA 0x278ba60
void IGameDiplomacy::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
