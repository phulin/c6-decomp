#include "GameCore/AI/UnitInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20045b0
UnitInfo::UnitInfo(const GameCore::AI::UnitInfo &) = default;

// Linux XP2 RVA 0x2005c20
UnitInfo::UnitInfo(GameCore::AI::UnitInfo &&) = default;

// Linux XP2 RVA 0x2007160
UnitInfo::UnitInfo() = default;

} // namespace GameCore::AI
