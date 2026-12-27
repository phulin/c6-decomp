#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class DealItem final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DealItemTypeHash;
    ::String::Basic m_DealItemType;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    bool m_AllowDurationTrade : 1;
public:
    // XP2 declaration 0x222b520
    DealItem() = default;
    // XP2 declaration 0x227a470
    // XP2 declaration 0x227a4b0
    virtual ~DealItem();
    DealItem(const GameCore::Definition::DealItem &);
    DealItem(GameCore::Definition::DealItem &&);
    GameCore::Definition::DealItem & operator=(const GameCore::Definition::DealItem &);
    GameCore::Definition::DealItem & operator=(GameCore::Definition::DealItem &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b5a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bb2c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bb7f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b630
    const char * GetTypeName() const;
    // XP2 declaration 0x2c70eb0
    bool IsAllowDurationTrade() const;
    // XP2 declaration 0x222b5b0
    void SetIsAllowDurationTrade(bool allowDurationTrade);
    const char * GetDealItemType() const;
    uint32 GetDealItemTypeHash() const;
    // XP2 declaration 0x21f1b50
    void SetDealItemType(const char * dealItemType);
    const char * GetDescription() const;
    // XP2 declaration 0x21f1b90
    void SetDescription(const char * description);
    // XP2 declaration 0x2c85330
    const char * GetName() const;
    // XP2 declaration 0x21f1bb0
    void SetName(const char * name);
    // XP2 declaration 0x231b600
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
