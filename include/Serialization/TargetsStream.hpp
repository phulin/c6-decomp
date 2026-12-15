#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::AI {
class AiTarget;
class ExplorationInfo;
class TargetList;
class Targets;
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::AiTarget&);
IStream& operator>>(IStream&, GameCore::AI::AiTarget&);
OStream& operator<<(OStream&, const GameCore::AI::ExplorationInfo&);
IStream& operator>>(IStream&, GameCore::AI::ExplorationInfo&);
OStream& operator<<(OStream&, const GameCore::AI::TargetList&);
IStream& operator>>(IStream&, GameCore::AI::TargetList&);
OStream& operator<<(OStream&, const GameCore::AI::Targets&);
IStream& operator>>(IStream&, GameCore::AI::Targets&);

} // namespace Serialization
