#include "GameCore/TerrainTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetTerrain.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetTerrain.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ec20
const char * CommandSetTerrain::GetName() const {
    return "Change Terrain";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ec30
bool CommandSetTerrain::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5ec50
bool CommandSetTerrain::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5ec60
bool CommandSetTerrain::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto terrainType = plot->GetTerrainType();
        const auto continentType = plot->GetContinentType();
        auto& terrainBuilder = GameCore::Map::EditInstance().GetTerrainBuilder();
        if (m_eTerrainType == terrainType) {
            terrainBuilder.SetContinentType(plot, m_eContinentType);
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x13ae3a55), plot->GetLocation(), static_cast<int>(m_eTerrainType));
        } else {
            terrainBuilder.SetTerrainType(plot, m_eTerrainType, m_eContinentType);
        }
        if (m_eContinentType != continentType) GameCore::WorldBuilder::Map::Manager::OnContinentTypeEdited(m_iPlotIndex, m_eContinentType);
        m_eTerrainType = terrainType;
        m_eContinentType = continentType;
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ebf0
CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(0), pkPlot) {
    m_eTerrainType = eTerrainType;
    m_eContinentType = eContinentType;
}

} // namespace GameCore::WorldBuilder::Map
