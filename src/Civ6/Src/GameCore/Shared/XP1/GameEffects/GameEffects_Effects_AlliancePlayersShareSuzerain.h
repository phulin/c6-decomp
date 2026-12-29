#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AlliancePlayersShareSuzerain final : public GameEffects::Effects::BaseEffect {
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x259a430
    AlliancePlayersShareSuzerain() = default;
    AlliancePlayersShareSuzerain(const GameEffects::Effects::AlliancePlayersShareSuzerain &);
    AlliancePlayersShareSuzerain(GameEffects::Effects::AlliancePlayersShareSuzerain &&);
    GameEffects::Effects::AlliancePlayersShareSuzerain & operator=(const GameEffects::Effects::AlliancePlayersShareSuzerain &);
    GameEffects::Effects::AlliancePlayersShareSuzerain & operator=(GameEffects::Effects::AlliancePlayersShareSuzerain &&);
    // XP2 declaration 0x2436930
    // XP2 declaration 0x2436960
    virtual ~AlliancePlayersShareSuzerain() = default;
    // XP2 declaration 0x23aabf0
    static const char * GetTypeName();
    // XP2 declaration 0x23aac00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aac10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aac70
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23aacc0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {
}
