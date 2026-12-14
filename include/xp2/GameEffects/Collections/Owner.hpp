#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class Owner : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2326fa0
    static const char * GetTypeName();
    // XP2 declaration 0x2326fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24309c0
    virtual ~Owner();
    // XP2 declaration 0x243e8c0
    Owner();
};

} // namespace xp2::GameEffects::Collections
