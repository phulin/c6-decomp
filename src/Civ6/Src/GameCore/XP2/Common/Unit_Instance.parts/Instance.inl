#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20a9180
inline int Instance::GetDamage() const {
    return m_iDamage.get();
}

// Linux XP2 RVA 0x20a8dc0
inline bool Instance::IsDead() const {
    return GetDamage() >= GetMaxDamage();
}

// Linux XP2 RVA 0x213d020
inline Experience& Instance::EditExperience() {
    return m_kExperience.edit();
}

// Linux XP2 RVA 0x241fee0
inline Religion& Instance::EditReligion() {
    return m_kReligion.edit();
}

// Linux XP2 RVA 0x2421030
inline Espionage& Instance::EditEspionage() {
    return m_kEspionage.edit();
}

// Linux XP2 RVA 0x24224d0
inline CombatModifiers& Instance::EditCombatModifiers() {
    return m_kCombatModifers.edit();
}

// Linux XP2 RVA 0x2422630
inline MovementModifiers& Instance::EditMovementModifiers() {
    return m_kMovementModifiers.edit();
}

// Linux XP2 RVA 0x24228b0
inline Archaeology& Instance::EditArchaeology() {
    return m_kArchaeology.edit();
}

// Linux XP2 RVA 0x24229e0
inline GreatPerson& Instance::EditGreatPerson() {
    return m_kGreatPerson.edit();
}

// Linux XP2 RVA 0x2423000
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x2423180
inline Trade& Instance::EditTrade() {
    return m_kTrade.edit();
}

// Linux XP2 RVA 0x2423e60
inline HealthModifiers& Instance::EditHealthModifiers() {
    return m_kHealthModifiers.edit();
}

// Linux XP2 RVA 0x242cb80
inline RockBand& Instance::EditRockBand() {
    return m_kRockBand.edit();
}

// Linux XP2 RVA 0x265ae50
inline Hero& Instance::EditHero() {
    return m_kHero.edit();
}

// Linux XP2 RVA 0x20e0900
inline const Religion& Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x213ca00
inline const AI::Planning::Instance* Instance::GetAiPlanner() const {
    return m_aiPlanner;
}

} // namespace GameCore::Unit
