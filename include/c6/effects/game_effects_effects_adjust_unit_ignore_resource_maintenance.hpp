#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance
namespace GameEffects::Effects {
class AdjustUnitIgnoreResourceMaintenance : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x24331a0
    virtual ~AdjustUnitIgnoreResourceMaintenance();  // virtual slot 0
    // XP2 declaration 0x24be310
    AdjustUnitIgnoreResourceMaintenance();
    // XP2 declaration 0x2358920
    static const char * GetTypeName();
    // XP2 declaration 0x2358930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23589a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2358a00
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x2358a20
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    bool m_bIgnore;  // offset 0x8
};
}
#endif // XP2 scaffold
