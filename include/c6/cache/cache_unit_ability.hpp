#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Ability
namespace GameCore::Cache::Unit {
class Ability {
public:
    // XP2 declaration 0x27f4600
    ~Ability();
    // XP2 declaration 0x27fb030
    Ability(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x27fb040
    void Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects);
    // XP2 declaration 0x27fb050
    void Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27fb110
    void Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27afa10
    const Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > & GetAbilities() const;
    // No separate body
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x27fb0c0
    static void Fill(const GameCore::Unit::Instance * pkUnit, GameCore::UnitAbility::Reflection::Variants1 * pkBuffer);
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // offset 0x0
    GameCore::UnitAbility::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold
