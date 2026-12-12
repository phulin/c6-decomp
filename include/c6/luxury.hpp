#pragma once

#include "c6/growth.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace c6 {

enum class ResourceClass { Other, Luxury, Bonus };
enum class ResourceOwnership : std::int32_t { Owned, Imported, Exported };

struct ResourceDefinition {
    ResourceClass resource_class = ResourceClass::Other;
    std::int32_t happiness = 0;
    std::optional<std::int32_t> peak_chronology{};

    [[nodiscard]] std::int32_t GetHappinessInEra(
        std::optional<std::int32_t> chronology) const noexcept;
};

struct ResourceStock {
    std::array<std::int32_t, 3> amounts{};
    std::int32_t reserved = 0;
    std::int32_t bans = 0;
    std::int32_t no_cap = 0;
};

struct LuxuryCity {
    std::uint32_t id;
    std::int32_t population;
    GrowthSources sources{};
};

struct CityResource {
    std::uint32_t city;
    std::int32_t resource;  // Definition index.
    bool operator==(const CityResource&) const = default;
};

class PlayerResources {
public:
    // Definitions live in the rules and must outlive the player.
    explicit PlayerResources(std::span<const ResourceDefinition> definitions);

    [[nodiscard]] std::span<ResourceStock> Stock() noexcept { return stock_; }
    [[nodiscard]] std::span<const CityResource> Assignments() const noexcept { return assignments_; }

    std::int32_t extra_per_owned_luxury = 0;
    std::int32_t extra_per_owned_bonus = 0;

    [[nodiscard]] std::int32_t GetReservedResourceAmount(std::int32_t type) const noexcept;
    [[nodiscard]] std::int32_t GetResourceAmount(std::int32_t type, ResourceOwnership ownership,
        bool subtract_reserved = true) const noexcept;
    [[nodiscard]] std::int32_t GetAvailableResourceAmount(
        std::int32_t type, bool subtract_reserved = true) const noexcept;
    [[nodiscard]] bool HasResource(std::int32_t type, ResourceOwnership ownership) const noexcept;
    [[nodiscard]] bool IsBannedResource(std::int32_t type) const noexcept;
    [[nodiscard]] bool IsNoCapResource(std::int32_t type) const noexcept;
    [[nodiscard]] bool CanAccessResourceForAmenities(std::int32_t type) const noexcept;
    [[nodiscard]] std::int32_t GetNumOwnedLuxuries() const noexcept;
    [[nodiscard]] std::int32_t GetLuxuries(std::uint32_t city) const noexcept;

    // Supply owned cities in player iterator order. Previous assignments are discarded.
    void AllocateLuxuries(std::span<const LuxuryCity> cities, const Economic& economic,
        std::optional<std::int32_t> chronology = std::nullopt);

private:
    std::span<const ResourceDefinition> definitions_;
    std::vector<ResourceStock> stock_;
    std::vector<CityResource> assignments_;
};

}  // namespace c6
