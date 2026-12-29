#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/WorldBuilder/Map/CommandSetTerrain.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ec20
const char * CommandSetTerrain::GetName() const {
    return "Change Terrain";
}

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
