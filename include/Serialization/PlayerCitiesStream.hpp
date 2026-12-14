#pragma once

#include "GameEffects/Effects/BuildingOverrides.hpp"
#include "Serialization/CityStream.hpp"

namespace c6 {

namespace found_city {
struct LoadedCity {
    // The player catalog is shared. Completion destinations belong to a city.
    BuildingWork work{};
    std::vector<BuildingCompletion> completions{};
    std::vector<BuildingDefinition> definitions{};
    BuildingProduction production{};
    std::optional<DistrictProduction> districts{};
    std::optional<tourism::City> tourism{};
};
} // namespace found_city

// Bind the owner's actual production rules, including the ordered overrides.
// Reused cities retain their local production and transfer bindings.
struct PlayerCitiesStream {
    using Pair = city_transfer::BuildingOverrides::Pair;
    const CityStream& city;
    city_transfer::BuildingOverrides& overrides;
    CityStream::Hashes continents{};
    const tourism::Rules* tourism = nullptr;

    found_city::Record* LoadArchive(std::uint32_t id, std::istream&) const;
    std::ostream& WritePair(std::ostream&, const Pair&) const;
    std::istream& ReadPair(std::istream&, Pair&) const;
    std::ostream& WriteContainer(std::ostream&) const;
    std::istream& ReadContainer(std::istream&) const;
    std::ostream& Write(std::ostream&) const;
    std::istream& Read(std::istream&) const;
};

} // namespace c6
