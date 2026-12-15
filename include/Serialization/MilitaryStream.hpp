#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::AI {
class Military;
class MilitaryDefense;
namespace Operation {
class Operation;
class OperationDef;
class OperationTarget;
class OperationTeam;
class TeamDefinition;
class TeamRequirement;
}
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::Military&);
IStream& operator>>(IStream&, GameCore::AI::Military&);
OStream& operator<<(OStream&, const GameCore::AI::MilitaryDefense&);
IStream& operator>>(IStream&, GameCore::AI::MilitaryDefense&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::Operation&);
IStream& operator>>(IStream&, GameCore::AI::Operation::Operation&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::OperationDef&);
IStream& operator>>(IStream&, GameCore::AI::Operation::OperationDef&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::OperationTeam&);
IStream& operator>>(IStream&, GameCore::AI::Operation::OperationTeam&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::OperationTarget&);
IStream& operator>>(IStream&, GameCore::AI::Operation::OperationTarget&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamDefinition&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamDefinition&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamRequirement&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamRequirement&);

} // namespace Serialization
