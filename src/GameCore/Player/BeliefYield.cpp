#include "GameCore/Player/BeliefYield.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b62500
BeliefYield::BeliefYield()
    : m_eBeliefYield(BeliefYieldTypes(-1)),
      m_eYield(YieldTypes(-1)),
      m_iAmount(0),
      m_iPerXItems(1),
      m_eDistrict(DistrictTypes(-1)) {}

// Linux XP2 RVA 0x2b627f0
AutoVariableString BeliefYield::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eBeliefYield=%i, m_eYield=%i , m_iAmount=%i, m_iPerXItems=%i m_eDistrict=%i",
        m_eBeliefYield, m_eYield, m_iAmount, m_iPerXItems, m_eDistrict);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b61790
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BeliefYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
