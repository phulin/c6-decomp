#pragma once

#include "XP2/Types.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Economic&);
IStream& operator>>(IStream&, GameCore::AI::Economic&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::Player&);
IStream& operator>>(IStream&, GameCore::AI::Trade::Player&);
OStream& operator<<(OStream&, const GameCore::AI::Governors&);
IStream& operator>>(IStream&, GameCore::AI::Governors&);
OStream& operator<<(OStream&, const GameCore::AI::GovernorAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::GovernorAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::GovernorPromotionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::GovernorPromotionAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::Research&);
IStream& operator>>(IStream&, GameCore::AI::Research&);
OStream& operator<<(OStream&, const GameCore::AI::TechTreeAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::TechTreeAnalysis&);
} // namespace Serialization
