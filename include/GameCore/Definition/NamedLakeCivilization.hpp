#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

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

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedLakeReference(const NamedLake* namedLakeReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedLake* GetNamedLakeReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedLakeType(const char * namedLakeType);
    NamedLakeCivilization();
    ~NamedLakeCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
