#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustBannedDiplomaticActionsSpecificCivilization final : public GameEffects::Effects::PlayerEffect {
    GameCore::AI::DiplomaticActions m_DiploAction;
    GameCore::CivilizationTypes m_CivilizationType;
public:
    // XP2 declaration 0x23cdf70
    static const char * GetTypeName();
    // XP2 declaration 0x23cdf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cdf90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce040
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23ce060
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
