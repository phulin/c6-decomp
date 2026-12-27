#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantFreeBuilding final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_Building;
    bool m_bIgnorePrereqs;
public:
    // XP2 declaration 0x236a150
    static const char * GetTypeName();
    // XP2 declaration 0x236a160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236a170
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236a210
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236a2b0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236a2c0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
