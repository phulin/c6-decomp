#include "GameCore/Player/DistrictCreateYield.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/DistrictCreateYield.cpp.h"

namespace GameCore::Player {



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
