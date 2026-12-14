#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaHornChestLoins : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23abea0
    static const char * GetTypeName();
    // XP2 declaration 0x23abeb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23abec0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23ac0e0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac320
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac330
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2436aa0
    virtual ~DiplomacyAgendaHornChestLoins();
protected:
    // XP2 declaration 0x2436ac0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x259c0c0
    DiplomacyAgendaHornChestLoins();
private:
    float m_TopPercentage;  // 0x78
    float m_BottomPercentage;  // 0x7c
    int m_TopRankingDiploMod;  // 0x80
    int m_BottomRankingDiploMod;  // 0x84
    int m_CantBuildDiploMod;  // 0x88
    GameCore::CivicTypes m_eCantBuildCivic;  // 0x8c
};

} // namespace xp2::GameEffects::Effects
