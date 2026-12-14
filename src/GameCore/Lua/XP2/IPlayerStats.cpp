#include "GameCore/Lua/XP2/IPlayerStats.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebb10
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerStats>();
}

// Linux XP2 RVA 0x2cebb80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerStats::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "ChangeScienceVictoryPoints", lChangeScienceVictoryPoints);
}

// Linux XP2 RVA 0x2cebbc0
IPlayerStats::IPlayerStats() = default;

// XP2 pending 0x2cebbe0
int32_t IPlayerStats::lChangeScienceVictoryPoints(lua_State * L) {
    /* XP2 assembly
    0x2cebbe0: mov    rsi,QWORD PTR [rip+0xe1bb61]        # 3b07748 <GameCore::Player::Stats::ChangeScienceVictoryPoints(FixedPointT<8u>)+0xf87568>
    0x2cebbe7: xor    edx,edx
    0x2cebbe9: jmp    1e4c0f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Stats::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cebbe0);
}

} // namespace GameCore::Lua::XP2
