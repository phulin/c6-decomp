#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingGovernment : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Era{};
    std::string m_Government{};
    bool m_Change{};
    const Era* m_EraReference{};
    const Government* m_GovernmentReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsChange(bool change);
    void SetEraReference(const Era* eraReference);
    void SetGovernmentReference(const Government* governmentReference);

    [[nodiscard]] const Government* GetGovernmentReference() const;
    [[nodiscard]] bool IsChange() const;

    void SetEra(const char * era);
    void SetGovernment(const char * government);
    StartingGovernment();
    ~StartingGovernment() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
