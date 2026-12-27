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
