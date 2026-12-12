#pragma once

#include "c6/great_people.hpp"
#include "c6/starting_grants.hpp"

namespace c6::eras { struct GameEras; }

namespace c6::great_people {

struct SpawnCity {
    const City& city;
    const plot_yield::CityState& plots;
};

struct SpawnDistrict {
    const DistrictWork& district;
    const City* city;
    const movement::Plot* plot;
};

struct SpawnLocations {
    std::vector<SpawnCity> cities{};
    std::vector<SpawnDistrict> districts{};
};

// Borrow the shared unit and era managers. City and district lists have
// independent player-manager order. Keep units alive through synchronous signals.
struct GreatGrants {
    using Unit = initialization::StartingUnit;
    initialization::StartingGrants& units;
    const eras::GameEras& eras;
    const plot_yield::Definitions& defs;
    std::span<const ZoningDefinition> zoning{};
    std::array<SpawnLocations, 64> locations{};
    bool obsolete_religion = false; // StartEra lookup
    std::function<void(const Unit&)> report_unit{}; // 0x9c3482f5
    std::function<void(Unit&)> created{}; // Unit creation signal, null city
    std::function<void(Unit&, Int person, Int yield, Int percent)> granted{};
    std::function<void(Int player, movement::Id unit)> manage_person{};
    std::function<void(const Unit&, Int type, Int person)> report_grant{}; // 0x8dfa08b7

    void Set(Unit&, Int person, Int type, Int charges) const;
    void ChangeActionCharges(Unit&, Int delta) const;
    [[nodiscard]] bool HasUsedActionCharges(const Unit&) const;
    [[nodiscard]] bool HasPassiveEffect(const Unit&) const;
    [[nodiscard]] Int GetGreatPersonEra(const Unit&) const;
    [[nodiscard]] Int GetGreatPersonEraChronologyIndex(const Unit&) const;
};

} // namespace c6::great_people
