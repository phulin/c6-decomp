#include "GameCore/Lua/XP1/IPlayerManager.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceac20
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerManager>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2ceac90
void IPlayerManager::RegisterMembers(lua_State* L) {
    GameCore::Lua::IPlayerManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCitiesPlayer, "GetFreeCitiesPlayer");
    RegisterMethod(L, lGetFreeCitiesPlayerID, "GetFreeCitiesPlayerID");
}

// XP2 pending 0x2ceacd0
int32_t IPlayerManager::lGetFreeCitiesPlayer(lua_State * L) {
    /* XP2 assembly
    0x2ceacd0: push   rbx
    0x2ceacd1: mov    rbx,rdi
    0x2ceacd4: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x2ceacd9: mov    rdi,rax
    0x2ceacdc: call   1e44840 <GameCore::FreeCities::Manager::GetPlayer() const@plt>
    0x2ceace1: mov    rdi,rax
    0x2ceace4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceace9: mov    rdi,rbx
    0x2ceacec: mov    esi,eax
    0x2ceacee: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2ceacf3: mov    eax,0x1
    0x2ceacf8: pop    rbx
    0x2ceacf9: ret
    */
    xp2::unimplemented(0x2ceacd0);
}

// XP2 pending 0x2cead00
int32_t IPlayerManager::lGetFreeCitiesPlayerID(lua_State * L) {
    /* XP2 assembly
    0x2cead00: push   rbx
    0x2cead01: mov    rbx,rdi
    0x2cead04: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x2cead09: mov    rdi,rax
    0x2cead0c: call   1e44840 <GameCore::FreeCities::Manager::GetPlayer() const@plt>
    0x2cead11: mov    rdi,rax
    0x2cead14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cead19: mov    rdi,rbx
    0x2cead1c: mov    esi,eax
    0x2cead1e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cead23: mov    eax,0x1
    0x2cead28: pop    rbx
    0x2cead29: ret
    */
    xp2::unimplemented(0x2cead00);
}

// Linux XP2 RVA 0x2cead30
IPlayerManager::IPlayerManager() = default;

} // namespace GameCore::Lua::XP1
