#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedDesert : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_DesertCivilizations{};

    // Linux XP2 RVA 0x2df2b00
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetDesertCivilizations() const { return m_DesertCivilizations; }
    // Linux XP2 RVA 0x295da60
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedDesertTypeHash{};

    // Linux XP2 RVA 0x295d8f0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9380
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedDesertTypeHash; }

public:
    // XP2 declaration 0x2203740
    void SetName(const char * name);
    // XP2 declaration 0x2203760
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x223f9d0
    static void Construct();
    // XP2 declaration 0x223fa40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e220
    // XP2 declaration 0x227e260
    void Destruct();
    // XP2 declaration 0x2299f20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299f40
    void SetDesertCivilizations(GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
    // XP2 declaration 0x22e8e50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d0f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d120
    const char * GetTypeName() const;
};
}
