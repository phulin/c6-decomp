#pragma once
#include "GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::AI::BehaviorTree {
inline ACTION_STATE UseScriptedCommand::Update(NodeData &, const Player::Instance &, BehaviorTree &) {
    return ACTION_STATE::BT_SUCCESS;
}
}
