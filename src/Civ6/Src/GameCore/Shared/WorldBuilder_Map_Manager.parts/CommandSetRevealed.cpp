#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Map_Visibility_Builder.h"
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetRevealed.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fe30
const char * CommandSetRevealed::GetName() const {
    return "Set Revealed";
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fe40
bool CommandSetRevealed::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fec0
bool CommandSetRevealed::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fe50
bool CommandSetRevealed::Redo() {
    if (GameCore::Map::EditInstance().GetPlayerVisibility().EditVisibility(m_ePlayer).IsRevealed(m_iPlotIndex) == m_bRevealed) return false;
    GameCore::Map::Player::Visibility::Builder::SetRevealed(m_ePlayer, m_iPlotIndex, m_bRevealed);
    GameCore::WorldBuilder::Manager::GetInstance().OnVisibilityChanged(m_ePlayer, m_iPlotIndex, m_bRevealed);
    return true;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fdf0
CommandSetRevealed::CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(7), kLocation) {
    m_ePlayer = ePlayer;
    m_bRevealed = bRevealed;
}

} // namespace GameCore::WorldBuilder::Map
