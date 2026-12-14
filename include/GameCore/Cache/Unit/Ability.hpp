#pragma once

#include "xp2/types.hpp"
#include "GameCore/UnitAbility/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27f4600 (implicit destructor)
class Ability {
public:
    // DWARF: const Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > & GetAbilities() const;
    const ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>>& GetAbilities() const;
    Ability(GameCore::Cache::Unit::Instance * pkParent);
    void Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects);
    void Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck);
    static void Fill(const GameCore::Unit::Instance * pkUnit, GameCore::UnitAbility::Reflection::Variants1 * pkBuffer);
    void Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEntry, bool bUpdateChildObjects);
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    GameCore::UnitAbility::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::Unit
