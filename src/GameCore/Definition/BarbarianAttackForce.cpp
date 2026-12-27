#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianAttackForce.cpp.h"

































namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
        m_AttackForceTypeHash = GameCore::Utilities::MakeHash(attackForceType);
    } else {
        m_AttackForceType.Empty();
        m_AttackForceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e9450
void BarbarianAttackForce::SetMaxTargetDifficulty(const char * maxTargetDifficulty) {
    if (maxTargetDifficulty) m_MaxTargetDifficulty = maxTargetDifficulty;
    else m_MaxTargetDifficulty.Clear();
}

// Linux XP2 RVA 0x21e94b0
void BarbarianAttackForce::SetMeleeTag(const char * meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.Clear();
}

// Linux XP2 RVA 0x21e9510
void BarbarianAttackForce::SetMinTargetDifficulty(const char * minTargetDifficulty) {
    if (minTargetDifficulty) m_MinTargetDifficulty = minTargetDifficulty;
    else m_MinTargetDifficulty.Clear();
}

// Linux XP2 RVA 0x21e9570
void BarbarianAttackForce::SetRangeTag(const char * rangeTag) {
    if (rangeTag) m_RangeTag = rangeTag;
    else m_RangeTag.Clear();
}

// Linux XP2 RVA 0x21e95d0
void BarbarianAttackForce::SetSiegeTag(const char * siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.Clear();
}

// Linux XP2 RVA 0x21e9630
void BarbarianAttackForce::SetSupportTag(const char * supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.Clear();
}







// Linux XP2 RVA 0x231acf0
const char * BarbarianAttackForce::GetTypeName() const {
    return m_AttackForceType.c_str();
}















} // namespace GameCore::Definition
