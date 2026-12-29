#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/AI/RockBandAnalysis.cpp.h"

namespace GameCore::AI {

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a700
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::RockBandAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
