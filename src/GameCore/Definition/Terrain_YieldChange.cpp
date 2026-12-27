#include "String/BasicT.inl"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Terrain_YieldChange.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x2219fe0
void Terrain_YieldChange::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
        m_TerrainTypeHash = GameCore::Utilities::MakeHash(terrainType);
    } else {
        m_TerrainType.Empty();
        m_TerrainTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221a020
void Terrain_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}







} // namespace GameCore::Definition
