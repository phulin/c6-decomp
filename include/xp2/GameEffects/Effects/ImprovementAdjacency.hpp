#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class ImprovementAdjacency : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236f690
    static const char * GetTypeName();
    // XP2 declaration 0x236f6a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434af0
    // XP2 declaration 0x2434b20
    virtual ~ImprovementAdjacency();
    // XP2 declaration 0x24f4630
    ImprovementAdjacency();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::ImprovementTypes m_Improvement;  // 0xc
    GameCore::YieldTypes m_Yield;  // 0x10
    int m_TilesRequired;  // 0x14
    int m_Amount;  // 0x18
    GameCore::LocalizationString m_Description;  // 0x20
};

} // namespace xp2::GameEffects::Effects
