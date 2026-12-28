#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "auto/GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetRevealed.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetRevealed.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fe30
const char * CommandSetRevealed::GetName() const {
    return "Set Revealed";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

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
