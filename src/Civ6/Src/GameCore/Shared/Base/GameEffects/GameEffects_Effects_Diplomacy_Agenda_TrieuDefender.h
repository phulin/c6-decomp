#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaTrieuDefender final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_maxBonus;
    int m_maxPenalty;
    int m_incrementPeace;
    int m_incrementWar;
public:
    // XP2 declaration 0x2364e40
    static const char * GetTypeName();
    // XP2 declaration 0x2364e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365010
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23650d0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23650e0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23650f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2364fd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2364e60
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2365000
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
};

} // namespace GameEffects::Effects
