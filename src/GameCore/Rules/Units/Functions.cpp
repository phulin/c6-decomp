#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3f20
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Units
