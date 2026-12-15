#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea830
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Improvements
