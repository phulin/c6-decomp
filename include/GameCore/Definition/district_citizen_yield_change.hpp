#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_CitizenYieldChange : public IProperties {
public:
    std::string m_DistrictType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const District* m_DistrictReference{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x228e0c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22306f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c3c50
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2230700
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x228fb70
    void SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }
    // Linux XP2 RVA 0x228fba0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6950
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6940
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    void SetDistrictType(const char * districtType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2230690
    static void Construct();
    // XP2 declaration 0x227b1e0
    // XP2 declaration 0x227b210
    void Destruct();
    // XP2 declaration 0x231bab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
