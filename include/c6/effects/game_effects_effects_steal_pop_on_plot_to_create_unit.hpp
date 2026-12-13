#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::StealPopOnPlotToCreateUnit
namespace GameEffects::Effects {
class StealPopOnPlotToCreateUnit : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2434d70
    // XP2 declaration 0x2434da0
    virtual ~StealPopOnPlotToCreateUnit();  // virtual slot 0
    // XP2 declaration 0x24fa6f0
    StealPopOnPlotToCreateUnit();
    // XP2 declaration 0x2371170
    static const char * GetTypeName();
    // XP2 declaration 0x2371180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2371190
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23712f0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x2371670
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x2371680
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::UnitTypes m_UnitType;  // offset 0x8
    bool m_AllowUniqueOverride;  // offset 0xc
    bool m_AllowAlternative;  // offset 0xd
    int m_Amount;  // offset 0x10
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x18
};
}
#endif // XP2 scaffold
