#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitProperty
namespace GameEffects::Effects {
class AdjustUnitProperty : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2433590
    virtual ~AdjustUnitProperty();  // virtual slot 0
    // XP2 declaration 0x24c64b0
    AdjustUnitProperty();
    // XP2 declaration 0x235a930
    static const char * GetTypeName();
    // XP2 declaration 0x235a940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a950
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235aa40
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x235aa90
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    int32_t m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
