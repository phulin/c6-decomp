#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Leader.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2104020
bool GameCore::Definition::Leader::IsIsBarbarianLeader() const {
    return m_IsBarbarianLeader;
}

// Linux XP2 RVA 0x2104030
uint32 GameCore::Definition::Leader::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x223da40
void GameCore::Definition::Leader::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223da50
void GameCore::Definition::Leader::SetIsIsBarbarianLeader(bool isBarbarianLeader) {
    this->m_IsBarbarianLeader = isBarbarianLeader;
}

// Linux XP2 RVA 0x223da60
void GameCore::Definition::Leader::SetSameSexPercentage(int32 sameSexPercentage) {
    this->m_SameSexPercentage = sameSexPercentage;
}

// Linux XP2 RVA 0x223da70
void GameCore::Definition::Leader::SetSceneLayers(int32 sceneLayers) {
    this->m_SceneLayers = sceneLayers;
}

// Linux XP2 RVA 0x2282d80
int32 GameCore::Definition::Leader::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e2270
void GameCore::Definition::Leader::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e2790
uint32 GameCore::Definition::Leader::GetTypeHash() const {
    return m_LeaderTypeHash;
}

// Linux XP2 RVA 0x2426500
uint32 GameCore::Definition::Leader::GetLeaderTypeHash() const {
    return m_LeaderTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcc310
const char * Leader::GetLeaderType() const { return m_LeaderType.c_str(); }

// Linux XP2 RVA 0x214f660
const char * Leader::GetOperationList() const {
    return m_OperationList.IsValid() ? m_OperationList.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x214f690
const GameCore::Definition::Leader * Leader::GetInheritLeaderReference() const { return m_InheritLeaderReference; }

// Linux XP2 RVA 0x2201350
void Leader::SetInheritFrom(const char * inheritFrom) {
    if (inheritFrom) m_InheritFrom = inheritFrom;
    else m_InheritFrom.Clear();
}

// Linux XP2 RVA 0x22013b0
void Leader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22013f0
void Leader::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x2201470
void Leader::SetSex(const char * sex) {
    if (sex) m_Sex = sex;
    else m_Sex.Empty();
}

// Linux XP2 RVA 0x22993f0
void Leader::SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference) { m_InheritLeaderReference = inheritLeaderReference; }

// Linux XP2 RVA 0x231cc90
void Leader::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ccc0
const char * Leader::GetTypeName() const { return m_LeaderType.c_str(); }

// Linux XP2 RVA 0x242a3d0
const char * Leader::GetSex() const { return m_Sex.c_str(); }

// Linux XP2 RVA 0x2792a40
const char * Leader::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x223d960
Leader::Leader() = default;

// Linux XP2 RVA 0x227db30
// Linux XP2 RVA 0x227dbb0
Leader::~Leader() = default;

// Linux XP2 RVA 0x21043a0
const CivilizationReferenceCollection & Leader::GetCivilizationCollection() const {
    return m_CivilizationCollection;
}

// Linux XP2 RVA 0x2299330
void Leader::SetCivilizationCollection(CivilizationReferenceCollection && civilizationCollection) {
    m_CivilizationCollection = std::move(civilizationCollection);
}

// Linux XP2 RVA 0x29fbc40
const AgendaPreferredLeaderReferenceCollection & Leader::GetPreferredAgendaCollection() const {
    return m_PreferredAgendaCollection;
}

// Linux XP2 RVA 0x22996d0
void Leader::SetPreferredAgendaCollection(AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    m_PreferredAgendaCollection = std::move(preferredAgendaCollection);
}

// Linux XP2 RVA 0x217a460
const ReligionReferenceCollection & Leader::GetReligionCollection() const {
    return m_ReligionCollection;
}

// Linux XP2 RVA 0x2299790
void Leader::SetReligionCollection(ReligionReferenceCollection && religionCollection) {
    m_ReligionCollection = std::move(religionCollection);
}

// Linux XP2 RVA 0x2425a40
const TraitReferenceCollection & Leader::GetTraitCollection() const {
    return m_TraitCollection;
}

// Linux XP2 RVA 0x22997c0
void Leader::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}

} // namespace GameCore::Definition
