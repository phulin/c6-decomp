#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedDesertCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedDesertType{};
    const NamedDesert* m_NamedDesertReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedDesertReference(const NamedDesert* namedDesertReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedDesert* GetNamedDesertReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedDesertType(const char * namedDesertType);
    NamedDesertCivilization();
    ~NamedDesertCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
