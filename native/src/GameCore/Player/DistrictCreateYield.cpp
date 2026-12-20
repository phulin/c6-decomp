#include "GameCore/Player/DistrictCreateYield.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4340
DistrictCreateYield::DistrictCreateYield()
    : m_eDistrict{-1}, m_eYield{-1}, m_iAmount(0), m_bYieldBasedOnAppeal(false),
      m_bMustReplaceImprovement(false), m_eImprovement{-1} {}

} // namespace GameCore::Player
