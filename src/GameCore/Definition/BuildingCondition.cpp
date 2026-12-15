#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed6f0
void BuildingCondition::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2226870
BuildingCondition::BuildingCondition() = default;

// Linux XP2 RVA 0x22793b0
// Linux XP2 RVA 0x22793e0
BuildingCondition::~BuildingCondition() = default;

// Linux XP2 RVA 0x231b120
void BuildingCondition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b150
const char* BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287440
    [[nodiscard]] std::int32_t BuildingCondition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22268b0
    void BuildingCondition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b3d40
    void BuildingCondition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22b4270
    [[nodiscard]] std::uint32_t BuildingCondition::GetTypeHash() const { return m_BuildingTypeHash; }

    // Linux XP2 RVA 0x22268c0
    void BuildingCondition::SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }

    // Linux XP2 RVA 0x2287460
    void BuildingCondition::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x2a5d250
    [[nodiscard]] bool BuildingCondition::IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    // Linux XP2 RVA 0x2a5d240
    [[nodiscard]] std::uint32_t BuildingCondition::GetBuildingTypeHash() const { return m_BuildingTypeHash; }

}
