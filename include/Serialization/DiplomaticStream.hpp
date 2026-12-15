#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::AI {
struct Diplomatic;
class TradeItem;
class DiplomaticTransition;
class TriggeredTransition;
class DiplomaticState;
class StateVector;
class DiplomaticActionHandler;
class ActionEvalVector;
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::TradeItem&);
IStream& operator>>(IStream&, GameCore::AI::TradeItem&);

OStream& operator<<(OStream&, const GameCore::AI::DiplomaticTransition&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticTransition&);

OStream& operator<<(OStream&, const GameCore::AI::TriggeredTransition&);
IStream& operator>>(IStream&, GameCore::AI::TriggeredTransition&);

OStream& operator<<(OStream&, const GameCore::AI::DiplomaticState&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticState&);

OStream& operator<<(OStream&, const GameCore::AI::StateVector&);
IStream& operator>>(IStream&, GameCore::AI::StateVector&);

OStream& operator<<(OStream&, const GameCore::AI::DiplomaticActionHandler&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticActionHandler&);

OStream& operator<<(OStream&, const GameCore::AI::ActionEvalVector&);
IStream& operator>>(IStream&, GameCore::AI::ActionEvalVector&);

OStream& operator<<(OStream&, const GameCore::AI::Diplomatic&);
IStream& operator>>(IStream&, GameCore::AI::Diplomatic&);

} // namespace Serialization
