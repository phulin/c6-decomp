#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernorReplace : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ReplacesGovernorType{};
    std::string m_UniqueGovernorType{};
    const Governor* m_BaseGovernorReference{};
    const Governor* m_ReplacementGovernorReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBaseGovernorReference(const Governor* baseGovernorReference);
    void SetReplacementGovernorReference(const Governor* replacementGovernorReference);

    [[nodiscard]] const Governor* GetBaseGovernorReference() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;

    void SetReplacesGovernorType(const char * replacesGovernorType);
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    GovernorReplace();
    ~GovernorReplace() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
