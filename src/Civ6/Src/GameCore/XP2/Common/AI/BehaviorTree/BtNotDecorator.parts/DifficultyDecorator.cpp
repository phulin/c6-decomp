#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/DifficultyDecorator.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da320
unsigned int DifficultyDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da330
ACTION_STATE DifficultyDecorator::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.InDifficulty;
    if (myData.LowDifficulty == static_cast<HandicapTypes>(0) && myData.HighDifficulty == static_cast<HandicapTypes>(0)) {
        if (myData.LowEndDifficulty.Get() == nullptr) {
            myData.LowDifficulty = HandicapTypes::NO_HANDICAP;
        } else {
            const auto * difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
                GameCore::Utilities::MakeHash(myData.LowEndDifficulty.Get()->c_str()));
            myData.LowDifficulty = difficultyDef != nullptr
                ? static_cast<HandicapTypes>(difficultyDef->GetCollectionIndex())
                : HandicapTypes::NO_HANDICAP;
        }

        if (myData.HighEndDifficulty.Get() == nullptr) {
            myData.HighDifficulty = HandicapTypes::NO_HANDICAP;
        } else {
            const auto * difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
                GameCore::Utilities::MakeHash(myData.HighEndDifficulty.Get()->c_str()));
            myData.HighDifficulty = difficultyDef != nullptr
                ? static_cast<HandicapTypes>(difficultyDef->GetCollectionIndex())
                : HandicapTypes::NO_HANDICAP;
        }
    }

    if (myData.HighDifficulty == HandicapTypes::NO_HANDICAP &&
        myData.LowDifficulty == HandicapTypes::NO_HANDICAP)
        return ACTION_STATE::BT_ERROR;

    auto handicap = owner.GetHandicap();
    if (myData.ApplyToOpponent.Get() && *myData.ApplyToOpponent.Get())
        handicap = currentTree.GetTrigger().Handicap;

    if (handicap != HandicapTypes::NO_HANDICAP) {
        ACTION_STATE failCase = myData.FailIfOutside.Get() && *myData.FailIfOutside.Get()
            ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;
        if (myData.LowDifficulty != HandicapTypes::NO_HANDICAP && handicap < myData.LowDifficulty) {
            decision.StartAt = decision.Jump;
            return failCase;
        }
        if (myData.HighDifficulty != HandicapTypes::NO_HANDICAP && handicap > myData.HighDifficulty) {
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
