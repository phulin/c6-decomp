#include "GameCore/Player/DistrictCreateYield.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4340
DistrictCreateYield::DistrictCreateYield()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eYield(static_cast<decltype(m_eYield)>(-1)), m_iAmount(0), m_bYieldBasedOnAppeal(false),
      m_bMustReplaceImprovement(false), m_eImprovement(static_cast<decltype(m_eImprovement)>(-1)) {}

// Linux XP2 RVA 0x2ae4850
AutoVariableString DistrictCreateYield::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eYield=%i , m_iAmount=%i, m_eImprovementType=%i",
        m_eDistrict, m_eYield, m_iAmount, m_eImprovement);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
