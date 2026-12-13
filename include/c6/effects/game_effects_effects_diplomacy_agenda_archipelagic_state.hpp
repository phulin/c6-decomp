#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaArchipelagicState
namespace GameEffects::Effects {
class DiplomacyAgendaArchipelagicState : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433c80
    virtual ~DiplomacyAgendaArchipelagicState();  // virtual slot 0
    // XP2 declaration 0x24d4ae0
    DiplomacyAgendaArchipelagicState();
    // XP2 declaration 0x2360100
    static const char * GetTypeName();
    // XP2 declaration 0x2360110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23603a0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23606e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23606f0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2360700
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433ca0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23605b0
    GameCore::FixedPoint GetIslandPercentage(const GameEffects::PlayerReference & object);
    // XP2 declaration 0x2360120
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    GameCore::FixedPoint m_fAcceptableIslandPercentage;  // offset 0x78
    int m_iMaxTilesSmallIsland;  // offset 0x7c
    int m_iMaxTilesMediumIsland;  // offset 0x80
    int m_iMaxTilesLargeIsland;  // offset 0x84
    int m_iMaxPositiveModifier;  // offset 0x88
    int m_iMaxNegativeModifier;  // offset 0x8c
};
}
#endif // XP2 scaffold
