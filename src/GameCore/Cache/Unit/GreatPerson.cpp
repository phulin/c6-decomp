#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Unit/GreatPerson.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803100
GreatPerson::GreatPerson(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x28031e0
void GreatPerson::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x28031f0
GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}

// Linux XP2 RVA 0x2803200
GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
}

// Linux XP2 RVA 0x2803210
int GreatPerson::GetActionCharges() const {
    return m_Variants.m_iActionCharges;
}

// Linux XP2 RVA 0x2803220
bool GreatPerson::HasPassiveEffect() const {
    return m_Variants.m_bHasPassiveEffect;
}

// Linux XP2 RVA 0x28032c0
GameCore::Cache::Unit::Instance * GreatPerson::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2803430
bool GreatPerson::IsGreatPerson() const {
    return static_cast<int>(m_Variants.m_eIndividual) != -1 && static_cast<int>(m_Variants.m_eClass) != -1;
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803230
String::Basic GreatPerson::GetPassiveNameText() const {
    return m_Variants.m_sPassiveNameText;
}

// Linux XP2 RVA 0x2803250
String::Basic GreatPerson::GetPassiveEffectText() const {
    return m_Variants.m_sPassiveEffectText;
}

} // namespace GameCore::Cache::Unit
