#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandEditRiver.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f4c0
const char * CommandEditRiver::GetName() const {
    return "Edit River";
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fc50
bool CommandEditRiver::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f4d0
bool CommandEditRiver::CanRedo() const {
    return IsValidPlot();
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f480
CommandEditRiver::CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(5), pkPlot) {
    m_eSide = eSide;
    m_bAdd = bAdd;
}

} // namespace GameCore::WorldBuilder::Map
