#pragma once

#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"

namespace Simulation::FoundCity {

// The simulator stores location and original owner in the live identity view
// and the delayed death flag in the queue effects shared by admission checks.
struct IInstance {
    WorkerCityID key;
    City city{0, 0};
    GameCore::City::CulturalIdentity identity;
    PlotYield::PropertyMap properties{}, attributes{}, attribute_arrays{};
    IInstance();
    IInstance(const IInstance&) = delete;
    IInstance& operator=(const IInstance&) = delete;
};

struct CInstance : IInstance {
    GameCore::City::BuildQueue queue{};
    CInstance();
};

} // namespace Simulation::FoundCity
