#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitTeleport
namespace GameEffects::Effects {
class UnitTeleport : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2434e40
    virtual ~UnitTeleport();  // virtual slot 0
    // XP2 declaration 0x2371ca0
    static const char * GetTypeName();
    // XP2 declaration 0x2371cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2371c70
    UnitTeleport();
    // XP2 declaration 0x2371cc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2371dc0
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x23720f0
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    int m_iMinRange;  // offset 0x8
    int m_iMaxRange;  // offset 0xc
    bool m_bKeepDomain;  // offset 0x10
};
}
#endif // XP2 scaffold
