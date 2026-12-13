#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGameRealismSetting
namespace GameEffects::Effects {
class AdjustGameRealismSetting : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x2437930
    virtual ~AdjustGameRealismSetting();  // virtual slot 0
    // XP2 declaration 0x25f2b00
    AdjustGameRealismSetting();
    // XP2 declaration 0x23d04a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d04b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d04c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d0530
    virtual bool Apply(GameEffects::GameReference object);  // virtual slot 13
    // XP2 declaration 0x23d0550
    virtual bool Remove(GameEffects::GameReference object);  // virtual slot 14
private:
    int m_Setting;  // offset 0x8
};
}
#endif // XP2 scaffold
