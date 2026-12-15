#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becde0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Simulation::Components::MovementRules>(slot);
}

} // namespace GameCore::Rules::Movement
