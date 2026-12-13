#pragma once

#include "c6/building_overrides.hpp"
#include "c6/city_stream.hpp"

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
    Id expended_person_tiles = 0, plots_from_culture = 0;
    bool universal_fresh_water = false;
};
} // namespace found_city

// Bind the owner's actual production rules, including the ordered overrides.
// Read into a reset player before installing external views of individual cities.
struct PlayerCitiesStream {
    using Pair = city_transfer::BuildingOverrides::Pair;
    const CityStream& city;
    city_transfer::BuildingOverrides& overrides;
    CityStream::Hashes continents{};
    const tourism::Rules* tourism = nullptr;

    std::ostream& WritePair(std::ostream&, const Pair&) const;
    std::istream& ReadPair(std::istream&, Pair&) const;
    std::ostream& WriteContainer(std::ostream&) const;
    std::istream& ReadContainer(std::istream&) const;
    std::ostream& Write(std::ostream&) const;
    std::istream& Read(std::istream&) const;
};

} // namespace c6
