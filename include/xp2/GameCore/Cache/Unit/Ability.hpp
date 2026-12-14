#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Unit {

class Ability {
public:
    // XP2 declaration 0x27afa10
    // DWARF: const Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > & GetAbilities() const;
    const xp2::Type<"Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> >"> & GetAbilities() const;
    // XP2 declaration 0x27f4600
    ~Ability();
    // XP2 declaration 0x27fb030
    Ability(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x27fb040
    void Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects);
    // XP2 declaration 0x27fb050
    void Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27fb0c0
    static void Fill(const GameCore::Unit::Instance * pkUnit, GameCore::UnitAbility::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27fb110
    void Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEntry, bool bUpdateChildObjects);
private:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::UnitAbility::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::Unit
