#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TerrainClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    TerrainReferenceCollection m_Terrains{};

    // Linux XP2 RVA 0x2322c90
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22726a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230bfc0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x23232b0
    void SetTerrains(TerrainReferenceCollection&& terrains) { m_Terrains = std::move(terrains); }

    std::string m_TerrainClassType{};

    // Linux XP2 RVA 0x231ea30
    [[nodiscard]] const char* GetTypeName() const { return m_TerrainClassType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TerrainClassTypeHash{};

    // Linux XP2 RVA 0x295bb20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x24272a0
    [[nodiscard]] std::uint32_t GetTerrainClassTypeHash() const { return m_TerrainClassTypeHash; }
    // Linux XP2 RVA 0x230c4f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TerrainClassTypeHash; }

    // XP2 declaration 0x2219e90
    void SetName(const char * name);
    // XP2 declaration 0x2219ed0
    void SetTerrainClassType(const char * terrainClassType);
    // XP2 declaration 0x2272630
    static void Construct();
    // XP2 declaration 0x2280e20
    // XP2 declaration 0x2280e60
    void Destruct();
    // XP2 declaration 0x231ea00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295bc90
    const char * GetName() const;
};
}
