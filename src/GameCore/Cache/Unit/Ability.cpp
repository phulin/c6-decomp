#include "GameCore/Cache/Unit/Ability.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "c6/initialization/starting_grants.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27afa10
const ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>>& Ability::GetAbilities() const {
    return m_kVariants.m_aAbilities;
}

// Linux XP2 RVA 0x27fb030
Ability::Ability(GameCore::Cache::Unit::Instance* pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27fb040
void Ability::Initialize(const GameCore::Unit::Instance* pkUnit, bool) {
    Update(pkUnit, false, false);
}

// Linux XP2 RVA 0x27fb050
void Ability::Update(const GameCore::Unit::Instance* pkUnit, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_kVariants) check;
        Fill(pkUnit, &check);
    }
    Fill(pkUnit, &m_kVariants);
}

// Linux XP2 RVA 0x27fb0c0
void Ability::Fill(const GameCore::Unit::Instance* pkUnit, GameCore::UnitAbility::Reflection::Variants1* pkBuffer) {
    const auto abilities = pkUnit->veteran.GetAbilities();
    pkBuffer->m_aAbilities.clear();
    for (auto ability : abilities)
        pkBuffer->m_aAbilities.push_back(static_cast<GameCore::UnitAbilityTypes>(ability));
}

// Linux XP2 RVA 0x27fb110
void Ability::Update(const GameCore::Cache::UnitAbility::EventStream::Entry& kEntry, bool) {
    m_kVariants = kEntry.m_kVariants;
}

} // namespace GameCore::Cache::Unit
