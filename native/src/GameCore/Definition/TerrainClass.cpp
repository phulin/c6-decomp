#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/TerrainClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22726a0
void GameCore::Definition::TerrainClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x230bfc0
void GameCore::Definition::TerrainClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x230c4f0
uint32 GameCore::Definition::TerrainClass::GetTypeHash() const {
    return m_TerrainClassTypeHash;
}

// Linux XP2 RVA 0x2322c90
int32 GameCore::Definition::TerrainClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x24272a0
uint32 GameCore::Definition::TerrainClass::GetTerrainClassTypeHash() const {
    return m_TerrainClassTypeHash;
}

// Linux XP2 RVA 0x295bb20
uint32 GameCore::Definition::TerrainClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219e90
void TerrainClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
        m_NameHash = GameCore::Utilities::MakeHash(name);
    } else {
        m_Name.Empty();
        m_NameHash = 0;
    }
}

// Linux XP2 RVA 0x2219ed0
void TerrainClass::SetTerrainClassType(const char * terrainClassType) {
    if (terrainClassType) {
        m_TerrainClassType = terrainClassType;
        m_TerrainClassTypeHash = GameCore::Utilities::MakeHash(terrainClassType);
    } else {
        m_TerrainClassType.Empty();
        m_TerrainClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ea00
void TerrainClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ea30
const char * TerrainClass::GetTypeName() const { return m_TerrainClassType.c_str(); }

// Linux XP2 RVA 0x295bc90
const char * TerrainClass::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2272630
TerrainClass::TerrainClass() = default;

// Linux XP2 RVA 0x2280e20
// Linux XP2 RVA 0x2280e60
TerrainClass::~TerrainClass() = default;

// Linux XP2 RVA 0x23232b0
void TerrainClass::SetTerrains(TerrainReferenceCollection && terrains) {
    m_Terrains = std::move(terrains);
}

} // namespace GameCore::Definition
