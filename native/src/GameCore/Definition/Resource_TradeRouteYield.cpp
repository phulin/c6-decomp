#include "String/BasicT.inl"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x226ce00
void GameCore::Definition::Resource_TradeRouteYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226ce10
void GameCore::Definition::Resource_TradeRouteYield::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x22ff0f0
void GameCore::Definition::Resource_TradeRouteYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x231fde0
int32 GameCore::Definition::Resource_TradeRouteYield::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216500
void Resource_TradeRouteYield::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2216520
void Resource_TradeRouteYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x231df50
void Resource_TradeRouteYield::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x23205a0
void Resource_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x226cda0
Resource_TradeRouteYield::Resource_TradeRouteYield() = default;

// Linux XP2 RVA 0x227fee0
// Linux XP2 RVA 0x227ff10
Resource_TradeRouteYield::~Resource_TradeRouteYield() = default;

} // namespace GameCore::Definition
