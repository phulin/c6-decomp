#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be25f0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Instance>(slot);
}

} // namespace GameCore::Rules::Diplomacy
