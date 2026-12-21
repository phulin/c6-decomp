#include "GameCore/AI/AiTarget.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a86f0
AiTarget::AiTarget()
    : TargetType(AiTargetType::NO_AI_TARGET), TargetRange(0), TargetPriority(0),
      RefreshLocation(false), RefreshPriority(false), IsCurrentlyVisible(true) {}

} // namespace GameCore::AI
