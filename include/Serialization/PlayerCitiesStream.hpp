#pragma once

#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameEffects/Effects/BuildingOverrides.hpp"
#include "Serialization/CityStream.hpp"

namespace Simulation {

namespace FoundCity {
struct LoadedCity {
    // The player catalog is shared. Completion destinations belong to a city.
    BuildingWork work{};
    std::vector<BuildingCompletion> completions{};
    std::vector<BuildingDefinition> definitions{};
    BuildingProduction production{};
    std::optional<GameCore::City::Districts> districts{};
    std::optional<Tourism::City> tourism{};
};
} // namespace FoundCity

// Bind the owner's actual production rules, including the ordered overrides.
// Reused cities retain their local production and transfer bindings.
struct PlayerCitiesStream {
    using Pair = CityTransfer::BuildingOverrides::Pair;
    const CityStream& city;
    CityTransfer::BuildingOverrides& overrides;
    CityStream::Hashes continents{};
    const Tourism::Rules* tourism = nullptr;

    GameCore::City::Instance* LoadArchive(std::uint32_t id, std::istream&) const;
    std::ostream& WritePair(std::ostream&, const Pair&) const;
    std::istream& ReadPair(std::istream&, Pair&) const;
    std::ostream& WriteContainer(std::ostream&) const;
    std::istream& ReadContainer(std::istream&) const;
    std::ostream& Write(std::ostream&) const;
    std::istream& Read(std::istream&) const;
};

} // namespace Simulation
