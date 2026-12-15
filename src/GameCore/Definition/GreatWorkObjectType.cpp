#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fda60
void GreatWorkObjectType::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? GameCore::Utilities::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fdaa0
void GreatWorkObjectType::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x21fdac0
void GreatWorkObjectType::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fdae0
void GreatWorkObjectType::SetPseudoYieldType(const char* pseudoYieldType) {
    m_PseudoYieldType = pseudoYieldType ? pseudoYieldType : "";
}

// Linux XP2 RVA 0x2238f90
GreatWorkObjectType::GreatWorkObjectType() = default;

// Linux XP2 RVA 0x227ced0
// Linux XP2 RVA 0x227cf20
GreatWorkObjectType::~GreatWorkObjectType() = default;

// Linux XP2 RVA 0x231c890
void GreatWorkObjectType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287770
    [[nodiscard]] std::int32_t GreatWorkObjectType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2239030
    void GreatWorkObjectType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22da9d0
    void GreatWorkObjectType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2239040
    void GreatWorkObjectType::SetValue(std::int32_t value) { m_Value = value; }

    // Linux XP2 RVA 0x22968c0
    void GreatWorkObjectType::SetBuildingCollection(BuildingReferenceCollection&& buildingCollection) { m_BuildingCollection = std::move(buildingCollection); }

    // Linux XP2 RVA 0x203b900
    [[nodiscard]] const PseudoYield* GreatWorkObjectType::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

    // Linux XP2 RVA 0x22968f0
    void GreatWorkObjectType::SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

    // Linux XP2 RVA 0x2b627e0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GreatWorkObjectType::GetBuildingCollection() const { return m_BuildingCollection; }

    // Linux XP2 RVA 0x2c603d0
    [[nodiscard]] const char* GreatWorkObjectType::GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }

    // Linux XP2 RVA 0x29d3e70
    [[nodiscard]] const char* GreatWorkObjectType::GetIconString() const { return m_IconString.c_str(); }

    // Linux XP2 RVA 0x29d3e60
    [[nodiscard]] const char* GreatWorkObjectType::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x20e2c40
    [[nodiscard]] const char* GreatWorkObjectType::GetTypeName() const { return m_GreatWorkObjectType.c_str(); }

    // Linux XP2 RVA 0x203b950
    [[nodiscard]] std::uint32_t GreatWorkObjectType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2c60410
    [[nodiscard]] std::uint32_t GreatWorkObjectType::GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }

    // Linux XP2 RVA 0x203be90
    [[nodiscard]] std::uint32_t GreatWorkObjectType::GetTypeHash() const { return m_GreatWorkObjectTypeHash; }

}
