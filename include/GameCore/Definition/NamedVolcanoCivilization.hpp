#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedVolcanoCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedVolcanoType{};
    const NamedVolcano* m_NamedVolcanoReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedVolcanoReference(const NamedVolcano* namedVolcanoReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedVolcano* GetNamedVolcanoReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedVolcanoType(const char * namedVolcanoType);
    NamedVolcanoCivilization();
    ~NamedVolcanoCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
