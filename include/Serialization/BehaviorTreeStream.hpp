#pragma once

#include "Serialization/TradeGraphStream.hpp"
#include "XP2/Types.hpp"

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::Manager&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::Manager&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::BehaviorTree&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::BehaviorTree&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::ACTION_STATE&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::ACTION_STATE&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::DecisionState&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::DecisionState&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::NodeDefinition&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::NodeDefinition&);
OStream& operator<<(OStream&, const GameCore::AI::GameModifierAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::GameModifierAnalysis&);

} // namespace Serialization
