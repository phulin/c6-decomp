#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedSea : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedSeaTypeHash{};
    std::string m_Name{};
    std::string m_NamedSeaType{};
    DefinitionReferenceCollection<Civilization> m_SeaCivilizations{};

    // Linux XP2 RVA 0x229a470
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22409e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ec640
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a490
    void SetSeaCivilizations(CivilizationReferenceCollection&& seaCivilizations) { m_SeaCivilizations = std::move(seaCivilizations); }

    // Linux XP2 RVA 0x2df29a0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2ff0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetSeaCivilizations() const { return m_SeaCivilizations; }

    // Linux XP2 RVA 0x2df2f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ecb70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedSeaTypeHash; }

    void SetName(const char * name);
    void SetNamedSeaType(const char * namedSeaType);
    NamedSea();
    ~NamedSea() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
