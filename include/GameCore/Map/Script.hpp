#pragma once

#include "GameCore/Map/Instance.hpp"

#include <functional>
#include <initializer_list>
#include <variant>

namespace Simulation::Initialization {

// Synchronous, host-converted script calls on the map being generated.
// Scoped plot arguments borrow the current grid until its next initialization.
struct ScriptMap {
    GameCore::Map::Instance& world;
    using Plot = GameCore::Map::IInstance::Plot;
    using Argument = std::variant<Id, const Plot*>;
    using Arguments = std::initializer_list<Argument>;

    [[nodiscard]] std::array<Id, 2> GetGridSize() const;
    [[nodiscard]] Id GetPlotCount() const;
    [[nodiscard]] Id GetLandPlotCount() const;
    [[nodiscard]] Id GetResourceCount(Hash key) const;
    [[nodiscard]] Id GetLandResourceCount(Hash key) const;
    [[nodiscard]] Id GetFeatureCount(Hash key) const;
    [[nodiscard]] const Plot* GetPlot(Id x, Id y) const;
    [[nodiscard]] const Plot* GetPlotByIndex(Id index) const;
    [[nodiscard]] const Plot* GetPlotXY(Arguments) const;
    [[nodiscard]] const Plot* GetAdjacentPlot(Id x, Id y, Id direction) const;

    // Positions in the converted argument list are one-based, like Lua.
    [[nodiscard]] bool GetPlotLocation(Arguments, PlotCoord&, Id first, Id trailing, Id* next) const;
    [[nodiscard]] bool EditPlotInstance(Arguments, const Plot*&, Id first, Id trailing, Id* next) const;
    void SetTerrainType(Arguments);
    void CalculateAreas();
    void RecalculateAreas();

    struct FeatureTable {
        std::optional<bool> ignore_existing{}, check_multi_tiled{}, dont_check_multi_tiled{};
        std::optional<Id> direction{}, feature{};
    };
    using FeatureArgument = std::variant<std::monostate, bool, FeatureTable>;
    static bool GetFeatureParameters(const FeatureArgument&, Terrain::FeatureParam&,
                                     Terrain::FeatureCheckOptions&);
    [[nodiscard]] bool CanHaveFeature(const Plot&, Id feature, const FeatureArgument& = {}) const;
    [[nodiscard]] std::optional<std::vector<Id>> GetFeaturePlacementPlotList(
        const Plot&, Id feature, const FeatureArgument& = {}) const;
    bool SetFeatureType(const Plot&, Id feature);
    // Null represents a non-table. Values are plot indices in Lua traversal order.
    bool SetMultiPlotFeatureType(const std::vector<Id>* plots, Id feature);
    [[nodiscard]] Id GetAdjacentFeatureCount(const Plot*, Id feature) const;

    // No boolean is pushed for an unresolved row. XP2 still reports one result.
    [[nodiscard]] Id CanHaveResource(const Plot&, Hash key, const std::function<void(bool)>& push_boolean) const;
    void SetResourceType(const Plot&, Hash key, std::optional<Id> quantity = {});
    void SetResourceCount(const Plot&, Id quantity);
    void ChangeResourceCount(const Plot&, Id delta);
    [[nodiscard]] Id GetAdjacentResourceCount(Arguments) const;

    [[nodiscard]] GameCore::Player::Instance* GetPlayerInstance(std::optional<Id> reference) const;
    // An absent result indicates a missing player. A null plot indicates an unset start.
    [[nodiscard]] std::optional<const Plot*> GetStartingPlot(std::optional<Id> player) const;
    void SetStartingPlot(std::optional<Id> player, const Plot&);
};

} // namespace Simulation::Initialization
