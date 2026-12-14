#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219fe0
void Terrain_YieldChange::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
    m_TerrainTypeHash = terrainType ? GameCore::Utilities::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x221a020
void Terrain_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x22727e0
Terrain_YieldChange::Terrain_YieldChange() = default;

// Linux XP2 RVA 0x2280e80
// Linux XP2 RVA 0x2280eb0
Terrain_YieldChange::~Terrain_YieldChange() = default;

// Linux XP2 RVA 0x231e9d0
void Terrain_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
