#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaKaitiakitanga final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_TopPercentage;
    float m_BottomPercentage;
    int m_TopRankingDiploMod;
    int m_BottomRankingDiploMod;
public:
    // XP2 declaration 0x23daca0
    static const char * GetTypeName();
    // XP2 declaration 0x23dacb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dae50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23db3c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    // XP2 declaration 0x2438980
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23dacc0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
