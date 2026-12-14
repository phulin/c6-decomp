#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_TradeRouteYield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216500
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2216520
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226cda0
    Resource_TradeRouteYield();
    // XP2 declaration 0x226ce00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226ce10
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227fee0
    // XP2 declaration 0x227ff10
    virtual ~Resource_TradeRouteYield();
    // XP2 declaration 0x22ff0f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231df50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x231fde0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23205a0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_YieldChange;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Yield * m_YieldReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
