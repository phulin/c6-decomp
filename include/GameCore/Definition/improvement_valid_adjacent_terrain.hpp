#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrain : public IProperties {
public:
    std::string m_ImprovementType{};
    std::string m_TerrainType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Improvement* m_ImprovementReference{};

    // Linux XP2 RVA 0x2297bf0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223c740
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dfcf0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2298d00
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2298d30
    void SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    const Terrain* m_TerrainReference{};

    // Linux XP2 RVA 0x2a3e460
    [[nodiscard]] const Terrain* GetTerrainReference() const { return m_TerrainReference; }

    void SetImprovementType(const char * improvementType);
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x223c6e0
    static void Construct();
    // XP2 declaration 0x227d820
    // XP2 declaration 0x227d850
    void Destruct();
    // XP2 declaration 0x231cb40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
