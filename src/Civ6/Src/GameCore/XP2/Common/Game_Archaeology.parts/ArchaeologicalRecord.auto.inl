#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
namespace GameCore::Game {
inline ArchaeologicalRecord::ArchaeologicalRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra) : m_eType(eType),
      m_kActionPlot(kActionPlot),
      m_eActingPlayerID(eActingPlayerID),
      m_eActingPlayerEra(eActingPlayerEra),
      m_eTargetPlayerID(eTargetPlayerID),
      m_eTargetPlayerEra(eTargetPlayerEra) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game {
inline ArchaeologicalRecord::ArchaeologicalRecord() : m_eType(ArtifactType::NO_TYPE),
      m_kActionPlot(),
      m_eActingPlayerID(PlayerTypes::NO_PLAYER),
      m_eActingPlayerEra(EraTypes::NO_ERA),
      m_eTargetPlayerID(PlayerTypes::NO_PLAYER),
      m_eTargetPlayerEra(EraTypes::NO_ERA) {}
}
