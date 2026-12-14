#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_TradeRouteYield : public IProperties {
public:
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

public:
    // XP2 declaration 0x21f5a70
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5a90
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2230b90
    static void Construct();
    // XP2 declaration 0x2230bf0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230c00
    void SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination);
    // XP2 declaration 0x2230c10
    void SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination);
    // XP2 declaration 0x2230c20
    void SetYieldChangeAsOrigin(float yieldChangeAsOrigin);
    // XP2 declaration 0x227b280
    // XP2 declaration 0x227b2b0
    void Destruct();
    // XP2 declaration 0x228f650
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228fc70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fca0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22c4250
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bad0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
