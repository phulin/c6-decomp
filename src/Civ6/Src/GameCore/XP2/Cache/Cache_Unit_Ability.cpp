#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.parts/Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Cache/Unit/Ability.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27fb030
Ability::Ability(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27fb040
void Ability::Initialize(const GameCore::Unit::Instance * pkUnit, bool) {
    Update(pkUnit, false, false);
}

// Linux XP2 RVA 0x27fb050
void Ability::Update(const GameCore::Unit::Instance * pkUnit, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_kVariants) check;
        Fill(pkUnit, &check);
    }
    Fill(pkUnit, &m_kVariants);
}

// Linux XP2 RVA 0x27fb110
void Ability::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEntry, bool) {
    m_kVariants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x27fb0c0
void Ability::Fill(const GameCore::Unit::Instance * pkUnit, GameCore::UnitAbility::Reflection::Variants1 * pkBuffer) {
    pkBuffer->m_aAbilities = pkUnit->GetAbilities();
}

} // namespace GameCore::Cache::Unit
