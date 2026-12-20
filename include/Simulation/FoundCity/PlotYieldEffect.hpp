#pragma once

#include "GameCore/City/WorkerCityID.hpp"
#include "Simulation/FoundCity/Types.hpp"

#include <memory>

namespace GameEffects::Objects { struct PlotYields; }

namespace Simulation::FoundCity {

struct PlotYieldEffect {
    Hash id;
    Id plot;
    WorkerCityID city;
    Id improvement;
    std::shared_ptr<GameEffects::Objects::PlotYields> object;
};

} // namespace Simulation::FoundCity
