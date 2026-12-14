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

// XP2 pending 0x231df50
void Resource_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df50: ret
    */
    xp2::unimplemented(0x231df50);
}

} // namespace GameCore::Definition
