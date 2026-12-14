#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char* attackForceType) {
    m_AttackForceType = attackForceType ? attackForceType : "";
    m_AttackForceTypeHash = attackForceType ? c6::initialization::MakeHash(attackForceType) : 0;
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

// XP2 pending 0x231acc0
void BarbarianAttackForce::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231acc0: push   r14
    0x231acc2: push   rbx
    0x231acc3: push   rax
    0x231acc4: mov    r14,rsi
    0x231acc7: mov    rbx,rdi
    0x231acca: call   1e75f50 <GameCore::Definition::BarbarianAttackForce::GetTypeName() const@plt>
    0x231accf: mov    rdi,rbx
    0x231acd2: mov    rsi,r14
    0x231acd5: mov    rdx,rax
    0x231acd8: add    rsp,0x8
    0x231acdc: pop    rbx
    0x231acdd: pop    r14
    0x231acdf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231acc0);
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
