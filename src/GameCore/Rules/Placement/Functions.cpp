#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Placement {

// XP2 pending 0x2889810
GameCore::Rules::Placement::Instance & GetInstance() {
    /* XP2 assembly
    0x2889810: jmp    1eb3290 <GameCore::Rules::Placement::Get()@plt>
    */
    xp2::unimplemented(0x2889810);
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
