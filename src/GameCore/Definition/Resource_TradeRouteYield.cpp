#include "GameCore/Definition/Resource_TradeRouteYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216500
void Resource_TradeRouteYield::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2216520
void Resource_TradeRouteYield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x226cda0
Resource_TradeRouteYield::Resource_TradeRouteYield() = default;

// Linux XP2 RVA 0x227fee0
// Linux XP2 RVA 0x227ff10
Resource_TradeRouteYield::~Resource_TradeRouteYield() = default;

// Linux XP2 RVA 0x231df50
void Resource_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x231fde0
    [[nodiscard]] std::int32_t Resource_TradeRouteYield::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226ce00
    void Resource_TradeRouteYield::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ff0f0
    void Resource_TradeRouteYield::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226ce10
    void Resource_TradeRouteYield::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x23205a0
    void Resource_TradeRouteYield::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    [[nodiscard]] const Yield* Resource_TradeRouteYield::yield_reference() const { return m_YieldReference; }

}
