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

class DiplomacyAgendaKublaiPax final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_topMilitaryBonus;
    int m_topThirdMilitaryBonus;
    int m_bottomHalfMilitaryPenalty;
    int m_gptBonus;
    int m_gptPenalty;
public:
    // XP2 declaration 0x2362870
    static const char * GetTypeName();
    // XP2 declaration 0x2362880
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2362a90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2362d60
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2362d70
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2362d80
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2362a50
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2362890
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2362a80
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
};

} // namespace GameEffects::Effects
