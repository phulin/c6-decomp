#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
namespace GameCore::AI {
inline AiTarget::AiTarget()
    : TargetType(AiTargetType::NO_AI_TARGET), TargetRange(0), TargetPriority(0),
      RefreshLocation(false), RefreshPriority(false), IsCurrentlyVisible(true) {}
}
