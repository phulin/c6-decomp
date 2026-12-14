#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DealItem : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f1b50
    void SetDealItemType(const char * dealItemType);
    // XP2 declaration 0x21f1b90
    void SetDescription(const char * description);
    // XP2 declaration 0x21f1bb0
    void SetName(const char * name);
    // XP2 declaration 0x222b520
    DealItem();
    // XP2 declaration 0x222b5a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b5b0
    void SetIsAllowDurationTrade(bool allowDurationTrade);
    // XP2 declaration 0x227a470
    // XP2 declaration 0x227a4b0
    virtual ~DealItem();
    // XP2 declaration 0x22bb2c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b600
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b630
    const char * GetTypeName() const;
    // XP2 declaration 0x2c85330
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DealItemTypeHash;  // 0x18
    String::Basic m_DealItemType;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_Name;  // 0x30
    bool m_AllowDurationTrade;  // 0x38
};

} // namespace xp2::GameCore::Definition
