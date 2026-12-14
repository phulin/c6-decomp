#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/CollectionRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CollectionCountAtLeast : public GameEffects::Requirements::CollectionRequirement {
public:
    // XP2 declaration 0x2339120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b40
    virtual ~CollectionCountAtLeast();
    // XP2 declaration 0x24520d0
    CollectionCountAtLeast();
private:
    int m_Count;  // 0xf8
};

} // namespace xp2::GameEffects::Requirements
