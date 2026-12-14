#include "c6/unit_operations/unit_operations.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"

namespace GameCore::Unit::Operations::XP2 {

namespace ops = c6::skip_turn;
using c6::builder::Hash;
using c6::builder::Id;

// Linux XP2 RVA 0x2dc7c00
Id Repair::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc7c30
Repair::Repair(World& world) : c6::unit_pillage::Repair(world) {}

// Linux XP2 RVA 0x2dc7ed0
Hash Repair::GetOperationHash() { return 0x08ca367f; }

// Local operation manager adapter without a result map.
bool Repair::CanStart(const Manager& manager, const ops::Operation&, std::optional<c6::PlotCoord> coord,
                      bool visible_only) const {
    return CanStart(manager, coord, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc7c60
bool Repair::CanStart(const Manager& manager, std::optional<c6::PlotCoord> coord, bool visible_only,
                      Preview* preview) const {
    const auto* p = world.Resolve(coord);
    if (!world.Repairable(manager, p, true)) return false;
    if (visible_only) return true;
    const Id event = world.build.yields.climate.GetActiveDroughtTypeAtPlot(p->index);
    if (event == -1 || !world.build.IsDroughtRelatedImprovement(
            event, world.build.yields.plots.at(p->index).improvement)) return true;
    if (preview) preview->drought = true;
    return false;
}

// Linux XP2 RVA 0x2dc7b90
std::unique_ptr<Repair> Repair::Create(World& world) {
    return std::make_unique<Repair>(world);
}

// Linux XP2 RVA 0x2dc7b60
bool Repair::Register(c6::unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc7ee0
Repair::~Repair() = default;

} // namespace GameCore::Unit::Operations::XP2
