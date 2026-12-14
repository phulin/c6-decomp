#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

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
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_YieldChange;  // 0x18
    std::string m_ResourceType;  // 0x20
    std::string m_YieldType;  // 0x28
    const Yield* m_YieldReference;  // 0x30
};

} // namespace GameCore::Definition
