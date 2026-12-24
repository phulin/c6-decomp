#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b62570
ReligionBuildingYieldModifier::ReligionBuildingYieldModifier()
    : m_eYield(YieldTypes(-1)),
      m_iMultiplier(0),
      m_bFounderOnly(true) {}

} // namespace GameCore::Player
