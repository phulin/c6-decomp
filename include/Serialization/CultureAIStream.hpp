#pragma once

#include "XP2/Types.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::CultureAi&);
IStream& operator>>(IStream&, GameCore::AI::CultureAi&);
OStream& operator<<(OStream&, const GameCore::AI::CultureAi_GreatWorks&);
IStream& operator>>(IStream&, GameCore::AI::CultureAi_GreatWorks&);
OStream& operator<<(OStream&, const GameCore::AI::CivicAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::CivicAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::PolicyAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::PolicyAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::ResolutionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::ResolutionAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::RockBandAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::RockBandAnalysis&);
} // namespace Serialization
