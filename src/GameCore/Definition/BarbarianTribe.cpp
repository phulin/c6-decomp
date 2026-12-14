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
