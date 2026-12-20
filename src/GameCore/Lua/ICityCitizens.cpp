#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Transfer.hpp"

namespace GameCore::Lua {

namespace {
Simulation::CityCommandContext citizenContext(lua_State* L, GameCore::City::Citizens& citizens, int yield) {
    auto& world = ScriptMapBindings::Get(L).map.world.build.game;
    if (!world.transfers || !world.workers || !citizens.parent)
        luaL_error(L, "Missing citizen context.");
    if (unsigned(yield) >= citizens.focus.size()) luaL_error(L, "Invalid yield index.");
    auto& city = const_cast<GameCore::City::Instance&>(citizens.GetCity());
    Simulation::CityCommandContext context{*world.transfers, city};
    if (world.city_report) {
        context.report_focus = [&world, &city](auto hash, auto) {
            world.city_report(hash, city.GetComponentID());
        };
    }
    return context;
}
} // namespace

// Linux XP2 RVA 0x2ca4430
void ICityCitizens::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsYieldFavored", lIsYieldFavored);
    GameCore::Lua::detail::setMethod(L, t, "IsYieldDisfavored", lIsYieldDisfavored);
    GameCore::Lua::detail::setMethod(L, t, "SetFavoredYield", lSetFavoredYield);
    GameCore::Lua::detail::setMethod(L, t, "SetDisfavoredYield", lSetDisfavoredYield);
}

// Linux XP2 RVA 0x2ca4500
int32_t ICityCitizens::lIsYieldFavored(lua_State* L) {
    auto* citizens = GetInstance(L, 1);
    const int yield = Args::toValue<int>(L, 2);
    Args::pushValue(L, citizenContext(L, *citizens, yield).IsYieldFavored(yield));
    return 1;
}

// Linux XP2 RVA 0x2ca4510
int32_t ICityCitizens::lIsYieldDisfavored(lua_State* L) {
    auto* citizens = GetInstance(L, 1);
    const int yield = Args::toValue<int>(L, 2);
    Args::pushValue(L, citizenContext(L, *citizens, yield).IsYieldDisfavored(yield));
    return 1;
}

// Linux XP2 RVA 0x2ca4520
int32_t ICityCitizens::lSetFavoredYield(lua_State* L) {
    auto* citizens = GetInstance(L, 1);
    const int yield = Args::toValue<int>(L, 2);
    const bool enabled = Args::toValue<bool>(L, 3);
    citizenContext(L, *citizens, yield).SetFavoredYield(yield, enabled);
    return 0;
}

// Linux XP2 RVA 0x2ca4530
int32_t ICityCitizens::lSetDisfavoredYield(lua_State* L) {
    auto* citizens = GetInstance(L, 1);
    const int yield = Args::toValue<int>(L, 2);
    const bool enabled = Args::toValue<bool>(L, 3);
    citizenContext(L, *citizens, yield).SetDisfavoredYield(yield, enabled);
    return 0;
}

// Linux XP2 RVA 0x2ca3090
const char* ICityCitizens::GetTypeName() { return "CityCitizens"; }

// Linux XP2 RVA 0x2ca44f0
void ICityCitizens::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
