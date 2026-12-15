#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char* civUniqueBuildingType) {
    m_CivUniqueBuildingType = civUniqueBuildingType ? civUniqueBuildingType : "";
    m_CivUniqueBuildingTypeHash = civUniqueBuildingType ? GameCore::Utilities::MakeHash(civUniqueBuildingType) : 0;
}

// Linux XP2 RVA 0x21ed960
void BuildingReplace::SetReplacesBuildingType(const char* replacesBuildingType) {
    m_ReplacesBuildingType = replacesBuildingType ? replacesBuildingType : "";
}

// Linux XP2 RVA 0x2226c40
BuildingReplace::BuildingReplace() = default;

// Linux XP2 RVA 0x2279450
// Linux XP2 RVA 0x2279480
BuildingReplace::~BuildingReplace() = default;

// Linux XP2 RVA 0x231b170
void BuildingReplace::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2285940
    [[nodiscard]] std::int32_t BuildingReplace::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2226ca0
    void BuildingReplace::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b4850
    void BuildingReplace::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2287540
    void BuildingReplace::SetBaseBuildingReference(const Building* baseBuildingReference) { m_BaseBuildingReference = baseBuildingReference; }

    // Linux XP2 RVA 0x2287570
    void BuildingReplace::SetReplacementBuildingReference(const Building* replacementBuildingReference) { m_ReplacementBuildingReference = replacementBuildingReference; }

    // Linux XP2 RVA 0x26ac200
    [[nodiscard]] const Building* BuildingReplace::GetBaseBuildingReference() const { return m_BaseBuildingReference; }

    // Linux XP2 RVA 0x26ac1e0
    [[nodiscard]] const Building* BuildingReplace::GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }

    // Linux XP2 RVA 0x2939400
    [[nodiscard]] std::uint32_t BuildingReplace::GetCivUniqueBuildingTypeHash() const { return m_CivUniqueBuildingTypeHash; }

    // Linux XP2 RVA 0x2a5be20
    [[nodiscard]] std::uint32_t BuildingReplace::GetCollectionIndex() const { return m_CollectionIndex; }

}
