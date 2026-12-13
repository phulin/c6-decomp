#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToAdjacentPlotUnits
namespace GameEffects::Effects {
class AttachModifierToAdjacentPlotUnits : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x259a9d0
    AttachModifierToAdjacentPlotUnits();
    // No separate body
    AttachModifierToAdjacentPlotUnits(const GameEffects::Effects::AttachModifierToAdjacentPlotUnits &);
    // No separate body
    AttachModifierToAdjacentPlotUnits(GameEffects::Effects::AttachModifierToAdjacentPlotUnits &&);
    // No separate body
    GameEffects::Effects::AttachModifierToAdjacentPlotUnits & operator=(const GameEffects::Effects::AttachModifierToAdjacentPlotUnits &);
    // No separate body
    GameEffects::Effects::AttachModifierToAdjacentPlotUnits & operator=(GameEffects::Effects::AttachModifierToAdjacentPlotUnits &&);
    // XP2 declaration 0x2436980
    // XP2 declaration 0x24369b0
    virtual ~AttachModifierToAdjacentPlotUnits();  // virtual slot 0
    // XP2 declaration 0x23aad10
    static const char * GetTypeName();
    // XP2 declaration 0x23aad20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aad70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23aaf50
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x23ab220
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x23ab230
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameEffects::Instance * m_pGameEffects;  // offset 0x8
    GameEffects::ModifierId m_ModifierId;  // offset 0x10
    GameEffects::ArgumentList m_Arguments;  // offset 0x28
};
}
#endif // XP2 scaffold
