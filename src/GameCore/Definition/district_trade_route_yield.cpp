#include "GameCore/Definition/district_trade_route_yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5a70
void District_TradeRouteYield::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f5a90
void District_TradeRouteYield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2230b90
District_TradeRouteYield::District_TradeRouteYield() = default;

// Linux XP2 RVA 0x227b280
// Linux XP2 RVA 0x227b2b0
District_TradeRouteYield::~District_TradeRouteYield() = default;

// Linux XP2 RVA 0x231bad0
void District_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
