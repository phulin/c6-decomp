#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222660
void GameCore::Definition::BarbarianTribeName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2283840
int32 GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22add50
void GameCore::Definition::BarbarianTribeName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ae280
uint32 GameCore::Definition::BarbarianTribeName::GetTypeHash() const {
    return m_TribeNameTypeHash;
}

// Linux XP2 RVA 0x282a3b0
uint32 GameCore::Definition::BarbarianTribeName::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea170
void BarbarianTribeName::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.Clear();
}

// Linux XP2 RVA 0x21ea1d0
void BarbarianTribeName::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.Clear();
}

// Linux XP2 RVA 0x21ea230
void BarbarianTribeName::SetTribeDisplayName(const char * tribeDisplayName) {
    m_TribeDisplayName = tribeDisplayName ? tribeDisplayName : "";
}

// Linux XP2 RVA 0x21ea250
void BarbarianTribeName::SetTribeNameType(const char * tribeNameType) {
    m_TribeNameType = tribeNameType ? tribeNameType : "";
    m_TribeNameTypeHash = tribeNameType ? GameCore::Utilities::MakeHash(tribeNameType) : 0;
}

// Linux XP2 RVA 0x21ea290
void BarbarianTribeName::SetTribeType(const char * tribeType) {
    m_TribeType = tribeType ? tribeType : "";
}

// Linux XP2 RVA 0x2283be0
void BarbarianTribeName::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }

// Linux XP2 RVA 0x231ae20
void BarbarianTribeName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ae50
const char * BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x263da70
const char * BarbarianTribeName::GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }

// Linux XP2 RVA 0x26b3290
const GameCore::Definition::BarbarianTribe * BarbarianTribeName::GetTribeTypeReference() const { return m_TribeTypeReference; }

// Linux XP2 RVA 0x2829460
const char * BarbarianTribeName::GetTribeNameType() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x2829760
const char * BarbarianTribeName::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree ? m_ScoutingBehaviorTree.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x28298f0
const char * BarbarianTribeName::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree ? m_RaidingBehaviorTree.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition
