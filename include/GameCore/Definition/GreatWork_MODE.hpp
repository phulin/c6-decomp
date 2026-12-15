#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWork_MODE : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkTypeHash{};
    std::uint32_t m_RequiredGovernorHash{};
    std::string m_GreatWorkType{};
    std::optional<std::string> m_RequiredGovernor{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] std::uint32_t GetRequiredGovernorHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetGreatWorkType(const char * greatWorkType);
    void SetRequiredGovernor(const char * requiredGovernor);
    GreatWork_MODE();
    ~GreatWork_MODE() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
