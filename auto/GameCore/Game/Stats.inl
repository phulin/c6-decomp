#pragma once
#include "GameCore/Game/Stats.hpp"
#include "FAutoVariableAccess.inl"
inline int GameCore::Game::Stats::GetNumUnitsKilled() const { return m_NumUnitsKilled.get(); }
namespace GameCore::Game {
inline int Stats::GetNumBuildingsBuilt(GameCore::BuildingTypes building) const {
    return m_wondersBuilt.get()[static_cast<int>(building)];
}
}
namespace GameCore::Game {
inline int Stats::GetNumUnitsConstructed(GameCore::UnitTypes eUnit) const {
    return m_aiNumUnitsConstructed.get()[static_cast<uint>(eUnit)];
}
}
