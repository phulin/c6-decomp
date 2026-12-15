#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eea60
void Building_YieldPerEra::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21eeaa0
void Building_YieldPerEra::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2228330
Building_YieldPerEra::Building_YieldPerEra() = default;

// Linux XP2 RVA 0x2279820
// Linux XP2 RVA 0x2279850
Building_YieldPerEra::~Building_YieldPerEra() = default;

// Linux XP2 RVA 0x231b110
void Building_YieldPerEra::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287130
    [[nodiscard]] std::int32_t Building_YieldPerEra::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2228390
    void Building_YieldPerEra::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b3a20
    void Building_YieldPerEra::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22283a0
    void Building_YieldPerEra::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x289c3a0
    [[nodiscard]] std::uint32_t Building_YieldPerEra::GetBuildingTypeHash() const { return m_BuildingTypeHash; }

    // Linux XP2 RVA 0x289c3c0
    [[nodiscard]] std::int32_t Building_YieldPerEra::GetYieldChange() const { return m_YieldChange; }

    // Linux XP2 RVA 0x289c3b0
    [[nodiscard]] std::uint32_t Building_YieldPerEra::GetYieldTypeHash() const { return m_YieldTypeHash; }

}
