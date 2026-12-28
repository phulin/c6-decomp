#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_MapCondition.cpp.h"























namespace GameCore::Definition {





















} // namespace GameCore::Definition

namespace GameCore::Definition {

void BarbarianTribe_MapCondition::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
        m_TerrainTypeHash = GameCore::Utilities::MakeHash(terrainType);
    } else {
        m_TerrainType.Clear();
        m_TerrainTypeHash = 0;
    }
}

} // namespace GameCore::Definition
