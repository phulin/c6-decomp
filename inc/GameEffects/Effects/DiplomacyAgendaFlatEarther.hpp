#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaFlatEarther final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_TopRankingDiploMod;
    int m_DiploModForCircumnavigation;
    int m_DiploModPerSpaceport;
    int m_DiploModPerSpaceProject;
public:
    // XP2 declaration 0x23da5c0
    static const char * GetTypeName();
    // XP2 declaration 0x23da5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23da750
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23da8b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    // XP2 declaration 0x2438920
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23da5e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
