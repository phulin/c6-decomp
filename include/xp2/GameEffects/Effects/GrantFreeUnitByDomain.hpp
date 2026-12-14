#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeUnitByDomain : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236b100
    static const char * GetTypeName();
    // XP2 declaration 0x236b110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b120
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b210
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236b360
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236b370
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2434570
    // XP2 declaration 0x24345a0
    virtual ~GrantFreeUnitByDomain();
    // XP2 declaration 0x24e7b10
    GrantFreeUnitByDomain();
private:
    xp2::Type<"std::__1::string"> m_Domain;  // 0x8
};

} // namespace xp2::GameEffects::Effects
