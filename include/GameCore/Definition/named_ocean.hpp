#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedOcean : public IProperties {
public:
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

public:
    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2240330
    static void Construct();
    // XP2 declaration 0x22403a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    void Destruct();
    // XP2 declaration 0x229a250
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a270
    void SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
    // XP2 declaration 0x22eafe0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d1e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
};
}
