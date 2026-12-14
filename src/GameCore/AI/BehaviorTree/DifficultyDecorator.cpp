#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/initialization/make_hash.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26da320
unsigned int DifficultyDecorator::Next(unsigned int current, const DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da330
ACTION_STATE DifficultyDecorator::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto& range = data.get<InDifficultyData>();
    constexpr HandicapTypes missing{-1};
    if (range.LowDifficulty == HandicapTypes{} && range.HighDifficulty == HandicapTypes{}) {
        const auto resolve = [&](const std::string* name) {
            if (name) {
                const auto hash = c6::initialization::MakeHash(name->c_str());
                for (const auto& row : currentTree.manager().difficulties)
                    if (row.GetTypeHash() == hash) return static_cast<HandicapTypes>(row.GetCollectionIndex());
            }
            return missing;
        };
        range.LowDifficulty = resolve(range.LowEndDifficulty.Get());
        range.HighDifficulty = resolve(range.HighEndDifficulty.Get());
    }
    if (range.LowDifficulty == missing && range.HighDifficulty == missing) return BT_ERROR;
    auto handicap = static_cast<HandicapTypes>(owner.difficulty);
    if (const auto* opponent = range.ApplyToOpponent.Get(); opponent && *opponent)
        handicap = currentTree.GetTrigger().Handicap;
    if (handicap != missing &&
        ((range.LowDifficulty != missing && handicap < range.LowDifficulty) ||
         (range.HighDifficulty != missing && handicap > range.HighDifficulty))) {
        const auto* fail = range.FailIfOutside.Get();
        decision.StartAt = decision.Jump;
        return fail && *fail ? BT_FAILURE : BT_SUCCESS;
    }
    decision.StartAt = decision.FirstChild;
    return BT_READY;
}

// Linux XP2 RVA 0x26da4c0
unsigned int DifficultyDecorator::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision, const Manager& manager) {
    if (childState == BT_READY) return 0;
    currentState = childState;
    return decision.Jump;
}

// XP2 pending 0x26da4d0
const char * DifficultyDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da4d0: push   r15
    0x26da4d2: push   r14
    0x26da4d4: push   r12
    0x26da4d6: push   rbx
    0x26da4d7: push   rax
    0x26da4d8: mov    r14,rcx
    0x26da4db: mov    rbx,rdi
    0x26da4de: lea    r12,[rip+0x82aa64]        # 2f04f49 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x89>
    0x26da4e5: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x26da4e9: mov    r15,r12
    0x26da4ec: je     26da509
    0x26da4ee: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26da4f3: mov    esi,DWORD PTR [rbx+0x40]
    0x26da4f6: mov    rdi,rax
    0x26da4f9: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x26da4fe: mov    rdi,rax
    0x26da501: call   1e91650 <GameCore::Definition::Difficulty::GetDifficultyType() const@plt>
    0x26da506: mov    r15,rax
    0x26da509: cmp    DWORD PTR [rbx+0x44],0xffffffff
    0x26da50d: je     26da52a
    0x26da50f: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26da514: mov    esi,DWORD PTR [rbx+0x44]
    0x26da517: mov    rdi,rax
    0x26da51a: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x26da51f: mov    rdi,rax
    0x26da522: call   1e91650 <GameCore::Definition::Difficulty::GetDifficultyType() const@plt>
    0x26da527: mov    r12,rax
    0x26da52a: lea    rsi,[rip+0x82aa04]        # 2f04f35 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x75>
    0x26da531: xor    eax,eax
    0x26da533: mov    rdi,r14
    0x26da536: mov    rdx,r15
    0x26da539: mov    rcx,r12
    0x26da53c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26da541: mov    rdi,r14
    0x26da544: add    rsp,0x8
    0x26da548: pop    rbx
    0x26da549: pop    r12
    0x26da54b: pop    r14
    0x26da54d: pop    r15
    0x26da54f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26da4d0);
}

} // namespace GameCore::AI::BehaviorTree
