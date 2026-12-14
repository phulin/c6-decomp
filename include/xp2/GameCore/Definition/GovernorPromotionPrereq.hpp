#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fbde0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fbe00
    void SetPrereqGovernorPromotion(const char * prereqGovernorPromotion);
    // XP2 declaration 0x22372f0
    GovernorPromotionPrereq();
    // XP2 declaration 0x2237350
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ca40
    // XP2 declaration 0x227ca70
    virtual ~GovernorPromotionPrereq();
    // XP2 declaration 0x22d6ef0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c680
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_GovernorPromotionType;  // 0x18
    String::Basic m_PrereqGovernorPromotion;  // 0x20
};

} // namespace xp2::GameCore::Definition
