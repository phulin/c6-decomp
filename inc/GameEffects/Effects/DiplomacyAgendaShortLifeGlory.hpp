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

class DiplomacyAgendaShortLifeGlory final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_iMajorWarBonus;
    int m_iEachWarDeclaredBonus;
    int m_iMaxWarDeclaredBonus;
    int m_iNotAtWarPenalty;
    int m_iSinceWarPenaltyTurns;
public:
    // XP2 declaration 0x23ac340
    static const char * GetTypeName();
    // XP2 declaration 0x23ac350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac550
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac620
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac630
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23ac640
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x23ac360
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23ac390
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
