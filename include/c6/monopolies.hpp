#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <vector>

namespace c6::builder { struct World; }
namespace c6::city_transfer { struct World; }
namespace c6::initialization { struct Player; }
namespace c6::trade { struct Manager; }

namespace c6::monopolies {

using Int = std::int32_t;
using Hash = std::uint32_t;

struct Parameters {
    // Fallbacks passed to the global parameter loader.
    Int required = 60, medium = 75, maximum = 100;
    Int base_gold = 5, medium_gold = 10, maximum_gold = 25, foreign_trade_gold = 5;
};

struct ResourceMonopolySummary {
    Int player, count;
    ResourceMonopolySummary();
};

struct Business {
    Int player, resource;
    bool deactivated = false;
};

[[nodiscard]] bool IsResourceExtractableAt(const builder::World&, Int player, const Map::Plot*);
[[nodiscard]] bool HasRouteTo(const trade::Manager&, Int player, Int other);

struct Manager {
    // The builder and city transfer managers must share the same founding world.
    const builder::World* world = nullptr;
    const city_transfer::World* cities = nullptr;
    const trade::Manager* trade = nullptr;
    Parameters parameters{};
    std::function<bool(Hash)> capability{};
    std::function<Int(Int, Hash)> allowance{};
    // Synchronous. A loss without a successor also uses the gained signal in XP2.
    std::function<void(Int, Int)> gained{}, lost{};

    // Supply the map's cached counts in resource definition order after Reset.
    std::vector<Int> map_resources{};
    std::vector<Business> industries{}, corporations{};

    void Reset();
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Int player) const;
    void RecalculateValues();
    void CalculatePlayerControlledResources();
    void CalculateResourceMonopolies();
    void OnResourceVisibilityChanged(const initialization::Player*, Int resource);
    [[nodiscard]] Int GetNumControlledResources(Int player, Int resource) const;
    [[nodiscard]] Int GetNumResourceType(Int resource) const;
    [[nodiscard]] bool HasResourceMonopoly(Int player) const;
    [[nodiscard]] bool HasResourceMonopolyOf(Int player, Int resource) const;
    [[nodiscard]] bool IsResourceMonopoly(Int resource) const;
    [[nodiscard]] Int GetResourceMonopolyPlayer(Int resource) const;
    void GetMapResources(std::vector<Int>& result) const;
    void GetResourceMonopolies(std::vector<ResourceMonopolySummary>& result) const;
    void GetPlayerControlledResources(std::vector<std::vector<Int>>& result) const;

    void OnImprovementPillaged(const Map::Plot*, Int type);
    void OnImprovementRepaired(const Map::Plot*, Int type);
    void OnImprovementDestroyed(const Map::Plot*, Int previous_owner, Int type, bool pillaged);
    void EstablishIndustry(Int player, PlotCoord location);
    void DeactivateIndustry(Int player, PlotCoord location);
    void DeactivateCorporation(Int player, PlotCoord location);
    void ReactivateIndustry(Int player, PlotCoord location);
    void ReactivateCorporation(Int player, PlotCoord location);
    void RemoveIndustry(Int player, PlotCoord location);
    void RemoveCorporation(Int player, PlotCoord location);
    [[nodiscard]] bool HasIndustry(Int player) const;
    [[nodiscard]] bool HasIndustryOf(Int player, Int resource) const;
    [[nodiscard]] bool HasCorporation(Int player) const;
    [[nodiscard]] bool HasCorporationOf(Int player, Int resource) const;
    [[nodiscard]] Int GetCorporationPlayer(Int resource) const;
    [[nodiscard]] Int GetNumIndustries(Int player, bool) const;
    [[nodiscard]] Int GetNumCorporations(Int player, bool) const;
    [[nodiscard]] Int GetGoldFromMonopolies(Int player) const;
    [[nodiscard]] Int GetTourismFromMonopolies(Int player) const;

private:
    std::vector<ResourceMonopolySummary> summaries_{};
    std::vector<std::vector<Int>> controlled_{};
};

} // namespace c6::monopolies
