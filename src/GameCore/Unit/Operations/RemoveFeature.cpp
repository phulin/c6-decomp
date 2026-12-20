#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Operations/RemoveFeature.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {
namespace ops = Simulation::SkipTurn;
using Simulation::Builder::Hash;
using Simulation::Builder::Id;

// Linux XP2 RVA 0x2da8ad0
bool RemoveFeature::Register(Simulation::UnitOperations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da8b00
std::unique_ptr<RemoveFeature> RemoveFeature::Create(World& world) {
    return std::make_unique<RemoveFeature>(world);
}

// Linux XP2 RVA 0x2da8b40
Id RemoveFeature::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da8b70
RemoveFeature::RemoveFeature(World& world) : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da8ba0
bool RemoveFeature::CanStart(const GameCore::Unit::Operations::Manager& manager, const ops::Operation&,
                             std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    const auto& unit = world.Actor(manager);
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || !manager.unit.CanMove() || unit.IsGreatPerson()) return false;
    const auto& rules = world.build.yields;
    const auto* p = location ? rules.map.GetPlot(*location) : nullptr;
    if (!p || rules.plots.at(p->index).owner != unit.owner) return false;
    return visible_only || world.CanUnitRemoveFeature(p, &unit, false);
}

// Linux XP2 RVA 0x2da9050
Id RemoveFeature::ObtainYield(Id player, Id feature, const StartingUnit& unit) const {
    const auto it = world.features.find(feature);
    if (it == world.features.end()) return 0;
    Id total = 0;
    for (const auto& row : it->second.yields) {
        if (row.yield == -1) continue;
        auto* city = world.FindClosest(player, world.Location(unit), true, unit.owner);
        Id amount = row.amount;
        if (amount > 0) {
            amount = world.build.game.grants.AdjustForGameSpeed(world.Escalate(amount, player));
            amount = world.ApplyBonus(amount, city);
        }
        world.Award(player, city, row.yield, amount);
        total = Id(Hash(total) + Hash(amount));
    }
    return total;
}

// Both handlers send the old feature again after terrain removal. A listener
// can change the added flag before the virtual yield calculation.
Id RemoveFeature::ClearAndAward(GameCore::Unit::Operations::Manager& manager, StartingUnit& unit, Id feature) const {
    manager.Send({ops::EventType::started, hash, 0});
    world.ClearFeature(world.Location(unit));
    world.build.game.grants.game.GetSignals().feature_removed.Emit(&world.Location(unit), feature);
    if (world.feature_removed) world.feature_removed(world.Location(unit), feature);
    const auto tile = world.feature_plots.find(world.Location(unit).index);
    const Id total = tile != world.feature_plots.end() && tile->second.added
        ? 0 : ObtainYield(unit.owner, feature, unit);
    world.BonusFaith(unit.owner, total);
    return total;
}

// Linux XP2 RVA 0x2da8c30
void RemoveFeature::Start(GameCore::Unit::Operations::Manager& manager, const Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    const Id feature = world.build.yields.plots.at(world.Location(unit).index).feature;
    if (feature == -1) return;
    ClearAndAward(manager, unit, feature);
    world.Consume(manager, unit, true);
    data.action = true;
}

// Linux XP2 RVA 0x2da9030
ops::Request RemoveFeature::MakeRequest(const ops::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da9720
Hash RemoveFeature::GetOperationHash() {
    return 0xd1fde2e6;
}

// Linux XP2 RVA 0x2da9730
RemoveFeature::~RemoveFeature() = default;

} // namespace GameCore::Unit::Operations
