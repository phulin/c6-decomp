#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidTerrain : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    const Improvement* m_ImprovementReference{};
    const Terrain* m_TerrainReference{};

    // Linux XP2 RVA 0x2298f00
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223d190
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e08f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2194d00
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x2298f20
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2298f50
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2298f80
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x2298fb0
    void SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    std::string m_ImprovementType{};
    std::string m_TerrainType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x2a3e190
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }
    // Linux XP2 RVA 0x2a3e210
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a3e1a0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a3e240
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a3e1b0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2a3e180
    [[nodiscard]] const char* GetTerrainType() const { return m_TerrainType.c_str(); }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e170
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    // XP2 declaration 0x2200c80
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200ca0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2200d00
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2200d60
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x223d100
    static void Construct();
    // XP2 declaration 0x227d970
    // XP2 declaration 0x227d9b0
    void Destruct();
    // XP2 declaration 0x231cb80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
