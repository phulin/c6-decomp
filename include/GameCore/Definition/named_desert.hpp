#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedDesert : public IProperties {
public:
    std::string m_NamedDesertType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2299f20
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223fa40
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e8e50
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2299f40
    void SetDesertCivilizations(CivilizationReferenceCollection&& desertCivilizations) { m_DesertCivilizations = std::move(desertCivilizations); }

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

    void SetName(const char * name);
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x223f9d0
    static void Construct();
    // XP2 declaration 0x227e220
    // XP2 declaration 0x227e260
    void Destruct();
    // XP2 declaration 0x231d0f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
