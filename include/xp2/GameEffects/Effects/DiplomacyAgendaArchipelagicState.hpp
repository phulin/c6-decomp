#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaArchipelagicState : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2360100
    static const char * GetTypeName();
    // XP2 declaration 0x2360110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2360120
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23603a0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
private:
    // XP2 declaration 0x23605b0
    GameCore::FixedPoint GetIslandPercentage(const GameEffects::PlayerReference & object);
public:
    // XP2 declaration 0x23606e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23606f0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360700
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433c80
    virtual ~DiplomacyAgendaArchipelagicState();
protected:
    // XP2 declaration 0x2433ca0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d4ae0
    DiplomacyAgendaArchipelagicState();
private:
    GameCore::FixedPoint m_fAcceptableIslandPercentage;  // 0x78
    int m_iMaxTilesSmallIsland;  // 0x7c
    int m_iMaxTilesMediumIsland;  // 0x80
    int m_iMaxTilesLargeIsland;  // 0x84
    int m_iMaxPositiveModifier;  // 0x88
    int m_iMaxNegativeModifier;  // 0x8c
};

} // namespace xp2::GameEffects::Effects
