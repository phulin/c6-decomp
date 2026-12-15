#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9990
void BarbarianTribe::SetCityAttackOperation(const char* cityAttackOperation) {
    m_CityAttackOperation = cityAttackOperation ? cityAttackOperation : "";
}

// Linux XP2 RVA 0x21e99b0
void BarbarianTribe::SetDefenderTag(const char* defenderTag) {
    m_DefenderTag = defenderTag ? defenderTag : "";
}

// Linux XP2 RVA 0x21e99d0
void BarbarianTribe::SetMeleeTag(const char* meleeTag) {
    m_MeleeTag = meleeTag ? meleeTag : "";
}

// Linux XP2 RVA 0x21e99f0
void BarbarianTribe::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x21e9a50
void BarbarianTribe::SetRaidingBehaviorTree(const char* raidingBehaviorTree) {
    m_RaidingBehaviorTree = raidingBehaviorTree ? raidingBehaviorTree : "";
}

// Linux XP2 RVA 0x21e9a70
void BarbarianTribe::SetRangedTag(const char* rangedTag) {
    m_RangedTag = rangedTag ? rangedTag : "";
}

// Linux XP2 RVA 0x21e9a90
void BarbarianTribe::SetRequiredResource(const char* requiredResource) {
    if (requiredResource) m_RequiredResource = requiredResource;
    else m_RequiredResource.reset();
}

// Linux XP2 RVA 0x21e9b00
void BarbarianTribe::SetScoutingBehaviorTree(const char* scoutingBehaviorTree) {
    m_ScoutingBehaviorTree = scoutingBehaviorTree ? scoutingBehaviorTree : "";
}

// Linux XP2 RVA 0x21e9b20
void BarbarianTribe::SetScoutTag(const char* scoutTag) {
    m_ScoutTag = scoutTag ? scoutTag : "";
}

// Linux XP2 RVA 0x21e9b40
void BarbarianTribe::SetSiegeTag(const char* siegeTag) {
    m_SiegeTag = siegeTag ? siegeTag : "";
}

// Linux XP2 RVA 0x21e9b60
void BarbarianTribe::SetSupportTag(const char* supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.reset();
}

// Linux XP2 RVA 0x21e9bd0
void BarbarianTribe::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? GameCore::Utilities::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x2221f40
BarbarianTribe::BarbarianTribe() = default;

// Linux XP2 RVA 0x2278790
// Linux XP2 RVA 0x2278840
BarbarianTribe::~BarbarianTribe() = default;

// Linux XP2 RVA 0x231ad00
void BarbarianTribe::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ad30
const char* BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}

// Linux XP2 RVA 0x2829790
const char* BarbarianTribe::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.c_str();
}

// Linux XP2 RVA 0x2829920
const char* BarbarianTribe::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.c_str();
}

