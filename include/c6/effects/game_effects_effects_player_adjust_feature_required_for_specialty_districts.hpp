#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts
namespace GameEffects::Effects {
class PlayerAdjustFeatureRequiredForSpecialtyDistricts : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2434ba0
    virtual ~PlayerAdjustFeatureRequiredForSpecialtyDistricts();  // virtual slot 0
    // XP2 declaration 0x24f5bd0
    PlayerAdjustFeatureRequiredForSpecialtyDistricts();
    // XP2 declaration 0x236fe90
    static const char * GetTypeName();
    // XP2 declaration 0x236fea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236fee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236ff50
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x236ff70
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::FeatureTypes m_eFeatureType;  // offset 0x8
};
}
#endif // XP2 scaffold
