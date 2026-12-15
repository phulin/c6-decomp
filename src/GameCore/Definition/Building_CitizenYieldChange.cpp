#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edb80
void Building_CitizenYieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21edbc0
void Building_CitizenYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2226f30
Building_CitizenYieldChange::Building_CitizenYieldChange() = default;

// Linux XP2 RVA 0x22794f0
// Linux XP2 RVA 0x2279520
Building_CitizenYieldChange::~Building_CitizenYieldChange() = default;

// Linux XP2 RVA 0x231b000
void Building_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2284700
    [[nodiscard]] std::int32_t Building_CitizenYieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2226f90
    void Building_CitizenYieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b14d0
    void Building_CitizenYieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2226fa0
    void Building_CitizenYieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x22875c0
    void Building_CitizenYieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf69a0
    [[nodiscard]] std::int32_t Building_CitizenYieldChange::GetYieldChange() const { return m_YieldChange; }

    // Linux XP2 RVA 0x2bf6990
    [[nodiscard]] std::uint32_t Building_CitizenYieldChange::GetYieldTypeHash() const { return m_YieldTypeHash; }

}
