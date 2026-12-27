#pragma once
#include "GameCore/AI/AiTarget.hpp"
namespace GameCore::AI {
inline AiTarget::AiTarget()
    : TargetType(AiTargetType::NO_AI_TARGET), TargetRange(0), TargetPriority(0),
      RefreshLocation(false), RefreshPriority(false), IsCurrentlyVisible(true) {}
}
