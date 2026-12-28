#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/WorldBuilder/Map/CommandEditCliff.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandEditCliff.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fd30
const char * CommandEditCliff::GetName() const {
    return "Edit Cliff";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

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
