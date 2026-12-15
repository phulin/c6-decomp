#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f57d0
void District_CitizenYieldChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f57f0
void District_CitizenYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2230690
District_CitizenYieldChange::District_CitizenYieldChange() = default;

// Linux XP2 RVA 0x227b1e0
// Linux XP2 RVA 0x227b210
District_CitizenYieldChange::~District_CitizenYieldChange() = default;

// Linux XP2 RVA 0x231bab0
void District_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228e0c0
    [[nodiscard]] std::int32_t District_CitizenYieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22306f0
    void District_CitizenYieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c3c50
    void District_CitizenYieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2230700
    void District_CitizenYieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x228fb70
    void District_CitizenYieldChange::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x228fba0
    void District_CitizenYieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf6950
    [[nodiscard]] std::int32_t District_CitizenYieldChange::GetYieldChange() const { return m_YieldChange; }

    // Linux XP2 RVA 0x2bf6940
    [[nodiscard]] std::uint32_t District_CitizenYieldChange::GetYieldTypeHash() const { return m_YieldTypeHash; }

}
