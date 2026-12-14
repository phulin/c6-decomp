#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433ff0
class DiplomacyAgendaZealot : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2365a50
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2365b20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    // XP2 declaration 0x2434010
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24db9d0
    DiplomacyAgendaZealot();
private:
    int m_TopRankingDiploMod;  // 0x78
    int m_BottomRankingDiploMod;  // 0x7c
};

} // namespace GameEffects::Effects
