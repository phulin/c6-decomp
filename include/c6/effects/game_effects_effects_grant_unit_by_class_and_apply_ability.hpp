#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitByClassAndApplyAbility
namespace GameEffects::Effects {
class GrantUnitByClassAndApplyAbility : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2434920
    // XP2 declaration 0x2434950
    virtual ~GrantUnitByClassAndApplyAbility();  // virtual slot 0
    // XP2 declaration 0x24effa0
    GrantUnitByClassAndApplyAbility();
    // XP2 declaration 0x236d8e0
    static const char * GetTypeName();
    // XP2 declaration 0x236d8f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d900
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236da80
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x236dd60
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x236dd70
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::UnitPromotionClassTypes m_eClass;  // offset 0x8
    GameEffects::Instance * m_pGameEffects;  // offset 0x10
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x18
    GameEffects::ModifierId m_ModifierId;  // offset 0x28
};
}
#endif // XP2 scaffold
