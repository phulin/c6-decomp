#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class MapHasFeature : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237ad30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24350e0
    virtual ~MapHasFeature();
    // XP2 declaration 0x2511de0
    MapHasFeature();
};

} // namespace xp2::GameEffects::Requirements
