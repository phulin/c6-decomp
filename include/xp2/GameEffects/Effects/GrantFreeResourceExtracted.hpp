#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeResourceExtracted : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23dcb50
    static const char * GetTypeName();
    // XP2 declaration 0x23dcb60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438b60
    virtual ~GrantFreeResourceExtracted();
    // XP2 declaration 0x261ea60
    GrantFreeResourceExtracted();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
