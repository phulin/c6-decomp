#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class OwnerCity : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2340c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430d20
    // XP2 declaration 0x2430d50
    virtual ~OwnerCity();
    // XP2 declaration 0x2460600
    OwnerCity();
private:
    GameEffects::ModifierObjectReference m_Object;  // 0x58
};

} // namespace xp2::GameEffects::Collections
