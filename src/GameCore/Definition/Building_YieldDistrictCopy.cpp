#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee8f0
void Building_YieldDistrictCopy::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21ee910
void Building_YieldDistrictCopy::SetNewYieldType(const char* newYieldType) {
    m_NewYieldType = newYieldType ? newYieldType : "";
}

// Linux XP2 RVA 0x21ee930
void Building_YieldDistrictCopy::SetOldYieldType(const char* oldYieldType) {
    m_OldYieldType = oldYieldType ? oldYieldType : "";
}

// Linux XP2 RVA 0x2227fa0
Building_YieldDistrictCopy::Building_YieldDistrictCopy() = default;

// Linux XP2 RVA 0x22797c0
// Linux XP2 RVA 0x2279800
Building_YieldDistrictCopy::~Building_YieldDistrictCopy() = default;

// Linux XP2 RVA 0x231b0e0
void Building_YieldDistrictCopy::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2286db0
    [[nodiscard]] std::int32_t Building_YieldDistrictCopy::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2228020
    void Building_YieldDistrictCopy::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b3720
    void Building_YieldDistrictCopy::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2287cc0
    void Building_YieldDistrictCopy::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x2287cf0
    void Building_YieldDistrictCopy::SetNewYieldTypeReference(const Yield* newYieldTypeReference) { m_NewYieldTypeReference = newYieldTypeReference; }

    // Linux XP2 RVA 0x2287d20
    void Building_YieldDistrictCopy::SetOldYieldTypeReference(const Yield* oldYieldTypeReference) { m_OldYieldTypeReference = oldYieldTypeReference; }

    // Linux XP2 RVA 0x2869a80
    [[nodiscard]] const Yield* Building_YieldDistrictCopy::GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }

    // Linux XP2 RVA 0x2869a70
    [[nodiscard]] const Yield* Building_YieldDistrictCopy::GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }

}
