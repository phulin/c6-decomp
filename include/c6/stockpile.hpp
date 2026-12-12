#pragma once

#include "c6/growth.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6 {

enum class ResourceOwnership : std::int32_t { Owned, Imported, Exported };

struct ResourceConsumption {
    bool accumulate;
    std::int32_t base_rate;
    std::int32_t improved_rate;
    std::int32_t stockpile_cap;
};

struct ResourcePlot {
    std::int32_t visible_resource = -1;
    bool compatible_improvement = false;
    bool improvement_pillaged = false;
    bool district = false;
    bool district_pillaged = false;
    std::int32_t specific_bonus = 0;  // City's modifier for this resource.
    std::int32_t terrain_percent = 0;  // From the plot's owning city.
};

struct ResourceCity {
    std::span<const ResourcePlot> purchased_plots;
    std::int32_t extra = 0;
    std::int32_t diversity_bonus = 0;
    // CountLocalResourceTypes(type, true) in resource definition order.
    std::span<const std::int32_t> local_counts{};
};

struct BuildingResourceCost {
    std::int32_t resource;
    std::int32_t maintenance;
    bool present;
    bool pillaged = false;
};

// Bound to the same player as the stockpile. Omit callbacks for isolated arithmetic.
struct ResourceEffects {
    std::function<void()> allocate_luxuries;
    std::function<void(std::int32_t, ResourceOwnership, std::int32_t)> amount_changed;
    std::function<void(std::int32_t)> report_change;
    std::function<void()> begin_change_block;
    std::function<void()> end_change_block;
    std::function<void(std::int32_t, std::int32_t)> consume_for_building;
    std::function<void()> compute_park_amenities;
};

class PlayerResources {
public:
    // One entry per resource index. Empty means no Resource_Consumption row.
    PlayerResources(Economic economic, std::vector<std::optional<ResourceConsumption>> definitions);

    [[nodiscard]] std::int32_t GetResourceAmount(std::int32_t id, ResourceOwnership kind,
                                                 bool subtract_reserved = true) const;
    [[nodiscard]] bool HasResource(std::int32_t id, ResourceOwnership kind) const;
    [[nodiscard]] std::int32_t GetAvailableResourceAmount(std::int32_t id, bool subtract_reserved = true) const;
    [[nodiscard]] std::vector<std::int32_t> GetAvailableResourceAmounts() const;
    void ChangeResourceAmount(std::int32_t id, ResourceOwnership kind, std::int32_t delta,
                              const ResourceEffects& effects = {});
    [[nodiscard]] std::int32_t GetReservedResourceAmount(std::int32_t id) const;
    void ChangeReservedResourceAmount(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetResourceStockpileCap(std::int32_t id) const;
    void ChangeResourceStockpileCapModifier(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraAccumulationModifier(std::int32_t id) const;
    void ChangeExtraAccumulationModifier(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetResourceImportedExtracted(std::int32_t id) const;
    void ChangeImportResourceExtracted(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetFreeResourcesExtracted(std::int32_t id) const;
    void ChangeFreeResourcesExtracted(std::int32_t id, std::int32_t delta);
    // The getter returns raw Q8. Changes take whole resources.
    [[nodiscard]] std::int32_t GetResourceAccumulationPerTurn(std::int32_t id) const;
    void ChangeAccumulatedResourcesPerTurn(std::int32_t id, std::int32_t delta);

    void IncrementAccumulatedResources(std::span<const ResourceCity> cities, const ResourceEffects& effects = {});
    void DoTurnActivate(std::span<const ResourceCity> cities, const ResourceEffects& effects = {});
    // Ordered by city, then by Building_ResourceCost row.
    void PayResourceMaintenanceCosts(std::span<const BuildingResourceCost> costs, const ResourceEffects& effects = {});
    void DoTurnDeactivate(const ResourceEffects& effects = {});

private:
    struct Account {
        std::array<std::int32_t, 3> amounts{};
        std::int32_t reserved = 0;
        std::int32_t cap_modifier = 0;
        std::int32_t extra = 0;
        std::int32_t imported = 0;
        std::int32_t free = 0;
        std::int32_t accumulated_q8 = 0;
    };
    Economic economic_;
    std::vector<std::optional<ResourceConsumption>> definitions_;
    std::vector<Account> accounts_;

    [[nodiscard]] bool Valid(std::int32_t id) const;
    [[nodiscard]] bool Accumulates(std::int32_t id) const;
    [[nodiscard]] std::int32_t Extraction(const ResourceCity& city, const ResourcePlot& plot) const;
};

}  // namespace c6
