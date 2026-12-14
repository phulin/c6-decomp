#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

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

    // Linux XP2 RVA 0x22393c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d98a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x297aa40
    [[nodiscard]] std::uint32_t GetRequiredGovernorHash() const { return m_RequiredGovernorHash; }
    // Linux XP2 RVA 0x22d9dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkTypeHash; }

    void SetGreatWorkType(const char * greatWorkType);
    void SetRequiredGovernor(const char * requiredGovernor);
    GreatWork_MODE();
    ~GreatWork_MODE() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
