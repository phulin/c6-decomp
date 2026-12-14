#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeResourceInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236ade0
    static const char * GetTypeName();
    // XP2 declaration 0x236adf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434510
    virtual ~GrantFreeResourceInCity();
    // XP2 declaration 0x24e6af0
    GrantFreeResourceInCity();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
