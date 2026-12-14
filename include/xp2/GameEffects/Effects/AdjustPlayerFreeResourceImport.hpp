#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerFreeResourceImport : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e880
    static const char * GetTypeName();
    // XP2 declaration 0x234e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24320a0
    virtual ~AdjustPlayerFreeResourceImport();
    // XP2 declaration 0x2495700
    AdjustPlayerFreeResourceImport();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
