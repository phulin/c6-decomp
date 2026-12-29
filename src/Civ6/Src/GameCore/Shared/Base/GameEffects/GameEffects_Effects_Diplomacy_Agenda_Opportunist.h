#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaOpportunist final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_iRecentSurpriseWarBonus;
    int m_iSurpriseWarDegradeTurns;
    int m_iEachSurpriseWarBonus;
    int m_iNeverSurpriseWarPenalty;
public:
    // XP2 declaration 0x23639a0
    static const char * GetTypeName();
    // XP2 declaration 0x23639b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2363c10
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2363cc0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2363cd0
    virtual bool SupportsRemove() const;
protected:
    // XP2 declaration 0x2363a70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2363aa0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
