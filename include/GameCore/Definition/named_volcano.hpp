#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedVolcano : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x229a580
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2240d00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ed170
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a5a0
    void SetVolcanoCivilizations(CivilizationReferenceCollection&& volcanoCivilizations) { m_VolcanoCivilizations = std::move(volcanoCivilizations); }

    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_VolcanoCivilizations{};

    // Linux XP2 RVA 0x295dee0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2dd96e0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetVolcanoCivilizations() const { return m_VolcanoCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedVolcanoTypeHash{};

    // Linux XP2 RVA 0x2907600
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ed6a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedVolcanoTypeHash; }

    // XP2 declaration 0x2204520
    void SetName(const char * name);
    // XP2 declaration 0x2204540
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2240c90
    static void Construct();
    // XP2 declaration 0x227e640
    // XP2 declaration 0x227e680
    void Destruct();
    // XP2 declaration 0x231d2d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d300
    const char * GetTypeName() const;
};
}
