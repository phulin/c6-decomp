#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierPlotUnitsEffect
namespace GameEffects::Effects {
class AttachModifierPlotUnitsEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x259af80
    AttachModifierPlotUnitsEffect();
    // No separate body
    AttachModifierPlotUnitsEffect(const GameEffects::Effects::AttachModifierPlotUnitsEffect &);
    // No separate body
    AttachModifierPlotUnitsEffect(GameEffects::Effects::AttachModifierPlotUnitsEffect &&);
    // No separate body
    GameEffects::Effects::AttachModifierPlotUnitsEffect & operator=(const GameEffects::Effects::AttachModifierPlotUnitsEffect &);
    // No separate body
    GameEffects::Effects::AttachModifierPlotUnitsEffect & operator=(GameEffects::Effects::AttachModifierPlotUnitsEffect &&);
    // XP2 declaration 0x24369d0
    // XP2 declaration 0x2436a00
    virtual ~AttachModifierPlotUnitsEffect();  // virtual slot 0
    // XP2 declaration 0x23ab240
    static const char * GetTypeName();
    // XP2 declaration 0x23ab250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ab2a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23ab480
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x23ab6d0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x23ab6e0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameEffects::Instance * m_pGameEffects;  // offset 0x8
    GameEffects::ModifierId m_ModifierId;  // offset 0x10
    GameEffects::ArgumentList m_Arguments;  // offset 0x28
};
}
#endif // XP2 scaffold
