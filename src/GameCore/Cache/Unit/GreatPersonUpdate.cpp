#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "au/GameCore/Cache/Unit/GreatPersonUpdate.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803110
void GreatPerson::Initialize(const GameCore::Unit::GreatPerson* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x2803120
void GreatPerson::Update(const GameCore::Unit::GreatPerson* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::UnitGreatPerson::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x2803180
void GreatPerson::Fill(const GameCore::Unit::GreatPerson* pkSource, GameCore::UnitGreatPerson::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_eIndividual = pkSource->GetIndividual();
    pkBuffer->m_eClass = pkSource->GetClass();
    pkBuffer->m_iActionCharges = pkSource->GetActionCharges();
    pkBuffer->m_bHasPassiveEffect = pkSource->HasPassiveEffect();
    pkSource->GetPassiveNameText(pkBuffer->m_sPassiveNameText);
    pkSource->GetPassiveEffectText(pkBuffer->m_sPassiveEffectText);
}

} // namespace GameCore::Cache::Unit
