#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedLake : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedLakeTypeHash{};
    std::string m_Name{};
    std::string m_NamedLakeType{};
    DefinitionReferenceCollection<Civilization> m_LakeCivilizations{};

    // Linux XP2 RVA 0x229a030
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223fd60
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e9980
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a050
    void SetLakeCivilizations(CivilizationReferenceCollection&& lakeCivilizations) { m_LakeCivilizations = std::move(lakeCivilizations); }

    // Linux XP2 RVA 0x2df2d70
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetLakeCivilizations() const { return m_LakeCivilizations; }
    // Linux XP2 RVA 0x2df2900
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2df2cf0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9eb0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedLakeTypeHash; }

    void SetName(const char * name);
    void SetNamedLakeType(const char * namedLakeType);
    NamedLake();
    ~NamedLake() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
