#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_CitizenYieldChange : public IProperties {
public:
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6950
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6940
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

public:
    // XP2 declaration 0x21f57d0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f57f0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2230690
    static void Construct();
    // XP2 declaration 0x22306f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230700
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227b1e0
    // XP2 declaration 0x227b210
    void Destruct();
    // XP2 declaration 0x228e0c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228fb70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fba0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22c3c50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
