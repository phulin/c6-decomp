#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedLakeCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedLakeType{};
    const NamedLake* m_NamedLakeReference{};

    // Linux XP2 RVA 0x229a090
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223ff00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ea190
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a100
    void SetNamedLakeReference(const NamedLake* namedLakeReference) { m_NamedLakeReference = namedLakeReference; }

    // Linux XP2 RVA 0x2df2cd0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2ce0
    [[nodiscard]] const NamedLake* GetNamedLakeReference() const { return m_NamedLakeReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetNamedLakeType(const char * namedLakeType);
    NamedLakeCivilization();
    ~NamedLakeCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
