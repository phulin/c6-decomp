#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Resource_TradeRouteYield : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x231fde0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226ce00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ff0f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226ce10
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x23205a0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // XP2 declaration 0x2216500
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2216520
    void SetYieldType(const char * yieldType);
    Resource_TradeRouteYield();
    virtual ~Resource_TradeRouteYield();
    // XP2 declaration 0x231df50
    void ResolveProperties(Database::IDatabaseQuery1 * db);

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
