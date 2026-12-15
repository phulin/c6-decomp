#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2d80
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Economic
