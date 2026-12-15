#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bd8820
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Simulation::Combat::StrengthRules>(slot);
}

} // namespace GameCore::Rules::Combat
