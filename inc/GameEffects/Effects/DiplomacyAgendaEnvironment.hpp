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

class DiplomacyAgendaEnvironment final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_iPlotFeatureRemovedValue;
    int m_iNationalParkConstructedValue;
    int m_iForestPlacedValue;
    int m_iMaxDiploMagnitude;
    int m_iHighScoreThreshold;
    int m_iLowScoreThreshold;
    int m_iScoreAllowancePerEra;
public:
    // XP2 declaration 0x2361b00
    static const char * GetTypeName();
    // XP2 declaration 0x2361b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2361eb0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361ef0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361f00
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2361f10
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433d90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2361c40
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2361b20
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
};

} // namespace GameEffects::Effects
