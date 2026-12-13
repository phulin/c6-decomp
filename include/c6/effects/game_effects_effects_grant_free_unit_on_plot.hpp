#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitOnPlot
namespace GameEffects::Effects {
class GrantFreeUnitOnPlot : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x24345e0
    // XP2 declaration 0x2434610
    virtual ~GrantFreeUnitOnPlot();  // virtual slot 0
    // XP2 declaration 0x24e8710
    GrantFreeUnitOnPlot();
    // XP2 declaration 0x236b530
    static const char * GetTypeName();
    // XP2 declaration 0x236b540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b550
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236b670
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x236b980
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x236b990
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::UnitTypes m_UnitType;  // offset 0x8
    bool m_AllowUniqueOverride;  // offset 0xc
    bool m_AllowAlternative;  // offset 0xd
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x10
};
}
#endif // XP2 scaffold
