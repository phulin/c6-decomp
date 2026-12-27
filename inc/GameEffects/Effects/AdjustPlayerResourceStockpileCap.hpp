#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerResourceStockpileCap final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_eResource;
    int m_iAmount;
public:
    // XP2 declaration 0x23d4620
    static const char * GetTypeName();
    // XP2 declaration 0x23d4630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4640
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4700
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4890
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
