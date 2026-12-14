#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fbb20
    void SetEarliestGameEra(const char * earliestGameEra);
    // XP2 declaration 0x21fbb80
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x2237000
    GovernorPromotionCondition();
    // XP2 declaration 0x2237060
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2237070
    void SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs);
    // XP2 declaration 0x227c9a0
    // XP2 declaration 0x227c9d0
    virtual ~GovernorPromotionCondition();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernorPromotionTypeHash;  // 0x18
    String::Basic m_GovernorPromotionType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EarliestGameEra;  // 0x28
    bool m_HiddenWithoutPrereqs;  // 0x38
    const GameCore::Definition::Era * m_EarliestGameEraReference;  // 0x40
};

} // namespace xp2::GameCore::Definition
