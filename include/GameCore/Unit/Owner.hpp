#pragma once

#include "GameCore/Player/Espionage.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace Simulation::SkipTurn { struct Effects; }

namespace Simulation::UnitOwner {

using Unit = GameCore::Unit::Instance;
using Initialization::Id;
using Initialization::Hash;

struct Manager {
    GameCore::Unit::Manager& lifetime;
    CityTraining& live;
    Combat::HealthEffects& health;
    SkipTurn::Effects& effects;
    // Resolve by both owner and ID. Both rosters can have the same ID.
    std::function<GameCore::Unit::Experience&(Unit&)> experience;
    // Optional full initialization including the levy bit. The stock
    // StartingGrants path handles ordinary, non-levied units.
    std::function<Unit*(Id owner, PlotCoord, Hash type, bool levied)> initialize{};
    std::function<void(Unit&)> levy_changed{}, processed{}, unit_signal{};

    void ChangeOwner(Unit*, Id owner, bool levied, bool allow_alternate, Unit** output = nullptr) const;
    void operator()(Unit* unit, Id owner, bool levied, bool allow_alternate, Unit** output) const;
};

} // namespace Simulation::UnitOwner
