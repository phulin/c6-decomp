#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2889810
Instance& GetInstance() {
    return Simulation::Components::ActiveRule<Instance>("PLACEMENT");
}

// Linux XP2 RVA 0x2bef060
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  GameCore::Unit::Manager& units, Simulation::SkipTurn::Effects& reports,
                  const GameCore::Map::Improvement::Yields& plots) {
    return Simulation::Components::CreateRule<Instance>(slot, [&] {
        auto rule = std::make_unique<Instance>(units, reports, plots);
        rule->Bind();
        return rule;
    });
}

} // namespace GameCore::Rules::Placement
