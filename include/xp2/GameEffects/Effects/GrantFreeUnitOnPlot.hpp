#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeUnitOnPlot : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x236b530
    static const char * GetTypeName();
    // XP2 declaration 0x236b540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b550
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b670
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236b980
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236b990
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x24345e0
    // XP2 declaration 0x2434610
    virtual ~GrantFreeUnitOnPlot();
    // XP2 declaration 0x24e8710
    GrantFreeUnitOnPlot();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
    bool m_AllowUniqueOverride;  // 0xc
    bool m_AllowAlternative;  // 0xd
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
