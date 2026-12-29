#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ebb0
const GameCore::Map::Plot::Instance * BaseCommand::GetPlot() const {
    return GameCore::Map::GetInstance().GetPlot(m_iPlotIndex);
}

// Linux XP2 RVA 0x2d5ebd0
bool BaseCommand::IsValidPlot() const {
    return GameCore::Map::GetInstance().GetPlot(m_iPlotIndex);
}

} // namespace GameCore::WorldBuilder::Map
