#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTerrainWorkImpassableModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d53f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24380c0
    virtual ~AdjustPlayerTerrainWorkImpassableModifier();
    // XP2 declaration 0x2606700
    AdjustPlayerTerrainWorkImpassableModifier();
private:
    int m_bValid;  // 0x8
    GameCore::TerrainTypes m_eTerrain;  // 0xc
};

} // namespace xp2::GameEffects::Effects
