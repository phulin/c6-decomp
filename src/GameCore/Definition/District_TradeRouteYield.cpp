#include "GameCore/Definition/District_TradeRouteYield.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228f650
    [[nodiscard]] std::int32_t District_TradeRouteYield::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2230bf0
    void District_TradeRouteYield::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c4250
    void District_TradeRouteYield::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2230c00
    void District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination) { m_YieldChangeAsDomesticDestination = yieldChangeAsDomesticDestination; }

    // Linux XP2 RVA 0x2230c10
    void District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination) { m_YieldChangeAsInternationalDestination = yieldChangeAsInternationalDestination; }

    // Linux XP2 RVA 0x2230c20
    void District_TradeRouteYield::SetYieldChangeAsOrigin(float yieldChangeAsOrigin) { m_YieldChangeAsOrigin = yieldChangeAsOrigin; }

    // Linux XP2 RVA 0x228fc70
    void District_TradeRouteYield::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x228fca0
    void District_TradeRouteYield::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2c0d6d0
    [[nodiscard]] const District* District_TradeRouteYield::GetDistrictReference() const { return m_DistrictReference; }

    // Linux XP2 RVA 0x2c0d6f0
    [[nodiscard]] float District_TradeRouteYield::GetYieldChangeAsDomesticDestination() const { return m_YieldChangeAsDomesticDestination; }

    // Linux XP2 RVA 0x2c0d700
    [[nodiscard]] float District_TradeRouteYield::GetYieldChangeAsInternationalDestination() const { return m_YieldChangeAsInternationalDestination; }

    // Linux XP2 RVA 0x2c0d6e0
    [[nodiscard]] float District_TradeRouteYield::GetYieldChangeAsOrigin() const { return m_YieldChangeAsOrigin; }

    // Linux XP2 RVA 0x2c0d6c0
    [[nodiscard]] const Yield* District_TradeRouteYield::GetYieldReference() const { return m_YieldReference; }

}
