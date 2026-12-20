#pragma once

#include "Simulation/CityTransfer/Types.hpp"

namespace GameCore::City { struct Instance; }
namespace Simulation::CityTransfer { struct World; }

namespace Simulation::CityTransfer {

struct Player {
    World& world;
    Int owner;
    [[nodiscard]] GameCore::City::Instance* EditCapitalCity();
    [[nodiscard]] Hash GetNextCapturedCityID() const;
    [[nodiscard]] Hash GetNextRebelledCityID() const;
    [[nodiscard]] Int GetNumCapturedCityStates() const;
    [[nodiscard]] Int GetNumOriginalCities() const;
    void TransferCityByCulturalIdentity(Hash id, Int target);
};

} // namespace Simulation::CityTransfer
