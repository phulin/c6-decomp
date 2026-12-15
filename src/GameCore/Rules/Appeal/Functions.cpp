#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Appeal {

// Linux XP2 RVA 0x2bd3460
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  const Simulation::Builder::Planting& planting) {
    return Simulation::Components::CreateRule<Instance>(slot, [&] {
        auto rule = std::make_unique<Instance>(planting);
        rule->BindMap();
        return rule;
    });
}

} // namespace GameCore::Rules::Appeal
