#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2438990
class DiplomacyAgendaLawgiver : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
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
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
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

} // namespace GameEffects::Effects
