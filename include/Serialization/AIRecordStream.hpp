#pragma once

#include "XP2/Types.hpp"

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::Control::Contract&);
IStream& operator>>(IStream&, GameCore::AI::Control::Contract&);
OStream& operator<<(OStream&, const GameCore::AI::Control::Instance&);
IStream& operator>>(IStream&, GameCore::AI::Control::Instance&);
OStream& operator<<(OStream&, const GameCore::AI::Control::Manager&);
IStream& operator>>(IStream&, GameCore::AI::Control::Manager&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::DataEntry&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::DataEntry&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::StringTable&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::StringTable&);
OStream& operator<<(OStream&, const GameCore::AI::BehaviorTree::Blackboard&);
IStream& operator>>(IStream&, GameCore::AI::BehaviorTree::Blackboard&);
OStream& operator<<(OStream&, const GameCore::AI::GreatWorkCollectionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::GreatWorkCollectionAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::CitySiteEvaluation&);
IStream& operator>>(IStream&, GameCore::AI::CitySiteEvaluation&);
OStream& operator<<(OStream&, const GameCore::AI::FlavorManager&);
IStream& operator>>(IStream&, GameCore::AI::FlavorManager&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticPreference&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticPreference&);

} // namespace Serialization
