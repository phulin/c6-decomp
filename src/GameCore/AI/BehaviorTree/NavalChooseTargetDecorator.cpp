#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// XP2 pending 0x26e9570
const char * NavalChooseTargetDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9570: mov    rdi,rcx
    0x26e9573: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e9570);
}

// Linux XP2 RVA 0x26e9230
unsigned NavalChooseTargetDecorator::Next(unsigned, const DecisionState& decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26e9240
ACTION_STATE NavalChooseTargetDecorator::Update(DecisionState& decision, NodeData& data,
                                               const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto* operation = tree.EditOperation();
    if (!operation) return BT_ERROR;
    auto& state = data.get<NavalChooseTargetData>();
    const auto* fail = state.FailIfNoTarget.Get();
    const auto missing = !fail || *fail ? BT_FAILURE : BT_SUCCESS;
    // Domain zero (sea) also triggers a fresh lookup on the next update.
    if (state.ActualDomain == DomainTypes{0}) {
        const auto* name = state.DomainString.Get();
        state.ActualDomain = DomainTypes(name ? Simulation::NameToDomainType(Utilities::MakeHash(name->c_str())) : 2);
    }
    const auto& map = *owner.game->map_instance;
    const auto& targets = owner.GetTargets();
    const auto& all = targets.GetTargetList();
    const auto civilian = all.size() ? targets.resolve("TARGET_CIVILIAN_UNIT") : AiTargetType{-1};
    const auto high = all.size() ? targets.resolve("TARGET_HIGH_PRIORITY_UNIT") : AiTargetType{-1};
    // Predicate 0x26e9e00
    const auto candidates = all.Filter([&](const AiTarget& target) {
        if (target.TargetType < civilian || target.TargetType > high) return false;
        const auto* cell = map.grid.GetPlot(target.Location);
        return cell && map.View(cell->index).tile().IsWater(map.build.yields.defs) == (state.ActualDomain == DomainTypes{0});
    });
    auto best = PlotCoord::Default();
    int nearest = 0;
    for (const auto& target : candidates) {
        const int distance = map.grid.GetPlotDistance(operation->GetTargetPoint(), target.Location);
        if (best.IsValid() && distance >= nearest) continue;
        best = target.Location;
        state.FoundValidTarget = true;
        nearest = distance;
    }
    if (!best.IsValid()) {
        decision.StartAt = decision.Jump;
        return missing;
    }
    decision.StartAt = decision.FirstChild;
    operation->SetTargetAndRallyPoints(best, best);
    return BT_SUCCESS;
}

// Linux XP2 RVA 0x26e9560
unsigned NavalChooseTargetDecorator::ParentUpdate(ACTION_STATE& current, ACTION_STATE child, unsigned,
                                                 NodeData&, DecisionState& decision) {
    if (child == ACTION_STATE::BT_READY) return 0;
    current = child;
    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
