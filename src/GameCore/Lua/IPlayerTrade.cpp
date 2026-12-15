#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdd8f0
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTrade>();
}

// Linux XP2 RVA 0x2cdd970
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CountOutgoingRoutes", lCountOutgoingRoutes);
    GameCore::Lua::detail::setMethod(L, t, "GetOutgoingRouteCapacity", lGetOutgoingRouteCapacity);
}

// Linux XP2 RVA 0x2cdd9e0
IPlayerTrade::IPlayerTrade() = default;

// Linux XP2 RVA 0x2cdda00
int32_t IPlayerTrade::lCountOutgoingRoutes(lua_State* L) {
    const auto* player = GetInstance(L, 1);
    const auto* game = ScriptMapBindings::Get(L).map.world.game.components;
    Args::pushValue(L, player->CountOutgoingRoutes(game ? Simulation::Components::TradeComponent::Get(*game) : nullptr));
    return 1;
}

// Linux XP2 RVA 0x2cdda10
int32_t IPlayerTrade::lGetOutgoingRouteCapacity(lua_State* L) {
    Args::pushValue(L, GetInstance(L, 1)->GetOutgoingRouteCapacity());
    return 1;
}

// Linux XP2 RVA 0x2cd6230
const char* IPlayerTrade::GetTypeName() { return "PlayerTrade"; }

// Linux XP2 RVA 0x2cdd960
void IPlayerTrade::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
