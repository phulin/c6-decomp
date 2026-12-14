#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AssignDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x235d390
    static const char * GetTypeName();
    // XP2 declaration 0x235d3a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235d3b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235d5c0
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x235d690
    virtual bool Remove(GameEffects::DistrictReference object);
    // XP2 declaration 0x24339b0
    // XP2 declaration 0x24339e0
    virtual ~AssignDistrictProperty();
    // XP2 declaration 0x24cf6d0
    AssignDistrictProperty();
private:
    uint32_t m_Key;  // 0x8
    xp2::Type<"std::__1::string"> m_Value;  // 0x10
    xp2::Type<"std::__1::string"> m_RemoveValue;  // 0x28
};

} // namespace xp2::GameEffects::Effects
