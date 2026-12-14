#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_TradeRouteYield : public IProperties {
public:
    std::string m_DistrictType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x228f650
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2230bf0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c4250
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2230c00
    void SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination) { m_YieldChangeAsDomesticDestination = yieldChangeAsDomesticDestination; }
    // Linux XP2 RVA 0x2230c10
    void SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination) { m_YieldChangeAsInternationalDestination = yieldChangeAsInternationalDestination; }
    // Linux XP2 RVA 0x2230c20
    void SetYieldChangeAsOrigin(float yieldChangeAsOrigin) { m_YieldChangeAsOrigin = yieldChangeAsOrigin; }
    // Linux XP2 RVA 0x228fc70
    void SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }
    // Linux XP2 RVA 0x228fca0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    float m_YieldChangeAsDomesticDestination{};
    float m_YieldChangeAsInternationalDestination{};
    float m_YieldChangeAsOrigin{};
    const District* m_DistrictReference{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2c0d6d0
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2c0d6f0
    [[nodiscard]] float GetYieldChangeAsDomesticDestination() const { return m_YieldChangeAsDomesticDestination; }
    // Linux XP2 RVA 0x2c0d700
    [[nodiscard]] float GetYieldChangeAsInternationalDestination() const { return m_YieldChangeAsInternationalDestination; }
    // Linux XP2 RVA 0x2c0d6e0
    [[nodiscard]] float GetYieldChangeAsOrigin() const { return m_YieldChangeAsOrigin; }
    // Linux XP2 RVA 0x2c0d6c0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    void SetDistrictType(const char * districtType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2230b90
    static void Construct();
    // XP2 declaration 0x227b280
    // XP2 declaration 0x227b2b0
    void Destruct();
    // XP2 declaration 0x231bad0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
