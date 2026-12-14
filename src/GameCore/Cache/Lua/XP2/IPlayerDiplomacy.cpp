#include "GameCore/Cache/Lua/XP2/IPlayerDiplomacy.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813890
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x2813900
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IPlayerDiplomacy::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "CalcFavorPerTurnFromAlliances", lCalcFavorPerTurnFromAlliances);
    GameCore::Lua::detail::setMethod(L, t, "GetGrievancesAgainst", lGetGrievancesAgainst);
}

// XP2 pending 0x2813970
int32_t IPlayerDiplomacy::lGetGrievancesAgainst(lua_State * L) {
    /* XP2 assembly
    0x2813970: push   r14
    0x2813972: push   rbx
    0x2813973: push   rax
    0x2813974: mov    rbx,rdi
    0x2813977: mov    esi,0x1
    0x281397c: mov    edx,0x1
    0x2813981: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2813986: mov    r14,rax
    0x2813989: mov    esi,0x2
    0x281398e: mov    rdi,rbx
    0x2813991: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2813996: mov    rdi,r14
    0x2813999: mov    esi,eax
    0x281399b: call   1f06460 <GameCore::Cache::Player::Diplomacy::GetGrievancesWithPlayer(GameCore::PlayerTypes) const@plt>
    0x28139a0: mov    rdi,rbx
    0x28139a3: mov    esi,eax
    0x28139a5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28139aa: mov    eax,0x1
    0x28139af: add    rsp,0x8
    0x28139b3: pop    rbx
    0x28139b4: pop    r14
    0x28139b6: ret
    */
    xp2::unimplemented(0x2813970);
}

// Linux XP2 RVA 0x28139c0
IPlayerDiplomacy::IPlayerDiplomacy() = default;

// XP2 pending 0x28139e0
int32_t IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    /* XP2 assembly
    0x28139e0: mov    rsi,QWORD PTR [rip+0x130ad61]        # 3b1e748 <GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances() const+0x134f6c8>
    0x28139e7: xor    edx,edx
    0x28139e9: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x28139e0);
}

} // namespace GameCore::Cache::Lua::XP2
