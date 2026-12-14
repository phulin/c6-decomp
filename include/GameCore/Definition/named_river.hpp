#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedRiver : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x229a360
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22406c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ebb10
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a380
    void SetRiverCivilizations(CivilizationReferenceCollection&& riverCivilizations) { m_RiverCivilizations = std::move(riverCivilizations); }

    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_RiverCivilizations{};

    // Linux XP2 RVA 0x295dea0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2dea2f0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetRiverCivilizations() const { return m_RiverCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedRiverTypeHash{};

    // Linux XP2 RVA 0x295dd30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ec040
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedRiverTypeHash; }

    // XP2 declaration 0x2204080
    void SetName(const char * name);
    // XP2 declaration 0x22040a0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2240650
    static void Construct();
    // XP2 declaration 0x227e4e0
    // XP2 declaration 0x227e520
    void Destruct();
    // XP2 declaration 0x231d230
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d260
    const char * GetTypeName() const;
};
}
