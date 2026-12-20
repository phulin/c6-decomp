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
    return m_OperationList ? m_OperationList.Get().c_str() : nullptr;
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
    m_LeaderType = leaderType ? leaderType : "";
    m_LeaderTypeHash = leaderType ? GameCore::Utilities::MakeHash(leaderType) : 0;
}

// Linux XP2 RVA 0x22013f0
void Leader::SetName(const char * name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x2201470
void Leader::SetSex(const char * sex) {
    m_Sex = sex ? sex : "";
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

} // namespace GameCore::Definition
