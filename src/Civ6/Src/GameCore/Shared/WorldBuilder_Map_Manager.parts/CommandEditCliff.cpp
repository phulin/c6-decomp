#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "au/GameCore/WorldBuilder/Map/CommandEditCliff.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fd30
const char * CommandEditCliff::GetName() const {
    return "Edit Cliff";
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fd40
bool CommandEditCliff::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fdd0
bool CommandEditCliff::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fd50
bool CommandEditCliff::Redo() {
    auto* plot = GetPlot();
    if (plot) {
        auto& terrainBuilder = GameCore::Map::EditInstance().GetTerrainBuilder();
        if (m_eSide != static_cast<GameCore::DirectionTypes>(3)) {
            if (m_eSide != static_cast<GameCore::DirectionTypes>(2)) {
                if (m_eSide == static_cast<GameCore::DirectionTypes>(1)) terrainBuilder.SetWOfCliff(plot, m_bAdd);
            } else {
                terrainBuilder.SetNWOfCliff(plot, m_bAdd);
            }
        } else {
            terrainBuilder.SetNEOfCliff(plot, m_bAdd);
        }
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fcf0
CommandEditCliff::CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(6), pkPlot) {
    m_eSide = eSide;
    m_bAdd = bAdd;
}

} // namespace GameCore::WorldBuilder::Map
