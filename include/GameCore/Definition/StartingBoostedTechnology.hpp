#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingBoostedTechnology : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Era{};
    std::string m_Technology{};
    const Era* m_EraReference{};
    const Technology* m_TechnologyReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetEraReference(const Era* eraReference);
    void SetTechnologyReference(const Technology* technologyReference);

    [[nodiscard]] const Technology* GetTechnologyReference() const;

    void SetEra(const char * era);
    void SetTechnology(const char * technology);
    StartingBoostedTechnology();
    ~StartingBoostedTechnology() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
