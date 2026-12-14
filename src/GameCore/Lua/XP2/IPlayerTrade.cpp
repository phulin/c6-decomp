#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Lua/XP2/IPlayerTrade.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebc60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTrade>();
}

// Linux XP2 RVA 0x2cebcd0
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerTrade::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "CalcFavorPerTurnFromTradePartners", lCalcFavorPerTurnFromTradePartners);
}

// Linux XP2 RVA 0x2cebd10
IPlayerTrade::IPlayerTrade() = default;

// Linux XP2 RVA 0x2cebd30
int32_t IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State* L) {
    const auto* player = GetInstance(L, 1);
    const auto* game = ScriptMapBindings::Get(L).map.world.game.components;
    const auto* routes = game ? Simulation::Components::TradeComponent::Get(*game) : nullptr;
    const auto* congress = game ? GameCore::Congress::Manager::Get(*game) : nullptr;
    const int favor = routes && congress
        ? player->CalcFavorPerTurnFromTradePartners(*routes, congress->favor_per_partner) : 0;
    Args::pushValue(L, favor);
    return 1;
}

} // namespace GameCore::Lua::XP2
