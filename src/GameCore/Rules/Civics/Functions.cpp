#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civics/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Civics {

// Linux XP2 RVA 0x2bd8500
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

// Linux XP2 RVA 0x2bd8580
GameCore::Rules::Civics::Instance & Get() {
    return Simulation::Components::ActiveRule<Instance>("CIVICS");
}

} // namespace GameCore::Rules::Civics
