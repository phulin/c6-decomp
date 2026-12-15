#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Techs/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Techs {

// Linux XP2 RVA 0x2bf22c0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

// Linux XP2 RVA 0x2bf2340
GameCore::Rules::Techs::Instance & Get() {
    return Simulation::Components::ActiveRule<Instance>("TECHS");
}

} // namespace GameCore::Rules::Techs
