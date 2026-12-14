#pragma once

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace c6::unit_owner {

using Unit = initialization::StartingUnit;
using initialization::Id;
using initialization::Hash;

struct Manager {
    unit_lifetime::Manager& lifetime;
    CityTraining& live;
    combat::HealthEffects& health;
    skip_turn::Effects& effects;
    // Resolve by both owner and ID. Both rosters can have the same ID.
    std::function<UnitExperience&(Unit&)> experience;
    // Optional full initialization including the levy bit. The stock
    // StartingGrants path handles ordinary, non-levied units.
    std::function<Unit*(Id owner, PlotCoord, Hash type, bool levied)> initialize{};
    std::function<void(Unit&)> levy_changed{}, processed{}, unit_signal{};

    void ChangeOwner(Unit*, Id owner, bool levied, bool allow_alternate, Unit** output = nullptr) const;
    void operator()(Unit* unit, Id owner, bool levied, bool allow_alternate, Unit** output) const {
        ChangeOwner(unit, owner, levied, allow_alternate, output);
    }
};

} // namespace c6::unit_owner
