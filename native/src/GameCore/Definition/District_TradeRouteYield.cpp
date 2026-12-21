#include "String/BasicT.inl"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x2230bf0
void GameCore::Definition::District_TradeRouteYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2230c00
void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination) {
    this->m_YieldChangeAsDomesticDestination = yieldChangeAsDomesticDestination;
}

// Linux XP2 RVA 0x2230c10
void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination) {
    this->m_YieldChangeAsInternationalDestination = yieldChangeAsInternationalDestination;
}

// Linux XP2 RVA 0x2230c20
void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsOrigin(float yieldChangeAsOrigin) {
    this->m_YieldChangeAsOrigin = yieldChangeAsOrigin;
}

// Linux XP2 RVA 0x228f650
int32 GameCore::Definition::District_TradeRouteYield::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c4250
void GameCore::Definition::District_TradeRouteYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2c0d6e0
float GameCore::Definition::District_TradeRouteYield::GetYieldChangeAsOrigin() const {
    return m_YieldChangeAsOrigin;
}

// Linux XP2 RVA 0x2c0d6f0
float GameCore::Definition::District_TradeRouteYield::GetYieldChangeAsDomesticDestination() const {
    return m_YieldChangeAsDomesticDestination;
}

// Linux XP2 RVA 0x2c0d700
float GameCore::Definition::District_TradeRouteYield::GetYieldChangeAsInternationalDestination() const {
    return m_YieldChangeAsInternationalDestination;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5a70
void District_TradeRouteYield::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5a90
void District_TradeRouteYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x228fc70
void District_TradeRouteYield::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x228fca0
void District_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231bad0
void District_TradeRouteYield::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2c0d6c0
const GameCore::Definition::Yield * District_TradeRouteYield::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2c0d6d0
const GameCore::Definition::District * District_TradeRouteYield::GetDistrictReference() const { return m_DistrictReference; }

// Linux XP2 RVA 0x2230b90
District_TradeRouteYield::District_TradeRouteYield() = default;

// Linux XP2 RVA 0x227b280
// Linux XP2 RVA 0x227b2b0
District_TradeRouteYield::~District_TradeRouteYield() = default;

} // namespace GameCore::Definition
