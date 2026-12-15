#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee650
void Building_YieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ee690
void Building_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2227ca0
Building_YieldChange::Building_YieldChange() = default;

// Linux XP2 RVA 0x2279720
// Linux XP2 RVA 0x2279750
Building_YieldChange::~Building_YieldChange() = default;

// Linux XP2 RVA 0x231b0c0
void Building_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2286a30
    [[nodiscard]] std::int32_t Building_YieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2227d00
    void Building_YieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b3120
    void Building_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2227d10
    void Building_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2287c10
    void Building_YieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x20dd9b0
    [[nodiscard]] const Yield* Building_YieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x20dd9c0
    [[nodiscard]] std::int32_t Building_YieldChange::GetYieldChange() const { return m_YieldChange; }

}
