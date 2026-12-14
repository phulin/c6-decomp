#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotionCondition : public IProperties {
public:
    const Era* m_EarliestGameEraReference{};

    // Linux XP2 RVA 0x2b0d950
    [[nodiscard]] const Era* GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }

    std::uint32_t m_GovernorPromotionTypeHash{};

    // Linux XP2 RVA 0x2b0d940
    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }

public:
    // XP2 declaration 0x21fbb20
    void SetEarliestGameEra(const char * earliestGameEra);
    // XP2 declaration 0x21fbb80
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x2237000
    static void Construct();
    // XP2 declaration 0x2237060
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2237070
    void SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs);
    // XP2 declaration 0x227c9a0
    // XP2 declaration 0x227c9d0
    void Destruct();
    // XP2 declaration 0x2295a20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295a40
    void SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference);
    // XP2 declaration 0x22d63e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22d6910
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c610
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c640
    const char * GetTypeName() const;
};
}
