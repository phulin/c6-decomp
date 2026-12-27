#include "AutoVariableString.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "au/GameCore/Game/History/MomentText.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfba0
AutoVariableString Moment::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTypeHash = %i, m_eActingPlayerID = %i, m_kActionPlot.x = %i, m_kActionPlot.y = %i, m_iTurn = %i, m_eGameEra = %i, m_iID = %i, m_iEraScore = %i, m_bHasEverBeenCommemorated = %d, m_kCityName = %s, m_kOtherCityName = %s, m_kUnitCitizenName = %s, ",
        m_eTypeHash, m_eActingPlayerID, m_kActionPlot.x, m_kActionPlot.y, m_iTurn, m_eGameEra,
        m_iID, m_iEraScore, m_bHasEverBeenCommemorated, m_kCityName.c_str(),
        m_kOtherCityName.c_str(), m_kUnitCitizenName.c_str());
    text.append("m_vExtraData={");
    for (auto it = m_vExtraData.begin(); it != m_vExtraData.end(); ++it) {
        if (it != m_vExtraData.begin()) text.append(",");
        text.append_sprintf("(%d,%d)", it->first, it->second);
    }
    text.append("}");
    return text;
}

} // namespace GameCore::Game::History

// Linux XP2 RVA 0x29e10c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::History::Moment & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
