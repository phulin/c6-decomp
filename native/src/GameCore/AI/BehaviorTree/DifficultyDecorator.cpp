#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da320
unsigned int DifficultyDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da330
ACTION_STATE DifficultyDecorator::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.InDifficulty;
    if (myData.LowDifficulty == HandicapTypes{} && myData.HighDifficulty == HandicapTypes{}) {
        int difficultyIndex = -1;
        if (myData.LowEndDifficulty.Get()) {
            const auto * difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
                GameCore::Utilities::MakeHash(myData.LowEndDifficulty.Get()->c_str()));
            if (difficultyDef) difficultyIndex = static_cast<int>(difficultyDef->GetCollectionIndex());
        }
        myData.LowDifficulty = static_cast<HandicapTypes>(difficultyIndex);

        difficultyIndex = -1;
        if (myData.HighEndDifficulty.Get()) {
            const auto * difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
                GameCore::Utilities::MakeHash(myData.HighEndDifficulty.Get()->c_str()));
            if (difficultyDef) difficultyIndex = static_cast<int>(difficultyDef->GetCollectionIndex());
        }
        myData.HighDifficulty = static_cast<HandicapTypes>(difficultyIndex);
    }

    if ((static_cast<int>(myData.HighDifficulty) & static_cast<int>(myData.LowDifficulty)) == -1)
        return ACTION_STATE::BT_ERROR;

    auto handicap = owner.GetHandicap();
    if (myData.ApplyToOpponent.Get() && *myData.ApplyToOpponent.Get())
        handicap = currentTree.GetTrigger().Handicap;

    if (handicap != static_cast<HandicapTypes>(-1)) {
        ACTION_STATE failCase = ACTION_STATE::BT_SUCCESS;
        if (myData.FailIfOutside.Get())
            failCase = *myData.FailIfOutside.Get() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;

        if ((myData.LowDifficulty != static_cast<HandicapTypes>(-1) && handicap < myData.LowDifficulty) ||
            (myData.HighDifficulty != static_cast<HandicapTypes>(-1) && handicap > myData.HighDifficulty)) {
            decision.StartAt = decision.Jump;
            return failCase;
        }
    }

    decision.StartAt = decision.FirstChild;
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da4c0
unsigned int DifficultyDecorator::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision) {
    if (childState != ACTION_STATE::BT_READY) {
        currentState = childState;
        return decision.Jump;
    }
    return 0;
}

} // namespace GameCore::AI::BehaviorTree
