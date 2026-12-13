#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DealItem : public IProperties {
public:
    bool m_AllowDurationTrade{};

    // Linux XP2 RVA 0x2c70eb0
    [[nodiscard]] bool IsAllowDurationTrade() const { return m_AllowDurationTrade; }

    std::uint32_t m_DealItemTypeHash{};

    // Linux XP2 RVA 0x22bb7f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DealItemTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::DealItem
    // XP2 declaration 0x222b520
    DealItem();
    // XP2 declaration 0x227a470
    // XP2 declaration 0x227a4b0
    virtual ~DealItem();  // virtual slot 0
    // No separate body
    DealItem(const GameCore::Definition::DealItem &);
    // No separate body
    DealItem(GameCore::Definition::DealItem &&);
    // No separate body
    GameCore::Definition::DealItem & operator=(const GameCore::Definition::DealItem &);
    // No separate body
    GameCore::Definition::DealItem & operator=(GameCore::Definition::DealItem &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b5a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bb2c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b630
    const char * GetTypeName() const;
    // XP2 declaration 0x222b5b0
    void SetIsAllowDurationTrade(bool allowDurationTrade);
    // No separate body
    const char * GetDealItemType() const;
    // No separate body
    uint32 GetDealItemTypeHash() const;
    // XP2 declaration 0x21f1b50
    void SetDealItemType(const char * dealItemType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f1b90
    void SetDescription(const char * description);
    // XP2 declaration 0x2c85330
    const char * GetName() const;
    // XP2 declaration 0x21f1bb0
    void SetName(const char * name);
    // XP2 declaration 0x231b600
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DealItemType;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DealItemCollectionBuilder
namespace GameCore::Definition {
class DealItemCollectionBuilder {
public:
    // XP2 declaration 0x21f1bd0
    static GameCore::Definition::DealItem * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1cb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1cc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
