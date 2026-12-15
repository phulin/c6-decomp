#pragma once

#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Yields.hpp"

namespace Simulation {

// One synchronous assignment borrows the caller's scratch storage. Keep
// missing plots in the array so citizen indices still match city hexspace.
inline WorkerInputs CityWorkers(GameCore::City::Placement& world, GameCore::City::Instance& city,
                                std::vector<WorkerPlot>& plots) {
    const auto& rules = city.yields.value().rules;
    plots.assign(FoundCity::CityHexspace::GetNumPlots(), {});
    for (unsigned i = 0; i < plots.size(); ++i) {
        const auto* plot = FoundCity::CityHexspace::GetPlotFromCityIndex(rules.map, city, i);
        auto& worker = plots[i];
        if (!plot) {
            worker.present = false;
            continue;
        }
        const auto& tile = world.plots.at(plot->index);
        worker.location = plot->location;
        worker.owner = tile.owner;
        worker.working_city_matches = tile.working == city.key;
        worker.impassable = tile.impassable;
        worker.improvement = tile.improvement;
        worker.improvement_owner = tile.improvement_owner;
        worker.district = tile.district != -1;
    }
    WorkerInputs inputs{city.key, plots, city.citizens.focus};
    inputs.yield_rules = &rules;
    inputs.food_index = rules.defs.types.food;
    inputs.gold_index = rules.defs.types.gold;
    inputs.food_surplus_q8 = [&world, &city, food = inputs.food_index] {
        return GameCore::City::Growth::GetFoodSurplus(city.city, city.yields->GetYield(food), world.grants.economic);
    };
    return inputs;
}

} // namespace Simulation
