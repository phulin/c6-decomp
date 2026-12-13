#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerScienceVP
namespace GameEffects::Effects {
class AdjustPlayerScienceVP : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437fc0
    virtual ~AdjustPlayerScienceVP();  // virtual slot 0
    // XP2 declaration 0x2603bb0
    AdjustPlayerScienceVP();
    // XP2 declaration 0x23d4b30
    static const char * GetTypeName();
    // XP2 declaration 0x23d4b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4b50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d4be0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23d4c20
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::FixedPoint m_xAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
