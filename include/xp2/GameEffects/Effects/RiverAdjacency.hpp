#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class RiverAdjacency : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23aef40
    static const char * GetTypeName();
    // XP2 declaration 0x23aef50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436e50
    // XP2 declaration 0x2436e80
    virtual ~RiverAdjacency();
    // XP2 declaration 0x25a2fd0
    RiverAdjacency();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
    GameCore::LocalizationString m_Description;  // 0x18
};

} // namespace xp2::GameEffects::Effects
