#pragma once

#include "Simulation/Movement/Plot.hpp"

#include <cstdint>

namespace GameCore::Formation { struct Instance; }
namespace Serialization { class IStream; class OStream; }

namespace Simulation::Movement {

struct Budget {
    std::int32_t base;
    std::int32_t maximum_q8;
    std::int32_t remaining_q8;
};

enum class ZoneOfControl : std::int32_t { query, clear, slowed };

struct Values {
    Values();
    Values(const GameCore::Formation::Instance*, const Plot* from, const Plot* to, std::int32_t base,
           std::int32_t maximum_q8, std::int32_t remaining_q8, std::int32_t exit_moves_q8,
           ZoneOfControl);

    const GameCore::Formation::Instance* formation = nullptr;
    const Plot* from = nullptr;
    const Plot* to = nullptr;
    std::int32_t base_q8 = 0;
    std::int32_t maximum_q8 = 0;
    std::int32_t remaining_q8 = 0;
    std::int32_t exit_moves_q8 = 0;
    ZoneOfControl selector = ZoneOfControl::query;
    std::int32_t hard_minimum_q8 = 0;
    std::int32_t soft_maximum_q8 = 0x7fffff00;
    std::int32_t regular_q8 = 0;
    std::int32_t to_plot_exit_q8 = 0;

    void ChangeRegularCost(std::int32_t delta_q8);
    void ChangeToPlotExitCost(std::int32_t delta_q8);
    void UpdateHardMinimumCost(std::int32_t cost_q8);
    void UpdateSoftMaximumCost(std::int32_t cost_q8);
    [[nodiscard]] std::int32_t GetFinalCost() const;
    [[nodiscard]] std::int32_t GetToPlotExitCost() const;
    bool operator==(const Values&) const = default;
};

} // namespace Simulation::Movement

namespace GameCore::Rules::Movement {

// One directed edge. Spatial queries and definition lookups are supplied by the caller.
struct Instance {
    Simulation::Movement::Parameters parameters;
    Simulation::Movement::Grid grid;
    Simulation::Movement::Plot from;
    Simulation::Movement::Plot to;
    Simulation::Movement::Ignores ignore;
    bool can_embark;
    bool river_in_direction;
    bool portal_has_exit;
    Simulation::Movement::Budget moves;
    const GameCore::Formation::Instance* formation = nullptr;

    // Query objects borrow this edge's plots and copy its budget.
    [[nodiscard]] Simulation::Movement::Values CostValues(std::int32_t exit_moves_q8, Simulation::Movement::ZoneOfControl) const &;

    [[nodiscard]] bool IsRiverCrossing() const;
    [[nodiscard]] bool IsBridgeBetweenPlots() const;
    void ToPlotCity(Simulation::Movement::Values&) const;
    void ToPlotTerrain(Simulation::Movement::Values&) const;
    void ToPlotFeature(Simulation::Movement::Values&) const;
    void ToPlotImprovement(Simulation::Movement::Values&) const;
    void AlongRoute(Simulation::Movement::Values&) const;
    void CrossingRiver(Simulation::Movement::Values&) const;
    void CrossingPortal(Simulation::Movement::Values&) const;
    void Embarking(Simulation::Movement::Values&) const;
    void Disembarking(Simulation::Movement::Values&) const;
    void ApplyMovementRules(Simulation::Movement::Values&) const;
    [[nodiscard]] std::int32_t MovementCostNoZOC() const;
    [[nodiscard]] std::int32_t MovementCost(bool slowed_by_zoc, std::uint32_t flags = 0) const;
    [[nodiscard]] std::int32_t MovementCost(Simulation::Movement::Values&, bool slowed_by_zoc,
        std::uint32_t flags = 0) const;

private:
    void CrossShore(Simulation::Movement::Values&) const;

public:
    // XP2 declaration 0x2bece70
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bece90
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2becea0
    static void Construct();
    // XP2 declaration 0x2beced0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2becee0
    void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2beefe0
    void Destruct();
};

} // namespace GameCore::Rules::Movement
