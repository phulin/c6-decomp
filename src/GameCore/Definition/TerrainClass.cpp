#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219e90
void TerrainClass::SetName(const char* name) {
    m_Name = name ? name : "";
    m_NameHash = name ? GameCore::Utilities::MakeHash(name) : 0;
}

// Linux XP2 RVA 0x2219ed0
void TerrainClass::SetTerrainClassType(const char* terrainClassType) {
    m_TerrainClassType = terrainClassType ? terrainClassType : "";
    m_TerrainClassTypeHash = terrainClassType ? GameCore::Utilities::MakeHash(terrainClassType) : 0;
}

// Linux XP2 RVA 0x2272630
TerrainClass::TerrainClass() = default;

// Linux XP2 RVA 0x2280e20
// Linux XP2 RVA 0x2280e60
TerrainClass::~TerrainClass() = default;

// Linux XP2 RVA 0x231ea00
void TerrainClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295bc90
const char* TerrainClass::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
