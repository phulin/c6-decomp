#pragma once

#include "c6/initialization.hpp"
#include "c6/production.hpp"

namespace c6::initialization {

// The host resolves the two configured definitions and their direct traits.
// A missing definition differs from an existing definition with no traits.
struct DistrictTraits {
    struct Row {
        Id trait = -1;
        std::vector<Id> replaces{}, exclusions{}; // -1 represents a null exclusion row.
    };
    std::optional<std::span<const Id>> civilization{}, leader{};
    std::span<const Row> rows{};
};

struct DistrictManager : PlayerDistrictProduction {
    struct AbilityGrant { Id ability, district, promotion_class; };
    std::uint64_t archive_id = none;
    Id free_buildings = 0, non_specialty_envoys = 0;
    std::vector<AbilityGrant> ability_grants{};
    std::vector<Id> free_building_exceptions{}, district_envoys{};

    DistrictManager() = default;
    DistrictManager(const DistrictManager&) = delete;
    DistrictManager& operator=(const DistrictManager&) = delete;
    void Initialize(Player&, const DistrictTraits&, std::size_t features);
    void SetCanEverZone(const DistrictTraits&);
    void Reset(const DistrictTraits&, std::size_t features);
    void Uninitialize();

private:
    std::vector<Id> replacements{};
};

} // namespace c6::initialization
