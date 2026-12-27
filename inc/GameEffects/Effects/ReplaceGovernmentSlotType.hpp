#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class ReplaceGovernmentSlotType final : public GameEffects::Effects::PlayerEffect {
    GameCore::GovernmentSlotTypes m_eReplacedGovernmentSlotType;
    GameCore::GovernmentSlotTypes m_eAddedGovernmentSlotType;
    bool m_bReplacesAll;
public:
    // XP2 declaration 0x23aeda0
    static const char * GetTypeName();
    // XP2 declaration 0x23aedb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aee10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aeef0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23aef20
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
