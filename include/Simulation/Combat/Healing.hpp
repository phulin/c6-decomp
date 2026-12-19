#pragma once

#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/PlotCoord.hpp"

#include <cstdint>
#include <map>
#include <optional>
#include <span>

namespace GameCore::City {

struct Instance;

struct Placement;

} // namespace GameCore::City

namespace GameCore::Player { struct Governors; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation::RestRepair { struct District; }
namespace Simulation::UnitUpgrade { struct Territory; }

namespace Simulation::Combat {

struct HealingResource {
    bool ignores_requirement = false;
    std::int32_t owned = 0;
    std::int32_t imported = 0;
    std::string_view name = {};
};

struct PlayerHealing {
    bool no_foreign_heal = false;
    bool no_neutral_heal = false;
    void SetNoForeignHeal(bool value);
    void SetNoNeutralHeal(bool value);
    [[nodiscard]] bool IsNoForeignHeal() const;
    [[nodiscard]] bool IsNoNeutralHeal() const;
};

struct HealingWorld;

struct HealingContext : PlayerHealing {
    bool has_plot = false;
    Territory territory = Territory::none;
    std::optional<HealingResource> strategic_resource;
    bool city = false;
    bool owned_plot = false;
    std::int32_t district_religious_rate = 0;
    std::int32_t improvement_religious_rate = 0;
    bool improvement_pillaged = false;
    // Bind the player for shared restrictions and the world for live plot and city queries.
    const PlayerHealing* player = nullptr;
    const HealingWorld* world = nullptr;
    PlotCoord location = PlotCoord::Default();
    [[nodiscard]] const PlayerHealing& restrictions(const MeleeUnit&) const;
    [[nodiscard]] Territory current_territory(std::int32_t owner, PlotCoord current) const;
    [[nodiscard]] std::int32_t religious_rate(const MeleeUnit&, Territory current) const;
};

bool CanAccessResourceForUnitHealing(const HealingResource& resource);
void HealUnit(MeleeUnit* unit, const HealingContext& context, HealthEffects& effects);

// Bind the shared city and plot stores. Districts are those of the healing
// unit's player. Improvement rates are indexed by definition collection index.
struct HealingWorld {
    const GameCore::Map::Improvement::Yields& plots;
    const GameCore::City::Placement& cities;
    std::map<std::int32_t, const GameCore::Player::Governors*> governors{};
    std::span<const RestRepair::District> districts{};
    std::span<const std::int32_t> improvement_rates{};
    const UnitUpgrade::Territory* diplomacy = nullptr;
    [[nodiscard]] const GameCore::City::Instance* GetPurchasedByCity(PlotCoord) const;
};

// These counters already live on the movement unit and the combat actor.
void SetHealAfterAction(Simulation::Movement::Unit&, bool);
[[nodiscard]] bool CanHealAfterAction(const Simulation::Movement::Unit&);

} // namespace Simulation::Combat
