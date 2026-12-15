#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc200
void GreatPersonClass::SetActionIcon(const char* actionIcon) {
    m_ActionIcon = actionIcon ? actionIcon : "";
}

// Linux XP2 RVA 0x21fc220
void GreatPersonClass::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21fc240
void GreatPersonClass::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
    m_GreatPersonClassTypeHash = greatPersonClassType ? GameCore::Utilities::MakeHash(greatPersonClassType) : 0;
}

// Linux XP2 RVA 0x21fc280
void GreatPersonClass::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x21fc2a0
void GreatPersonClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x21fc320
void GreatPersonClass::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x22376a0
GreatPersonClass::GreatPersonClass() = default;

// Linux XP2 RVA 0x227cb90
// Linux XP2 RVA 0x227cc00
GreatPersonClass::~GreatPersonClass() = default;

// Linux XP2 RVA 0x231c6d0
void GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2c970d0
const char* GreatPersonClass::GetIconString() const {
    return m_IconString.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287690
    [[nodiscard]] std::int32_t GreatPersonClass::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22377b0
    void GreatPersonClass::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d7810
    void GreatPersonClass::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22377c0
    void GreatPersonClass::SetIsAvailableInTimeline(bool availableInTimeline) { m_AvailableInTimeline = availableInTimeline; }

    // Linux XP2 RVA 0x22377d0
    void GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals) { m_GenerateDuplicateIndividuals = generateDuplicateIndividuals; }

    // Linux XP2 RVA 0x22377e0
    void GreatPersonClass::SetMaxPlayerInstances(const std::optional<std::int32_t>& maxPlayerInstances) { m_MaxPlayerInstances = maxPlayerInstances; }

    // Linux XP2 RVA 0x2295b80
    void GreatPersonClass::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x2295e60
    void GreatPersonClass::SetExclusionReference(ExcludedGreatPersonClassReferenceCollection&& exclusionReference) { m_ExclusionReference = std::move(exclusionReference); }

    // Linux XP2 RVA 0x2295f20
    void GreatPersonClass::SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

    // Linux XP2 RVA 0x2295f50
    void GreatPersonClass::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x29d4110
    [[nodiscard]] const District* GreatPersonClass::GetDistrictReference() const { return m_DistrictReference; }

    // Linux XP2 RVA 0x29d3cc0
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedGreatPersonClass>& GreatPersonClass::GetExclusionReference() const { return m_ExclusionReference; }

    // Linux XP2 RVA 0x26d76d0
    [[nodiscard]] const char* GreatPersonClass::GetGreatPersonClassType() const { return m_GreatPersonClassType.c_str(); }

    // Linux XP2 RVA 0x2127c60
    [[nodiscard]] std::optional<std::int32_t> GreatPersonClass::GetMaxPlayerInstances() const { return m_MaxPlayerInstances; }

    // Linux XP2 RVA 0x28e11b0
    [[nodiscard]] const char* GreatPersonClass::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x20ddcd0
    [[nodiscard]] const PseudoYield* GreatPersonClass::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

    // Linux XP2 RVA 0x20e2c60
    [[nodiscard]] const char* GreatPersonClass::GetTypeName() const { return m_GreatPersonClassType.c_str(); }

    // Linux XP2 RVA 0x29d3d30
    [[nodiscard]] const Unit* GreatPersonClass::GetUnitReference() const { return m_UnitReference; }

    // Linux XP2 RVA 0x27581d0
    [[nodiscard]] bool GreatPersonClass::IsAvailableInTimeline() const { return m_AvailableInTimeline; }

    // Linux XP2 RVA 0x29d41b0
    [[nodiscard]] bool GreatPersonClass::IsGenerateDuplicateIndividuals() const { return m_GenerateDuplicateIndividuals; }

    // Linux XP2 RVA 0x20a1080
    [[nodiscard]] std::uint32_t GreatPersonClass::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x29393b0
    [[nodiscard]] std::uint32_t GreatPersonClass::GetGreatPersonClassTypeHash() const { return m_GreatPersonClassTypeHash; }

    // Linux XP2 RVA 0x20e2d20
    [[nodiscard]] std::uint32_t GreatPersonClass::GetTypeHash() const { return m_GreatPersonClassTypeHash; }

    // Linux XP2 RVA 0x2429d60
    [[nodiscard]] std::uint32_t GreatPersonClass::GetUnitTypeHash() const { return m_UnitTypeHash; }

}
