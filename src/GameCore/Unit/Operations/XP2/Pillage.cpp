#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"

namespace GameCore::Unit::Operations::XP2 {

namespace ops = Simulation::SkipTurn;
using Simulation::Builder::Hash;
using Simulation::Builder::Id;

// Linux XP2 RVA 0x2dc6d70
Id Pillage::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc6da0
Pillage::Pillage(World& world) : GameCore::Unit::Operations::Pillage(world) {}

// Linux XP2 RVA 0x2dc7280
Hash Pillage::GetOperationHash() { return 0x4885d724; }

// Local operation manager adapter without a result map.
bool Pillage::CanStart(const Manager& manager, const ops::Operation&, std::optional<Simulation::PlotCoord> coord,
                      bool visible_only) const {
    return CanStart(manager, coord, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc6dd0
bool Pillage::CanStart(const Manager& manager, std::optional<Simulation::PlotCoord> coord, bool visible_only,
                      Preview* preview) const {
    return world.PillageCheck(manager, world.Resolve(coord), true, visible_only, preview);
}

// Linux XP2 RVA 0x2dc6d00
std::unique_ptr<Pillage> Pillage::Create(World& world) {
    return std::make_unique<Pillage>(world);
}

// Linux XP2 RVA 0x2dc6cd0
bool Pillage::Register(Simulation::UnitOperations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc7290
Pillage::~Pillage() = default;

} // namespace GameCore::Unit::Operations::XP2
