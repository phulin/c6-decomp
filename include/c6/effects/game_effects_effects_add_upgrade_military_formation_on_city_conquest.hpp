#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest
namespace GameEffects::Effects {
class AddUpgradeMilitaryFormationOnCityConquest : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24357d0
    virtual ~AddUpgradeMilitaryFormationOnCityConquest();  // virtual slot 0
    // XP2 declaration 0x2573150
    AddUpgradeMilitaryFormationOnCityConquest();
    // XP2 declaration 0x23a14a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a14b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a14c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a14d0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a14f0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
};
}
#endif // XP2 scaffold
