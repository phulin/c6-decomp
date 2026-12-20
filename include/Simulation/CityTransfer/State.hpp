#pragma once

#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/CityTransfer/Types.hpp"

#include <optional>

namespace Simulation::CityTransfer {

struct State {
    ActivationCity activation{-1, -1};
    Int garrison_damage = 0, outer_damage = 0;
    bool destroying = false, transferring = false;
    std::optional<Relics::Buildings> works{}; // Local slots when no production view is bound.

    [[nodiscard]] bool IsTransferring() const;
};

} // namespace Simulation::CityTransfer
