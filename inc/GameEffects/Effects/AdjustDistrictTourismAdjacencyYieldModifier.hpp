#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/Effects/DistrictEffect.hpp"

namespace GameEffects::Effects {

class AdjustDistrictTourismAdjacencyYieldModifier final : public GameEffects::Effects::DistrictEffect {
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
public:
    // XP2 declaration 0x234abd0
    static const char * GetTypeName();
    // XP2 declaration 0x234abe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234abf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234acb0
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234acd0
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
