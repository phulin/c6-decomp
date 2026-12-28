#include "GameCore/Map/IInstanceIsPlot.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Functions.hpp"
#include "auto/GameCore/Map/StartPosInfo.inl"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetStartPos.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6db00
const char * CommandSetStartPos::GetName() const {
    return "Set Start Position";
}

// Linux XP2 RVA 0x2d6ea00
uint CommandSetStartPos::GetType() const {
    return 0x23d2a0f6;
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6db10
bool CommandSetStartPos::CanRedo() const {
    return GameCore::Map::GetInstance().IsPlot(m_iPlot);
}

// Linux XP2 RVA 0x2d6dc80
bool CommandSetStartPos::CanUndo() const {
    return GameCore::Map::GetInstance().IsPlot(m_iPlot);
}

} // namespace GameCore::WorldBuilder::Player
