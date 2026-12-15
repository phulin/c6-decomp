#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Turn.hpp"
#include "GameCore/Combat/Manager.hpp"

namespace Simulation::CityTransfer { struct CityRules; }
namespace Simulation::FoundCity { struct Player; }
namespace GameCore::City { struct Placement; }
namespace Simulation::CityRangeAttack { struct District; }

namespace Simulation::Combat {

// Both unit strength queries use the working city on the defender's plot.
// The anti-air query uses the owning city at the target instead.
struct CityCombatPlots {
    const GameCore::City::Placement& world;
    PlotCoord defender, target;
    std::function<std::int32_t(std::int32_t)> suzerain;
    std::function<bool(std::int32_t, std::int32_t)> teams_friendly;
    [[nodiscard]] const GameCore::City::Instance* WorkingCity() const;
    [[nodiscard]] const GameCore::City::Instance* OwningCity() const;
};

std::int32_t GetCityCombatBonus(const MeleeUnit&, const MeleeContext&);
std::int32_t GetCityFriendlyCombatBonus(const MeleeUnit&, const MeleeContext&);

} // namespace Simulation::Combat

namespace Simulation::CityCombat {
using Int = std::int32_t;

}
