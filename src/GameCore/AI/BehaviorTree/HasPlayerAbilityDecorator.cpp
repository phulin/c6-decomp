#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"

#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/Production.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da560
unsigned HasPlayerAbilityDecorator::Next(unsigned, const DecisionState& decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da570
ACTION_STATE HasPlayerAbilityDecorator::Update(DecisionState& decision, NodeData& data,
                                               const Player::Instance& owner, BehaviorTree&) {
    using enum ACTION_STATE;
    auto& state = data.get<HasPlayerAbilityData>();
    const bool fail = state.FailIfNone.Get() && *state.FailIfNone.Get();
    state.HasPassed = false;
    const auto* commands = owner.game->commands;
    const auto* production = commands ? commands->worlds.production : nullptr;
    const auto* modifiers = production && production->players.contains(owner.GetID())
        ? &production->players.at(owner.GetID()) : nullptr;
    if ((state.BuildersMakeWonders.Get() && *state.BuildersMakeWonders.Get() &&
         (!modifiers || modifiers->GetUnitModifiedWonderPercent() <= 0)) ||
        (state.BuildersMakeDistricts.Get() && *state.BuildersMakeDistricts.Get() &&
         (!modifiers || modifiers->GetUnitModifiedDistrictPercent() <= 0))) {
        decision.StartAt = decision.Jump;
        return fail ? BT_FAILURE : BT_SUCCESS;
    }
    decision.StartAt = decision.FirstChild;
    state.HasPassed = true;
    return BT_READY;
}

// Linux XP2 RVA 0x26da630
unsigned HasPlayerAbilityDecorator::ParentUpdate(ACTION_STATE& currentState, ACTION_STATE childState, unsigned,
                                                 NodeData&, DecisionState& decision) {
    if (childState == ACTION_STATE::BT_READY) return 0;
    currentState = childState;
    return decision.Jump;
}

// XP2 pending 0x26da640
const char * HasPlayerAbilityDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da640: push   r15
    0x26da642: push   r14
    0x26da644: push   r13
    0x26da646: push   r12
    0x26da648: push   rbx
    0x26da649: mov    r14,rcx
    0x26da64c: mov    r15,rdi
    0x26da64f: lea    rbx,[r15+0x10]
    0x26da653: mov    rdi,rbx
    0x26da656: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da65b: lea    r13,[rip+0x7225ee]        # 2dfcc50 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x480>
    0x26da662: mov    r12,r13
    0x26da665: test   rax,rax
    0x26da668: je     26da687
    0x26da66a: mov    rdi,rbx
    0x26da66d: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da672: cmp    BYTE PTR [rax],0x0
    0x26da675: lea    rax,[rip+0x7225d4]        # 2dfcc50 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x480>
    0x26da67c: lea    r12,[rip+0x759a02]        # 2e34085 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2a5>
    0x26da683: cmove  r12,rax
    0x26da687: lea    rbx,[r15+0x20]
    0x26da68b: mov    rdi,rbx
    0x26da68e: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da693: test   rax,rax
    0x26da696: je     26da6b5
    0x26da698: mov    rdi,rbx
    0x26da69b: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da6a0: cmp    BYTE PTR [rax],0x0
    0x26da6a3: lea    rax,[rip+0x7225a6]        # 2dfcc50 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x480>
    0x26da6aa: lea    r13,[rip+0x7599d4]        # 2e34085 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2a5>
    0x26da6b1: cmove  r13,rax
    0x26da6b5: cmp    BYTE PTR [r15+0x30],0x0
    0x26da6ba: lea    rax,[rip+0x82a897]        # 2f04f58 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x98>
    0x26da6c1: lea    r8,[rip+0x82a889]        # 2f04f51 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x91>
    0x26da6c8: cmove  r8,rax
    0x26da6cc: lea    rsi,[rip+0x755180]        # 2e2f853 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1c3>
    0x26da6d3: xor    eax,eax
    0x26da6d5: mov    rdi,r14
    0x26da6d8: mov    rdx,r12
    0x26da6db: mov    rcx,r13
    0x26da6de: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26da6e3: mov    rdi,r14
    0x26da6e6: pop    rbx
    0x26da6e7: pop    r12
    0x26da6e9: pop    r13
    0x26da6eb: pop    r14
    0x26da6ed: pop    r15
    0x26da6ef: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26da640);
}

} // namespace GameCore::AI::BehaviorTree
