#pragma once

#include "Simulation/Diplomacy/Types.hpp"

namespace Simulation::Diplomacy {

struct AiStateInformation {
    Int state = -1;
    Id reason = UINT32_MAX, auxiliary = UINT32_MAX;
    AiStateInformation();
    AiStateInformation(Int value, Id why, Id extra = UINT32_MAX);
    bool operator==(const AiStateInformation&) const = default;
};

} // namespace Simulation::Diplomacy
