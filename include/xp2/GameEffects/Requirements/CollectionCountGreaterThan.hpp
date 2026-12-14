#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/CollectionRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CollectionCountGreaterThan : public GameEffects::Requirements::CollectionRequirement {
public:
    // XP2 declaration 0x23393f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b80
    virtual ~CollectionCountGreaterThan();
    // XP2 declaration 0x24530d0
    CollectionCountGreaterThan();
private:
    int m_Count;  // 0xf8
};

} // namespace xp2::GameEffects::Requirements
