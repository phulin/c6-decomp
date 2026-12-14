#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitExtractSeaArtifacts : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357680
    static const char * GetTypeName();
    // XP2 declaration 0x2357690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432f70
    virtual ~AdjustUnitExtractSeaArtifacts();
    // XP2 declaration 0x24b8d10
    AdjustUnitExtractSeaArtifacts();
private:
    bool m_Extract;  // 0x8
};

} // namespace xp2::GameEffects::Effects
