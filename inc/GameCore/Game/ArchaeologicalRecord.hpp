#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/EraTypes.hpp"
#include "GameCore/Game/ArtifactType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Game {

class ArchaeologicalRecord {
public:
    GameCore::Game::ArtifactType m_eType;
    GameCore::PlotCoord m_kActionPlot;
    GameCore::PlayerTypes m_eActingPlayerID;
    GameCore::EraTypes m_eActingPlayerEra;
    GameCore::PlayerTypes m_eTargetPlayerID;
    GameCore::EraTypes m_eTargetPlayerEra;
    // XP2 declaration 0x295ebd0
    ArchaeologicalRecord();
    // XP2 declaration 0x295ebf0
    ArchaeologicalRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra);
    // XP2 declaration 0x295ec30
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
