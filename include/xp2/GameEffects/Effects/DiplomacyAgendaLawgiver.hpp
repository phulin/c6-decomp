#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaLawgiver : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23db3d0
    static const char * GetTypeName();
    // XP2 declaration 0x23db3e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23db3f0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23db5d0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
private:
    // XP2 declaration 0x23db790
    int ComputeLawgiverStatus(const GameEffects::PlayerReference & object);
public:
    // XP2 declaration 0x23db8e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2438990
    virtual ~DiplomacyAgendaLawgiver();
protected:
    // XP2 declaration 0x24389b0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x261acf0
    DiplomacyAgendaLawgiver();
private:
    float m_TopPercentage;  // 0x78
    float m_BottomPercentage;  // 0x7c
    int m_TopRankingDiploMod;  // 0x80
    int m_BottomRankingDiploMod;  // 0x84
    int m_BonusIfNotOriginalOwner;  // 0x88
};

} // namespace xp2::GameEffects::Effects
