#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitTagEraProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235b940
    static const char * GetTypeName();
    // XP2 declaration 0x235b950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433770
    // XP2 declaration 0x24337a0
    virtual ~AdjustUnitTagEraProduction();
    // XP2 declaration 0x24ca5f0
    AdjustUnitTagEraProduction();
private:
    xp2::Type<"std::__1::string"> m_ClassTag;  // 0x8
    GameCore::EraTypes m_EraType;  // 0x20
    int m_Amount;  // 0x24
};

} // namespace xp2::GameEffects::Effects
