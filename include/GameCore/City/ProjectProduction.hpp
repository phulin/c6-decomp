#pragma once

#include "GameCore/Player/ProjectStats.hpp"
#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/ResourceEffects.hpp"

#include <cstdint>
#include <functional>
#include <span>

namespace GameCore::City { struct BuildQueue; }
namespace GameCore::Player { class Resources; }

namespace Simulation {

struct CityYields;
struct CityEndEffects;
struct DistrictWork;
struct BuildingCompletion;
struct ProductionDiagnostics;

struct ProjectStartCost {
    std::int32_t project, resource, amount;
};

struct OuterDefenseRepair {
    std::span<DistrictWork* const> districts;
    CityEndEffects& effects;
    std::int32_t heal, hit_points, turn, cooldown;
    [[nodiscard]] std::int32_t GetLastTurnAnyDistrictDamaged() const;
    [[nodiscard]] std::int32_t GetHighestOuterDefenseDamage() const;
    bool ApplyOuterDefenseHealing(std::int32_t amount_q8) const;
};

enum class ProjectEvent : std::uint32_t {
    front = 0x2842ce14, progress = 0x4d2a6519, finished = 0x3182bc8e
};

struct ProjectProduction {
    std::span<const ProjectDefinition> definitions;
    ProjectStats& stats;
    [[nodiscard]] std::uint32_t GetProjectCostGroup(std::int32_t index) const;
    ProductionCosts scaling{};
    CityYields* yields = nullptr;
    std::int32_t conversion_bonus_percent = 0;
    std::span<const ProjectStartCost> costs{};
    GameCore::Player::Resources* resources = nullptr;
    bool major = true;
    ResourceEffects resource_effects{};
    std::function<void(std::int32_t resource, std::int32_t amount)> consume{};
    std::span<GameCore::City::BuildQueue* const> cities{};
    std::function<bool(ProductionItem)> banned{};
    std::function<bool(std::int32_t)> allowed{}, has_tech{}, has_civic{};
    std::function<bool(std::int32_t district)> can_ever_zone{};
    std::function<bool(std::int32_t resource)> can_access_resource{};
    // Bind the hero query for hero projects, and product queries for Project_MODE.
    std::function<bool(std::int32_t, bool preview, ProductionDiagnostics*)> hero_requirements{};
    std::function<bool()> products_allowed{}, product_slot{};
    std::function<bool(std::int32_t resource)> can_create_product{};
    std::function<bool(std::int32_t resource, bool final_check, ProductionDiagnostics*)> corporation{};
    // Additional host restrictions.
    std::function<bool(std::int32_t)> requirements{};
    std::int32_t move_capital_project = -1;
    bool capital = false, original_owner = true, owns_original_capital = true;
    OuterDefenseRepair* repair = nullptr;
    const BuildingCompletion* buildings = nullptr;
    ProductionRules visual_rules{};
    std::function<void(std::int32_t building)> remove_building{}, create_building{};
    std::function<void()> move_capital{};
    std::function<void(std::int32_t)> started{}, player_signal{}, game_signal{};
    std::function<void(ProjectEvent, std::int32_t index, std::int32_t visual)> report{};
};

} // namespace Simulation
