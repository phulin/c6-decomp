#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class StealPopOnPlotToCreateUnit : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2371170
    static const char * GetTypeName();
    // XP2 declaration 0x2371180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2371190
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23712f0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2371670
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2371680
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2434d70
    // XP2 declaration 0x2434da0
    virtual ~StealPopOnPlotToCreateUnit();
    // XP2 declaration 0x24fa6f0
    StealPopOnPlotToCreateUnit();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
    bool m_AllowUniqueOverride;  // 0xc
    bool m_AllowAlternative;  // 0xd
    int m_Amount;  // 0x10
    GameEffects::ModifierObjectReference m_Owner;  // 0x18
};

} // namespace xp2::GameEffects::Effects
