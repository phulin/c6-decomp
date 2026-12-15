#pragma once

#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <stdexcept>

namespace Simulation::Village {

template<class T>
T& required(T* manager) {
    if (!manager) throw std::logic_error("unbound goody hut manager");
    return *manager;
}

inline bool available(const GameCore::Player::Goody_Hut& hut, Int player, const GameCore::Map::Improvement::Yields& rules, Int id) {
    static const auto strategic = GameCore::Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
    if (rules.defs.resources[id].class_hash != strategic) return false;
    const auto& viewer = required(rules.players.GetValidPlayer(player));
    if (!rules.IsResourceVisible(viewer, id)) return false;
    const auto& stock = required(hut.resources.at(player));
    const Int cap = stock.GetResourceStockpileCap(id);
    return stock.GetResourceAmount(id, ResourceOwnership::Owned, true) < cap;
}

} // namespace Simulation::Village
