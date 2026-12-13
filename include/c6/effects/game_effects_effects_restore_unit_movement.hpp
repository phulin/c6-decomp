#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::RestoreUnitMovement
namespace GameEffects::Effects {
class RestoreUnitMovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2434d50
    virtual ~RestoreUnitMovement();  // virtual slot 0
    // XP2 declaration 0x24fa170
    RestoreUnitMovement();
    // XP2 declaration 0x2371090
    static const char * GetTypeName();
    // XP2 declaration 0x23710a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23710b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2371110
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x2371160
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    bool b_MovementOnly;  // offset 0x8
};
}
#endif // XP2 scaffold
