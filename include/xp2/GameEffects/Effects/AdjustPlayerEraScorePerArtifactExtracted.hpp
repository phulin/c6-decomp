#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerArtifactExtracted : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6080
    static const char * GetTypeName();
    // XP2 declaration 0x23a6090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436030
    virtual ~AdjustPlayerEraScorePerArtifactExtracted();
    // XP2 declaration 0x2587af0
    AdjustPlayerEraScorePerArtifactExtracted();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
