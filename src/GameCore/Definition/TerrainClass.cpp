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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2322c90
    [[nodiscard]] std::int32_t TerrainClass::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22726a0
    void TerrainClass::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230bfc0
    void TerrainClass::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x23232b0
    void TerrainClass::SetTerrains(TerrainReferenceCollection&& terrains) { m_Terrains = std::move(terrains); }

    // Linux XP2 RVA 0x231ea30
    [[nodiscard]] const char* TerrainClass::GetTypeName() const { return m_TerrainClassType.c_str(); }

    // Linux XP2 RVA 0x295bb20
    [[nodiscard]] std::uint32_t TerrainClass::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x24272a0
    [[nodiscard]] std::uint32_t TerrainClass::GetTerrainClassTypeHash() const { return m_TerrainClassTypeHash; }

    // Linux XP2 RVA 0x230c4f0
    [[nodiscard]] std::uint32_t TerrainClass::GetTypeHash() const { return m_TerrainClassTypeHash; }

}
