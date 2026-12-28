#include "GameCore/AI/ResolutionBestOption.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/ResolutionAnalysis.cpp.h"

#include <algorithm>

namespace GameCore::AI {





} // namespace GameCore::AI

namespace GameCore::AI {





} // namespace GameCore::AI

// Linux XP2 RVA 0x202a650
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ResolutionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
