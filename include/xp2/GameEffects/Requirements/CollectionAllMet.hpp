#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/CollectionRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CollectionAllMet : public GameEffects::Requirements::CollectionRequirement {
public:
    // XP2 declaration 0x2338d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b00
    virtual ~CollectionAllMet();
    // XP2 declaration 0x2451030
    CollectionAllMet();
private:
    unsigned int m_MinimumCount;  // 0xf8
};

} // namespace xp2::GameEffects::Requirements
