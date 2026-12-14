#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/CollectionRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CollectionAnyMet : public GameEffects::Requirements::CollectionRequirement {
public:
    // XP2 declaration 0x2338f60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b20
    virtual ~CollectionAnyMet();
    // XP2 declaration 0x24518d0
    CollectionAnyMet();
};

} // namespace xp2::GameEffects::Requirements
