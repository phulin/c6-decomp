#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fbcd0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fbcf0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2237180
    GovernorPromotionModifier();
    // XP2 declaration 0x22371e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227c9f0
    // XP2 declaration 0x227ca20
    virtual ~GovernorPromotionModifier();
    // XP2 declaration 0x2295a80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295aa0
    void SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference);
    // XP2 declaration 0x22d6bf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c650
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_GovernorPromotionType;  // 0x18
    String::Basic m_ModifierId;  // 0x20
    const GameCore::Definition::GovernorPromotion * m_GovernorPromotionReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
