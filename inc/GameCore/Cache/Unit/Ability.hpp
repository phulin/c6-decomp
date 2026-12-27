#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitAbility::EventStream { class Entry; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/UnitAbility/Reflection/Variants1.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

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

} // namespace GameCore::Cache::Unit
