#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5970
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Yields
