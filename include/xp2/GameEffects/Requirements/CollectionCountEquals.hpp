#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/CollectionRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CollectionCountEquals : public GameEffects::Requirements::CollectionRequirement {
public:
    // XP2 declaration 0x2339280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b60
    virtual ~CollectionCountEquals();
    // XP2 declaration 0x24528d0
    CollectionCountEquals();
private:
    int m_Count;  // 0xf8
};

} // namespace xp2::GameEffects::Requirements
