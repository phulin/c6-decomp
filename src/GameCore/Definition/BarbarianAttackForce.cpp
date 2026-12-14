#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char* attackForceType) {
    m_AttackForceType = attackForceType ? attackForceType : "";
    m_AttackForceTypeHash = attackForceType ? GameCore::Utilities::MakeHash(attackForceType) : 0;
}

// Linux XP2 RVA 0x21e9450
void BarbarianAttackForce::SetMaxTargetDifficulty(const char* maxTargetDifficulty) {
    if (maxTargetDifficulty) m_MaxTargetDifficulty = maxTargetDifficulty;
    else m_MaxTargetDifficulty.reset();
}

// Linux XP2 RVA 0x21e94b0
void BarbarianAttackForce::SetMeleeTag(const char* meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.reset();
}

// Linux XP2 RVA 0x21e9510
void BarbarianAttackForce::SetMinTargetDifficulty(const char* minTargetDifficulty) {
    if (minTargetDifficulty) m_MinTargetDifficulty = minTargetDifficulty;
    else m_MinTargetDifficulty.reset();
}

// Linux XP2 RVA 0x21e9570
void BarbarianAttackForce::SetRangeTag(const char* rangeTag) {
    if (rangeTag) m_RangeTag = rangeTag;
    else m_RangeTag.reset();
}

// Linux XP2 RVA 0x21e95d0
void BarbarianAttackForce::SetSiegeTag(const char* siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.reset();
}

// Linux XP2 RVA 0x21e9630
void BarbarianAttackForce::SetSupportTag(const char* supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.reset();
}

// Linux XP2 RVA 0x2221bc0
BarbarianAttackForce::BarbarianAttackForce() = default;

// Linux XP2 RVA 0x22786f0
// Linux XP2 RVA 0x2278750
BarbarianAttackForce::~BarbarianAttackForce() = default;

// Linux XP2 RVA 0x231acc0
void BarbarianAttackForce::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231acf0
const char* BarbarianAttackForce::GetTypeName() const {
    return m_AttackForceType.c_str();
}

// Linux XP2 RVA 0x26b32a0
const char* BarbarianAttackForce::GetMeleeTag() const {
    return m_MeleeTag ? m_MeleeTag->c_str() : nullptr;
}

// Linux XP2 RVA 0x26b32d0
const char* BarbarianAttackForce::GetRangeTag() const {
    return m_RangeTag ? m_RangeTag->c_str() : nullptr;
}

// Linux XP2 RVA 0x26b3300
const char* BarbarianAttackForce::GetSiegeTag() const {
    return m_SiegeTag ? m_SiegeTag->c_str() : nullptr;
}

// Linux XP2 RVA 0x26b3330
const char* BarbarianAttackForce::GetSupportTag() const {
    return m_SupportTag ? m_SupportTag->c_str() : nullptr;
}

} // namespace GameCore::Definition
