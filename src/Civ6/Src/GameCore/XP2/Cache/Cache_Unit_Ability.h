#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitAbility::EventStream { class Entry; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitAbility_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Unit {

class Ability {
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;
    GameCore::UnitAbility::Reflection::Variants1 m_kVariants;
public:
    // XP2 declaration 0x27fb030
    Ability(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x27fb040
    void Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects);
    // XP2 declaration 0x27fb050
    void Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27fb110
    void Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27afa10
    const ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > & GetAbilities() const;
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x27fb0c0
    static void Fill(const GameCore::Unit::Instance * pkUnit, GameCore::UnitAbility::Reflection::Variants1 * pkBuffer);
};

// Linux XP2 RVA 0x27afa10
inline const ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > & Ability::GetAbilities() const {
    return m_kVariants.m_aAbilities;
}

} // namespace GameCore::Cache::Unit
