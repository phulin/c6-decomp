#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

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
    m_TribeNameTypeHash = tribeNameType ? GameCore::Utilities::MakeHash(tribeNameType) : 0;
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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2283840
    [[nodiscard]] std::int32_t BarbarianTribeName::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2222660
    void BarbarianTribeName::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22add50
    void BarbarianTribeName::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22ae280
    [[nodiscard]] std::uint32_t BarbarianTribeName::GetTypeHash() const { return m_TribeNameTypeHash; }

    // Linux XP2 RVA 0x2222670
    void BarbarianTribeName::SetNumMilitary(const std::optional<std::int32_t>& numMilitary) { m_NumMilitary = numMilitary; }

    // Linux XP2 RVA 0x22226a0
    void BarbarianTribeName::SetNumScouts(const std::optional<std::int32_t>& numScouts) { m_NumScouts = numScouts; }

    // Linux XP2 RVA 0x22226b0
    void BarbarianTribeName::SetPercentRangedUnits(const std::optional<std::int32_t>& percentRangedUnits) { m_PercentRangedUnits = percentRangedUnits; }

    // Linux XP2 RVA 0x22226c0
    void BarbarianTribeName::SetRaidingBoldness(const std::optional<std::int32_t>& raidingBoldness) { m_RaidingBoldness = raidingBoldness; }

    // Linux XP2 RVA 0x22226d0
    void BarbarianTribeName::SetTurnsToWarriorSpawn(const std::optional<std::int32_t>& turnsToWarriorSpawn) { m_TurnsToWarriorSpawn = turnsToWarriorSpawn; }

    // Linux XP2 RVA 0x2829950
    [[nodiscard]] const BarbarianAttackForceReferenceCollection& BarbarianTribeName::GetAttackCollection() const { return m_AttackCollection; }

    // Linux XP2 RVA 0x2283b60
    void BarbarianTribeName::SetAttackCollection(BarbarianAttackForceReferenceCollection&& attackCollection) { m_AttackCollection = std::move(attackCollection); }

    // Linux XP2 RVA 0x2283be0
    void BarbarianTribeName::SetTribeTypeReference(const BarbarianTribe* tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }

    // Linux XP2 RVA 0x28293f0
    [[nodiscard]] std::optional<std::int32_t> BarbarianTribeName::GetNumMilitary() const { return m_NumMilitary; }

    // Linux XP2 RVA 0x28293d0
    [[nodiscard]] std::optional<std::int32_t> BarbarianTribeName::GetNumScouts() const { return m_NumScouts; }

    // Linux XP2 RVA 0x2829430
    [[nodiscard]] std::optional<std::int32_t> BarbarianTribeName::GetPercentRangedUnits() const { return m_PercentRangedUnits; }

    // Linux XP2 RVA 0x28295e0
    [[nodiscard]] std::optional<std::int32_t> BarbarianTribeName::GetRaidingBoldness() const { return m_RaidingBoldness; }

    // Linux XP2 RVA 0x263da70
    [[nodiscard]] const char* BarbarianTribeName::GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }

    // Linux XP2 RVA 0x26b3290
    [[nodiscard]] const BarbarianTribe* BarbarianTribeName::GetTribeTypeReference() const { return m_TribeTypeReference; }

    // Linux XP2 RVA 0x2829410
    [[nodiscard]] std::optional<std::int32_t> BarbarianTribeName::GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

    // Linux XP2 RVA 0x282a3b0
    [[nodiscard]] std::uint32_t BarbarianTribeName::GetCollectionIndex() const { return m_CollectionIndex; }

}