// Linux XP2 RVA 0x2829940
const char* BarbarianTribe::GetCityAttackOperation() const {
    return m_CityAttackOperation.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22833a0
    [[nodiscard]] std::int32_t BarbarianTribe::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2222100
    void BarbarianTribe::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ac0f0
    void BarbarianTribe::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22ac620
    [[nodiscard]] std::uint32_t BarbarianTribe::GetTypeHash() const { return m_TribeTypeHash; }

    // Linux XP2 RVA 0x2222110
    void BarbarianTribe::SetCityAttackBoldness(std::int32_t cityAttackBoldness) { m_CityAttackBoldness = cityAttackBoldness; }

    // Linux XP2 RVA 0x2222120
    void BarbarianTribe::SetIsIsCoastal(bool isCoastal) { m_IsCoastal = isCoastal; }

    // Linux XP2 RVA 0x2222140
    void BarbarianTribe::SetPercentRangedUnits(std::int32_t percentRangedUnits) { m_PercentRangedUnits = percentRangedUnits; }

    // Linux XP2 RVA 0x2222150
    void BarbarianTribe::SetRaidingBoldness(std::int32_t raidingBoldness) { m_RaidingBoldness = raidingBoldness; }

    // Linux XP2 RVA 0x2222160
    void BarbarianTribe::SetResourceRange(std::int32_t resourceRange) { m_ResourceRange = resourceRange; }

    // Linux XP2 RVA 0x2222170
    void BarbarianTribe::SetTurnsToWarriorSpawn(std::int32_t turnsToWarriorSpawn) { m_TurnsToWarriorSpawn = turnsToWarriorSpawn; }

    // Linux XP2 RVA 0x28299b0
    [[nodiscard]] const BarbarianAttackForceReferenceCollection& BarbarianTribe::GetAttackCollection() const { return m_AttackCollection; }

    // Linux XP2 RVA 0x2283670
    void BarbarianTribe::SetAttackCollection(BarbarianAttackForceReferenceCollection&& attackCollection) { m_AttackCollection = std::move(attackCollection); }

    // Linux XP2 RVA 0x2283790
    void BarbarianTribe::SetRequiredResourceReference(const Resource* requiredResourceReference) { m_RequiredResourceReference = requiredResourceReference; }

    // Linux XP2 RVA 0x2283a80
    void BarbarianTribe::SetTribeNames(BarbarianTribeNameReferenceCollection&& tribeNames) { m_TribeNames = std::move(tribeNames); }

    // Linux XP2 RVA 0x263d460
    [[nodiscard]] const char* BarbarianTribe::GetDefenderTag() const { return m_DefenderTag.c_str(); }

    // Linux XP2 RVA 0x263d430
    [[nodiscard]] const char* BarbarianTribe::GetMeleeTag() const { return m_MeleeTag.c_str(); }

    // Linux XP2 RVA 0x263d440
    [[nodiscard]] const char* BarbarianTribe::GetRangedTag() const { return m_RangedTag.c_str(); }

    // Linux XP2 RVA 0x2832cc0
    [[nodiscard]] const Resource* BarbarianTribe::GetRequiredResourceReference() const { return m_RequiredResourceReference; }

    // Linux XP2 RVA 0x263d450
    [[nodiscard]] const char* BarbarianTribe::GetScoutTag() const { return m_ScoutTag.c_str(); }

    // Linux XP2 RVA 0x263d470
    [[nodiscard]] const char* BarbarianTribe::GetSiegeTag() const { return m_SiegeTag.c_str(); }

    // Linux XP2 RVA 0x263d480
    [[nodiscard]] const char* BarbarianTribe::GetSupportTag() const { return m_SupportTag ? m_SupportTag->c_str() : nullptr; }

    // Linux XP2 RVA 0x2832fc0
    [[nodiscard]] const DefinitionReferenceCollection<BarbarianTribeName>& BarbarianTribe::GetTribeNames() const { return m_TribeNames; }

    // Linux XP2 RVA 0x263cfa0
    [[nodiscard]] bool BarbarianTribe::IsIsCoastal() const { return m_IsCoastal; }

    // Linux XP2 RVA 0x2829580
    [[nodiscard]] std::int32_t BarbarianTribe::GetCityAttackBoldness() const { return m_CityAttackBoldness; }

    // Linux XP2 RVA 0x263cf60
    [[nodiscard]] std::uint32_t BarbarianTribe::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2829450
    [[nodiscard]] std::int32_t BarbarianTribe::GetPercentRangedUnits() const { return m_PercentRangedUnits; }

    // Linux XP2 RVA 0x2829600
    [[nodiscard]] std::int32_t BarbarianTribe::GetRaidingBoldness() const { return m_RaidingBoldness; }

    // Linux XP2 RVA 0x2832cd0
    [[nodiscard]] std::int32_t BarbarianTribe::GetResourceRange() const { return m_ResourceRange; }

    // Linux XP2 RVA 0x28298c0
    [[nodiscard]] std::uint32_t BarbarianTribe::GetTribeTypeHash() const { return m_TribeTypeHash; }

    // Linux XP2 RVA 0x28299c0
    [[nodiscard]] std::int32_t BarbarianTribe::GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

}
