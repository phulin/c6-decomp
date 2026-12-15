#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Religions/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Religions {

// Linux XP2 RVA 0x2bf2130
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

// Linux XP2 RVA 0x2bf21b0
Instance& Get() {
    return Simulation::Components::ActiveRule<Instance>("RELIGIONS");
}

} // namespace GameCore::Rules::Religions
