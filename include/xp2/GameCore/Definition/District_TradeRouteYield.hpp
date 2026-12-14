#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_TradeRouteYield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5a70
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5a90
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2230b90
    District_TradeRouteYield();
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
    virtual ~District_TradeRouteYield();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    float m_YieldChangeAsDomesticDestination;  // 0x18
    float m_YieldChangeAsInternationalDestination;  // 0x1c
    float m_YieldChangeAsOrigin;  // 0x20
    String::Basic m_DistrictType;  // 0x28
    String::Basic m_YieldType;  // 0x30
    const GameCore::Definition::District * m_DistrictReference;  // 0x38
    const GameCore::Definition::Yield * m_YieldReference;  // 0x40
};

} // namespace xp2::GameCore::Definition
