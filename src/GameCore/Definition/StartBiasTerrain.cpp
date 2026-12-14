#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217f80
void StartBiasTerrain::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x2217fc0
void StartBiasTerrain::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
}

// Linux XP2 RVA 0x226eb70
StartBiasTerrain::StartBiasTerrain() = default;

// Linux XP2 RVA 0x2280540
// Linux XP2 RVA 0x2280570
StartBiasTerrain::~StartBiasTerrain() = default;

// Linux XP2 RVA 0x231e510
void StartBiasTerrain::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
