#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Civilizations {

// Linux XP2 RVA 0x2bd8690
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

// Linux XP2 RVA 0x2bd8710
Instance& Get() {
    return Simulation::Components::ActiveRule<Instance>("CIVILIZATIONS");
}

} // namespace GameCore::Rules::Civilizations
