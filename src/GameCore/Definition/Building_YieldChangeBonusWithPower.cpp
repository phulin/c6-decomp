#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee7a0
void Building_YieldChangeBonusWithPower::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ee7e0
void Building_YieldChangeBonusWithPower::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2227e20
Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower() = default;

// Linux XP2 RVA 0x2279770
// Linux XP2 RVA 0x22797a0
Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() = default;

// Linux XP2 RVA 0x231b0d0
void Building_YieldChangeBonusWithPower::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287c50
    [[nodiscard]] std::int32_t Building_YieldChangeBonusWithPower::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2227e80
    void Building_YieldChangeBonusWithPower::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b3420
    void Building_YieldChangeBonusWithPower::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2227e90
    void Building_YieldChangeBonusWithPower::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2287c70
    void Building_YieldChangeBonusWithPower::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x289c320
    [[nodiscard]] const Yield* Building_YieldChangeBonusWithPower::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x289c310
    [[nodiscard]] std::uint32_t Building_YieldChangeBonusWithPower::GetBuildingTypeHash() const { return m_BuildingTypeHash; }

    // Linux XP2 RVA 0x289c330
    [[nodiscard]] std::int32_t Building_YieldChangeBonusWithPower::GetYieldChange() const { return m_YieldChange; }

}
