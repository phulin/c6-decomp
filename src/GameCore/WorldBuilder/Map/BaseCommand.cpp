#include "auto/GameCore/Map/Instance.inl"
#include "auto/GameCore/Map/Functions.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"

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
