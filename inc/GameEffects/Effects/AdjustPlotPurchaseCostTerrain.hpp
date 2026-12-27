#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TerrainTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustPlotPurchaseCostTerrain final : public GameEffects::Effects::CityEffect {
    int m_Amount;
    GameCore::TerrainTypes m_TerrainType;
public:
    // XP2 declaration 0x23d5fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5ff0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d60b0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23d60d0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
