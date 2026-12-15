#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Governments/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Governments {

// Linux XP2 RVA 0x2bea6a0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

// Linux XP2 RVA 0x2bea720
Instance& Get() {
    return Simulation::Components::ActiveRule<Instance>("GOVERNMENTS");
}

} // namespace GameCore::Rules::Governments
