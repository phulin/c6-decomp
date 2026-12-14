#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasTerrain : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228aca0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226ebd0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x23062d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226ebe0
    void SetTier(std::int32_t tier) { m_Tier = tier; }
    // Linux XP2 RVA 0x2321080
    void SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }
    // Linux XP2 RVA 0x23210b0
    void SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetTerrainType(const char * terrainType);
    StartBiasTerrain();
    virtual ~StartBiasTerrain();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Civilization* civilization_reference() const { return m_CivilizationReference; }
    [[nodiscard]] const Terrain* terrain_reference() const { return m_TerrainReference; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::int32_t m_Tier;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    std::string m_TerrainType;  // 0x28
    const Civilization* m_CivilizationReference;  // 0x30
    const Terrain* m_TerrainReference;  // 0x38
};

} // namespace GameCore::Definition
