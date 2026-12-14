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
private:
    GameCore::UnitPromotionClassTypes m_eClass;  // offset 0x8
    GameEffects::Instance * m_pGameEffects;  // offset 0x10
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x18
    GameEffects::ModifierId m_ModifierId;  // offset 0x28
};
}
#endif // XP2 scaffold
