#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class CityGrantRandomResourceProduct : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235edb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433bc0
    virtual ~CityGrantRandomResourceProduct();
    // XP2 declaration 0x24d2510
    CityGrantRandomResourceProduct();
private:
    GameCore::ResourceTypes m_eResourceType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
