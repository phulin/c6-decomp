#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedRiverCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedRiverType{};
    const NamedRiver* m_NamedRiverReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedRiverReference(const NamedRiver* namedRiverReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedRiver* GetNamedRiverReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedRiverType(const char * namedRiverType);
    NamedRiverCivilization();
    ~NamedRiverCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
