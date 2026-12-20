#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2438a20 0x261be50
class DiplomacyAgendaTurtler : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    int m_TopRankingDiploMod;  // 0x78
    int m_BottomRankingDiploMod;  // 0x7c
};

} // namespace GameEffects::Effects
