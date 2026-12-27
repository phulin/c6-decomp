#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TerrainTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTerrainWorkImpassableModifier final : public GameEffects::Effects::PlayerEffect {
    int m_bValid;
    GameCore::TerrainTypes m_eTerrain;
public:
    // XP2 declaration 0x23d53f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5410
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d54b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d54e0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
