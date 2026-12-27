#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class CityGrantRandomResourceProduct final : public GameEffects::Effects::CityEffect {
    GameCore::ResourceTypes m_eResourceType;
public:
    // XP2 declaration 0x235eda0
    static const char * GetTypeName();
    // XP2 declaration 0x235edb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235edf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235ee60
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235eea0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x235eeb0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
