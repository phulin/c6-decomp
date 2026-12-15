#pragma once

#include "Simulation/Initialization/Types.hpp"
#include "GameCore/Player/Districts/Production.hpp"

namespace Simulation::Initialization {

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

struct DistrictManager : GameCore::Player::Districts {
    std::uint64_t archive_id = none;

    DistrictManager() = default;
    DistrictManager(const DistrictManager&) = delete;
    DistrictManager& operator=(const DistrictManager&) = delete;
    void Initialize(GameCore::Player::Instance&, const DistrictTraits&, std::size_t features);
    void SetCanEverZone(const DistrictTraits&);
    void Reset(const DistrictTraits&, std::size_t features);
    void Uninitialize();

private:
    std::vector<Id> replacements{};
};

} // namespace Simulation::Initialization
