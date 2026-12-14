#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DealItem : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x222b5a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bb2c0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222b5b0
    void SetIsAllowDurationTrade(bool allowDurationTrade) { m_AllowDurationTrade = allowDurationTrade; }

    bool m_AllowDurationTrade{};

    // Linux XP2 RVA 0x2c70eb0
    [[nodiscard]] bool IsAllowDurationTrade() const { return m_AllowDurationTrade; }

    std::uint32_t m_DealItemTypeHash{};

    // Linux XP2 RVA 0x22bb7f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DealItemTypeHash; }

    // XP2 declaration 0x21f1b50
    void SetDealItemType(const char * dealItemType);
    // XP2 declaration 0x21f1b90
    void SetDescription(const char * description);
    // XP2 declaration 0x21f1bb0
    void SetName(const char * name);
    // XP2 declaration 0x222b520
    static void Construct();
    // XP2 declaration 0x227a470
    // XP2 declaration 0x227a4b0
    void Destruct();
    // XP2 declaration 0x231b600
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b630
    const char * GetTypeName() const;
    // XP2 declaration 0x2c85330
    const char * GetName() const;
};
}
