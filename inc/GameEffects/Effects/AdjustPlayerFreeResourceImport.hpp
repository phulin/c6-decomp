#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerFreeResourceImport final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
public:
    // XP2 declaration 0x234e880
    static const char * GetTypeName();
    // XP2 declaration 0x234e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234e8a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234e960
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234e980
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
