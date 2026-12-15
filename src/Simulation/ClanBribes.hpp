#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <stdexcept>

namespace Simulation::ClanBribes {

bool active(const Initialization::StartingGrants& grants);

// Placement and pillage both honor CLAN_EXCLUDE_UNIT_TYPE. Only placement
// checks the mode before looking up the tribe.
bool blocksUnit(const GameCore::Barbarian::Manager& manager,
                const GameCore::Unit::Instance& unit, int owner);
bool blocksPlacement(const Initialization::StartingGrants& grants,
                     const GameCore::Unit::Instance& unit, int owner);

} // namespace Simulation::ClanBribes
