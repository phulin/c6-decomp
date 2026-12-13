#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitDistrictPercent
namespace GameEffects::Effects {
class AdjustPlayerUnitDistrictPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24325b0
    virtual ~AdjustPlayerUnitDistrictPercent();  // virtual slot 0
    // XP2 declaration 0x24a2220
    AdjustPlayerUnitDistrictPercent();
    // XP2 declaration 0x2351da0
    static const char * GetTypeName();
    // XP2 declaration 0x2351db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2351dc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2351e40
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2351e60
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
