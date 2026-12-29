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

class DiplomacyThirdPartyWarmonger final : public GameEffects::Effects::DiplomacySimpleEffect {
protected:
    int m_LowerLimit;
    int m_PercentOfGrievanceDelta;
public:
    // XP2 declaration 0x23dc460
    static const char * GetTypeName();
    // XP2 declaration 0x23dc470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc550
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc6a0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc6b0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23dc6c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x23dc480
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2438ad0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
    // XP2 declaration 0x23dc600
    int GetTotalGrievancesAgainst(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eSkippedPlayer);
};

} // namespace GameEffects::Effects
