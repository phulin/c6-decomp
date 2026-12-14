#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantYieldPerResourceTypeInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236f4c0
    static const char * GetTypeName();
    // XP2 declaration 0x236f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f4e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236f600
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236f670
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236f680
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2434ad0
    virtual ~GrantYieldPerResourceTypeInCity();
    // XP2 declaration 0x24f4080
    GrantYieldPerResourceTypeInCity();
private:
    GameCore::ResourceTypes m_Resource;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
    bool m_Improved;  // 0x14
};

} // namespace xp2::GameEffects::Effects
