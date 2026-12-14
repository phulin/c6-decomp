#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class ArchaeologicalRecord {
public:
    // XP2 declaration 0x295ec30
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::Game::ArtifactType m_eType;  // 0x0
    GameCore::PlotCoord m_kActionPlot;  // 0x4
    GameCore::PlayerTypes m_eActingPlayerID;  // 0xc
    GameCore::EraTypes m_eActingPlayerEra;  // 0x10
    GameCore::PlayerTypes m_eTargetPlayerID;  // 0x14
    GameCore::EraTypes m_eTargetPlayerEra;  // 0x18
};

} // namespace xp2::GameCore::Game
