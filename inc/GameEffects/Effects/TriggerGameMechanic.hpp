#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/LocalizationString.hpp"
#include "GameEffects/Effects/GameEffect.hpp"
#include "GameEffects/GameReference.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameEffects::Effects {

class TriggerGameMechanic final : public GameEffects::Effects::GameEffect {
    GameCore::LocalizationString m_MechanicName;
public:
    // XP2 declaration 0x2371a60
    static const char * GetTypeName();
    // XP2 declaration 0x2371a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2371aa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2371b50
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x2371bc0
    virtual bool Remove(GameEffects::GameReference object);
    // XP2 declaration 0x2371bd0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
