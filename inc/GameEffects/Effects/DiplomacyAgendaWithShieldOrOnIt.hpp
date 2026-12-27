#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaWithShieldOrOnIt final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_iWentToWarBonus;
    int m_iMinWarLengthTurns;
    int m_iAvoidedWarPenalty;
    int m_iturnsToRampAWP;
    int m_iPaidForPeacePenalty;
    int m_iturnsToFadeP4P;
    int m_iMaxDiploMagnitude;
    int m_iHighScoreThreshold;
    int m_iLowScoreThreshold;
public:
    // XP2 declaration 0x2365140
    static const char * GetTypeName();
    // XP2 declaration 0x2365150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365970
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23659c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23659d0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23659e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2365480
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2365160
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23654d0
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
};

} // namespace GameEffects::Effects
