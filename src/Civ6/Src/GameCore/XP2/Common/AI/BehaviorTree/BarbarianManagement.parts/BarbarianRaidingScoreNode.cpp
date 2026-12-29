#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "au/GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b2e20
ACTION_STATE BarbarianRaidingScoreNode::Update(NodeData & data, ACTION_STATE, bool, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.BarbarianRaiding;
    if (myData.TribeNumber.Get() && myData.NeededScore.Get()) {
        const bool * signal = myData.SignalAtStart.Get();
        if (signal && *myData.SignalAtStart.Get() && !myData.HasSignaled && currentTree.GetTrigger().City) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnBarbarianAttackAtCity.Dispatch(
                static_cast<GameCore::BarbarianNameTypes>(*myData.TribeNumber.Get()),
                currentTree.GetTrigger().City);

            const uint tribeNumber = static_cast<uint>(*myData.TribeNumber.Get());
            GameCore::Player::UnitID dummyUnitId(owner.GetID(), tribeNumber);
            const auto cityId = currentTree.GetTrigger().City->GetComponentID();
            GameCore::Reporting::Event::Send(0xad786513u, cityId, dummyUnitId);
        }

        const auto & barbarians = GameCore::Barbarian::Manager::Get();
        if (barbarians.GetRaidScoreForTribe(*myData.TribeNumber.Get()) >= *myData.NeededScore.Get()) return ACTION_STATE::BT_SUCCESS;
        return ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_ERROR;
}

} // namespace GameCore::AI::BehaviorTree
