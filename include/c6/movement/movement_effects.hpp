#pragma once

#include "c6/geometry.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace c6 {
struct UnitMaintenance;
namespace initialization { struct GrantPlayer; struct Initializer; struct StartingGrants; struct StartingUnit; }
namespace plot_yield { struct Definitions; struct Feature; struct Rules; struct Terrain; }
namespace routes { class Manager; }
namespace trade { struct Unit; }
namespace unit_sight { struct Manager; }
}

namespace c6::movement {

struct Unit;
using initialization::StartingUnit;

// Supply the argument processor's resolved values, including signed raw Q8 amounts.
struct AdjustEmbarkedUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

};

struct AdjustUnitSeaMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitExertZoc {
    bool enabled = false;
    bool Initialize(bool exert = false);
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;

};

struct AdjustUnitIgnoreZoc {
    std::int32_t enabled = 0;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitAttackAndMove {
    bool enabled = false;
    bool Initialize(bool can_move = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitMoveAndAttack {
    bool enabled = false;
    bool Initialize(bool can_attack = false);
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;

};

struct AdjustUnitTradeRoutePlunderImmunity {
    std::int32_t domain = -1;
    bool Initialize(const std::string& domain_type = {});
    bool Apply(trade::Unit&) const;
    bool Remove(trade::Unit&) const;

};

struct AdjustUnitValidTerrain {
    std::int32_t terrain = -1;
    bool valid = false;
    bool Initialize(std::int32_t terrain_type = -1, bool is_valid = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitIgnoreTerrainCost {
    const plot_yield::Definitions& definitions;
    bool ignore = false;
    std::int32_t index = 0;
    bool terrain = false, feature = false;

    static bool MatchesTerrain(std::string_view type, const plot_yield::Terrain&);
    static bool MatchesFeature(std::string_view type, const plot_yield::Feature&);
    bool Initialize(bool enabled = false, std::string_view type = {});
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;
private:
    bool change(Unit&, bool removing) const;

};

void SetHiddenVisibility(initialization::Initializer&, UnitMaintenance*, bool);

struct AdjustUnitHiddenVisibility {
    bool hidden = false;
    bool Initialize(bool value = false);
    bool Apply(initialization::Initializer&, UnitMaintenance*) const;
    bool Remove(initialization::Initializer&, UnitMaintenance*) const;

};

struct AdjustUnitSeeHidden {
    bool see_hidden = false;
    bool Initialize(bool value = false);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

};

struct AdjustUnitSeeThroughFeatures {
    std::int32_t enabled = 0;
    bool Initialize(bool can_see = false);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

};

struct AdjustUnitSeeThroughTerrain {
    std::int32_t enabled = 0;
    bool Initialize(bool can_see = false);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

};

struct AdjustUnitSight {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

};

// The optional source represents the modifier object's plot interface.
struct AddMountainPortal {
    const plot_yield::Rules& tiles;
    routes::Manager& routes;
    void AddAt(PlotCoord source, const Map::Plot&) const;
    void RemoveAt(PlotCoord source, const Map::Plot&) const;
    bool Apply(std::optional<PlotCoord> source) const;
    bool Remove(std::optional<PlotCoord> source) const;

};

struct UnitYield {
    initialization::StartingGrants& grants;
    const plot_yield::Rules& tiles;
};

struct GrantUnitFeatureYield {
    std::int32_t feature = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t feature_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;

};

struct GrantUnitTerrainYield {
    std::int32_t terrain = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t terrain_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;

};

struct GrantUnitNaturalWonderYield {
    std::int32_t yield = -1, amount = 0;
    bool Initialize(std::int32_t yield_type = -1, std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;
    bool SupportsRemove() const;

};

} // namespace c6::movement
