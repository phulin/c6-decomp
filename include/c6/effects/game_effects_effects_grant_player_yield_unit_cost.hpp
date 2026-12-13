#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerYieldUnitCost
namespace GameEffects::Effects {
class GrantPlayerYieldUnitCost : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2434730
    virtual ~GrantPlayerYieldUnitCost();  // virtual slot 0
    // XP2 declaration 0x24ebcd0
    GrantPlayerYieldUnitCost();
    // XP2 declaration 0x236c2f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c310
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236c3d0
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x236c530
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    GameCore::YieldTypes m_Yield;  // offset 0x8
    int m_UnitCostPercent;  // offset 0xc
};
}
#endif // XP2 scaffold
