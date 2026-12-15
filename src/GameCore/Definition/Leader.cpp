#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x214f660
const char* Leader::GetOperationList() const {
    return m_OperationList ? m_OperationList->c_str() : nullptr;
}

// Linux XP2 RVA 0x2201350
void Leader::SetInheritFrom(const char* inheritFrom) {
    if (inheritFrom) m_InheritFrom = inheritFrom;
    else m_InheritFrom.reset();
}

// Linux XP2 RVA 0x22013b0
void Leader::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
    m_LeaderTypeHash = leaderType ? GameCore::Utilities::MakeHash(leaderType) : 0;
}

// Linux XP2 RVA 0x22013f0
void Leader::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char* operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.reset();
}

// Linux XP2 RVA 0x2201470
void Leader::SetSex(const char* sex) {
    m_Sex = sex ? sex : "";
}

// Linux XP2 RVA 0x223d960
Leader::Leader() = default;

// Linux XP2 RVA 0x227db30
// Linux XP2 RVA 0x227dbb0
Leader::~Leader() = default;

// Linux XP2 RVA 0x231cc90
void Leader::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282d80
    [[nodiscard]] std::int32_t Leader::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223da40
    void Leader::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e2270
    void Leader::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2104020
    [[nodiscard]] bool Leader::IsIsBarbarianLeader() const { return m_IsBarbarianLeader; }

    // Linux XP2 RVA 0x223da50
    void Leader::SetIsIsBarbarianLeader(bool isBarbarianLeader) { m_IsBarbarianLeader = isBarbarianLeader; }

    // Linux XP2 RVA 0x223da60
    void Leader::SetSameSexPercentage(std::int32_t sameSexPercentage) { m_SameSexPercentage = sameSexPercentage; }

    // Linux XP2 RVA 0x223da70
    void Leader::SetSceneLayers(std::int32_t sceneLayers) { m_SceneLayers = sceneLayers; }

    // Linux XP2 RVA 0x2299330
    void Leader::SetCivilizationCollection(CivilizationReferenceCollection&& civilizationCollection) { m_CivilizationCollection = std::move(civilizationCollection); }

    // Linux XP2 RVA 0x22993f0
    void Leader::SetInheritLeaderReference(const Leader* inheritLeaderReference) { m_InheritLeaderReference = inheritLeaderReference; }

    // Linux XP2 RVA 0x22996d0
    void Leader::SetPreferredAgendaCollection(AgendaPreferredLeaderReferenceCollection&& preferredAgendaCollection) { m_PreferredAgendaCollection = std::move(preferredAgendaCollection); }

    // Linux XP2 RVA 0x217a460
    [[nodiscard]] const ReligionReferenceCollection& Leader::GetReligionCollection() const { return m_ReligionCollection; }

    // Linux XP2 RVA 0x2299790
    void Leader::SetReligionCollection(ReligionReferenceCollection&& religionCollection) { m_ReligionCollection = std::move(religionCollection); }

    // Linux XP2 RVA 0x22997c0
    void Leader::SetTraitCollection(TraitReferenceCollection&& traitCollection) { m_TraitCollection = std::move(traitCollection); }

    // Linux XP2 RVA 0x21043a0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& Leader::GetCivilizationCollection() const { return m_CivilizationCollection; }

    // Linux XP2 RVA 0x214f690
    [[nodiscard]] const Leader* Leader::GetInheritLeaderReference() const { return m_InheritLeaderReference; }

    // Linux XP2 RVA 0x1fcc310
    [[nodiscard]] const char* Leader::GetLeaderType() const { return m_LeaderType.c_str(); }

    // Linux XP2 RVA 0x2792a40
    [[nodiscard]] const char* Leader::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x29fbc40
    [[nodiscard]] const DefinitionReferenceCollection<AgendaPreferredLeader>& Leader::GetPreferredAgendaCollection() const { return m_PreferredAgendaCollection; }

    // Linux XP2 RVA 0x242a3d0
    [[nodiscard]] const char* Leader::GetSex() const { return m_Sex.c_str(); }

    // Linux XP2 RVA 0x2425a40
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& Leader::GetTraitCollection() const { return m_TraitCollection; }

    // Linux XP2 RVA 0x231ccc0
    [[nodiscard]] const char* Leader::GetTypeName() const { return m_LeaderType.c_str(); }

    // Linux XP2 RVA 0x2104030
    [[nodiscard]] std::uint32_t Leader::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2426500
    [[nodiscard]] std::uint32_t Leader::GetLeaderTypeHash() const { return m_LeaderTypeHash; }

    // Linux XP2 RVA 0x22e2790
    [[nodiscard]] std::uint32_t Leader::GetTypeHash() const { return m_LeaderTypeHash; }

}
