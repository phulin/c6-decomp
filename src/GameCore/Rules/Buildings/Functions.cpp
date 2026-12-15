#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Buildings {

// Linux XP2 RVA 0x2bd3ec0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Buildings
