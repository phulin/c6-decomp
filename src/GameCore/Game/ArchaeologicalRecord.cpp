#include "AutoVariableString.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "au/GameCore/Game/ArchaeologicalRecord.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x295ebd0
ArchaeologicalRecord::ArchaeologicalRecord() : m_eType(ArtifactType::NO_TYPE),
      m_kActionPlot(),
      m_eActingPlayerID(PlayerTypes::NO_PLAYER),
      m_eActingPlayerEra(EraTypes::NO_ERA),
      m_eTargetPlayerID(PlayerTypes::NO_PLAYER),
      m_eTargetPlayerEra(EraTypes::NO_ERA) {}



// Linux XP2 RVA 0x295ec30
AutoVariableString ArchaeologicalRecord::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_kActionPlot.x = %i, m_kActionPlot.y = %i, m_eActingPlayerID = %i, m_eActingPlayerEra = %i, m_eTargetPlayerID = %i, m_eTargetPlayerEra = %i",
        m_eType, m_kActionPlot.x, m_kActionPlot.y, m_eActingPlayerID, m_eActingPlayerEra,
        m_eTargetPlayerID, m_eTargetPlayerEra);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29605c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ArchaeologicalRecord & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
