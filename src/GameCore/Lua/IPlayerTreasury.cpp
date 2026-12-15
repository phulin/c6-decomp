#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Lua/IPlayerTreasury.hpp"

namespace GameCore::Lua {

namespace {
const Simulation::TreasuryInputs& treasuryInputs(lua_State* L, Player::Treasury* treasury) {
    const auto* player = ScriptMapBindings::Get(L).map.world.game.GetPlayer(treasury->GetPlayer());
    auto* active = player ? player->active_upkeep() : nullptr;
    if (!active || &active->treasury != treasury) luaL_error(L, "Player has no treasury inputs.");
    return active->gold;
}
} // namespace

// Linux XP2 RVA 0x2cddb50
void IPlayerTreasury::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetGoldYield", lGetGoldYield);
    GameCore::Lua::detail::setMethod(L, t, "GetGoldBalance", lGetGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "SetGoldBalance", lSetGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "ChangeGoldBalance", lChangeGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "ChangeGoldBalanceByPercentage", lChangeGoldBalanceByPercentage);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalMaintenance", lGetTotalMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingMaintenance", lGetBuildingMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrictMaintenance", lGetDistrictMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitMaintenance", lGetUnitMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetWMDMaintenance", lGetWMDMaintenance);
}

// Linux XP2 RVA 0x2cddd20
int32_t IPlayerTreasury::lChangeGoldBalanceByPercentage(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    treasury->MultiplyGoldBalance(int(unsigned(lua_tointeger(L, 2)) << 8));
    return 0;
}

// Linux XP2 RVA 0x2cddda0
int32_t IPlayerTreasury::lGetGoldYield(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    const auto& inputs = treasuryInputs(L, treasury);
    Args::pushValue(L, FixedPointT<8>::FromRaw(treasury->GetGoldYield(inputs)));
    return 1;
}

// Linux XP2 RVA 0x2cdddb0
int32_t IPlayerTreasury::lGetGoldBalance(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    Args::pushValue(L, FixedPointT<8>::FromRaw(treasury->GetGoldBalance()));
    return 1;
}

// Linux XP2 RVA 0x2cdddc0
int32_t IPlayerTreasury::lSetGoldBalance(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    treasury->SetGoldBalance(Args::toValue<FixedPointT<8>>(L, 2).raw);
    return 0;
}

// Linux XP2 RVA 0x2cdddd0
int32_t IPlayerTreasury::lChangeGoldBalance(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    treasury->ChangeGoldBalance(Args::toValue<FixedPointT<8>>(L, 2).raw);
    return 0;
}

// Linux XP2 RVA 0x2cddde0
int32_t IPlayerTreasury::lGetTotalMaintenance(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    const auto& inputs = treasuryInputs(L, treasury);
    Args::pushValue(L, FixedPointT<8>::FromRaw(treasury->GetTotalMaintenance(inputs)));
    return 1;
}

// XP2 pending 0x2cdddf0
int32_t IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdddf0: mov    rsi,QWORD PTR [rip+0xe3be81]        # 3b19c78 <GameCore::Player::Treasury::GetBuildingMaintenance() const+0xf7db58>
    0x2cdddf7: xor    edx,edx
    0x2cdddf9: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdddf0);
}

// XP2 pending 0x2cdde00
int32_t IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde00: mov    rsi,QWORD PTR [rip+0xe2f719]        # 3b0d520 <GameCore::Player::Treasury::GetDistrictMaintenance() const+0xf71270>
    0x2cdde07: xor    edx,edx
    0x2cdde09: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdde00);
}

// Linux XP2 RVA 0x2cdde10
int32_t IPlayerTreasury::lGetUnitMaintenance(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    const auto& inputs = treasuryInputs(L, treasury);
    Args::pushValue(L, treasury->GetUnitMaintenance(inputs.units, inputs.stats));
    return 1;
}

// Linux XP2 RVA 0x2cdde20
int32_t IPlayerTreasury::lGetWMDMaintenance(lua_State* L) {
    auto* treasury = GetInstance(L, 1);
    const auto& inputs = treasuryInputs(L, treasury);
    Args::pushValue(L, treasury->GetWMDMaintenance(inputs.wmds));
    return 1;
}

// Linux XP2 RVA 0x2cd6250
const char* IPlayerTreasury::GetTypeName() { return "PlayerTreasury"; }

// Linux XP2 RVA 0x2cddd90
void IPlayerTreasury::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
