#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachUnitModifier
namespace GameEffects::Effects {
class AttachUnitModifier : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x259b510
    AttachUnitModifier();
    // No separate body
    AttachUnitModifier(const GameEffects::Effects::AttachUnitModifier &);
    // No separate body
    AttachUnitModifier(GameEffects::Effects::AttachUnitModifier &&);
    // No separate body
    GameEffects::Effects::AttachUnitModifier & operator=(const GameEffects::Effects::AttachUnitModifier &);
    // No separate body
    GameEffects::Effects::AttachUnitModifier & operator=(GameEffects::Effects::AttachUnitModifier &&);
    // XP2 declaration 0x2436a20
    // XP2 declaration 0x2436a50
    virtual ~AttachUnitModifier();  // virtual slot 0
    // XP2 declaration 0x23ab6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ab700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ab750
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23ab8a0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x23aba50
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
private:
    GameEffects::Instance * m_pGameEffects;  // offset 0x8
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x10
    GameEffects::ModifierId m_ModifierId;  // offset 0x20
};
}
#endif // XP2 scaffold
