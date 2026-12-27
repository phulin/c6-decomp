#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "au/GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b2e20
ACTION_STATE BarbarianRaidingScoreNode::Update(NodeData & data, ACTION_STATE, bool, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.BarbarianRaiding;
    ACTION_STATE result = ACTION_STATE::BT_ERROR;
    if (myData.TribeNumber.Get() && myData.NeededScore.Get()) {
        const bool * signal = myData.SignalAtStart.Get();
        if (signal && *myData.SignalAtStart.Get() && !myData.HasSignaled && currentTree.GetTrigger().City) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnBarbarianAttackAtCity.Dispatch(
                static_cast<GameCore::BarbarianNameTypes>(*myData.TribeNumber.Get()),
                currentTree.GetTrigger().City);

            const GameCore::PlayerTypes ownerId = owner.GetID();
            const uint tribeNumber = static_cast<uint>(*myData.TribeNumber.Get());
            GameCore::Player::UnitID dummyUnitId(ownerId, tribeNumber);
            GameCore::Reporting::Event::Type eventType(0xad786513u);
            const auto cityId = currentTree.GetTrigger().City->GetComponentID();
            GameCore::Reporting::Event::Send(eventType, cityId, dummyUnitId);
        }

        const auto & barbarians = GameCore::Barbarian::Manager::Get();
        const int score = barbarians.GetRaidScoreForTribe(*myData.TribeNumber.Get());
        result = score < *myData.NeededScore.Get() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;
    }
    return result;
}

} // namespace GameCore::AI::BehaviorTree
