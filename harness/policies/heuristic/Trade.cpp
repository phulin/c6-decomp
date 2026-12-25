#include <algorithm>
#include <tuple>

#include "Strategy.hpp"

namespace Policies::Heuristic {

std::optional<Command> OrderTrader(const View& view) {
    const auto routes = view.TradeRoutes();
    const auto origins = view.TradeOrigins();
    if (routes.empty() && origins.empty()) return std::nullopt;
    const auto& facts = view.Known();
    const Board board(facts);
    std::vector<int> enemies;
    for (const auto& [id, unit] : facts.foreign_units)
        if (unit.current && facts.hostile.count(unit.owner) && facts.unit_types.at(unit.type).Attacks()) enemies.push_back(unit.plot);
    const auto is_near = [&](int plot, const std::vector<int>& threats, int radius) {
        return std::any_of(threats.begin(), threats.end(), [&](int threat) { return board.GetDistance(plot, threat) <= radius; });
    };
    const auto is_unsafe = [&](int plot) {
        const Tile* tile = FindTile(view, plot);
        return is_near(plot, enemies, 1) || is_near(plot, facts.camps, 2) || (tile && facts.hostile.count(tile->owner));
    };
    const auto make = [](Command::Kind kind, int trader, int city) {
        Command command;
        command.kind = kind;
        command.actor = trader;
        command.target = city;
        return command;
    };

    std::optional<std::tuple<long long, int, int, int>> best;
    for (const auto& route : routes) {
        if (std::any_of(route.path.begin(), route.path.end(), is_unsafe)) continue;
        const Yields& income = route.income;
        long long score = 5LL * income.food + 6LL * income.production + 3LL * income.gold + 4LL * income.science + 5LL * income.culture + 2LL * income.faith;
        if (route.domestic) {
            // A trader leaves a road behind.
            const auto roads = std::count_if(route.path.begin(), route.path.end(), [&](int plot) {
                const Tile* tile = FindTile(view, plot);
                return tile && tile->city == NONE && !tile->road && !tile->IsWater();
            });
            score += 60 * std::min<long long>(roads, 6);
        } else if (route.quest) {
            score += 500;
        }
        const std::tuple<long long, int, int, int> rank(score, -static_cast<int>(route.path.size()), -route.trader, -route.city);
        if (!best || rank > *best) best = rank;
    }
    if (best) return make(Command::TRADE, -std::get<2>(*best), -std::get<3>(*best));

    // Only a trader outside any city needs a new home. Others would go back and forth.
    std::optional<std::tuple<int, int, int>> home;
    for (const auto& origin : origins) {
        const auto unit = facts.units.find(origin.trader);
        const auto city = facts.cities.find(origin.city);
        if (unit == facts.units.end() || city == facts.cities.end() || is_unsafe(city->second.plot)) continue;
        if (std::any_of(facts.cities.begin(), facts.cities.end(), [&](const auto& own) { return own.second.plot == unit->second.plot; })) continue;
        const std::tuple<int, int, int> rank(city->second.population, -origin.trader, -origin.city);
        if (!home || rank > *home) home = rank;
    }
    if (home) return make(Command::CHANGE_ORIGIN, -std::get<1>(*home), -std::get<2>(*home));
    return std::nullopt;
}

} // namespace Policies::Heuristic
