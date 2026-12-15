#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf12f0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Players
