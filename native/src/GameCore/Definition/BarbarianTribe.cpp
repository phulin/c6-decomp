#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222100
void GameCore::Definition::BarbarianTribe::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2222110
void GameCore::Definition::BarbarianTribe::SetCityAttackBoldness(int32 cityAttackBoldness) {
    this->m_CityAttackBoldness = cityAttackBoldness;
}

// Linux XP2 RVA 0x2222120
void GameCore::Definition::BarbarianTribe::SetIsIsCoastal(bool isCoastal) {
    this->m_IsCoastal = isCoastal;
}

// Linux XP2 RVA 0x2222140
void GameCore::Definition::BarbarianTribe::SetPercentRangedUnits(int32 percentRangedUnits) {
    this->m_PercentRangedUnits = percentRangedUnits;
}

// Linux XP2 RVA 0x2222150
void GameCore::Definition::BarbarianTribe::SetRaidingBoldness(int32 raidingBoldness) {
    this->m_RaidingBoldness = raidingBoldness;
}

// Linux XP2 RVA 0x2222160
void GameCore::Definition::BarbarianTribe::SetResourceRange(int32 resourceRange) {
    this->m_ResourceRange = resourceRange;
}

// Linux XP2 RVA 0x2222170
void GameCore::Definition::BarbarianTribe::SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn) {
    this->m_TurnsToWarriorSpawn = turnsToWarriorSpawn;
}

// Linux XP2 RVA 0x22833a0
int32 GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ac0f0
void GameCore::Definition::BarbarianTribe::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ac620
uint32 GameCore::Definition::BarbarianTribe::GetTypeHash() const {
    return m_TribeTypeHash;
}

// Linux XP2 RVA 0x263cf60
uint32 GameCore::Definition::BarbarianTribe::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x263cfa0
bool GameCore::Definition::BarbarianTribe::IsIsCoastal() const {
    return m_IsCoastal;
}

// Linux XP2 RVA 0x2829450
int32 GameCore::Definition::BarbarianTribe::GetPercentRangedUnits() const {
    return m_PercentRangedUnits;
}

// Linux XP2 RVA 0x2829580
int32 GameCore::Definition::BarbarianTribe::GetCityAttackBoldness() const {
    return m_CityAttackBoldness;
}

// Linux XP2 RVA 0x2829600
int32 GameCore::Definition::BarbarianTribe::GetRaidingBoldness() const {
    return m_RaidingBoldness;
}

// Linux XP2 RVA 0x28298c0
uint32 GameCore::Definition::BarbarianTribe::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}

// Linux XP2 RVA 0x28299c0
int32 GameCore::Definition::BarbarianTribe::GetTurnsToWarriorSpawn() const {
    return m_TurnsToWarriorSpawn;
}

// Linux XP2 RVA 0x2832cd0
int32 GameCore::Definition::BarbarianTribe::GetResourceRange() const {
    return m_ResourceRange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9990
void BarbarianTribe::SetCityAttackOperation(const char * cityAttackOperation) {
    if (cityAttackOperation) m_CityAttackOperation = cityAttackOperation;
    else m_CityAttackOperation.Empty();
}

// Linux XP2 RVA 0x21e99b0
void BarbarianTribe::SetDefenderTag(const char * defenderTag) {
    if (defenderTag) m_DefenderTag = defenderTag;
    else m_DefenderTag.Empty();
}

// Linux XP2 RVA 0x21e99d0
void BarbarianTribe::SetMeleeTag(const char * meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.Empty();
}

// Linux XP2 RVA 0x21e99f0
void BarbarianTribe::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x21e9a50
void BarbarianTribe::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.Empty();
}

// Linux XP2 RVA 0x21e9a70
void BarbarianTribe::SetRangedTag(const char * rangedTag) {
    if (rangedTag) m_RangedTag = rangedTag;
    else m_RangedTag.Empty();
}

// Linux XP2 RVA 0x21e9a90
void BarbarianTribe::SetRequiredResource(const char * requiredResource) {
    if (requiredResource) m_RequiredResource = requiredResource;
    else m_RequiredResource.Clear();
}

// Linux XP2 RVA 0x21e9b00
void BarbarianTribe::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.Empty();
}

// Linux XP2 RVA 0x21e9b20
void BarbarianTribe::SetScoutTag(const char * scoutTag) {
    if (scoutTag) m_ScoutTag = scoutTag;
    else m_ScoutTag.Empty();
}

// Linux XP2 RVA 0x21e9b40
void BarbarianTribe::SetSiegeTag(const char * siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.Empty();
}

// Linux XP2 RVA 0x21e9b60
void BarbarianTribe::SetSupportTag(const char * supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.Clear();
}

// Linux XP2 RVA 0x21e9bd0
void BarbarianTribe::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2283790
void BarbarianTribe::SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference) { m_RequiredResourceReference = requiredResourceReference; }

// Linux XP2 RVA 0x231ad00
void BarbarianTribe::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ad30
const char * BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}

// Linux XP2 RVA 0x263d430
const char * BarbarianTribe::GetMeleeTag() const { return m_MeleeTag.c_str(); }

// Linux XP2 RVA 0x263d440
const char * BarbarianTribe::GetRangedTag() const { return m_RangedTag.c_str(); }

// Linux XP2 RVA 0x263d450
const char * BarbarianTribe::GetScoutTag() const { return m_ScoutTag.c_str(); }

// Linux XP2 RVA 0x263d460
const char * BarbarianTribe::GetDefenderTag() const { return m_DefenderTag.c_str(); }

// Linux XP2 RVA 0x263d470
const char * BarbarianTribe::GetSiegeTag() const { return m_SiegeTag.c_str(); }

// Linux XP2 RVA 0x263d480
const char * BarbarianTribe::GetSupportTag() const { return m_SupportTag.IsValid() ? m_SupportTag.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2829790
const char * BarbarianTribe::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.c_str();
}

// Linux XP2 RVA 0x2829920
const char * BarbarianTribe::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.c_str();
}

// Linux XP2 RVA 0x2829940
const char * BarbarianTribe::GetCityAttackOperation() const {
    return m_CityAttackOperation.c_str();
}

// Linux XP2 RVA 0x2832cc0
const GameCore::Definition::Resource * BarbarianTribe::GetRequiredResourceReference() const { return m_RequiredResourceReference; }

// Linux XP2 RVA 0x2221f40
BarbarianTribe::BarbarianTribe() = default;

// Linux XP2 RVA 0x2278790
// Linux XP2 RVA 0x2278840
BarbarianTribe::~BarbarianTribe() = default;

// Linux XP2 RVA 0x28299b0
const BarbarianAttackForceReferenceCollection & BarbarianTribe::GetAttackCollection() const {
    return m_AttackCollection;
}

// Linux XP2 RVA 0x2283670
void BarbarianTribe::SetAttackCollection(BarbarianAttackForceReferenceCollection && attackCollection) {
    m_AttackCollection = std::move(attackCollection);
}

// Linux XP2 RVA 0x2832fc0
const BarbarianTribeNameReferenceCollection & BarbarianTribe::GetTribeNames() const {
    return m_TribeNames;
}

// Linux XP2 RVA 0x2283a80
void BarbarianTribe::SetTribeNames(BarbarianTribeNameReferenceCollection && tribeNames) {
    m_TribeNames = std::move(tribeNames);
}

} // namespace GameCore::Definition
