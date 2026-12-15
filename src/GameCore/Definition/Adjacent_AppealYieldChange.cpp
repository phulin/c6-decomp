#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7d50
void Adjacent_AppealYieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21e7d90
void Adjacent_AppealYieldChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7db0
void Adjacent_AppealYieldChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21e7dd0
void Adjacent_AppealYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x22205b0
Adjacent_AppealYieldChange::Adjacent_AppealYieldChange() = default;

// Linux XP2 RVA 0x22780f0
// Linux XP2 RVA 0x2278130
Adjacent_AppealYieldChange::~Adjacent_AppealYieldChange() = default;

// Linux XP2 RVA 0x231a980
void Adjacent_AppealYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282240
    [[nodiscard]] std::int32_t Adjacent_AppealYieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2220640
    void Adjacent_AppealYieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a6b10
    void Adjacent_AppealYieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2220650
    void Adjacent_AppealYieldChange::SetMaximumValue(std::int32_t maximumValue) { m_MaximumValue = maximumValue; }

    // Linux XP2 RVA 0x2220660
    void Adjacent_AppealYieldChange::SetMinimumValue(std::int32_t minimumValue) { m_MinimumValue = minimumValue; }

    // Linux XP2 RVA 0x2220670
    void Adjacent_AppealYieldChange::SetIsUnimproved(bool unimproved) { m_Unimproved = unimproved; }

    // Linux XP2 RVA 0x2220680
    void Adjacent_AppealYieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2282260
    void Adjacent_AppealYieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf6b10
    [[nodiscard]] const Yield* Adjacent_AppealYieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2bf6b20
    [[nodiscard]] bool Adjacent_AppealYieldChange::IsUnimproved() const { return m_Unimproved; }

    // Linux XP2 RVA 0x2bf6b30
    [[nodiscard]] std::uint32_t Adjacent_AppealYieldChange::GetBuildingTypeHash() const { return m_BuildingTypeHash; }

    // Linux XP2 RVA 0x2bf6b50
    [[nodiscard]] std::int32_t Adjacent_AppealYieldChange::GetMaximumValue() const { return m_MaximumValue; }

    // Linux XP2 RVA 0x2bf6b40
    [[nodiscard]] std::int32_t Adjacent_AppealYieldChange::GetMinimumValue() const { return m_MinimumValue; }

    // Linux XP2 RVA 0x2bf6b60
    [[nodiscard]] std::int32_t Adjacent_AppealYieldChange::GetYieldChange() const { return m_YieldChange; }

}
