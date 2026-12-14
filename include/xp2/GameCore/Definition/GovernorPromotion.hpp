#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotion : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2104380
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21d5d10
    int32_t GetLevel() const;
    // XP2 declaration 0x21fb940
    void SetDescription(const char * description);
    // XP2 declaration 0x21fb960
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fb9a0
    void SetName(const char * name);
    // XP2 declaration 0x2236cd0
    GovernorPromotion();
    // XP2 declaration 0x2236d60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236d70
    void SetIsBaseAbility(bool baseAbility);
    // XP2 declaration 0x2236d80
    void SetColumn(int32_t column);
    // XP2 declaration 0x2236d90
    void SetLevel(int32_t level);
    // XP2 declaration 0x227c900
    // XP2 declaration 0x227c950
    virtual ~GovernorPromotion();
    // XP2 declaration 0x2294fd0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295920
    void SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection);
    // XP2 declaration 0x22959e0
    void SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
    // XP2 declaration 0x22d5bd0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295d3e0
    const char * GetName() const;
    // XP2 declaration 0x2dcec20
    uint32_t GetGovernorPromotionTypeHash() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernorPromotionTypeHash;  // 0x18
    int32_t m_Column;  // 0x1c
    int32_t m_Level;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_GovernorPromotionType;  // 0x30
    String::Basic m_Name;  // 0x38
    bool m_BaseAbility;  // 0x40
    GameCore::Definition::GovernorReferenceCollection m_GovernorCollection;  // 0x48
    GameCore::Definition::GovernorPromotionReferenceCollection m_PrereqGovernorPromotions;  // 0x60
};

} // namespace xp2::GameCore::Definition
