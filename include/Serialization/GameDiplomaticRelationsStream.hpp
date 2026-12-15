#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore {
enum class WarTypes : int;
namespace Game {
struct DiplomaticRelations;
struct GrievanceLogItem;
}
}

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::WarTypes&);
IStream& operator>>(IStream&, GameCore::WarTypes&);
OStream& operator<<(OStream&, const GameCore::Game::GrievanceLogItem&);
IStream& operator>>(IStream&, GameCore::Game::GrievanceLogItem&);
OStream& operator<<(OStream&, const GameCore::Game::DiplomaticRelations&);
IStream& operator>>(IStream&, GameCore::Game::DiplomaticRelations&);
} // namespace Serialization
