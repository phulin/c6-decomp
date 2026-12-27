#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ProjectTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustProjectProduction final : public GameEffects::Effects::CityEffect {
    GameCore::ProjectTypes m_ProjectType;
    int m_Amount;
public:
    // XP2 declaration 0x23a84d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a84e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a84f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a85b0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a85e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
