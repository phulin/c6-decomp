#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/RemoveImprovement.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9d20
bool RemoveImprovement::Register(Simulation::UnitOperations::Registry& registry, Map::Improvement::Builder& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da9d50
std::unique_ptr<RemoveImprovement> RemoveImprovement::Create(Map::Improvement::Builder& world) {
    return std::make_unique<RemoveImprovement>(world);
}

// Linux XP2 RVA 0x2da9dc0
RemoveImprovement::RemoveImprovement(Map::Improvement::Builder& world)
    : BaseHandler(Simulation::Builder::Base::RemoveImprovement::GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2daa0a0
RemoveImprovement::~RemoveImprovement() = default;

} // namespace GameCore::Unit::Operations
