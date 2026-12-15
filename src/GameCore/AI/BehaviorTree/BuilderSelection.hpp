#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"

namespace Simulation::BuilderSelection {
using GameCore::AI::BehaviorTree::ACTION_STATE;
using GameCore::AI::BehaviorTree::PriorityList;
using GameCore::IdList;
using GameCore::IDType;

IdList candidates(const GameCore::Player::Instance& owner, GameCore::AI::BehaviorTree::BehaviorTree& tree,
                  const PriorityList<unsigned>* list);

// These leaves prefer the first unit able to act this turn. A later candidate
// can still win after an earlier one used its last move reaching the site.
ACTION_STATE select(const GameCore::Player::Instance& owner, const IdList& ids, const PlotCoord* target,
                    bool skipDying, IDType& chosen);

void release(const GameCore::Player::Instance& player, IDType id);

} // namespace Simulation::BuilderSelection
