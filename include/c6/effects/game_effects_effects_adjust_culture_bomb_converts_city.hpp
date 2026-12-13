#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCultureBombConvertsCity
namespace GameEffects::Effects {
class AdjustCultureBombConvertsCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24317f0
    virtual ~AdjustCultureBombConvertsCity();  // virtual slot 0
    // XP2 declaration 0x2480300
    AdjustCultureBombConvertsCity();
    // XP2 declaration 0x2349db0
    static const char * GetTypeName();
    // XP2 declaration 0x2349dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349dd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2349e40
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2349e60
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    bool m_bConvertsCity;  // offset 0x8
};
}
#endif // XP2 scaffold
