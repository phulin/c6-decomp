#pragma once
#include "GameCore/Game/ArchaeologicalRecord.hpp"
namespace GameCore::Game {
inline ArchaeologicalRecord::ArchaeologicalRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra) : m_eType(eType),
      m_kActionPlot(kActionPlot),
      m_eActingPlayerID(eActingPlayerID),
      m_eActingPlayerEra(eActingPlayerEra),
      m_eTargetPlayerID(eTargetPlayerID),
      m_eTargetPlayerEra(eTargetPlayerEra) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Game {
inline ArchaeologicalRecord::ArchaeologicalRecord() : m_eType(ArtifactType::NO_TYPE),
      m_kActionPlot(),
      m_eActingPlayerID(PlayerTypes::NO_PLAYER),
      m_eActingPlayerEra(EraTypes::NO_ERA),
      m_eTargetPlayerID(PlayerTypes::NO_PLAYER),
      m_eTargetPlayerEra(EraTypes::NO_ERA) {}
}
namespace GameCore::Game {
inline AutoVariableString ArchaeologicalRecord::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_kActionPlot.x = %i, m_kActionPlot.y = %i, m_eActingPlayerID = %i, m_eActingPlayerEra = %i, m_eTargetPlayerID = %i, m_eTargetPlayerEra = %i",
        m_eType, m_kActionPlot.x, m_kActionPlot.y, m_eActingPlayerID, m_eActingPlayerEra,
        m_eTargetPlayerID, m_eTargetPlayerEra);
    return text;
}
}
