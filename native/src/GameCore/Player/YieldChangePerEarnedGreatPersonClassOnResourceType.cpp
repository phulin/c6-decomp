#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b14890
YieldChangePerEarnedGreatPersonClassOnResourceType::YieldChangePerEarnedGreatPersonClassOnResourceType()
    : m_eYield(YieldTypes(-1)),
      m_eGreatPersonClass(GreatPersonClassTypes(-1)),
      m_eResource(ResourceTypes(-1)),
      m_iAmount(0) {}

} // namespace GameCore::Player
