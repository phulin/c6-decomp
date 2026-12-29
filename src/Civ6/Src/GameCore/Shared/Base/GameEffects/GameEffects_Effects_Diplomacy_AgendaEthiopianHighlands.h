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

class DiplomacyAgendaEthiopianHighlands final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_nearHillsPenalty;
    int m_offHillsBonus;
    int m_iMaxDiploMagnitude;
    int m_iHighScoreThreshold;
    int m_iLowScoreThreshold;
public:
    // XP2 declaration 0x235f910
    static const char * GetTypeName();
    // XP2 declaration 0x235f920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235fd50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235fd90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235fdb0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x235fdc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x235faf0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x235f930
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235fb40
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
};

} // namespace GameEffects::Effects
