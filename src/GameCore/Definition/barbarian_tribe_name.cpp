#include "GameCore/Definition/barbarian_tribe_name.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea170
void BarbarianTribeName::SetRaidingBehaviorTree(const char* raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.reset();
}

// Linux XP2 RVA 0x21ea1d0
void BarbarianTribeName::SetScoutingBehaviorTree(const char* scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.reset();
}

// Linux XP2 RVA 0x21ea230
void BarbarianTribeName::SetTribeDisplayName(const char* tribeDisplayName) {
    m_TribeDisplayName = tribeDisplayName ? tribeDisplayName : "";
}

// Linux XP2 RVA 0x21ea250
void BarbarianTribeName::SetTribeNameType(const char* tribeNameType) {
    m_TribeNameType = tribeNameType ? tribeNameType : "";
    m_TribeNameTypeHash = tribeNameType ? c6::initialization::MakeHash(tribeNameType) : 0;
}

// Linux XP2 RVA 0x21ea290
void BarbarianTribeName::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
}

// Linux XP2 RVA 0x2222570
BarbarianTribeName::BarbarianTribeName() = default;

// Linux XP2 RVA 0x2278930
// Linux XP2 RVA 0x2278990
BarbarianTribeName::~BarbarianTribeName() = default;

// Linux XP2 RVA 0x231ae20
void BarbarianTribeName::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ae50
const char* BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x2829460
const char* BarbarianTribeName::GetTribeNameType() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x2829760
const char* BarbarianTribeName::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree ? m_ScoutingBehaviorTree->c_str() : nullptr;
}

// Linux XP2 RVA 0x28298f0
const char* BarbarianTribeName::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree ? m_RaidingBehaviorTree->c_str() : nullptr;
}

} // namespace GameCore::Definition
