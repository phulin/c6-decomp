#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernorPromotionCondition : public IProperties {
public:
    std::optional<std::string> m_EarliestGameEra{};
    std::string m_GovernorPromotionType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_HiddenWithoutPrereqs{};

    // Linux XP2 RVA 0x2295a20
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2237060
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d63e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22d6910
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernorPromotionTypeHash; }
    // Linux XP2 RVA 0x2237070
    void SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) { m_HiddenWithoutPrereqs = hiddenWithoutPrereqs; }
    // Linux XP2 RVA 0x2295a40
    void SetEarliestGameEraReference(const Era* earliestGameEraReference) { m_EarliestGameEraReference = earliestGameEraReference; }

    const Era* m_EarliestGameEraReference{};

    // Linux XP2 RVA 0x2b0d950
    [[nodiscard]] const Era* GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }

    std::uint32_t m_GovernorPromotionTypeHash{};

    // Linux XP2 RVA 0x2b0d940
    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }

    void SetEarliestGameEra(const char * earliestGameEra);
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x2237000
    static void Construct();
    // XP2 declaration 0x227c9a0
    // XP2 declaration 0x227c9d0
    void Destruct();
    // XP2 declaration 0x231c610
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
