#include "FixedPointT.inl"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/AI/RockBandAnalysis.cpp.h"



namespace GameCore::AI {





















} // namespace GameCore::AI

// Linux XP2 RVA 0x202a700
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::RockBandAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
