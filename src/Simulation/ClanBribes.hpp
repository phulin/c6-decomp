#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <stdexcept>

namespace Simulation::ClanBribes {

inline bool active(const Initialization::StartingGrants& grants) {
    const auto* caps = grants.game.capability_manager;
    return caps ? GameCore::Barbarian::ClansManager::IsActive(*caps) : grants.clans_active;
}

// Placement and pillage both honor CLAN_EXCLUDE_UNIT_TYPE. Only placement
// checks the mode before looking up the tribe.
inline bool blocksUnit(const GameCore::Barbarian::Manager& manager,
                       const GameCore::Unit::Instance& unit, int owner) {
    const auto* tribe = manager.GetTribe(unit.GetBarbarianTribeIndex());
    if (!tribe || tribe->GetPlayerBribeTurnsRemaining(owner) <= 0) return false;
    const auto* clans = manager.GetClansManager();
    const auto* player = manager.GetPlayer();
    if (!clans || !player) throw std::logic_error("missing clan unit definitions");
    return !clans->IsClanExcludeUnitType(*player, unit.GetType());
}

inline bool blocksPlacement(const Initialization::StartingGrants& grants,
                            const GameCore::Unit::Instance& unit, int owner) {
    if (!unit.IsBarbarian(grants.game) || unit.GetBarbarianTribeIndex() < 0 || !active(grants)) return false;
    if (!grants.barbarians) throw std::logic_error("clan placement requires the barbarian manager");
    return blocksUnit(*grants.barbarians, unit, owner);
}

} // namespace Simulation::ClanBribes
