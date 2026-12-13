#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity
namespace GameEffects::Effects {
class PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2434c00
    virtual ~PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity();  // virtual slot 0
    // XP2 declaration 0x24f6bd0
    PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity();
    // XP2 declaration 0x23700e0
    static const char * GetTypeName();
    // XP2 declaration 0x23700f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370100
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2370120
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23701a0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
};
}
#endif // XP2 scaffold
