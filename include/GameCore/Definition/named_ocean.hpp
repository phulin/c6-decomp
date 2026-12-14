#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedOcean : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x229a250
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22403a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22eafe0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a270
    void SetOceanCivilizations(CivilizationReferenceCollection&& oceanCivilizations) { m_OceanCivilizations = std::move(oceanCivilizations); }

    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_OceanCivilizations{};

    // Linux XP2 RVA 0x2df2a30
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2eb0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetOceanCivilizations() const { return m_OceanCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedOceanTypeHash{};

    // Linux XP2 RVA 0x2df2e30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22eb510
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedOceanTypeHash; }

    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2240330
    static void Construct();
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    void Destruct();
    // XP2 declaration 0x231d1e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
};
}
